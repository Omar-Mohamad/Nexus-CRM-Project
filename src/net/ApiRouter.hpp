#pragma once

#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#include "core/AuthManager.hpp"
#include "core/Config.hpp"
#include "core/CrmService.hpp"
#include "json.hpp"

namespace nexus {

using nlohmann::json;

struct NodeConfig {
    std::string mode = "UNCONFIGURED";
    std::string hostIp = "127.0.0.1";
    std::uint16_t port = DEFAULT_LAN_PORT;
    std::vector<std::uint8_t> pairingKey;
    std::string cachedLogoFilename;
};

class ApiRouter {
public:
    ApiRouter(AuthManager& auth, CrmService& crm, const AppPaths& paths);
    ~ApiRouter();

    ApiRouter(const ApiRouter&) = delete;
    ApiRouter& operator=(const ApiRouter&) = delete;

    void startLanServerIfHost();
    void stopLanServer();

    std::string handleIpcJson(const std::string& rawRequest);
    std::string resolveActiveLogoPath() const;

private:
    json dispatchLocal(
        const std::string& action,
        const std::string& sessionToken,
        const json& payload,
        const std::string& workstationIp
    );
    json forwardToHost(const json& requestEnvelope);
    void cacheWorkstationLogo(const std::string& filename, const std::string& base64Data);
    void syncWorkstationLogoIfNeeded(const json& bootObj);

    NodeConfig loadNodeConfig() const;
    void saveNodeConfig(const NodeConfig& cfg) const;
    void startLanServer(std::uint16_t port);

    AuthManager& auth_;
    CrmService& crm_;
    AppPaths paths_;

    mutable std::mutex nodeMutex_;
    NodeConfig node_;

    mutable std::mutex replayMutex_;
    std::unordered_map<std::string, std::int64_t> seenNonces_;

    struct ServerHolder;
    std::unique_ptr<ServerHolder> server_;
    std::thread serverThread_;
    std::atomic<bool> serverRunning_{false};
};

}