#pragma once

#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>

namespace nexus
{

    inline constexpr const char *VIRTUAL_HOST = "nexus.local";
    inline constexpr const char *VIRTUAL_ORIGIN = "https://nexus.local";
    inline constexpr std::uint16_t DEFAULT_LAN_PORT = 8443;
    inline constexpr std::uint32_t PBKDF2_ITERATIONS = 100000;
    inline constexpr int MAX_LOGIN_ATTEMPTS = 5;
    inline constexpr std::int64_t LOCKOUT_SECONDS = 60;
    inline constexpr std::int64_t DEFAULT_IDLE_TIMEOUT_SEC = 900;
    inline constexpr int SOFT_DELETE_RETENTION_DAYS = 30;
    inline constexpr int MAX_LOGO_DIMENSION_PX = 256;

    struct CurrencyInfo
    {
        std::string code;
        std::string symbol;
        std::string name;
    };

    struct BrandAccent
    {
        std::string key;
        std::string lightHex;
        std::string darkHex;
        std::string label;
    };

    struct AppPaths
    {
        std::filesystem::path dataDir;
        std::filesystem::path dbPath;
        std::filesystem::path brandingDir;
        std::filesystem::path backupsDir;
    };

    inline const std::vector<CurrencyInfo> &supportedCurrencies()
    {
        static const std::vector<CurrencyInfo> list = {
            {"EGP", "E\xC2\xA3", "Egyptian Pound"},
            {"SAR", "SAR", "Saudi Riyal"},
            {"AED", "AED", "UAE Dirham"},
            {"USD", "$", "US Dollar"},
            {"EUR", "\xE2\x82\xAC", "Euro"}};
        return list;
    }

    inline const std::vector<BrandAccent> &supportedAccents()
    {
        static const std::vector<BrandAccent> list = {
            {"cobalt", "#2563EB", "#3B82F6", "Nexus Cobalt"},
            {"emerald", "#059669", "#10B981", "Emerald"},
            {"indigo", "#4F46E5", "#6366F1", "Indigo"},
            {"charcoal", "#1E293B", "#475569", "Slate Charcoal"},
            {"amber", "#D97706", "#F59E0B", "Amber Gold"},
            {"crimson", "#DC2626", "#EF4444", "Crimson"},
            {"teal", "#0D9488", "#14B8A6", "Teal"},
            {"violet", "#7C3AED", "#8B5CF6", "Violet"}};
        return list;
    }

    inline const std::vector<std::string> &supportedPresets()
    {
        static const std::vector<std::string> list = {
            "orders",
            "subscriptions",
            "projects",
            "services",
            "quotes"};
        return list;
    }

    inline AppPaths resolveAppPaths()
    {
        // Stored under %ProgramData% so installer upgrades in Program Files leave data intact.
        char *envBuf = nullptr;
        std::size_t envLen = 0;
        std::filesystem::path base("C:\\ProgramData");
        if (_dupenv_s(&envBuf, &envLen, "ProgramData") == 0 && envBuf != nullptr)
        {
            if (*envBuf != '\0')
            {
                base = std::filesystem::path(envBuf);
            }
            std::free(envBuf);
        }
        std::filesystem::path root = base / "Nexus";
        return {
            root,
            root / "nexus.db",
            root / "branding",
            root / "backups"};
    }

    inline void ensureAppDirectories(const AppPaths &paths)
    {
        std::filesystem::create_directories(paths.dataDir);
        std::filesystem::create_directories(paths.brandingDir);
        std::filesystem::create_directories(paths.backupsDir);
    }

    inline const CurrencyInfo *findCurrency(const std::string &code)
    {
        for (const auto &item : supportedCurrencies())
        {
            if (item.code == code)
            {
                return &item;
            }
        }
        return nullptr;
    }

    inline bool isValidAccent(const std::string &key)
    {
        for (const auto &item : supportedAccents())
        {
            if (item.key == key)
            {
                return true;
            }
        }
        return false;
    }

    inline bool isValidPreset(const std::string &preset)
    {
        for (const auto &item : supportedPresets())
        {
            if (item == preset)
            {
                return true;
            }
        }
        return false;
    }

}