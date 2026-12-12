#include "core/CrmService.hpp"
#include "core/CryptoEngine.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <mutex>
#include <shared_mutex>
#include <sstream>
#include <stdexcept>

using namespace std;

namespace nexus
{

    namespace
    {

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

        string logoExtensionFromMime(const string &mime)
        {
            if (mime == "image/png")
                return ".png";
            if (mime == "image/svg+xml")
                return ".svg";
            if (mime == "image/jpeg")
                return ".jpg";
            if (mime == "image/webp")
                return ".webp";
            throw runtime_error("Logo must be PNG, SVG, JPG, or WebP");
        }

        string escapeCsvCell(const string &value)
        {
            string safe = value;
            if (!safe.empty())
            {
                char first = safe[0];
                if (first == '=' || first == '+' || first == '-' || first == '@' || first == '\t' || first == '\r')
                {
                    safe.insert(safe.begin(), '\'');
                }
            }
            bool needsQuotes = safe.find_first_of(",\"\r\n") != string::npos;
            if (!needsQuotes)
                return safe;
            string out = "\"";
            for (char ch : safe)
            {
                if (ch == '"')
                    out += "\"\"";
                else
                    out.push_back(ch);
            }
            out.push_back('"');
            return out;
        }

        vector<vector<string>> parseCsv(const string &text)
        {
            size_t start = 0;
            if (text.size() >= 3 &&
                static_cast<unsigned char>(text[0]) == 0xEF &&
                static_cast<unsigned char>(text[1]) == 0xBB &&
                static_cast<unsigned char>(text[2]) == 0xBF)
            {
                start = 3;
            }

            vector<vector<string>> rows;
            vector<string> row;
            string cell;
            bool inQuotes = false;

            for (size_t i = start; i < text.size(); ++i)
            {
                char ch = text[i];
                if (inQuotes)
                {
                    if (ch == '"')
                    {
                        if (i + 1 < text.size() && text[i + 1] == '"')
                        {
                            cell.push_back('"');
                            ++i;
                        }
                        else
                        {
                            inQuotes = false;
                        }
                    }
                    else
                    {
                        cell.push_back(ch);
                    }
                    continue;
                }

                if (ch == '"')
                {
                    inQuotes = true;
                }
                else if (ch == ',')
                {
                    row.push_back(cell);
                    cell.clear();
                }
                else if (ch == '\r' || ch == '\n')
                {
                    if (ch == '\r' && i + 1 < text.size() && text[i + 1] == '\n')
                    {
                        ++i;
                    }
                    row.push_back(cell);
                    cell.clear();
                    if (!(row.size() == 1 && row[0].empty()))
                    {
                        rows.push_back(row);
                    }
                    row.clear();
                }
                else
                {
                    cell.push_back(ch);
                }
            }

            if (inQuotes)
            {
                throw runtime_error("CSV contains an unclosed quote");
            }

            if (!cell.empty() || !row.empty())
            {
                row.push_back(cell);
                rows.push_back(row);
            }
            return rows;
        }

        void copySqliteFile(const filesystem::path &srcPath, const filesystem::path &dstPath)
        {
            sqlite3 *src = nullptr;
            sqlite3 *dst = nullptr;

            string srcUtf8 = srcPath.u8string();
            string dstUtf8 = dstPath.u8string();

            if (sqlite3_open_v2(srcUtf8.c_str(), &src, SQLITE_OPEN_READONLY, nullptr) != SQLITE_OK)
            {
                if (src)
                    sqlite3_close(src);
                throw runtime_error("Failed to open source database for backup");
            }
            if (sqlite3_open_v2(dstUtf8.c_str(), &dst, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr) != SQLITE_OK)
            {
                sqlite3_close(src);
                if (dst)
                    sqlite3_close(dst);
                throw runtime_error("Failed to open destination database for backup");
            }

            sqlite3_backup *backup = sqlite3_backup_init(dst, "main", src, "main");
            if (!backup)
            {
                sqlite3_close(dst);
                sqlite3_close(src);
                throw runtime_error("sqlite3_backup_init failed");
            }

            sqlite3_backup_step(backup, -1);
            int rc = sqlite3_backup_finish(backup);
            sqlite3_close(dst);
            sqlite3_close(src);

            if (rc != SQLITE_OK)
            {
                throw runtime_error("SQLite backup failed");
            }
        }

    }

    CrmService::CrmService(Database &db, AuthManager &auth, const AppPaths &paths)
        : db_(db), auth_(auth), paths_(paths) {}

    int CrmService::purgeExpiredCustomers()
    {
        unique_lock<shared_mutex> serviceGuard(serviceMutex_);
        int64_t cutoff = AuthManager::nowUnix() - static_cast<int64_t>(SOFT_DELETE_RETENTION_DAYS) * 86400;
        vector<pair<int64_t, string>> expired;

        Statement find = db_.prepare(
            "SELECT id, customer_code FROM customers "
            "WHERE is_deleted = 1 AND deleted_at IS NOT NULL AND deleted_at <= ?;");
        find.bindInt64(1, cutoff);
        while (find.step())
        {
            expired.push_back({find.columnInt64(0), find.columnText(1)});
        }

        if (expired.empty())
            return 0;

        db_.inTransaction([&]()
                          {
        for (const auto& item : expired) {
            const char* childDeletes[] = {
                "DELETE FROM notifications WHERE customer_id = ?;",
                "DELETE FROM recent_views WHERE customer_id = ?;",
                "DELETE FROM interactions WHERE customer_id = ?;",
                "DELETE FROM tasks WHERE customer_id = ?;",
                "DELETE FROM business_records WHERE customer_id = ?;"
            };
            for (const char* sql : childDeletes) {
                Statement delChild = db_.prepare(sql);
                delChild.bindInt64(1, item.first);
                delChild.exec();
            }

            Statement delCust = db_.prepare("DELETE FROM customers WHERE id = ?;");
            delCust.bindInt64(1, item.first);
            delCust.exec();

            auth_.writeAudit(
                0,
                "System",
                "SYSTEM",
                "ACCOUNT_PURGED",
                "CUSTOMER",
                item.second,
                "127.0.0.1",
                "Auto-purged after 30 days in Trash Bin"
            );
        } });

        return static_cast<int>(expired.size());
    }

    bool CrmService::isInitialized() const
    {
        shared_lock<shared_mutex> serviceGuard(serviceMutex_);
        Statement stmt = db_.prepare("SELECT COUNT(*) FROM workspace_config WHERE id = 1;");
        stmt.step();
        return stmt.columnInt(0) > 0;
    }

    WorkspaceState CrmService::loadWorkspace() const
    {
        Statement stmt = db_.prepare(
            "SELECT company_name, logo_filename, brand_accent_key, currency_code, preset_type, "
            "statuses_json, custom_slots_json, idle_timeout_sec, mask_financials_for_it, "
            "wrapped_master_key, wrapped_pairing_key "
            "FROM workspace_config WHERE id = 1;");

        WorkspaceState ws;
        if (!stmt.step())
        {
            return ws;
        }

        ws.initialized = true;
        ws.companyName = stmt.columnText(0);
        ws.logoFilename = stmt.columnIsNull(1) ? "" : stmt.columnText(1);
        ws.brandAccentKey = stmt.columnText(2);
        ws.currencyCode = stmt.columnText(3);
        ws.presetType = stmt.columnText(4);
        ws.statuses = json::parse(stmt.columnText(5));
        ws.customSlots = json::parse(stmt.columnText(6));
        ws.idleTimeoutSec = stmt.columnInt64(7);
        ws.maskFinancialsForIt = stmt.columnInt(8) != 0;
        ws.masterKey = CryptoEngine::dpapiUnprotect(stmt.columnBlob(9));
        ws.pairingKey = CryptoEngine::dpapiUnprotect(stmt.columnBlob(10));
        return ws;
    }

    vector<uint8_t> CrmService::getPairingKey() const
    {
        shared_lock<shared_mutex> serviceGuard(serviceMutex_);
        WorkspaceState ws = loadWorkspace();
        return ws.pairingKey;
    }

    string CrmService::getLogoPath() const
    {
        shared_lock<shared_mutex> serviceGuard(serviceMutex_);
        Statement stmt = db_.prepare("SELECT logo_filename FROM workspace_config WHERE id = 1;");
        if (!stmt.step() || stmt.columnIsNull(0))
            return "";
        string filename = stmt.columnText(0);
        if (filename.empty())
            return "";
        return (paths_.brandingDir / filename).u8string();
    }

    bool CrmService::shouldMaskFinancials(const Session &actor, const WorkspaceState &ws) const
    {
        return actor.role == "IT_ADMIN" && ws.maskFinancialsForIt;
    }

    string CrmService::formatCurrency(double amount, const string &currencyCode) const
    {
        const CurrencyInfo *info = findCurrency(currencyCode);
        string symbol = info ? info->symbol : currencyCode;

        bool neg = amount < 0.0;
        double absVal = fabs(amount);

        ostringstream raw;
        raw << fixed << setprecision(2) << absVal;
        string text = raw.str();

        size_t dotPos = text.find('.');
        string whole = dotPos == string::npos ? text : text.substr(0, dotPos);
        string frac = dotPos == string::npos ? ".00" : text.substr(dotPos);

        string grouped;
        int count = 0;
        for (int i = static_cast<int>(whole.size()) - 1; i >= 0; --i)
        {
            if (count > 0 && count % 3 == 0)
                grouped.push_back(',');
            grouped.push_back(whole[static_cast<size_t>(i)]);
            ++count;
        }
        reverse(grouped.begin(), grouped.end());

        return (neg ? "-" : "") + symbol + " " + grouped + frac;
    }

    string CrmService::formatMasked(const string &currencyCode) const
    {
        const CurrencyInfo *info = findCurrency(currencyCode);
        string symbol = info ? info->symbol : currencyCode;
        return symbol + " \xE2\x80\xA2\xE2\x80\xA2\xE2\x80\xA2\xE2\x80\xA2";
    }

    json CrmService::formatMoneyValue(double amount, const Session &actor, const WorkspaceState &ws) const
    {
        if (shouldMaskFinancials(actor, ws))
        {
            return {
                {"amount", nullptr},
                {"formatted", formatMasked(ws.currencyCode)},
                {"masked", true}};
        }
        double rounded = round(amount * 100.0) / 100.0;
        return {
            {"amount", rounded},
            {"formatted", formatCurrency(rounded, ws.currencyCode)},
            {"masked", false}};
    }

    json CrmService::defaultStatusesForPreset(const string &preset) const
    {
        if (preset == "orders")
            return json::array({"Processing", "In Transit", "Delivered", "Draft"});
        if (preset == "subscriptions")
            return json::array({"Paid", "Scheduled", "Past Due"});
        if (preset == "projects")
            return json::array({"Planned", "In Progress", "Active", "Completed"});
        if (preset == "services")
            return json::array({"Scheduled", "In Progress", "Completed"});
        return json::array({"Draft", "Sent", "Won", "Lost"});
    }

    string CrmService::nextCustomerCode() const
    {
        Statement stmt = db_.prepare(
            "SELECT COALESCE(MAX(CAST(SUBSTR(customer_code, 4) AS INTEGER)), 1000) "
            "FROM customers WHERE customer_code GLOB 'NX-[0-9]*';");
        stmt.step();
        int64_t nextNum = stmt.columnInt64(0) + 1;
        return "NX-" + to_string(nextNum);
    }

    json CrmService::buildBootState() const
    {
        Statement stmt = db_.prepare(
            "SELECT company_name, logo_filename, brand_accent_key, currency_code, "
            "preset_type, statuses_json, custom_slots_json, idle_timeout_sec, mask_financials_for_it "
            "FROM workspace_config WHERE id = 1;");

        if (!stmt.step())
        {
            return {
                {"initialized", false},
                {"companyName", "Nexus"},
                {"logoUrl", nullptr},
                {"brandAccentKey", "cobalt"},
                {"currencyCode", "EGP"},
                {"presetType", "orders"},
                {"statuses", defaultStatusesForPreset("orders")},
                {"customSlots", json::array({"Account Tier", "Preferred Channel", "Tax / VAT ID", "Delivery Zone"})},
                {"idleTimeoutSec", DEFAULT_IDLE_TIMEOUT_SEC},
                {"maskFinancialsForIt", true}};
        }

        string logoFile = stmt.columnIsNull(1) ? "" : stmt.columnText(1);
        json logoUrl = nullptr;
        if (!logoFile.empty())
        {
            logoUrl = string(VIRTUAL_ORIGIN) + "/branding/logo?v=" + logoFile;
        }

        return {
            {"initialized", true},
            {"companyName", stmt.columnText(0)},
            {"logoUrl", logoUrl},
            {"brandAccentKey", stmt.columnText(2)},
            {"currencyCode", stmt.columnText(3)},
            {"presetType", stmt.columnText(4)},
            {"statuses", json::parse(stmt.columnText(5))},
            {"customSlots", json::parse(stmt.columnText(6))},
            {"idleTimeoutSec", stmt.columnInt64(7)},
            {"maskFinancialsForIt", stmt.columnInt(8) != 0}};
    }

    json CrmService::getBootState() const
    {
        shared_lock<shared_mutex> serviceGuard(serviceMutex_);
        return buildBootState();
    }

    json CrmService::setupHostWorkspace(const json &payload, const string &workstationIp)
    {
        unique_lock<shared_mutex> serviceGuard(serviceMutex_);
        auto dbGuard = db_.lock();

        Statement initCheck = db_.prepare("SELECT COUNT(*) FROM workspace_config WHERE id = 1;");
        initCheck.step();
        if (initCheck.columnInt(0) > 0)
        {
            throw runtime_error("Workspace is already initialized");
        }

        string companyName = payload.value("companyName", "");
        string currencyCode = payload.value("currencyCode", "EGP");
        string accentKey = payload.value("brandAccentKey", "cobalt");
        string presetType = payload.value("presetType", "orders");
        string ownerName = payload.value("ownerFullName", "");
        string ownerUsername = payload.value("ownerUsername", "");
        string ownerPassword = payload.value("ownerPassword", "");
        string ownerPin = payload.value("ownerPin", "");
        bool loadSample = payload.value("loadSampleData", true);

        if (companyName.empty() || ownerName.empty() || ownerUsername.empty() || ownerPassword.empty())
        {
            throw runtime_error("Company name and owner credentials are required");
        }
        if (!findCurrency(currencyCode))
        {
            throw runtime_error("Unsupported currency");
        }
        if (!isValidAccent(accentKey))
        {
            throw runtime_error("Unsupported brand accent");
        }
        if (!isValidPreset(presetType))
        {
            throw runtime_error("Unsupported business preset");
        }

        json customSlots = payload.value(
            "customSlots",
            json::array({"Account Tier", "Preferred Channel", "Tax / VAT ID", "Delivery Zone"}));
        if (!customSlots.is_array() || customSlots.size() > 4)
        {
            throw runtime_error("Configure up to 4 customer attributes");
        }

        string logoFilename;
        if (payload.contains("logoBase64") && payload["logoBase64"].is_string())
        {
            string b64 = payload["logoBase64"].get<string>();
            if (!b64.empty())
            {
                string ext = logoExtensionFromMime(payload.value("logoMime", "image/png"));
                vector<uint8_t> bytes = decodeBase64(b64);
                if (bytes.empty())
                {
                    throw runtime_error("Invalid logo image data");
                }
                filesystem::create_directories(paths_.brandingDir);
                logoFilename = "company_logo_" + to_string(AuthManager::nowUnix()) + ext;
                filesystem::path logoFile = paths_.brandingDir / logoFilename;
                ofstream out(logoFile, ios::binary);
                out.write(reinterpret_cast<const char *>(bytes.data()), static_cast<streamsize>(bytes.size()));
                out.flush();
                out.close();
                if (!out)
                {
                    error_code ec;
                    filesystem::remove(logoFile, ec);
                    throw runtime_error("Failed to save company logo");
                }
            }
        }

        vector<uint8_t> masterKey = CryptoEngine::randomBytes(32);
        vector<uint8_t> pairingKey = CryptoEngine::randomBytes(32);
        string pairingKeyHex = CryptoEngine::toHex(pairingKey);
        string recoveryKey = CryptoEngine::generateRecoveryKey();

        vector<uint8_t> wrappedMaster = CryptoEngine::dpapiProtect(masterKey);
        vector<uint8_t> recoveryKek = CryptoEngine::deriveRecoveryKek(recoveryKey);
        vector<uint8_t> recoveryWrapped = CryptoEngine::encryptAesGcm(recoveryKek, masterKey);
        vector<uint8_t> wrappedPairing = CryptoEngine::dpapiProtect(pairingKey);
        string pairingHash = CryptoEngine::sha256Hex(pairingKeyHex);

        int64_t ownerId = 0;
        db_.inTransaction([&]()
                          {
        Statement cfg = db_.prepare(
            "INSERT INTO workspace_config "
            "(id, company_name, logo_filename, brand_accent_key, currency_code, preset_type, "
            "statuses_json, custom_slots_json, idle_timeout_sec, mask_financials_for_it, "
            "wrapped_master_key, recovery_wrapped_key, wrapped_pairing_key, pairing_key_hash) "
            "VALUES (1, ?, ?, ?, ?, ?, ?, ?, ?, 1, ?, ?, ?, ?);"
        );
        cfg.bindText(1, companyName);
        if (logoFilename.empty()) cfg.bindNull(2);
        else cfg.bindText(2, logoFilename);
        cfg.bindText(3, accentKey);
        cfg.bindText(4, currencyCode);
        cfg.bindText(5, presetType);
        cfg.bindText(6, defaultStatusesForPreset(presetType).dump());
        cfg.bindText(7, customSlots.dump());
        cfg.bindInt64(8, DEFAULT_IDLE_TIMEOUT_SEC);
        cfg.bindBlob(9, wrappedMaster);
        cfg.bindBlob(10, recoveryWrapped);
        cfg.bindBlob(11, wrappedPairing);
        cfg.bindText(12, pairingHash);
        cfg.exec();

        string salt = CryptoEngine::toHex(CryptoEngine::randomBytes(16));
        string pwHash = CryptoEngine::hashSecret(ownerPassword, salt);
        string pinHash = ownerPin.empty() ? "" : CryptoEngine::hashSecret(ownerPin, salt);

        Statement owner = db_.prepare(
            "INSERT INTO users (full_name, username, password_hash, pin_hash, salt, role, team_id, created_at) "
            "VALUES (?, ?, ?, ?, ?, 'OWNER', NULL, ?);"
        );
        owner.bindText(1, ownerName);
        owner.bindText(2, ownerUsername);
        owner.bindText(3, pwHash);
        if (pinHash.empty()) owner.bindNull(4);
        else owner.bindText(4, pinHash);
        owner.bindText(5, salt);
        owner.bindInt64(6, AuthManager::nowUnix());
        owner.exec();
        ownerId = db_.lastInsertRowId();

        if (loadSample) {
            WorkspaceState ws;
            ws.currencyCode = currencyCode;
            ws.presetType = presetType;
            ws.masterKey = masterKey;
            seedSampleDataset(ws, ownerId);
        } });

        auth_.writeAudit(ownerId, ownerName, "OWNER", "WORKSPACE_CREATED", "WORKSPACE", companyName, workstationIp, presetType);

        return {
            {"recoveryKey", recoveryKey},
            {"pairingKey", pairingKeyHex},
            {"boot", buildBootState()}};
    }

    void CrmService::seedSampleDataset(const WorkspaceState &ws, int64_t ownerId)
    {
        int64_t now = AuthManager::nowUnix();

        Statement t1 = db_.prepare("INSERT INTO teams (name) VALUES ('Front Desk');");
        t1.exec();
        int64_t frontDeskId = db_.lastInsertRowId();

        Statement t2 = db_.prepare("INSERT INTO teams (name) VALUES ('Support');");
        t2.exec();
        int64_t supportId = db_.lastInsertRowId();

        auto insertDemoUser = [&](const string &name, const string &uname, const string &role, int64_t teamId)
        {
            string salt = CryptoEngine::toHex(CryptoEngine::randomBytes(16));
            string pwHash = CryptoEngine::hashSecret("NexusDemo!2026", salt);
            string pinHash = CryptoEngine::hashSecret("1234", salt);
            Statement u = db_.prepare(
                "INSERT INTO users (full_name, username, password_hash, pin_hash, salt, role, team_id, created_at) "
                "VALUES (?, ?, ?, ?, ?, ?, ?, ?);");
            u.bindText(1, name);
            u.bindText(2, uname);
            u.bindText(3, pwHash);
            u.bindText(4, pinHash);
            u.bindText(5, salt);
            u.bindText(6, role);
            if (teamId > 0)
                u.bindInt64(7, teamId);
            else
                u.bindNull(7);
            u.bindInt64(8, now);
            u.exec();
            return db_.lastInsertRowId();
        };

        int64_t omarId = insertDemoUser("Omar M.", "omar.m", "FRONTLINE", frontDeskId);
        int64_t mayaId = insertDemoUser("Maya R.", "maya.r", "FRONTLINE", supportId);
        int64_t lenaId = insertDemoUser("Lena K.", "lena.k", "TEAM_LEAD", supportId);
        insertDemoUser("Ravi S.", "ravi.s", "OPS_MANAGER", 0);
        insertDemoUser("Dana H.", "dana.h", "IT_ADMIN", 0);

        struct DemoCustomer
        {
            string code;
            string name;
            string company;
            string tier;
            string phone;
            string email;
            json slots;
            string handledBy;
        };

        vector<DemoCustomer> customers = {
            {"NX-1042", "Elena Marchetti", "Brightwave Studio", "Enterprise", "+20 100 555 0148", "elena@brightwave.co",
             json::array({"Enterprise", "WhatsApp", "EG-204-557-102", "New Cairo"}), "Maya R."},
            {"NX-1051", "Daniel Okafor", "Northline Logistics", "Growth", "+20 111 555 0172", "d.okafor@northline.io",
             json::array({"Growth", "Email", "EG-318-902-441", "Nasr City"}), "Omar M."},
            {"NX-1032", "Sofia Alvarez", "Alvarez Dental", "Standard", "+20 122 555 0119", "sofia@alvarezdental.com",
             json::array({"Standard", "Phone", "EG-117-664-208", "Maadi"}), "Lena K."}};

        vector<int64_t> customerIds;
        for (const auto &c : customers)
        {
            Statement ins = db_.prepare(
                "INSERT INTO customers "
                "(customer_code, full_name, company_label, tier_label, contact_email_enc, contact_phone_enc, "
                "email_lookup_hash, phone_lookup_hash, custom_slots_enc, last_handled_by, last_handled_at) "
                "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?);");
            ins.bindText(1, c.code);
            ins.bindText(2, c.name);
            ins.bindText(3, c.company);
            ins.bindText(4, c.tier);
            ins.bindBlob(5, CryptoEngine::encryptString(ws.masterKey, c.email));
            ins.bindBlob(6, CryptoEngine::encryptString(ws.masterKey, c.phone));
            ins.bindText(7, CryptoEngine::deriveLookupHash(CryptoEngine::normalizeEmail(c.email), "email"));
            ins.bindText(8, CryptoEngine::deriveLookupHash(CryptoEngine::normalizePhone(c.phone), "phone"));
            ins.bindBlob(9, CryptoEngine::encryptString(ws.masterKey, c.slots.dump()));
            ins.bindText(10, c.handledBy);
            ins.bindInt64(11, now - 1200);
            ins.exec();
            customerIds.push_back(db_.lastInsertRowId());
        }

        Statement task = db_.prepare(
            "INSERT INTO tasks "
            "(customer_id, title, handoff_note_enc, routed_to_user_id, routed_to_team_id, due_at, "
            "is_escalated, status, created_by_id, created_by_name, created_by_role, created_at) "
            "VALUES (?, ?, ?, ?, ?, ?, 1, 'OPEN', ?, 'Maya R.', 'FRONTLINE', ?);");
        task.bindInt64(1, customerIds[0]);
        task.bindText(2, "Confirm revised invoice & delivery window");
        task.bindBlob(3, CryptoEngine::encryptString(ws.masterKey, "Client updated the shipping address; needs sign-off before dispatch."));
        task.bindInt64(4, omarId);
        task.bindInt64(5, supportId);
        task.bindInt64(6, now - 86400);
        task.bindInt64(7, mayaId);
        task.bindInt64(8, now - 1800);
        task.exec();

        json sampleItems = json::array({{{"name", "Heavy-Duty Thermal Label Rolls (Case of 24)"}, {"note", "Batch #TL-92"}, {"qty", 4}, {"unitPrice", 1450.0}},
                                        {{"name", "Barcode Scanner Cradle"}, {"note", "Black"}, {"qty", 1}, {"unitPrice", 890.0}}});

        Statement rec = db_.prepare(
            "INSERT INTO business_records "
            "(customer_id, preset_type, reference_code, display_date, status, total_amount_enc, items_json_enc, created_by_name, created_at) "
            "VALUES (?, ?, 'ORD-8845', 'Nov 24, 2026', ?, ?, ?, 'Omar M.', ?);");
        rec.bindInt64(1, customerIds[0]);
        rec.bindText(2, ws.presetType);
        rec.bindText(3, defaultStatusesForPreset(ws.presetType)[0].get<string>());
        rec.bindBlob(4, CryptoEngine::encryptString(ws.masterKey, "6690.00"));
        rec.bindBlob(5, CryptoEngine::encryptString(ws.masterKey, sampleItems.dump()));
        rec.bindInt64(6, now - 3600);
        rec.exec();

        Statement note = db_.prepare(
            "INSERT INTO interactions (customer_id, author_id, author_name, author_role, type, body_enc, created_at) "
            "VALUES (?, ?, 'Lena K.', 'TEAM_LEAD', 'STATUS_CHANGE', ?, ?);");
        note.bindInt64(1, customerIds[0]);
        note.bindInt64(2, lenaId);
        note.bindBlob(3, CryptoEngine::encryptString(ws.masterKey, "Task escalated for sign-off"));
        note.bindInt64(4, now - 7200);
        note.exec();

        Statement notif = db_.prepare(
            "INSERT INTO notifications (user_id, customer_id, message, created_at) VALUES (?, ?, ?, ?);");
        notif.bindInt64(1, ownerId);
        notif.bindInt64(2, customerIds[0]);
        notif.bindText(3, "Workspace sample dataset ready");
        notif.bindInt64(4, now);
        notif.exec();
    }

    json CrmService::queryCustomers(const Session &actor, const json &payload)
    {
        WorkspaceState ws = loadWorkspace();
        string query = payload.value("query", "");
        string likePattern = "%" + query + "%";
        string emailHash = CryptoEngine::deriveLookupHash(CryptoEngine::normalizeEmail(query), "email");
        string phoneHash = CryptoEngine::deriveLookupHash(CryptoEngine::normalizePhone(query), "phone");

        Statement stmt = db_.prepare(
            "SELECT id, customer_code, full_name, COALESCE(company_label, ''), tier_label, "
            "contact_phone_enc, last_handled_by, last_handled_at "
            "FROM customers "
            "WHERE is_deleted = 0 AND ("
            "  ? = '' OR full_name LIKE ? OR COALESCE(company_label, '') LIKE ? OR customer_code LIKE ? "
            "  OR (? != '' AND email_lookup_hash = ?) "
            "  OR (? != '' AND phone_lookup_hash = ?)"
            ") "
            "ORDER BY last_handled_at DESC LIMIT 50;");
        stmt.bindText(1, query);
        stmt.bindText(2, likePattern);
        stmt.bindText(3, likePattern);
        stmt.bindText(4, likePattern);
        stmt.bindText(5, emailHash);
        stmt.bindText(6, emailHash);
        stmt.bindText(7, phoneHash);
        stmt.bindText(8, phoneHash);

        json items = json::array();
        while (stmt.step())
        {
            int64_t cid = stmt.columnInt64(0);
            string phone = CryptoEngine::decryptString(ws.masterKey, stmt.columnBlob(5));

            double total = 0.0;
            int recordCount = 0;
            Statement recs = db_.prepare(
                "SELECT total_amount_enc FROM business_records "
                "WHERE customer_id = ? AND preset_type = ? AND is_voided = 0;");
            recs.bindInt64(1, cid);
            recs.bindText(2, ws.presetType);
            while (recs.step())
            {
                string rawTotal = CryptoEngine::decryptString(ws.masterKey, recs.columnBlob(0));
                if (!rawTotal.empty())
                {
                    total += stod(rawTotal);
                }
                ++recordCount;
            }

            items.push_back({{"id", cid},
                             {"customerCode", stmt.columnText(1)},
                             {"fullName", stmt.columnText(2)},
                             {"companyLabel", stmt.columnText(3)},
                             {"tierLabel", stmt.columnText(4)},
                             {"phone", phone},
                             {"recordCount", recordCount},
                             {"totalValue", formatMoneyValue(total, actor, ws)},
                             {"lastHandledBy", stmt.columnText(6)},
                             {"lastHandledAt", stmt.columnInt64(7)}});
        }

        return {{"customers", items}};
    }

    json CrmService::searchCustomers(const Session &actor, const json &payload)
    {
        shared_lock<shared_mutex> serviceGuard(serviceMutex_);
        return queryCustomers(actor, payload);
    }

    json CrmService::getFollowupsFeed(const Session &actor, const json &payload)
    {
        shared_lock<shared_mutex> serviceGuard(serviceMutex_);
        WorkspaceState ws = loadWorkspace();
        string filter = payload.value("filter", "all");
        int64_t now = AuthManager::nowUnix();

        Statement stmt = db_.prepare(
            "SELECT t.id, t.customer_id, c.customer_code, c.full_name, COALESCE(c.company_label, ''), "
            "c.tier_label, t.title, t.handoff_note_enc, t.routed_to_user_id, COALESCE(u.full_name, ''), "
            "t.routed_to_team_id, COALESCE(tm.name, ''), t.due_at, t.is_escalated, "
            "t.created_by_name, t.created_by_role, t.created_at, t.version "
            "FROM tasks t "
            "JOIN customers c ON c.id = t.customer_id "
            "LEFT JOIN users u ON u.id = t.routed_to_user_id "
            "LEFT JOIN teams tm ON tm.id = t.routed_to_team_id "
            "WHERE t.status = 'OPEN' AND c.is_deleted = 0 "
            "ORDER BY t.is_escalated DESC, COALESCE(t.due_at, t.created_at) ASC;");

        json tasks = json::array();
        while (stmt.step())
        {
            int64_t routedUserId = stmt.columnIsNull(8) ? 0 : stmt.columnInt64(8);
            int64_t routedTeamId = stmt.columnIsNull(10) ? 0 : stmt.columnInt64(10);
            int64_t dueAt = stmt.columnIsNull(12) ? 0 : stmt.columnInt64(12);
            bool escalated = stmt.columnInt(13) != 0;
            bool overdue = dueAt > 0 && dueAt < now;

            if (actor.role == "FRONTLINE" && routedUserId != actor.userId && !(routedUserId == 0 && routedTeamId == actor.teamId))
            {
                continue;
            }
            if (filter == "mine" && routedUserId != actor.userId)
                continue;
            if (filter == "overdue" && !overdue)
                continue;
            if (filter == "escalated" && !escalated)
                continue;

            tasks.push_back({{"taskId", stmt.columnInt64(0)},
                             {"customerId", stmt.columnInt64(1)},
                             {"customerCode", stmt.columnText(2)},
                             {"customerName", stmt.columnText(3)},
                             {"companyLabel", stmt.columnText(4)},
                             {"tierLabel", stmt.columnText(5)},
                             {"title", stmt.columnText(6)},
                             {"handoffNote", CryptoEngine::decryptString(ws.masterKey, stmt.columnBlob(7))},
                             {"routedToUserId", routedUserId},
                             {"routedToUserName", stmt.columnText(9)},
                             {"routedToTeamId", routedTeamId},
                             {"routedToTeamName", stmt.columnText(11)},
                             {"dueAt", dueAt > 0 ? json(dueAt) : json(nullptr)},
                             {"isOverdue", overdue},
                             {"isUrgent", overdue || escalated},
                             {"isEscalated", escalated},
                             {"createdByName", stmt.columnText(14)},
                             {"createdByRole", stmt.columnText(15)},
                             {"createdAt", stmt.columnInt64(16)},
                             {"version", stmt.columnInt(17)}});
        }

        return {{"tasks", tasks}};
    }

    json CrmService::getSharedDirectory(const Session &actor)
    {
        shared_lock<shared_mutex> serviceGuard(serviceMutex_);
        return queryCustomers(actor, {{"query", ""}});
    }

    json CrmService::getRecentCustomers(const Session &actor)
    {
        shared_lock<shared_mutex> serviceGuard(serviceMutex_);
        Statement stmt = db_.prepare(
            "SELECT c.id, c.customer_code, c.full_name, COALESCE(c.company_label, ''), c.tier_label, rv.viewed_at "
            "FROM recent_views rv "
            "JOIN customers c ON c.id = rv.customer_id "
            "WHERE rv.user_id = ? AND c.is_deleted = 0 "
            "ORDER BY rv.viewed_at DESC LIMIT 8;");
        stmt.bindInt64(1, actor.userId);

        json items = json::array();
        while (stmt.step())
        {
            items.push_back({{"id", stmt.columnInt64(0)},
                             {"customerCode", stmt.columnText(1)},
                             {"fullName", stmt.columnText(2)},
                             {"companyLabel", stmt.columnText(3)},
                             {"tierLabel", stmt.columnText(4)},
                             {"viewedAt", stmt.columnInt64(5)}});
        }
        return {{"recent", items}};
    }

    json CrmService::getCustomer360(const Session &actor, const json &payload)
    {
        shared_lock<shared_mutex> serviceGuard(serviceMutex_);
        WorkspaceState ws = loadWorkspace();
        int64_t customerId = payload.at("customerId").get<int64_t>();
        int64_t now = AuthManager::nowUnix();

        Statement cust = db_.prepare(
            "SELECT id, customer_code, full_name, COALESCE(company_label, ''), tier_label, "
            "contact_email_enc, contact_phone_enc, custom_slots_enc, "
            "last_handled_by, last_handled_at, version, is_deleted "
            "FROM customers WHERE id = ?;");
        cust.bindInt64(1, customerId);
        if (!cust.step() || cust.columnInt(11) != 0)
        {
            throw runtime_error("Customer not found");
        }

        Statement rv = db_.prepare(
            "INSERT INTO recent_views (user_id, customer_id, viewed_at) VALUES (?, ?, ?) "
            "ON CONFLICT(user_id, customer_id) DO UPDATE SET viewed_at = excluded.viewed_at;");
        rv.bindInt64(1, actor.userId);
        rv.bindInt64(2, customerId);
        rv.bindInt64(3, now);
        rv.exec();

        string slotsRaw = CryptoEngine::decryptString(ws.masterKey, cust.columnBlob(7));
        json slotValues = slotsRaw.empty() ? json::array() : json::parse(slotsRaw);

        Statement taskStmt = db_.prepare(
            "SELECT t.id, t.title, t.handoff_note_enc, t.routed_to_user_id, COALESCE(u.full_name, ''), "
            "t.routed_to_team_id, COALESCE(tm.name, ''), t.due_at, t.is_escalated, t.status, "
            "t.created_by_name, t.created_by_role, t.created_at, COALESCE(t.completed_by_name, ''), "
            "t.completed_at, t.version "
            "FROM tasks t "
            "LEFT JOIN users u ON u.id = t.routed_to_user_id "
            "LEFT JOIN teams tm ON tm.id = t.routed_to_team_id "
            "WHERE t.customer_id = ? "
            "ORDER BY CASE WHEN t.status = 'OPEN' THEN 0 ELSE 1 END, t.created_at DESC;");
        taskStmt.bindInt64(1, customerId);

        json tasks = json::array();
        while (taskStmt.step())
        {
            int64_t dueAt = taskStmt.columnIsNull(7) ? 0 : taskStmt.columnInt64(7);
            bool escalated = taskStmt.columnInt(8) != 0;
            bool open = taskStmt.columnText(9) == "OPEN";
            bool overdue = open && dueAt > 0 && dueAt < now;

            tasks.push_back({{"taskId", taskStmt.columnInt64(0)},
                             {"title", taskStmt.columnText(1)},
                             {"handoffNote", CryptoEngine::decryptString(ws.masterKey, taskStmt.columnBlob(2))},
                             {"routedToUserId", taskStmt.columnIsNull(3) ? 0 : taskStmt.columnInt64(3)},
                             {"routedToUserName", taskStmt.columnText(4)},
                             {"routedToTeamId", taskStmt.columnIsNull(5) ? 0 : taskStmt.columnInt64(5)},
                             {"routedToTeamName", taskStmt.columnText(6)},
                             {"dueAt", dueAt > 0 ? json(dueAt) : json(nullptr)},
                             {"isOverdue", overdue},
                             {"isUrgent", overdue || escalated},
                             {"isEscalated", escalated},
                             {"status", taskStmt.columnText(9)},
                             {"createdByName", taskStmt.columnText(10)},
                             {"createdByRole", taskStmt.columnText(11)},
                             {"createdAt", taskStmt.columnInt64(12)},
                             {"completedByName", taskStmt.columnText(13)},
                             {"completedAt", taskStmt.columnIsNull(14) ? json(nullptr) : json(taskStmt.columnInt64(14))},
                             {"version", taskStmt.columnInt(15)}});
        }

        Statement actStmt = db_.prepare(
            "SELECT id, author_name, author_role, type, body_enc, created_at "
            "FROM interactions WHERE customer_id = ? ORDER BY created_at DESC;");
        actStmt.bindInt64(1, customerId);

        json interactions = json::array();
        while (actStmt.step())
        {
            interactions.push_back({{"id", actStmt.columnInt64(0)},
                                    {"authorName", actStmt.columnText(1)},
                                    {"authorRole", actStmt.columnText(2)},
                                    {"type", actStmt.columnText(3)},
                                    {"body", CryptoEngine::decryptString(ws.masterKey, actStmt.columnBlob(4))},
                                    {"createdAt", actStmt.columnInt64(5)}});
        }

        Statement recStmt = db_.prepare(
            "SELECT id, preset_type, reference_code, display_date, status, total_amount_enc, "
            "items_json_enc, created_by_name, created_at, is_voided, voided_at, "
            "COALESCE(voided_by_name, ''), COALESCE(void_reason, '') "
            "FROM business_records WHERE customer_id = ? AND preset_type = ? "
            "ORDER BY created_at DESC;");
        recStmt.bindInt64(1, customerId);
        recStmt.bindText(2, ws.presetType);

        bool masked = shouldMaskFinancials(actor, ws);
        json records = json::array();
        double activeSum = 0.0;
        int activeCount = 0;

        while (recStmt.step())
        {
            string rawTotal = CryptoEngine::decryptString(ws.masterKey, recStmt.columnBlob(5));
            double recTotal = rawTotal.empty() ? 0.0 : stod(rawTotal);
            bool voided = recStmt.columnInt(9) != 0;
            if (!voided)
            {
                activeSum += recTotal;
                ++activeCount;
            }

            json rawItems = json::parse(CryptoEngine::decryptString(ws.masterKey, recStmt.columnBlob(6)));
            json outItems = json::array();
            for (const auto &item : rawItems)
            {
                double qty = item.value("qty", 1.0);
                double unitPrice = item.value("unitPrice", 0.0);
                outItems.push_back({{"name", item.value("name", "")},
                                    {"note", item.value("note", "")},
                                    {"qty", qty},
                                    {"unitPrice", formatMoneyValue(unitPrice, actor, ws)},
                                    {"lineSubtotal", formatMoneyValue(qty * unitPrice, actor, ws)}});
            }

            records.push_back({{"id", recStmt.columnInt64(0)},
                               {"presetType", recStmt.columnText(1)},
                               {"referenceCode", recStmt.columnText(2)},
                               {"displayDate", recStmt.columnText(3)},
                               {"status", recStmt.columnText(4)},
                               {"total", formatMoneyValue(recTotal, actor, ws)},
                               {"items", outItems},
                               {"createdByName", recStmt.columnText(7)},
                               {"createdAt", recStmt.columnInt64(8)},
                               {"isVoided", voided},
                               {"voidedAt", recStmt.columnIsNull(10) ? json(nullptr) : json(recStmt.columnInt64(10))},
                               {"voidedByName", recStmt.columnText(11)},
                               {"voidReason", recStmt.columnText(12)}});
        }

        double avgOrder = activeCount > 0 ? activeSum / activeCount : 0.0;

        return {
            {"customer", {{"id", cust.columnInt64(0)}, {"customerCode", cust.columnText(1)}, {"fullName", cust.columnText(2)}, {"companyLabel", cust.columnText(3)}, {"tierLabel", cust.columnText(4)}, {"email", CryptoEngine::decryptString(ws.masterKey, cust.columnBlob(5))}, {"phone", CryptoEngine::decryptString(ws.masterKey, cust.columnBlob(6))}, {"customSlots", slotValues}, {"lastHandledBy", cust.columnText(8)}, {"lastHandledAt", cust.columnInt64(9)}, {"version", cust.columnInt(10)}}},
            {"tasks", tasks},
            {"interactions", interactions},
            {"ledger", {{"presetType", ws.presetType}, {"currencyCode", ws.currencyCode}, {"financialsMasked", masked}, {"activeCount", activeCount}, {"activeTotal", formatMoneyValue(activeSum, actor, ws)}, {"averageValue", formatMoneyValue(avgOrder, actor, ws)}, {"records", records}}}};
    }

    json CrmService::createCustomer(const Session &actor, const json &payload, const string &workstationIp)
    {
        unique_lock<shared_mutex> serviceGuard(serviceMutex_);
        WorkspaceState ws = loadWorkspace();
        string fullName = payload.value("fullName", "");
        if (fullName.empty())
        {
            throw runtime_error("Customer full name is required");
        }

        string company = payload.value("companyLabel", "");
        string tier = payload.value("tierLabel", "Standard");
        string email = payload.value("email", "");
        string phone = payload.value("phone", "");
        bool allowDuplicate = payload.value("allowDuplicate", false);
        json customSlots = payload.value("customSlots", json::array({"", "", "", ""}));

        string emailHash = CryptoEngine::deriveLookupHash(CryptoEngine::normalizeEmail(email), "email");
        string phoneHash = CryptoEngine::deriveLookupHash(CryptoEngine::normalizePhone(phone), "phone");

        if (!allowDuplicate && (!emailHash.empty() || !phoneHash.empty()))
        {
            Statement dup = db_.prepare(
                "SELECT id, customer_code, full_name FROM customers "
                "WHERE is_deleted = 0 AND ("
                "  (? != '' AND email_lookup_hash = ?) OR (? != '' AND phone_lookup_hash = ?)"
                ") LIMIT 1;");
            dup.bindText(1, emailHash);
            dup.bindText(2, emailHash);
            dup.bindText(3, phoneHash);
            dup.bindText(4, phoneHash);
            if (dup.step())
            {
                return {
                    {"duplicateWarning", true},
                    {"existingCustomer", {{"id", dup.columnInt64(0)}, {"customerCode", dup.columnText(1)}, {"fullName", dup.columnText(2)}}}};
            }
        }

        string code = nextCustomerCode();
        int64_t now = AuthManager::nowUnix();
        int64_t newId = 0;

        db_.inTransaction([&]()
                          {
        Statement ins = db_.prepare(
            "INSERT INTO customers "
            "(customer_code, full_name, company_label, tier_label, contact_email_enc, contact_phone_enc, "
            "email_lookup_hash, phone_lookup_hash, custom_slots_enc, last_handled_by, last_handled_at) "
            "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?);"
        );
        ins.bindText(1, code);
        ins.bindText(2, fullName);
        ins.bindText(3, company);
        ins.bindText(4, tier);
        ins.bindBlob(5, CryptoEngine::encryptString(ws.masterKey, email));
        ins.bindBlob(6, CryptoEngine::encryptString(ws.masterKey, phone));
        ins.bindText(7, emailHash);
        ins.bindText(8, phoneHash);
        ins.bindBlob(9, CryptoEngine::encryptString(ws.masterKey, customSlots.dump()));
        ins.bindText(10, actor.fullName);
        ins.bindInt64(11, now);
        ins.exec();
        newId = db_.lastInsertRowId();

        Statement act = db_.prepare(
            "INSERT INTO interactions (customer_id, author_id, author_name, author_role, type, body_enc, created_at) "
            "VALUES (?, ?, ?, ?, 'SYSTEM', ?, ?);"
        );
        act.bindInt64(1, newId);
        act.bindInt64(2, actor.userId);
        act.bindText(3, actor.fullName);
        act.bindText(4, actor.role);
        act.bindBlob(5, CryptoEngine::encryptString(ws.masterKey, "Customer profile created"));
        act.bindInt64(6, now);
        act.exec(); });

        auth_.writeAudit(actor.userId, actor.fullName, actor.role, "CUSTOMER_CREATED", "CUSTOMER", code, workstationIp, fullName);
        return {{"duplicateWarning", false}, {"customerId", newId}, {"customerCode", code}};
    }

    json CrmService::updateCustomer(const Session &actor, const json &payload, const string &workstationIp)
    {
        unique_lock<shared_mutex> serviceGuard(serviceMutex_);
        WorkspaceState ws = loadWorkspace();
        int64_t customerId = payload.at("customerId").get<int64_t>();
        int expectedVersion = payload.at("expectedVersion").get<int>();

        Statement cur = db_.prepare(
            "SELECT customer_code, contact_email_enc, contact_phone_enc, email_lookup_hash, "
            "phone_lookup_hash, custom_slots_enc, version "
            "FROM customers WHERE id = ? AND is_deleted = 0;");
        cur.bindInt64(1, customerId);
        if (!cur.step())
        {
            throw runtime_error("Customer not found");
        }

        string code = cur.columnText(0);
        if (cur.columnInt(6) != expectedVersion)
        {
            return {
                {"conflict", true},
                {"currentVersion", cur.columnInt(6)}};
        }

        string email = payload.contains("email")
                           ? payload["email"].get<string>()
                           : CryptoEngine::decryptString(ws.masterKey, cur.columnBlob(1));
        string phone = payload.contains("phone")
                           ? payload["phone"].get<string>()
                           : CryptoEngine::decryptString(ws.masterKey, cur.columnBlob(2));
        string slotsJson = payload.contains("customSlots")
                               ? payload["customSlots"].dump()
                               : CryptoEngine::decryptString(ws.masterKey, cur.columnBlob(5));

        string emailHash = CryptoEngine::deriveLookupHash(CryptoEngine::normalizeEmail(email), "email");
        string phoneHash = CryptoEngine::deriveLookupHash(CryptoEngine::normalizePhone(phone), "phone");
        int64_t now = AuthManager::nowUnix();

        Statement upd = db_.prepare(
            "UPDATE customers SET full_name = ?, company_label = ?, tier_label = ?, "
            "contact_email_enc = ?, contact_phone_enc = ?, email_lookup_hash = ?, phone_lookup_hash = ?, "
            "custom_slots_enc = ?, last_handled_by = ?, last_handled_at = ?, version = version + 1 "
            "WHERE id = ? AND version = ?;");
        upd.bindText(1, payload.at("fullName").get<string>());
        upd.bindText(2, payload.value("companyLabel", ""));
        upd.bindText(3, payload.value("tierLabel", "Standard"));
        upd.bindBlob(4, CryptoEngine::encryptString(ws.masterKey, email));
        upd.bindBlob(5, CryptoEngine::encryptString(ws.masterKey, phone));
        upd.bindText(6, emailHash);
        upd.bindText(7, phoneHash);
        upd.bindBlob(8, CryptoEngine::encryptString(ws.masterKey, slotsJson));
        upd.bindText(9, actor.fullName);
        upd.bindInt64(10, now);
        upd.bindInt64(11, customerId);
        upd.bindInt(12, expectedVersion);
        upd.exec();

        if (db_.changes() == 0)
        {
            return {{"conflict", true}};
        }

        auth_.writeAudit(actor.userId, actor.fullName, actor.role, "CUSTOMER_UPDATED", "CUSTOMER", code, workstationIp, "Profile updated");
        return {{"conflict", false}, {"version", expectedVersion + 1}, {"lastHandledBy", actor.fullName}, {"lastHandledAt", now}};
    }

    json CrmService::createBusinessRecord(const Session &actor, const json &payload, const string &workstationIp)
    {
        unique_lock<shared_mutex> serviceGuard(serviceMutex_);
        if (actor.role == "IT_ADMIN")
        {
            auth_.writeAudit(actor.userId, actor.fullName, actor.role, "CLEARANCE_DENIED", "BUSINESS_RECORD", "", workstationIp, "IT Admin cannot create records");
            throw runtime_error("Clearance required");
        }

        WorkspaceState ws = loadWorkspace();
        int64_t customerId = payload.at("customerId").get<int64_t>();
        string presetType = payload.value("presetType", ws.presetType);
        string referenceCode = payload.at("referenceCode").get<string>();
        string displayDate = payload.at("displayDate").get<string>();
        string status = payload.at("status").get<string>();
        json items = payload.at("items");

        if (!isValidPreset(presetType) || !items.is_array() || items.empty())
        {
            throw runtime_error("Provide at least one line item");
        }

        double total = 0.0;
        for (const auto &item : items)
        {
            double qty = item.value("qty", 0.0);
            double unitPrice = item.value("unitPrice", 0.0);
            if (qty < 0.0 || unitPrice < 0.0)
            {
                throw runtime_error("Quantities and prices cannot be negative");
            }
            total += qty * unitPrice;
        }

        ostringstream totalBuf;
        totalBuf << fixed << setprecision(2) << total;

        int64_t now = AuthManager::nowUnix();
        int64_t recordId = 0;

        db_.inTransaction([&]()
                          {
        Statement ins = db_.prepare(
            "INSERT INTO business_records "
            "(customer_id, preset_type, reference_code, display_date, status, total_amount_enc, items_json_enc, created_by_name, created_at) "
            "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?);"
        );
        ins.bindInt64(1, customerId);
        ins.bindText(2, presetType);
        ins.bindText(3, referenceCode);
        ins.bindText(4, displayDate);
        ins.bindText(5, status);
        ins.bindBlob(6, CryptoEngine::encryptString(ws.masterKey, totalBuf.str()));
        ins.bindBlob(7, CryptoEngine::encryptString(ws.masterKey, items.dump()));
        ins.bindText(8, actor.fullName);
        ins.bindInt64(9, now);
        ins.exec();
        recordId = db_.lastInsertRowId();

        Statement touch = db_.prepare(
            "UPDATE customers SET last_handled_by = ?, last_handled_at = ? WHERE id = ?;"
        );
        touch.bindText(1, actor.fullName);
        touch.bindInt64(2, now);
        touch.bindInt64(3, customerId);
        touch.exec(); });

        string formatted = formatCurrency(total, ws.currencyCode);
        auth_.writeAudit(
            actor.userId,
            actor.fullName,
            actor.role,
            "BUSINESS_RECORD_CREATED",
            "BUSINESS_RECORD",
            referenceCode,
            workstationIp,
            to_string(items.size()) + " line items, " + formatted);

        return {
            {"recordId", recordId},
            {"currencyCode", ws.currencyCode},
            {"formattedTotal", formatted},
            {"lastHandledBy", actor.fullName},
            {"lastHandledAt", now}};
    }

    json CrmService::updateBusinessRecordStatus(const Session &actor, const json &payload, const string &workstationIp)
    {
        unique_lock<shared_mutex> serviceGuard(serviceMutex_);
        if (actor.role == "IT_ADMIN")
        {
            auth_.writeAudit(actor.userId, actor.fullName, actor.role, "CLEARANCE_DENIED", "BUSINESS_RECORD", "", workstationIp, "IT Admin cannot update records");
            throw runtime_error("Clearance required");
        }

        int64_t recordId = payload.at("recordId").get<int64_t>();
        string status = payload.at("status").get<string>();

        Statement cur = db_.prepare("SELECT customer_id, reference_code, is_voided FROM business_records WHERE id = ?;");
        cur.bindInt64(1, recordId);
        if (!cur.step())
            throw runtime_error("Record not found");
        if (cur.columnInt(2) != 0)
            throw runtime_error("Cannot update a voided record");

        int64_t customerId = cur.columnInt64(0);
        string ref = cur.columnText(1);
        int64_t now = AuthManager::nowUnix();

        db_.inTransaction([&]()
                          {
        Statement upd = db_.prepare("UPDATE business_records SET status = ? WHERE id = ?;");
        upd.bindText(1, status);
        upd.bindInt64(2, recordId);
        upd.exec();

        Statement touch = db_.prepare("UPDATE customers SET last_handled_by = ?, last_handled_at = ? WHERE id = ?;");
        touch.bindText(1, actor.fullName);
        touch.bindInt64(2, now);
        touch.bindInt64(3, customerId);
        touch.exec(); });

        auth_.writeAudit(actor.userId, actor.fullName, actor.role, "BUSINESS_RECORD_UPDATED", "BUSINESS_RECORD", ref, workstationIp, "Status -> " + status);
        return {{"recordId", recordId}, {"status", status}};
    }

    json CrmService::voidBusinessRecord(const Session &actor, const json &payload, const string &workstationIp)
    {
        unique_lock<shared_mutex> serviceGuard(serviceMutex_);
        auth_.requireRole(actor, {"OPS_MANAGER", "OWNER"}, "BUSINESS_RECORD", "", workstationIp);

        int64_t recordId = payload.at("recordId").get<int64_t>();
        string reason = payload.value("reason", "");
        if (reason.empty())
        {
            throw runtime_error("Provide a reason for voiding this record");
        }

        Statement cur = db_.prepare("SELECT customer_id, reference_code, is_voided FROM business_records WHERE id = ?;");
        cur.bindInt64(1, recordId);
        if (!cur.step())
            throw runtime_error("Record not found");
        if (cur.columnInt(2) != 0)
            throw runtime_error("Record is already voided");

        int64_t customerId = cur.columnInt64(0);
        string ref = cur.columnText(1);
        int64_t now = AuthManager::nowUnix();

        db_.inTransaction([&]()
                          {
        Statement upd = db_.prepare(
            "UPDATE business_records SET is_voided = 1, voided_at = ?, voided_by_name = ?, void_reason = ? "
            "WHERE id = ?;"
        );
        upd.bindInt64(1, now);
        upd.bindText(2, actor.fullName);
        upd.bindText(3, reason);
        upd.bindInt64(4, recordId);
        upd.exec();

        Statement touch = db_.prepare("UPDATE customers SET last_handled_by = ?, last_handled_at = ? WHERE id = ?;");
        touch.bindText(1, actor.fullName);
        touch.bindInt64(2, now);
        touch.bindInt64(3, customerId);
        touch.exec(); });

        auth_.writeAudit(actor.userId, actor.fullName, actor.role, "BUSINESS_RECORD_VOIDED", "BUSINESS_RECORD", ref, workstationIp, reason);
        return {{"recordId", recordId}, {"isVoided", true}, {"voidedAt", now}, {"voidedByName", actor.fullName}};
    }

    json CrmService::handoffTask(const Session &actor, const json &payload, const string &workstationIp)
    {
        unique_lock<shared_mutex> serviceGuard(serviceMutex_);
        WorkspaceState ws = loadWorkspace();
        int64_t customerId = payload.at("customerId").get<int64_t>();
        string title = payload.at("title").get<string>();
        string note = payload.value("handoffNote", "");
        int64_t routedUserId = payload.value("routedToUserId", int64_t(0));
        int64_t routedTeamId = payload.value("routedToTeamId", int64_t(0));
        int64_t dueAt = payload.value("dueAt", int64_t(0));
        bool escalated = payload.value("isEscalated", false);

        if (title.empty() || (routedUserId <= 0 && routedTeamId <= 0))
        {
            throw runtime_error("Task title and recipient user or team are required");
        }

        Statement cust = db_.prepare("SELECT customer_code FROM customers WHERE id = ? AND is_deleted = 0;");
        cust.bindInt64(1, customerId);
        if (!cust.step())
            throw runtime_error("Customer not found");
        string code = cust.columnText(0);

        int64_t now = AuthManager::nowUnix();
        int64_t taskId = 0;

        db_.inTransaction([&]()
                          {
        Statement ins = db_.prepare(
            "INSERT INTO tasks "
            "(customer_id, title, handoff_note_enc, routed_to_user_id, routed_to_team_id, due_at, "
            "is_escalated, status, created_by_id, created_by_name, created_by_role, created_at) "
            "VALUES (?, ?, ?, ?, ?, ?, ?, 'OPEN', ?, ?, ?, ?);"
        );
        ins.bindInt64(1, customerId);
        ins.bindText(2, title);
        ins.bindBlob(3, CryptoEngine::encryptString(ws.masterKey, note));
        if (routedUserId > 0) ins.bindInt64(4, routedUserId);
        else ins.bindNull(4);
        if (routedTeamId > 0) ins.bindInt64(5, routedTeamId);
        else ins.bindNull(5);
        if (dueAt > 0) ins.bindInt64(6, dueAt);
        else ins.bindNull(6);
        ins.bindInt(7, escalated ? 1 : 0);
        ins.bindInt64(8, actor.userId);
        ins.bindText(9, actor.fullName);
        ins.bindText(10, actor.role);
        ins.bindInt64(11, now);
        ins.exec();
        taskId = db_.lastInsertRowId();

        Statement act = db_.prepare(
            "INSERT INTO interactions (customer_id, author_id, author_name, author_role, type, body_enc, created_at) "
            "VALUES (?, ?, ?, ?, 'HANDOFF', ?, ?);"
        );
        act.bindInt64(1, customerId);
        act.bindInt64(2, actor.userId);
        act.bindText(3, actor.fullName);
        act.bindText(4, actor.role);
        act.bindBlob(5, CryptoEngine::encryptString(ws.masterKey, title + (note.empty() ? "" : ": " + note)));
        act.bindInt64(6, now);
        act.exec();

        if (routedUserId > 0) {
            Statement notif = db_.prepare(
                "INSERT INTO notifications (user_id, customer_id, message, created_at) VALUES (?, ?, ?, ?);"
            );
            notif.bindInt64(1, routedUserId);
            notif.bindInt64(2, customerId);
            notif.bindText(3, (escalated ? "Escalation from " : "Task from ") + actor.fullName + ": " + title);
            notif.bindInt64(4, now);
            notif.exec();
        }

        Statement touch = db_.prepare("UPDATE customers SET last_handled_by = ?, last_handled_at = ? WHERE id = ?;");
        touch.bindText(1, actor.fullName);
        touch.bindInt64(2, now);
        touch.bindInt64(3, customerId);
        touch.exec(); });

        auth_.writeAudit(actor.userId, actor.fullName, actor.role, "TASK_HANDOFF", "CUSTOMER", code, workstationIp, title);
        return {{"taskId", taskId}, {"lastHandledBy", actor.fullName}, {"lastHandledAt", now}};
    }

    json CrmService::completeActiveTask(const Session &actor, const json &payload, const string &workstationIp)
    {
        unique_lock<shared_mutex> serviceGuard(serviceMutex_);
        WorkspaceState ws = loadWorkspace();
        int64_t taskId = payload.at("taskId").get<int64_t>();
        int expectedVersion = payload.at("expectedVersion").get<int>();

        Statement cur = db_.prepare("SELECT customer_id, title, status, version FROM tasks WHERE id = ?;");
        cur.bindInt64(1, taskId);
        if (!cur.step())
            throw runtime_error("Task not found");
        if (cur.columnText(2) != "OPEN")
            throw runtime_error("Task is already completed");

        if (cur.columnInt(3) != expectedVersion)
        {
            return {{"conflict", true}, {"currentVersion", cur.columnInt(3)}};
        }

        int64_t customerId = cur.columnInt64(0);
        string title = cur.columnText(1);
        int64_t now = AuthManager::nowUnix();
        bool updated = false;

        db_.inTransaction([&]()
                          {
        Statement upd = db_.prepare(
            "UPDATE tasks SET status = 'DONE', completed_by_name = ?, completed_at = ?, version = version + 1 "
            "WHERE id = ? AND status = 'OPEN' AND version = ?;"
        );
        upd.bindText(1, actor.fullName);
        upd.bindInt64(2, now);
        upd.bindInt64(3, taskId);
        upd.bindInt(4, expectedVersion);
        upd.exec();
        updated = db_.changes() > 0;
        if (!updated) return;

        Statement act = db_.prepare(
            "INSERT INTO interactions (customer_id, author_id, author_name, author_role, type, body_enc, created_at) "
            "VALUES (?, ?, ?, ?, 'STATUS_CHANGE', ?, ?);"
        );
        act.bindInt64(1, customerId);
        act.bindInt64(2, actor.userId);
        act.bindText(3, actor.fullName);
        act.bindText(4, actor.role);
        act.bindBlob(5, CryptoEngine::encryptString(ws.masterKey, "Completed task: " + title));
        act.bindInt64(6, now);
        act.exec();

        Statement touch = db_.prepare("UPDATE customers SET last_handled_by = ?, last_handled_at = ? WHERE id = ?;");
        touch.bindText(1, actor.fullName);
        touch.bindInt64(2, now);
        touch.bindInt64(3, customerId);
        touch.exec(); });

        if (!updated)
            return {{"conflict", true}};

        auth_.writeAudit(actor.userId, actor.fullName, actor.role, "TASK_COMPLETED", "TASK", to_string(taskId), workstationIp, title);
        return {{"conflict", false}, {"taskId", taskId}, {"version", expectedVersion + 1}};
    }

    json CrmService::reassignTask(const Session &actor, const json &payload, const string &workstationIp)
    {
        unique_lock<shared_mutex> serviceGuard(serviceMutex_);
        auth_.requireRole(actor, {"TEAM_LEAD", "OPS_MANAGER", "OWNER"}, "TASK", "", workstationIp);

        int64_t taskId = payload.at("taskId").get<int64_t>();
        int64_t routedUserId = payload.at("routedToUserId").get<int64_t>();
        int expectedVersion = payload.at("expectedVersion").get<int>();

        Statement cur = db_.prepare("SELECT customer_id, routed_to_team_id, title, version FROM tasks WHERE id = ? AND status = 'OPEN';");
        cur.bindInt64(1, taskId);
        if (!cur.step())
            throw runtime_error("Open task not found");

        int64_t customerId = cur.columnInt64(0);
        int64_t taskTeamId = cur.columnIsNull(1) ? 0 : cur.columnInt64(1);
        string title = cur.columnText(2);

        if (actor.role == "TEAM_LEAD" && taskTeamId > 0 && taskTeamId != actor.teamId)
        {
            auth_.writeAudit(actor.userId, actor.fullName, actor.role, "CLEARANCE_DENIED", "TASK", to_string(taskId), workstationIp, "Cross-team reassign denied");
            throw runtime_error("Clearance required");
        }

        if (cur.columnInt(3) != expectedVersion)
        {
            return {{"conflict", true}, {"currentVersion", cur.columnInt(3)}};
        }

        int64_t now = AuthManager::nowUnix();
        bool updated = false;

        db_.inTransaction([&]()
                          {
        Statement upd = db_.prepare(
            "UPDATE tasks SET routed_to_user_id = ?, version = version + 1 "
            "WHERE id = ? AND status = 'OPEN' AND version = ?;"
        );
        upd.bindInt64(1, routedUserId);
        upd.bindInt64(2, taskId);
        upd.bindInt(3, expectedVersion);
        upd.exec();
        updated = db_.changes() > 0;
        if (!updated) return;

        Statement notif = db_.prepare(
            "INSERT INTO notifications (user_id, customer_id, message, created_at) VALUES (?, ?, ?, ?);"
        );
        notif.bindInt64(1, routedUserId);
        notif.bindInt64(2, customerId);
        notif.bindText(3, "Task reassigned by " + actor.fullName + ": " + title);
        notif.bindInt64(4, now);
        notif.exec(); });

        if (!updated)
            return {{"conflict", true}};

        auth_.writeAudit(actor.userId, actor.fullName, actor.role, "TASK_HANDOFF", "TASK", to_string(taskId), workstationIp, "Reassigned");
        return {{"conflict", false}, {"taskId", taskId}, {"version", expectedVersion + 1}};
    }

    json CrmService::logInteraction(const Session &actor, const json &payload, const string &workstationIp)
    {
        unique_lock<shared_mutex> serviceGuard(serviceMutex_);
        WorkspaceState ws = loadWorkspace();
        int64_t customerId = payload.at("customerId").get<int64_t>();
        string type = payload.value("type", "NOTE");
        string body = payload.at("body").get<string>();

        if (body.empty())
            throw runtime_error("Interaction text is required");
        if (type != "NOTE" && type != "CALL" && type != "HANDOFF" && type != "STATUS_CHANGE" && type != "SYSTEM")
        {
            throw runtime_error("Invalid interaction type");
        }

        int64_t now = AuthManager::nowUnix();
        int64_t interactionId = 0;

        db_.inTransaction([&]()
                          {
        Statement ins = db_.prepare(
            "INSERT INTO interactions (customer_id, author_id, author_name, author_role, type, body_enc, created_at) "
            "VALUES (?, ?, ?, ?, ?, ?, ?);"
        );
        ins.bindInt64(1, customerId);
        ins.bindInt64(2, actor.userId);
        ins.bindText(3, actor.fullName);
        ins.bindText(4, actor.role);
        ins.bindText(5, type);
        ins.bindBlob(6, CryptoEngine::encryptString(ws.masterKey, body));
        ins.bindInt64(7, now);
        ins.exec();
        interactionId = db_.lastInsertRowId();

        Statement touch = db_.prepare("UPDATE customers SET last_handled_by = ?, last_handled_at = ? WHERE id = ?;");
        touch.bindText(1, actor.fullName);
        touch.bindInt64(2, now);
        touch.bindInt64(3, customerId);
        touch.exec(); });

        auth_.writeAudit(actor.userId, actor.fullName, actor.role, "INTERACTION_LOGGED", "CUSTOMER", to_string(customerId), workstationIp, type);
        return {{"interactionId", interactionId}, {"lastHandledBy", actor.fullName}, {"lastHandledAt", now}};
    }

    json CrmService::softDeleteCustomer(const Session &actor, const json &payload, const string &workstationIp)
    {
        unique_lock<shared_mutex> serviceGuard(serviceMutex_);
        auth_.requireRole(actor, {"OPS_MANAGER", "OWNER"}, "CUSTOMER", "", workstationIp);

        int64_t customerId = payload.at("customerId").get<int64_t>();
        Statement cur = db_.prepare("SELECT customer_code FROM customers WHERE id = ? AND is_deleted = 0;");
        cur.bindInt64(1, customerId);
        if (!cur.step())
            throw runtime_error("Customer not found");
        string code = cur.columnText(0);

        int64_t now = AuthManager::nowUnix();
        Statement del = db_.prepare(
            "UPDATE customers SET is_deleted = 1, deleted_at = ?, deleted_by_name = ? WHERE id = ?;");
        del.bindInt64(1, now);
        del.bindText(2, actor.fullName);
        del.bindInt64(3, customerId);
        del.exec();

        auth_.writeAudit(actor.userId, actor.fullName, actor.role, "ACCOUNT_DELETED", "CUSTOMER", code, workstationIp, "Moved to Trash Bin");
        return {{"customerId", customerId}, {"deletedAt", now}};
    }

    json CrmService::restoreCustomer(const Session &actor, const json &payload, const string &workstationIp)
    {
        unique_lock<shared_mutex> serviceGuard(serviceMutex_);
        auth_.requireRole(actor, {"OPS_MANAGER", "OWNER"}, "CUSTOMER", "", workstationIp);

        int64_t customerId = payload.at("customerId").get<int64_t>();
        Statement cur = db_.prepare("SELECT customer_code FROM customers WHERE id = ? AND is_deleted = 1;");
        cur.bindInt64(1, customerId);
        if (!cur.step())
            throw runtime_error("Deleted customer not found");
        string code = cur.columnText(0);

        Statement res = db_.prepare(
            "UPDATE customers SET is_deleted = 0, deleted_at = NULL, deleted_by_name = NULL WHERE id = ?;");
        res.bindInt64(1, customerId);
        res.exec();

        auth_.writeAudit(actor.userId, actor.fullName, actor.role, "ACCOUNT_RESTORED", "CUSTOMER", code, workstationIp, "Restored from Trash Bin");
        return {{"customerId", customerId}};
    }

    json CrmService::listDeletedCustomers(const Session &actor, const string &workstationIp)
    {
        shared_lock<shared_mutex> serviceGuard(serviceMutex_);
        auth_.requireRole(actor, {"OPS_MANAGER", "OWNER"}, "TRASH_BIN", "", workstationIp);
        int64_t now = AuthManager::nowUnix();

        Statement stmt = db_.prepare(
            "SELECT id, customer_code, full_name, deleted_at, COALESCE(deleted_by_name, '') "
            "FROM customers WHERE is_deleted = 1 ORDER BY deleted_at DESC;");

        json items = json::array();
        while (stmt.step())
        {
            int64_t deletedAt = stmt.columnInt64(3);
            int64_t elapsedDays = (now - deletedAt) / 86400;
            int64_t daysLeft = max(int64_t(0), static_cast<int64_t>(SOFT_DELETE_RETENTION_DAYS) - elapsedDays);
            items.push_back({{"id", stmt.columnInt64(0)},
                             {"customerCode", stmt.columnText(1)},
                             {"fullName", stmt.columnText(2)},
                             {"deletedAt", deletedAt},
                             {"deletedByName", stmt.columnText(4)},
                             {"daysUntilPurge", daysLeft}});
        }
        return {{"deleted", items}};
    }

    json CrmService::getNotifications(const Session &actor)
    {
        shared_lock<shared_mutex> serviceGuard(serviceMutex_);
        Statement stmt = db_.prepare(
            "SELECT id, customer_id, message, is_read, created_at "
            "FROM notifications WHERE user_id = ? ORDER BY created_at DESC LIMIT 30;");
        stmt.bindInt64(1, actor.userId);

        json items = json::array();
        int unread = 0;
        while (stmt.step())
        {
            bool read = stmt.columnInt(3) != 0;
            if (!read)
                ++unread;
            items.push_back({{"id", stmt.columnInt64(0)},
                             {"customerId", stmt.columnInt64(1)},
                             {"message", stmt.columnText(2)},
                             {"isRead", read},
                             {"createdAt", stmt.columnInt64(4)}});
        }
        return {{"unreadCount", unread}, {"notifications", items}};
    }

    json CrmService::markNotificationRead(const Session &actor, const json &payload)
    {
        unique_lock<shared_mutex> serviceGuard(serviceMutex_);
        int64_t id = payload.at("notificationId").get<int64_t>();
        Statement stmt = db_.prepare("UPDATE notifications SET is_read = 1 WHERE id = ? AND user_id = ?;");
        stmt.bindInt64(1, id);
        stmt.bindInt64(2, actor.userId);
        stmt.exec();
        return {{"notificationId", id}, {"isRead", true}};
    }

    json CrmService::getTeamOverview(const Session &actor, const string &workstationIp)
    {
        shared_lock<shared_mutex> serviceGuard(serviceMutex_);
        auth_.requireRole(actor, {"TEAM_LEAD", "OPS_MANAGER", "OWNER"}, "TEAM_OVERVIEW", "", workstationIp);

        int64_t now = AuthManager::nowUnix();
        int64_t dayStart = now - (now % 86400);
        bool scopeToTeam = actor.role == "TEAM_LEAD";

        Statement users = db_.prepare(
            "SELECT id, full_name, role, team_id FROM users "
            "WHERE is_active = 1 AND (? = 0 OR team_id = ?) "
            "ORDER BY full_name ASC;");
        users.bindInt(1, scopeToTeam ? 1 : 0);
        users.bindInt64(2, actor.teamId);

        json employees = json::array();
        int totalOpen = 0;
        int totalOverdue = 0;
        int totalEscalations = 0;
        int totalInteractions = 0;

        while (users.step())
        {
            int64_t uid = users.columnInt64(0);

            Statement tStmt = db_.prepare(
                "SELECT due_at, is_escalated FROM tasks WHERE routed_to_user_id = ? AND status = 'OPEN';");
            tStmt.bindInt64(1, uid);

            int active = 0;
            int overdue = 0;
            int escalated = 0;
            while (tStmt.step())
            {
                ++active;
                int64_t dueAt = tStmt.columnIsNull(0) ? 0 : tStmt.columnInt64(0);
                if (dueAt > 0 && dueAt < now)
                    ++overdue;
                if (tStmt.columnInt(1) != 0)
                    ++escalated;
            }

            Statement iStmt = db_.prepare(
                "SELECT COUNT(*) FROM interactions WHERE author_id = ? AND created_at >= ?;");
            iStmt.bindInt64(1, uid);
            iStmt.bindInt64(2, dayStart);
            iStmt.step();
            int todayCount = iStmt.columnInt(0);

            totalOpen += active;
            totalOverdue += overdue;
            totalEscalations += escalated;
            totalInteractions += todayCount;

            employees.push_back({{"userId", uid},
                                 {"fullName", users.columnText(1)},
                                 {"role", users.columnText(2)},
                                 {"activeTasks", active},
                                 {"overdueTasks", overdue},
                                 {"escalations", escalated},
                                 {"interactionsToday", todayCount}});
        }

        return {
            {"scopedToTeam", scopeToTeam},
            {"kpis", {{"openFollowUps", totalOpen}, {"overdueTasks", totalOverdue}, {"activeEscalations", totalEscalations}, {"interactionsToday", totalInteractions}}},
            {"employees", employees}};
    }

    json CrmService::getAuditLogs(const Session &actor, const json &payload, const string &workstationIp)
    {
        shared_lock<shared_mutex> serviceGuard(serviceMutex_);
        auth_.requireRole(actor, {"IT_ADMIN", "OWNER"}, "AUDIT_LOGS", "", workstationIp);

        string query = payload.value("query", "");
        string action = payload.value("action", "");
        int64_t since = payload.value("since", int64_t(0));
        string likePattern = "%" + query + "%";

        Statement stmt = db_.prepare(
            "SELECT id, timestamp, actor_name, actor_role, action, "
            "COALESCE(target_type, ''), COALESCE(target_id, ''), COALESCE(workstation_ip, ''), COALESCE(details, '') "
            "FROM audit_logs "
            "WHERE (? = '' OR action = ?) "
            "  AND (? = 0 OR timestamp >= ?) "
            "  AND (? = '' OR actor_name LIKE ? OR COALESCE(target_id, '') LIKE ? OR COALESCE(details, '') LIKE ?) "
            "ORDER BY timestamp DESC, id DESC LIMIT 200;");
        stmt.bindText(1, action);
        stmt.bindText(2, action);
        stmt.bindInt64(3, since);
        stmt.bindInt64(4, since);
        stmt.bindText(5, query);
        stmt.bindText(6, likePattern);
        stmt.bindText(7, likePattern);
        stmt.bindText(8, likePattern);

        json logs = json::array();
        while (stmt.step())
        {
            logs.push_back({{"id", stmt.columnInt64(0)},
                            {"timestamp", stmt.columnInt64(1)},
                            {"actorName", stmt.columnText(2)},
                            {"actorRole", stmt.columnText(3)},
                            {"action", stmt.columnText(4)},
                            {"targetType", stmt.columnText(5)},
                            {"targetId", stmt.columnText(6)},
                            {"workstationIp", stmt.columnText(7)},
                            {"details", stmt.columnText(8)}});
        }
        return {{"logs", logs}};
    }

    json CrmService::updateWorkspaceBranding(const Session &actor, const json &payload, const string &workstationIp)
    {
        unique_lock<shared_mutex> serviceGuard(serviceMutex_);
        auth_.requireRole(actor, {"IT_ADMIN", "OWNER"}, "WORKSPACE", "branding", workstationIp);
        WorkspaceState ws = loadWorkspace();

        bool resetDefault = payload.value("resetDefault", false);
        string companyName = payload.value("companyName", ws.companyName);
        string accentKey = resetDefault ? "cobalt" : payload.value("brandAccentKey", ws.brandAccentKey);
        string logoFilename = ws.logoFilename;

        if (companyName.empty())
            throw runtime_error("Company name is required");
        if (!isValidAccent(accentKey))
            throw runtime_error("Unsupported brand accent");

        if (resetDefault || payload.value("removeLogo", false))
        {
            logoFilename.clear();
        }
        else if (payload.contains("logoBase64") && payload["logoBase64"].is_string())
        {
            string b64 = payload["logoBase64"].get<string>();
            if (!b64.empty())
            {
                string ext = logoExtensionFromMime(payload.value("logoMime", "image/png"));
                vector<uint8_t> bytes = decodeBase64(b64);
                if (bytes.empty())
                {
                    throw runtime_error("Invalid logo image data");
                }
                filesystem::create_directories(paths_.brandingDir);
                logoFilename = "company_logo_" + to_string(AuthManager::nowUnix()) + ext;
                filesystem::path logoFile = paths_.brandingDir / logoFilename;
                ofstream out(logoFile, ios::binary);
                out.write(reinterpret_cast<const char *>(bytes.data()), static_cast<streamsize>(bytes.size()));
                out.flush();
                out.close();
                if (!out)
                {
                    error_code ec;
                    filesystem::remove(logoFile, ec);
                    throw runtime_error("Failed to save company logo");
                }
            }
        }

        Statement upd = db_.prepare(
            "UPDATE workspace_config SET company_name = ?, logo_filename = ?, brand_accent_key = ? WHERE id = 1;");
        upd.bindText(1, companyName);
        if (logoFilename.empty())
            upd.bindNull(2);
        else
            upd.bindText(2, logoFilename);
        upd.bindText(3, accentKey);
        upd.exec();

        auth_.writeAudit(actor.userId, actor.fullName, actor.role, "BRANDING_UPDATED", "WORKSPACE", companyName, workstationIp, "Accent: " + accentKey);
        return buildBootState();
    }

    json CrmService::updateWorkspaceSettings(const Session &actor, const json &payload, const string &workstationIp)
    {
        unique_lock<shared_mutex> serviceGuard(serviceMutex_);
        auth_.requireRole(actor, {"IT_ADMIN", "OWNER"}, "WORKSPACE", "settings", workstationIp);
        WorkspaceState ws = loadWorkspace();

        string nextCurrency = payload.value("currencyCode", ws.currencyCode);
        string nextPreset = payload.value("presetType", ws.presetType);
        json nextStatuses = payload.value("statuses", ws.statuses);
        json nextSlots = payload.value("customSlots", ws.customSlots);
        int64_t nextIdle = payload.value("idleTimeoutSec", ws.idleTimeoutSec);
        bool nextMask = ws.maskFinancialsForIt;

        if (!findCurrency(nextCurrency))
            throw runtime_error("Unsupported currency");
        if (!isValidPreset(nextPreset))
            throw runtime_error("Unsupported business preset");
        if (!nextSlots.is_array() || nextSlots.size() > 4)
            throw runtime_error("Configure up to 4 customer attributes");

        if (payload.contains("maskFinancialsForIt"))
        {
            bool requestedMask = payload["maskFinancialsForIt"].get<bool>();
            if (requestedMask != ws.maskFinancialsForIt)
            {
                auth_.requireRole(actor, {"OWNER"}, "WORKSPACE", "mask_financials_for_it", workstationIp);
                nextMask = requestedMask;
            }
        }

        if (nextPreset != ws.presetType && !payload.contains("statuses"))
        {
            nextStatuses = defaultStatusesForPreset(nextPreset);
        }

        Statement upd = db_.prepare(
            "UPDATE workspace_config SET currency_code = ?, preset_type = ?, statuses_json = ?, "
            "custom_slots_json = ?, idle_timeout_sec = ?, mask_financials_for_it = ? WHERE id = 1;");
        upd.bindText(1, nextCurrency);
        upd.bindText(2, nextPreset);
        upd.bindText(3, nextStatuses.dump());
        upd.bindText(4, nextSlots.dump());
        upd.bindInt64(5, nextIdle);
        upd.bindInt(6, nextMask ? 1 : 0);
        upd.exec();

        if (nextCurrency != ws.currencyCode)
        {
            auth_.writeAudit(
                actor.userId,
                actor.fullName,
                actor.role,
                "CURRENCY_CHANGED",
                "WORKSPACE",
                nextCurrency,
                workstationIp,
                ws.currencyCode + " -> " + nextCurrency);
        }

        return buildBootState();
    }

    json CrmService::importCsv(const Session &actor, const json &payload, const string &workstationIp)
    {
        unique_lock<shared_mutex> serviceGuard(serviceMutex_);
        auth_.requireRole(actor, {"OPS_MANAGER", "OWNER"}, "CSV", "import", workstationIp);
        WorkspaceState ws = loadWorkspace();

        vector<vector<string>> rows = parseCsv(payload.at("csvText").get<string>());
        if (rows.size() < 2)
        {
            throw runtime_error("CSV must contain a header row and at least one customer");
        }

        json map = payload.at("columnMap");
        auto cell = [](const vector<string> &row, int idx) -> string
        {
            if (idx < 0 || static_cast<size_t>(idx) >= row.size())
                return "";
            return row[static_cast<size_t>(idx)];
        };

        auto colIndex = [&map](const char *key, int fallback) -> int
        {
            auto it = map.find(key);
            if (it == map.end() || !it->is_number_integer())
                return fallback;
            return it->get<int>();
        };

        int nameCol = colIndex("fullName", 0);
        int companyCol = colIndex("companyLabel", -1);
        int phoneCol = colIndex("phone", -1);
        int emailCol = colIndex("email", -1);
        int slot0Col = colIndex("slot0", -1);
        int slot1Col = colIndex("slot1", -1);
        int slot2Col = colIndex("slot2", -1);
        int slot3Col = colIndex("slot3", -1);

        int imported = 0;
        int skipped = 0;
        int64_t now = AuthManager::nowUnix();

        db_.inTransaction([&]()
                          {
        for (size_t i = 1; i < rows.size(); ++i) {
            string fullName = cell(rows[i], nameCol);
            if (fullName.empty()) {
                ++skipped;
                continue;
            }

            string email = cell(rows[i], emailCol);
            string phone = cell(rows[i], phoneCol);
            string emailHash = CryptoEngine::deriveLookupHash(CryptoEngine::normalizeEmail(email), "email");
            string phoneHash = CryptoEngine::deriveLookupHash(CryptoEngine::normalizePhone(phone), "phone");

            if (!emailHash.empty() || !phoneHash.empty()) {
                Statement dup = db_.prepare(
                    "SELECT id FROM customers WHERE is_deleted = 0 AND ("
                    "  (? != '' AND email_lookup_hash = ?) OR (? != '' AND phone_lookup_hash = ?)"
                    ") LIMIT 1;"
                );
                dup.bindText(1, emailHash);
                dup.bindText(2, emailHash);
                dup.bindText(3, phoneHash);
                dup.bindText(4, phoneHash);
                if (dup.step()) {
                    ++skipped;
                    continue;
                }
            }

            json slots = json::array({
                cell(rows[i], slot0Col),
                cell(rows[i], slot1Col),
                cell(rows[i], slot2Col),
                cell(rows[i], slot3Col)
            });

            Statement ins = db_.prepare(
                "INSERT INTO customers "
                "(customer_code, full_name, company_label, tier_label, contact_email_enc, contact_phone_enc, "
                "email_lookup_hash, phone_lookup_hash, custom_slots_enc, last_handled_by, last_handled_at) "
                "VALUES (?, ?, ?, 'Standard', ?, ?, ?, ?, ?, ?, ?);"
            );
            ins.bindText(1, nextCustomerCode());
            ins.bindText(2, fullName);
            ins.bindText(3, cell(rows[i], companyCol));
            ins.bindBlob(4, CryptoEngine::encryptString(ws.masterKey, email));
            ins.bindBlob(5, CryptoEngine::encryptString(ws.masterKey, phone));
            ins.bindText(6, emailHash);
            ins.bindText(7, phoneHash);
            ins.bindBlob(8, CryptoEngine::encryptString(ws.masterKey, slots.dump()));
            ins.bindText(9, actor.fullName);
            ins.bindInt64(10, now);
            ins.exec();
            ++imported;
        } });

        auth_.writeAudit(
            actor.userId,
            actor.fullName,
            actor.role,
            "CSV_IMPORT",
            "CSV",
            "customers",
            workstationIp,
            to_string(imported) + " imported, " + to_string(skipped) + " skipped");

        return {{"imported", imported}, {"skippedDuplicates", skipped}};
    }

    json CrmService::exportCsv(const Session &actor, const string &workstationIp)
    {
        shared_lock<shared_mutex> serviceGuard(serviceMutex_);
        auth_.requireRole(actor, {"OPS_MANAGER", "OWNER"}, "CSV", "export", workstationIp);
        WorkspaceState ws = loadWorkspace();

        ostringstream csv;
        csv << "customer_code,full_name,company,tier,phone,email,currency,record_count,total_value,last_handled_by\n";

        Statement stmt = db_.prepare(
            "SELECT id, customer_code, full_name, COALESCE(company_label, ''), tier_label, "
            "contact_phone_enc, contact_email_enc, last_handled_by "
            "FROM customers WHERE is_deleted = 0 ORDER BY id ASC;");

        int rowCount = 0;
        while (stmt.step())
        {
            int64_t cid = stmt.columnInt64(0);
            double total = 0.0;
            int recCount = 0;

            Statement recs = db_.prepare(
                "SELECT total_amount_enc FROM business_records "
                "WHERE customer_id = ? AND preset_type = ? AND is_voided = 0;");
            recs.bindInt64(1, cid);
            recs.bindText(2, ws.presetType);
            while (recs.step())
            {
                string rawTotal = CryptoEngine::decryptString(ws.masterKey, recs.columnBlob(0));
                if (!rawTotal.empty())
                {
                    total += stod(rawTotal);
                }
                ++recCount;
            }

            csv << escapeCsvCell(stmt.columnText(1)) << ","
                << escapeCsvCell(stmt.columnText(2)) << ","
                << escapeCsvCell(stmt.columnText(3)) << ","
                << escapeCsvCell(stmt.columnText(4)) << ","
                << escapeCsvCell(CryptoEngine::decryptString(ws.masterKey, stmt.columnBlob(5))) << ","
                << escapeCsvCell(CryptoEngine::decryptString(ws.masterKey, stmt.columnBlob(6))) << ","
                << escapeCsvCell(ws.currencyCode) << ","
                << recCount << ","
                << escapeCsvCell(formatCurrency(total, ws.currencyCode)) << ","
                << escapeCsvCell(stmt.columnText(7)) << "\n";
            ++rowCount;
        }

        auth_.writeAudit(actor.userId, actor.fullName, actor.role, "CSV_EXPORT", "CSV", "customers", workstationIp, to_string(rowCount) + " rows");
        return {{"currencyCode", ws.currencyCode}, {"csvText", csv.str()}};
    }

    json CrmService::createBackup(const Session &actor, const string &workstationIp)
    {
        shared_lock<shared_mutex> serviceGuard(serviceMutex_);
        auth_.requireRole(actor, {"IT_ADMIN", "OWNER"}, "BACKUP", "create", workstationIp);

        Statement keyRow = db_.prepare("SELECT recovery_wrapped_key, wrapped_master_key FROM workspace_config WHERE id = 1;");
        if (!keyRow.step())
            throw runtime_error("Workspace is not initialized");
        vector<uint8_t> recoveryWrapped = keyRow.columnBlob(0);
        vector<uint8_t> masterKey = CryptoEngine::dpapiUnprotect(keyRow.columnBlob(1));

        int64_t now = AuthManager::nowUnix();
        filesystem::path tempDb = paths_.backupsDir / ("tmp_" + to_string(now) + ".db");
        filesystem::path bakPath = paths_.backupsDir / ("nexus_" + to_string(now) + ".bak");

        copySqliteFile(paths_.dbPath, tempDb);

        ifstream in(tempDb, ios::binary);
        vector<uint8_t> rawDb((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
        in.close();
        error_code removeEc;
        filesystem::remove(tempDb, removeEc);

        // Encrypted under masterKey; recoveryWrapped sits in the header so another PC can unwrap it.
        vector<uint8_t> ciphertext = CryptoEngine::encryptAesGcm(masterKey, rawDb);
        json header = {
            {"version", 1},
            {"createdAt", now},
            {"recoveryWrappedKey", CryptoEngine::toHex(recoveryWrapped)}};
        string headerStr = header.dump() + "\n";

        ofstream out(bakPath, ios::binary);
        out.write(headerStr.data(), static_cast<streamsize>(headerStr.size()));
        out.write(reinterpret_cast<const char *>(ciphertext.data()), static_cast<streamsize>(ciphertext.size()));
        out.close();

        auth_.writeAudit(actor.userId, actor.fullName, actor.role, "BACKUP_CREATED", "BACKUP", bakPath.filename().string(), workstationIp, "Encrypted snapshot");
        return {{"backupPath", bakPath.string()}, {"createdAt", now}};
    }

    json CrmService::restoreBackup(const Session &actor, const json &payload, const string &workstationIp)
    {
        unique_lock<shared_mutex> serviceGuard(serviceMutex_);
        auto dbGuard = db_.lock();
        auth_.requireRole(actor, {"IT_ADMIN", "OWNER"}, "BACKUP", "restore", workstationIp);

        string backupPathStr = payload.at("backupPath").get<string>();
        string recoveryKey = payload.at("recoveryKey").get<string>();

        ifstream in(filesystem::path(backupPathStr), ios::binary);
        if (!in)
            throw runtime_error("Backup file not found");

        string headerLine;
        getline(in, headerLine);
        vector<uint8_t> ciphertext((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
        in.close();

        json header = json::parse(headerLine);
        vector<uint8_t> recoveryWrapped = CryptoEngine::fromHex(header.at("recoveryWrappedKey").get<string>());
        vector<uint8_t> recoveryKek = CryptoEngine::deriveRecoveryKek(recoveryKey);
        vector<uint8_t> masterKey = CryptoEngine::decryptAesGcm(recoveryKek, recoveryWrapped);
        vector<uint8_t> rawDb = CryptoEngine::decryptAesGcm(masterKey, ciphertext);

        filesystem::path tempDb = paths_.backupsDir / ("restore_" + to_string(AuthManager::nowUnix()) + ".db");
        ofstream out(tempDb, ios::binary);
        out.write(reinterpret_cast<const char *>(rawDb.data()), static_cast<streamsize>(rawDb.size()));
        out.flush();
        out.close();
        if (!out)
        {
            error_code ec;
            filesystem::remove(tempDb, ec);
            throw runtime_error("Failed to write temporary restore database");
        }

        filesystem::path walPath = paths_.dbPath;
        walPath += L"-wal";
        filesystem::path shmPath = paths_.dbPath;
        shmPath += L"-shm";

        db_.close();
        error_code ec;
        filesystem::remove(walPath, ec);
        filesystem::remove(shmPath, ec);
        filesystem::copy_file(tempDb, paths_.dbPath, filesystem::copy_options::overwrite_existing);
        filesystem::remove(tempDb, ec);

        db_.open(paths_.dbPath);
        db_.initSchema();

        vector<uint8_t> rewrappedMaster = CryptoEngine::dpapiProtect(masterKey);
        Statement updMaster = db_.prepare("UPDATE workspace_config SET wrapped_master_key = ? WHERE id = 1;");
        updMaster.bindBlob(1, rewrappedMaster);
        updMaster.exec();

        // DPAPI blobs cannot cross machines; rotate pairing key if unprotect fails here.
        Statement pairRow = db_.prepare("SELECT wrapped_pairing_key FROM workspace_config WHERE id = 1;");
        if (pairRow.step())
        {
            try
            {
                CryptoEngine::dpapiUnprotect(pairRow.columnBlob(0));
            }
            catch (...)
            {
                vector<uint8_t> freshPairing = CryptoEngine::randomBytes(32);
                string freshHex = CryptoEngine::toHex(freshPairing);
                Statement updPair = db_.prepare(
                    "UPDATE workspace_config SET wrapped_pairing_key = ?, pairing_key_hash = ? WHERE id = 1;");
                updPair.bindBlob(1, CryptoEngine::dpapiProtect(freshPairing));
                updPair.bindText(2, CryptoEngine::sha256Hex(freshHex));
                updPair.exec();
            }
        }

        auth_.revokeAllSessions();

        auth_.writeAudit(actor.userId, actor.fullName, actor.role, "BACKUP_RESTORED", "BACKUP", backupPathStr, workstationIp, "Restored with Recovery Key");
        return {{"restored", true}, {"boot", buildBootState()}};
    }

}