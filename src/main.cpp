#include <windows.h>
#include <shlwapi.h>
#include <wrl.h>
#include <winsock2.h>

#include <atomic>
#include <condition_variable>
#include <exception>
#include <filesystem>
#include <fstream>
#include <memory>
#include <mutex>
#include <string>
#include <thread>

#include "WebView2.h"
#include "core/AuthManager.hpp"
#include "core/Config.hpp"
#include "core/CrmService.hpp"
#include "core/Database.hpp"
#include "net/ApiRouter.hpp"

using namespace std;
using Microsoft::WRL::Callback;
using Microsoft::WRL::ComPtr;
using namespace nexus;

namespace
{

    constexpr UINT WM_IPC_COMPLETE = WM_APP + 1;

    ComPtr<ICoreWebView2Controller> g_controller;
    ComPtr<ICoreWebView2> g_webview;
    unique_ptr<ApiRouter> g_router;

    atomic<bool> g_shuttingDown{false};
    mutex g_ipcMutex;
    condition_variable g_ipcCv;
    size_t g_inFlightIpc = 0;

    wstring toWide(const string &utf8)
    {
        if (utf8.empty())
            return L"";
        int len = MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), nullptr, 0);
        wstring out(static_cast<size_t>(len), L'\0');
        MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), out.data(), len);
        return out;
    }

    string toUtf8(const wstring &wide)
    {
        if (wide.empty())
            return "";
        int len = WideCharToMultiByte(CP_UTF8, 0, wide.data(), static_cast<int>(wide.size()), nullptr, 0, nullptr, nullptr);
        string out(static_cast<size_t>(len), '\0');
        WideCharToMultiByte(CP_UTF8, 0, wide.data(), static_cast<int>(wide.size()), out.data(), len, nullptr, nullptr);
        return out;
    }

    filesystem::path getExeDir()
    {
        wchar_t buf[MAX_PATH]{};
        GetModuleFileNameW(nullptr, buf, MAX_PATH);
        return filesystem::path(buf).parent_path();
    }

    wstring mimeFromExtension(const filesystem::path &path)
    {
        string ext = path.extension().string();
        if (ext == ".svg")
            return L"image/svg+xml";
        if (ext == ".jpg" || ext == ".jpeg")
            return L"image/jpeg";
        if (ext == ".webp")
            return L"image/webp";
        return L"image/png";
    }

}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_SIZE:
        if (g_controller)
        {
            RECT bounds{};
            GetClientRect(hwnd, &bounds);
            g_controller->put_Bounds(bounds);
        }
        return 0;

    case WM_IPC_COMPLETE:
    {
        auto *responseUtf8 = reinterpret_cast<string *>(lParam);
        if (g_webview && responseUtf8)
        {
            wstring wide = toWide(*responseUtf8);
            g_webview->PostWebMessageAsJson(wide.c_str());
        }
        delete responseUtf8;
        return 0;
    }

    case WM_DESTROY:
        if (g_router)
        {
            g_router->stopLanServer();
        }
        PostQuitMessage(0);
        return 0;

    default:
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

void initWebView(HWND hwnd)
{
    filesystem::path uiDir = getExeDir() / "ui";
    filesystem::path userDataDir = resolveAppPaths().dataDir / "webview2";

    auto envHandler = Callback<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>(
        [hwnd, uiDir](HRESULT envResult, ICoreWebView2Environment *env) -> HRESULT
        {
            if (FAILED(envResult) || !env)
                return envResult;

            ComPtr<ICoreWebView2Environment> envRef = env;
            auto ctrlHandler = Callback<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>(
                [hwnd, uiDir, envRef](HRESULT ctrlResult, ICoreWebView2Controller *controller) -> HRESULT
                {
                    if (FAILED(ctrlResult) || !controller)
                        return ctrlResult;

                    g_controller = controller;
                    g_controller->get_CoreWebView2(&g_webview);

                    RECT bounds{};
                    GetClientRect(hwnd, &bounds);
                    g_controller->put_Bounds(bounds);

                    ComPtr<ICoreWebView2_3> webview3;
                    if (SUCCEEDED(g_webview.As(&webview3)))
                    {
                        webview3->SetVirtualHostNameToFolderMapping(
                            L"nexus.local",
                            uiDir.c_str(),
                            COREWEBVIEW2_HOST_RESOURCE_ACCESS_KIND_ALLOW);

                        filesystem::path brandingDir = resolveAppPaths().brandingDir;
                        error_code dirEc;
                        filesystem::create_directories(brandingDir, dirEc);
                        webview3->SetVirtualHostNameToFolderMapping(
                            L"branding.nexus.local",
                            brandingDir.c_str(),
                            COREWEBVIEW2_HOST_RESOURCE_ACCESS_KIND_ALLOW);
                    }

                    g_webview->add_WebMessageReceived(
                        Callback<ICoreWebView2WebMessageReceivedEventHandler>(
                            [hwnd](ICoreWebView2 *, ICoreWebView2WebMessageReceivedEventArgs *args) -> HRESULT
                            {
                                LPWSTR rawJson = nullptr;
                                if (FAILED(args->get_WebMessageAsJson(&rawJson)) || !rawJson)
                                {
                                    return S_OK;
                                }
                                string reqUtf8 = toUtf8(rawJson);
                                CoTaskMemFree(rawJson);

                                {
                                    lock_guard<mutex> lock(g_ipcMutex);
                                    if (g_shuttingDown.load())
                                    {
                                        return S_OK;
                                    }
                                    ++g_inFlightIpc;
                                }

                                thread([hwnd, reqUtf8]()
                                       {
                                    if (!g_shuttingDown.load())
                                    {
                                        string resp = g_router ? g_router->handleIpcJson(reqUtf8) : "{}";
                                        lock_guard<mutex> lock(g_ipcMutex);
                                        if (!g_shuttingDown.load() && IsWindow(hwnd))
                                        {
                                            PostMessageW(hwnd, WM_IPC_COMPLETE, 0, reinterpret_cast<LPARAM>(new string(resp)));
                                        }
                                    }
                                    {
                                        lock_guard<mutex> lock(g_ipcMutex);
                                        if (g_inFlightIpc > 0)
                                        {
                                            --g_inFlightIpc;
                                        }
                                        if (g_inFlightIpc == 0)
                                        {
                                            g_ipcCv.notify_all();
                                        }
                                    } })
                                    .detach();
                                return S_OK;
                            })
                            .Get(),
                        nullptr);

                    g_webview->add_DocumentTitleChanged(
                        Callback<ICoreWebView2DocumentTitleChangedEventHandler>(
                            [hwnd](ICoreWebView2 *sender, IUnknown *) -> HRESULT
                            {
                                LPWSTR title = nullptr;
                                if (SUCCEEDED(sender->get_DocumentTitle(&title)) && title)
                                {
                                    SetWindowTextW(hwnd, title);
                                    CoTaskMemFree(title);
                                }
                                return S_OK;
                            })
                            .Get(),
                        nullptr);

                    g_webview->Navigate(L"https://nexus.local/index.html");
                    return S_OK;
                });

            return env->CreateCoreWebView2Controller(hwnd, ctrlHandler.Get());
        });

    CreateCoreWebView2EnvironmentWithOptions(
        nullptr,
        userDataDir.c_str(),
        nullptr,
        envHandler.Get());
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow)
{
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    WSADATA wsa{};
    WSAStartup(MAKEWORD(2, 2), &wsa);

    int exitCode = 0;
    try
    {
        AppPaths paths = resolveAppPaths();
        ensureAppDirectories(paths);

        Database db;
        db.open(paths.dbPath);
        db.initSchema();

        AuthManager auth(db);
        CrmService crm(db, auth, paths);
        crm.purgeExpiredCustomers();

        g_router = make_unique<ApiRouter>(auth, crm, paths);
        g_router->startLanServerIfHost();

        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(WNDCLASSEXW);
        wc.lpfnWndProc = WindowProc;
        wc.hInstance = hInstance;
        wc.lpszClassName = L"NexusDesktopWindow";
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.hIcon = static_cast<HICON>(LoadImageW(
            hInstance,
            MAKEINTRESOURCEW(101),
            IMAGE_ICON,
            GetSystemMetrics(SM_CXICON),
            GetSystemMetrics(SM_CYICON),
            LR_DEFAULTCOLOR));
        wc.hIconSm = static_cast<HICON>(LoadImageW(
            hInstance,
            MAKEINTRESOURCEW(101),
            IMAGE_ICON,
            GetSystemMetrics(SM_CXSMICON),
            GetSystemMetrics(SM_CYSMICON),
            LR_DEFAULTCOLOR));
        RegisterClassExW(&wc);

        HWND hwnd = CreateWindowExW(
            0,
            wc.lpszClassName,
            L"Nexus",
            WS_OVERLAPPEDWINDOW,
            CW_USEDEFAULT,
            CW_USEDEFAULT,
            1360,
            840,
            nullptr,
            nullptr,
            hInstance,
            nullptr);

        ShowWindow(hwnd, nCmdShow);
        UpdateWindow(hwnd);
        initWebView(hwnd);

        MSG msg{};
        while (GetMessageW(&msg, nullptr, 0, 0))
        {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        {
            unique_lock<mutex> lock(g_ipcMutex);
            g_shuttingDown.store(true);
            g_ipcCv.wait(lock, []()
                         { return g_inFlightIpc == 0; });
        }

        g_router.reset();
        db.close();
        exitCode = static_cast<int>(msg.wParam);
    }
    catch (const exception &ex)
    {
        g_router.reset();
        wstring message = toWide(ex.what());
        MessageBoxW(nullptr, message.c_str(), L"Nexus Startup Error", MB_OK | MB_ICONERROR);
        exitCode = 1;
    }

    WSACleanup();
    CoUninitialize();
    return exitCode;
}
