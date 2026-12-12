cmake_minimum_required(VERSION 3.20)
project(Nexus LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

set(WEBVIEW2_NATIVE "${CMAKE_CURRENT_SOURCE_DIR}/packages/Microsoft.Web.WebView2/build/native")

add_executable(Nexus WIN32
    third_party/sqlite3.c
    src/app.rc
    src/main.cpp
    src/core/CryptoEngine.cpp
    src/core/Database.cpp
    src/core/AuthManager.cpp
    src/core/CrmService.cpp
    src/net/ApiRouter.cpp
)

target_include_directories(Nexus PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party"
    "${WEBVIEW2_NATIVE}/include"
)

target_compile_definitions(Nexus PRIVATE
    UNICODE
    _UNICODE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
    _CRT_SECURE_NO_WARNINGS
)

target_link_libraries(Nexus PRIVATE
    "${WEBVIEW2_NATIVE}/x64/WebView2LoaderStatic.lib"
    bcrypt
    crypt32
    shlwapi
    ws2_32
)

add_custom_command(TARGET Nexus POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/ui"
        "$<TARGET_FILE_DIR:Nexus>/ui"
)