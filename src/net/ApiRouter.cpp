#include "httplib.h"
#include "net/ApiRouter.hpp"
#include "core/CryptoEngine.hpp"

#include <cstdlib>
#include <fstream>
#include <stdexcept>

using namespace std;

namespace nexus
{

    struct ApiRouter::ServerHolder
    {
        httplib::Server http;
    };

    namespace
    {

        string encodeBase64(const vector<uint8_t> &data)
        {
            static constexpr char ALPHABET[] =
                "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
            string out;
            int val = 0;
            int valb = -6;
            for (uint8_t c : data)
            {
                val = (val << 8) + c;
                valb += 8;
                while (valb >= 0)
                {
                    out.push_back(ALPHABET[(val >> valb) & 0x3F]);
                    valb -= 6;
                }
            }
            if (valb > -6)
            {
                out.push_back(ALPHABET[((val << 8) >> (valb + 8)) & 0x3F]);
            }
            while (out.size() % 4 != 0)
            {
                out.push_back('=');
            }
            return out;
        }

        vector<uint8_t> decodeBase64(const string &input)
        {
            static const int TABLE[256] = {
                -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 62, -1, -1, -1, 63,
                52, 53, 54, 55, 56, 57, 58, 59, 60, 61, -1, -1, -1, -1, -1, -1,
                -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14,
                15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, -1, -1, -1, -1, -1,
                -1, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40,
                41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, -1, -1, -1, -1, -1,
                -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};

            vector<uint8_t> out;
            int val = 0;
            int valb = -8;
            for (unsigned char c : input)
            {
                if (c == '=')
                    break;
                int d = TABLE[c];
                if (d == -1)
                    continue;
                val = (val << 6) + d;
                valb += 6;
                if (valb >= 0)
                {
                    out.push_back(static_cast<uint8_t>((val >> valb) & 0xFF));
                    valb -= 8;
                }
            }
            return out;
        }

        string detectHostName()
        {
            char buf[256]{};
            if (gethostname(buf, sizeof(buf) - 1) == 0 && buf[0] != '\0')
            {
                return string(buf);
            }
            return "HOST-PC";
        }

        string detectLanIp()
        {
            string host = detectHostName();
            addrinfo hints{};
            hints.ai_family = AF_INET;
            hints.ai_socktype = SOCK_STREAM;

            addrinfo *res = nullptr;
            if (getaddrinfo(host.c_str(), nullptr, &hints, &res) != 0)
            {
                return "127.0.0.1";
            }

            string picked = "127.0.0.1";
            for (addrinfo *p = res; p != nullptr; p = p->ai_next)
            {
                auto *addr = reinterpret_cast<sockaddr_in *>(p->ai_addr);
                char ipBuf[INET_ADDRSTRLEN]{};
                if (inet_ntop(AF_INET, &addr->sin_addr, ipBuf, sizeof(ipBuf)))
                {
                    string candidate(ipBuf);
                    if (candidate.rfind("127.", 0) != 0)
                    {
                        picked = candidate;
                        break;
                    }
                }
            }
            freeaddrinfo(res);
            return picked;
        }

        string logoVersionFromBoot(const json &bootObj)
        {
            if (!bootObj.contains("logoUrl") || !bootObj["logoUrl"].is_string())
                return "";
            string url = bootObj["logoUrl"].get<string>();
            size_t pos = url.find("?v=");
            if (pos == string::npos)
                return "";
            return url.substr(pos + 3);
        }

        json serializeUsers(const vector<UserSummary> &users)
        {
            json out = json::array();
            for (const auto &u : users)
            {
                out.push_back({{"id", u.id},
                               {"fullName", u.fullName},
                               {"username", u.username},
                               {"role", u.role},
                               {"teamId", u.teamId},
                               {"teamName", u.teamName},
                               {"isActive", u.isActive},
                               {"failedAttempts", u.failedAttempts},
                               {"lockedUntil", u.lockedUntil},
                               {"createdAt", u.createdAt}});
            }
            return out;
        }

    }

    ApiRouter::ApiRouter(AuthManager &auth, CrmService &crm, const AppPaths &paths)
        : auth_(auth), crm_(crm), paths_(paths)
    {
        node_ = loadNodeConfig();
        if (node_.mode == "UNCONFIGURED" && crm_.isInitialized())
        {
            node_.mode = "HOST";
            node_.hostIp = detectLanIp();
            node_.port = DEFAULT_LAN_PORT;
            saveNodeConfig(node_);
        }
    }

    ApiRouter::~ApiRouter()
    {
        stopLanServer();
    }

    NodeConfig ApiRouter::loadNodeConfig() const
    {
        NodeConfig cfg;
        filesystem::path nodePath = paths_.dataDir / "node.json";
        ifstream in(nodePath);
        if (!in)
            return cfg;

        json raw = json::parse(in, nullptr, false);
        if (raw.is_discarded())
            return cfg;

        cfg.mode = raw.value("mode", "UNCONFIGURED");
        cfg.hostIp = raw.value("hostIp", "127.0.0.1");
        cfg.port = static_cast<uint16_t>(raw.value("port", static_cast<int>(DEFAULT_LAN_PORT)));
        cfg.cachedLogoFilename = raw.value("cachedLogoFilename", "");

        string wrappedHex = raw.value("wrappedPairingKeyHex", "");
        if (!wrappedHex.empty())
        {
            try
            {
                cfg.pairingKey = CryptoEngine::dpapiUnprotect(CryptoEngine::fromHex(wrappedHex));
            }
            catch (...)
            {
                cfg.pairingKey.clear();
            }
        }
        return cfg;
    }

    void ApiRouter::saveNodeConfig(const NodeConfig &cfg) const
    {
        json out = {
            {"mode", cfg.mode},
            {"hostIp", cfg.hostIp},
            {"port", cfg.port},
            {"cachedLogoFilename", cfg.cachedLogoFilename}};
        if (!cfg.pairingKey.empty())
        {
            out["wrappedPairingKeyHex"] = CryptoEngine::toHex(CryptoEngine::dpapiProtect(cfg.pairingKey));
        }

        ofstream file(paths_.dataDir / "node.json", ios::trunc);
        file << out.dump(2);
    }

    string ApiRouter::resolveActiveLogoPath() const
    {
        NodeConfig cfg;
        {
            lock_guard<mutex> lock(nodeMutex_);
            cfg = node_;
        }

        if (cfg.mode == "WORKSTATION")
        {
            if (cfg.cachedLogoFilename.empty())
                return "";
            return (paths_.brandingDir / filesystem::u8path(cfg.cachedLogoFilename)).u8string();
        }
        return crm_.getLogoPath();
    }

    void ApiRouter::startLanServerIfHost()
    {
        NodeConfig cfg;
        {
            lock_guard<mutex> lock(nodeMutex_);
            cfg = node_;
        }
        if (cfg.mode == "HOST")
        {
            startLanServer(cfg.port);
        }
    }

    void ApiRouter::startLanServer(uint16_t port)
    {
        if (serverRunning_.load())
            return;

        server_ = make_unique<ServerHolder>();
        server_->http.Post("/api/rpc", [this](const httplib::Request &req, httplib::Response &res)
                           {
        vector<uint8_t> pairingKey;
        string plainText;
        try {
            pairingKey = crm_.getPairingKey();
            json wire = json::parse(req.body);
            vector<uint8_t> packet = CryptoEngine::fromHex(wire.at("packet").get<string>());
            plainText = CryptoEngine::decryptString(pairingKey, packet);
        } catch (...) {
            res.status = 403;
            res.set_content(json({{"ok", false}, {"error", "Invalid pairing key"}}).dump(), "application/json");
            return;
        }

        string requestId;
        try {
            json envelope = json::parse(plainText);
            requestId = envelope.value("requestId", "");

            string nonce = envelope.value("nonce", "");
            int64_t ts = envelope.value("ts", int64_t(0));
            int64_t now = AuthManager::nowUnix();
            if (nonce.size() < 16 || std::llabs(now - ts) > 60) {
                res.status = 403;
                res.set_content(json({{"ok", false}, {"error", "Expired or replayed packet"}}).dump(), "application/json");
                return;
            }
            {
                lock_guard<mutex> replayLock(replayMutex_);
                for (auto it = seenNonces_.begin(); it != seenNonces_.end();) {
                    if (now - it->second > 120) {
                        it = seenNonces_.erase(it);
                    } else {
                        ++it;
                    }
                }
                if (seenNonces_.find(nonce) != seenNonces_.end()) {
                    res.status = 403;
                    res.set_content(json({{"ok", false}, {"error", "Expired or replayed packet"}}).dump(), "application/json");
                    return;
                }
                seenNonces_.emplace(nonce, ts);
            }

            string action = envelope.at("action").get<string>();
            string token = envelope.value("sessionToken", "");
            json payload = envelope.value("payload", json::object());
            string clientIp = req.remote_addr.empty() ? "127.0.0.1" : req.remote_addr;

            json data = dispatchLocal(action, token, payload, clientIp);
            json plainResp = {
                {"requestId", requestId},
                {"ok", true},
                {"error", nullptr},
                {"data", data}
            };
            string sealed = CryptoEngine::toHex(CryptoEngine::encryptString(pairingKey, plainResp.dump()));
            res.set_content(json({{"packet", sealed}}).dump(), "application/json");
        } catch (const exception& ex) {
            try {
                json plainResp = {
                    {"requestId", requestId},
                    {"ok", false},
                    {"error", ex.what()},
                    {"data", nullptr}
                };
                string sealed = CryptoEngine::toHex(CryptoEngine::encryptString(pairingKey, plainResp.dump()));
                res.set_content(json({{"packet", sealed}}).dump(), "application/json");
            } catch (...) {
                res.status = 403;
                res.set_content(json({{"ok", false}, {"error", "Invalid pairing key"}}).dump(), "application/json");
            }
        } });

        serverRunning_.store(true);
        serverThread_ = thread([this, port]()
                               {
        server_->http.listen("0.0.0.0", port);
        serverRunning_.store(false); });
    }

    void ApiRouter::stopLanServer()
    {
        if (server_)
        {
            server_->http.stop();
        }
        if (serverThread_.joinable())
        {
            serverThread_.join();
        }
        server_.reset();
        serverRunning_.store(false);
    }

    json ApiRouter::forwardToHost(const json &requestEnvelope)
    {
        NodeConfig cfg;
        {
            lock_guard<mutex> lock(nodeMutex_);
            cfg = node_;
        }

        httplib::Client client(cfg.hostIp, cfg.port);
        client.set_connection_timeout(3, 0);
        client.set_read_timeout(10, 0);

        json envelope = requestEnvelope;
        envelope["ts"] = AuthManager::nowUnix();
        envelope["nonce"] = CryptoEngine::toHex(CryptoEngine::randomBytes(16));

        string sealed = CryptoEngine::toHex(CryptoEngine::encryptString(cfg.pairingKey, envelope.dump()));
        auto res = client.Post("/api/rpc", json({{"packet", sealed}}).dump(), "application/json");
        if (!res || res->status != 200)
        {
            throw runtime_error("Host unreachable");
        }

        json wire = json::parse(res->body);
        string plainText = CryptoEngine::decryptString(cfg.pairingKey, CryptoEngine::fromHex(wire.at("packet").get<string>()));
        return json::parse(plainText);
    }

    void ApiRouter::cacheWorkstationLogo(const string &filename, const string &base64Data)
    {
        if (filename.empty() || base64Data.empty())
            return;
        filesystem::path safeName = filesystem::u8path(filename).filename();
        if (safeName.empty())
            return;

        vector<uint8_t> bytes = decodeBase64(base64Data);
        if (bytes.empty())
            return;

        error_code ec;
        filesystem::create_directories(paths_.brandingDir, ec);
        filesystem::path logoFile = paths_.brandingDir / safeName;
        ofstream out(logoFile, ios::binary | ios::trunc);
        out.write(reinterpret_cast<const char *>(bytes.data()), static_cast<streamsize>(bytes.size()));
        out.flush();
        out.close();
        if (!out)
        {
            filesystem::remove(logoFile, ec);
            return;
        }

        lock_guard<mutex> lock(nodeMutex_);
        node_.cachedLogoFilename = safeName.u8string();
        saveNodeConfig(node_);
    }

    void ApiRouter::syncWorkstationLogoIfNeeded(const json &bootObj)
    {
        string filename = logoVersionFromBoot(bootObj);
        if (filename.empty())
        {
            lock_guard<mutex> lock(nodeMutex_);
            if (!node_.cachedLogoFilename.empty())
            {
                node_.cachedLogoFilename.clear();
                saveNodeConfig(node_);
            }
            return;
        }

        filesystem::path safeName = filesystem::u8path(filename).filename();
        error_code ec;
        if (!safeName.empty() && filesystem::exists(paths_.brandingDir / safeName, ec))
        {
            string normalized = safeName.u8string();
            lock_guard<mutex> lock(nodeMutex_);
            if (node_.cachedLogoFilename != normalized)
            {
                node_.cachedLogoFilename = normalized;
                saveNodeConfig(node_);
            }
            return;
        }

        json resp = forwardToHost({{"requestId", "logo-sync"},
                                   {"sessionToken", ""},
                                   {"action", "sync_logo"},
                                   {"payload", json::object()}});
        if (resp.value("ok", false) && resp["data"].is_object())
        {
            cacheWorkstationLogo(
                resp["data"].value("logoFilename", ""),
                resp["data"].value("logoBase64", ""));
        }
    }

    string ApiRouter::handleIpcJson(const string &rawRequest)
    {
        string requestId;
        try
        {
            json req = json::parse(rawRequest);
            requestId = req.value("requestId", "");
            string action = req.at("action").get<string>();
            string token = req.value("sessionToken", "");
            json payload = req.value("payload", json::object());

            NodeConfig cfg;
            {
                lock_guard<mutex> lock(nodeMutex_);
                cfg = node_;
            }

            if (action == "connect_workstation")
            {
                string hostIp = payload.at("hostIp").get<string>();
                uint16_t port = static_cast<uint16_t>(payload.value("port", static_cast<int>(DEFAULT_LAN_PORT)));
                vector<uint8_t> pairingKey = CryptoEngine::fromHex(payload.at("pairingKey").get<string>());

                NodeConfig nextCfg;
                nextCfg.mode = "WORKSTATION";
                nextCfg.hostIp = hostIp;
                nextCfg.port = port;
                nextCfg.pairingKey = pairingKey;

                {
                    lock_guard<mutex> lock(nodeMutex_);
                    node_ = nextCfg;
                }

                json resp;
                try
                {
                    resp = forwardToHost({{"requestId", requestId},
                                          {"sessionToken", ""},
                                          {"action", "connect_workstation"},
                                          {"payload", json::object()}});
                }
                catch (...)
                {
                    lock_guard<mutex> lock(nodeMutex_);
                    node_ = cfg;
                    throw;
                }

                if (!resp.value("ok", false))
                {
                    lock_guard<mutex> lock(nodeMutex_);
                    node_ = cfg;
                    return resp.dump();
                }

                saveNodeConfig(nextCfg);
                json data = resp["data"];
                cacheWorkstationLogo(data.value("logoFilename", ""), data.value("logoBase64", ""));
                data["boot"]["nodeMode"] = "WORKSTATION";
                data["boot"]["hostIp"] = hostIp;
                data["boot"]["port"] = port;
                data["boot"]["reconnecting"] = false;

                return json({{"requestId", requestId},
                             {"ok", true},
                             {"error", nullptr},
                             {"data", data["boot"]}})
                    .dump();
            }

            if (action == "setup_host_workspace")
            {
                string mode = payload.value("mode", "HOST");
                if (mode != "HOST" && mode != "STANDALONE")
                {
                    throw runtime_error("Invalid setup mode");
                }
                uint16_t port = static_cast<uint16_t>(payload.value("port", static_cast<int>(DEFAULT_LAN_PORT)));
                json data = crm_.setupHostWorkspace(payload, "127.0.0.1");

                NodeConfig nextCfg;
                nextCfg.mode = mode;
                nextCfg.hostIp = mode == "HOST" ? detectLanIp() : "127.0.0.1";
                nextCfg.port = port;

                {
                    lock_guard<mutex> lock(nodeMutex_);
                    node_ = nextCfg;
                    saveNodeConfig(node_);
                }

                if (mode == "HOST")
                {
                    startLanServer(port);
                }

                data["boot"]["nodeMode"] = nextCfg.mode;
                data["boot"]["hostIp"] = nextCfg.hostIp;
                data["boot"]["port"] = nextCfg.port;
                data["boot"]["reconnecting"] = false;

                return json({{"requestId", requestId},
                             {"ok", true},
                             {"error", nullptr},
                             {"data", data}})
                    .dump();
            }

            if (cfg.mode == "WORKSTATION")
            {
                json resp = forwardToHost(req);
                if (resp.value("ok", false) && (action == "get_boot_state" || action == "update_workspace_branding" || action == "update_workspace_settings"))
                {
                    syncWorkstationLogoIfNeeded(resp["data"]);
                    resp["data"]["nodeMode"] = "WORKSTATION";
                    resp["data"]["hostIp"] = cfg.hostIp;
                    resp["data"]["port"] = cfg.port;
                    resp["data"]["reconnecting"] = false;
                }
                return resp.dump();
            }

            json data = dispatchLocal(action, token, payload, "127.0.0.1");
            if (action == "get_boot_state" || action == "update_workspace_branding" || action == "update_workspace_settings")
            {
                data["nodeMode"] = cfg.mode;
                data["hostIp"] = cfg.hostIp;
                data["port"] = cfg.port;
                data["reconnecting"] = false;
            }

            return json({{"requestId", requestId},
                         {"ok", true},
                         {"error", nullptr},
                         {"data", data}})
                .dump();
        }
        catch (const exception &ex)
        {
            return json({{"requestId", requestId},
                         {"ok", false},
                         {"error", ex.what()},
                         {"data", nullptr}})
                .dump();
        }
    }

    json ApiRouter::dispatchLocal(
        const string &action,
        const string &sessionToken,
        const json &payload,
        const string &workstationIp)
    {
        if (action == "get_boot_state")
        {
            return crm_.getBootState();
        }

        if (action == "sync_logo" || action == "connect_workstation")
        {
            string logoFilename;
            string logoBase64;
            string fullPath = crm_.getLogoPath();
            if (!fullPath.empty())
            {
                filesystem::path logoPath = filesystem::u8path(fullPath);
                error_code ec;
                if (filesystem::exists(logoPath, ec))
                {
                    logoFilename = logoPath.filename().u8string();
                    ifstream in(logoPath, ios::binary);
                    vector<uint8_t> bytes((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
                    logoBase64 = encodeBase64(bytes);
                }
            }
            return {
                {"boot", crm_.getBootState()},
                {"logoFilename", logoFilename},
                {"logoBase64", logoBase64}};
        }

        if (action == "login_password")
        {
            Session s = auth_.loginPassword(
                payload.at("username").get<string>(),
                payload.at("password").get<string>(),
                workstationIp);
            return {
                {"sessionToken", s.token},
                {"user", {{"id", s.userId}, {"fullName", s.fullName}, {"username", s.username}, {"role", s.role}, {"teamId", s.teamId}}}};
        }

        if (action == "login_pin")
        {
            Session s = auth_.loginPin(
                payload.at("username").get<string>(),
                payload.at("pin").get<string>(),
                workstationIp);
            return {
                {"sessionToken", s.token},
                {"user", {{"id", s.userId}, {"fullName", s.fullName}, {"username", s.username}, {"role", s.role}, {"teamId", s.teamId}}}};
        }

        if (action == "logout")
        {
            auth_.logout(sessionToken);
            return {{"loggedOut", true}};
        }

        if (action == "lock_session")
        {
            auth_.lockSession(sessionToken, workstationIp);
            return {{"locked", true}};
        }

        Session actor = auth_.requireSession(sessionToken);

        if (action == "search_customers")
            return crm_.searchCustomers(actor, payload);
        if (action == "get_followups_feed")
            return crm_.getFollowupsFeed(actor, payload);
        if (action == "get_shared_directory")
            return crm_.getSharedDirectory(actor);
        if (action == "get_recent_customers")
            return crm_.getRecentCustomers(actor);
        if (action == "get_customer_360")
            return crm_.getCustomer360(actor, payload);
        if (action == "create_customer")
            return crm_.createCustomer(actor, payload, workstationIp);
        if (action == "update_customer")
            return crm_.updateCustomer(actor, payload, workstationIp);
        if (action == "create_business_record")
            return crm_.createBusinessRecord(actor, payload, workstationIp);
        if (action == "update_business_record_status")
            return crm_.updateBusinessRecordStatus(actor, payload, workstationIp);
        if (action == "void_business_record")
            return crm_.voidBusinessRecord(actor, payload, workstationIp);
        if (action == "handoff_task")
            return crm_.handoffTask(actor, payload, workstationIp);
        if (action == "complete_active_task")
            return crm_.completeActiveTask(actor, payload, workstationIp);
        if (action == "reassign_task")
            return crm_.reassignTask(actor, payload, workstationIp);
        if (action == "log_interaction")
            return crm_.logInteraction(actor, payload, workstationIp);
        if (action == "soft_delete_customer")
            return crm_.softDeleteCustomer(actor, payload, workstationIp);
        if (action == "restore_customer")
            return crm_.restoreCustomer(actor, payload, workstationIp);
        if (action == "list_deleted_customers")
            return crm_.listDeletedCustomers(actor, workstationIp);
        if (action == "get_notifications")
            return crm_.getNotifications(actor);
        if (action == "mark_notification_read")
            return crm_.markNotificationRead(actor, payload);
        if (action == "get_team_overview")
            return crm_.getTeamOverview(actor, workstationIp);
        if (action == "get_audit_logs")
            return crm_.getAuditLogs(actor, payload, workstationIp);
        if (action == "update_workspace_branding")
            return crm_.updateWorkspaceBranding(actor, payload, workstationIp);
        if (action == "update_workspace_settings")
            return crm_.updateWorkspaceSettings(actor, payload, workstationIp);
        if (action == "import_csv")
            return crm_.importCsv(actor, payload, workstationIp);
        if (action == "export_csv")
            return crm_.exportCsv(actor, workstationIp);
        if (action == "create_backup")
            return crm_.createBackup(actor, workstationIp);
        if (action == "restore_backup")
            return crm_.restoreBackup(actor, payload, workstationIp);

        if (action == "list_users")
        {
            auto users = auth_.listUsers();
            if (actor.role == "OWNER" || actor.role == "IT_ADMIN")
            {
                return {{"users", serializeUsers(users)}};
            }
            json minimal = json::array();
            for (const auto &u : users)
            {
                if (!u.isActive)
                    continue;
                minimal.push_back({{"id", u.id},
                                   {"fullName", u.fullName},
                                   {"role", u.role},
                                   {"teamId", u.teamId},
                                   {"teamName", u.teamName},
                                   {"isActive", u.isActive}});
            }
            return {{"users", minimal}};
        }

        if (action == "create_user")
        {
            int64_t id = auth_.createUser(
                actor,
                payload.at("fullName").get<string>(),
                payload.at("username").get<string>(),
                payload.at("password").get<string>(),
                payload.value("pin", ""),
                payload.at("role").get<string>(),
                payload.value("teamId", int64_t(0)),
                workstationIp);
            return {{"userId", id}};
        }

        if (action == "update_user_role")
        {
            auth_.updateUserRole(
                actor,
                payload.at("userId").get<int64_t>(),
                payload.at("role").get<string>(),
                payload.value("teamId", int64_t(0)),
                workstationIp);
            return {{"updated", true}};
        }

        if (action == "reset_user_credentials")
        {
            auth_.resetUserCredentials(
                actor,
                payload.at("userId").get<int64_t>(),
                payload.value("password", ""),
                payload.value("pin", ""),
                workstationIp);
            return {{"reset", true}};
        }

        if (action == "deactivate_user")
        {
            auth_.deactivateUser(
                actor,
                payload.at("userId").get<int64_t>(),
                payload.value("reassignTasksToUserId", int64_t(0)),
                workstationIp);
            return {{"deactivated", true}};
        }

        if (action == "get_host_network_info")
        {
            auth_.requireRole(actor, {"IT_ADMIN", "OWNER"}, "WORKSPACE", "network", workstationIp);
            NodeConfig cfg;
            {
                lock_guard<mutex> lock(nodeMutex_);
                cfg = node_;
            }
            return {
                {"hostMachine", detectHostName()},
                {"lanIp", detectLanIp()},
                {"port", cfg.port},
                {"pairingKey", CryptoEngine::toHex(crm_.getPairingKey())}};
        }

        throw runtime_error("Unknown action: " + action);
    }

}
