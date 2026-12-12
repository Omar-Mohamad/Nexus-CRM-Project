#pragma once

#include <cstdint>
#include <shared_mutex>
#include <string>
#include <vector>

#include "core/AuthManager.hpp"
#include "core/Config.hpp"
#include "core/Database.hpp"
#include "json.hpp"

namespace nexus
{

    using nlohmann::json;

    struct WorkspaceState
    {
        bool initialized = false;
        std::string companyName = "Nexus";
        std::string logoFilename;
        std::string brandAccentKey = "cobalt";
        std::string currencyCode = "EGP";
        std::string presetType = "orders";
        json statuses = json::array();
        json customSlots = json::array();
        std::int64_t idleTimeoutSec = DEFAULT_IDLE_TIMEOUT_SEC;
        bool maskFinancialsForIt = true;
        std::vector<std::uint8_t> masterKey;
        std::vector<std::uint8_t> pairingKey;
    };

    class CrmService
    {
    public:
        CrmService(Database &db, AuthManager &auth, const AppPaths &paths);

        int purgeExpiredCustomers();
        bool isInitialized() const;
        std::vector<std::uint8_t> getPairingKey() const;
        std::string getLogoPath() const;

        json getBootState() const;
        json setupHostWorkspace(const json &payload, const std::string &workstationIp);

        json searchCustomers(const Session &actor, const json &payload);
        json getFollowupsFeed(const Session &actor, const json &payload);
        json getSharedDirectory(const Session &actor);
        json getRecentCustomers(const Session &actor);
        json getCustomer360(const Session &actor, const json &payload);

        json createCustomer(const Session &actor, const json &payload, const std::string &workstationIp);
        json updateCustomer(const Session &actor, const json &payload, const std::string &workstationIp);
        json createBusinessRecord(const Session &actor, const json &payload, const std::string &workstationIp);
        json updateBusinessRecordStatus(const Session &actor, const json &payload, const std::string &workstationIp);
        json voidBusinessRecord(const Session &actor, const json &payload, const std::string &workstationIp);

        json handoffTask(const Session &actor, const json &payload, const std::string &workstationIp);
        json completeActiveTask(const Session &actor, const json &payload, const std::string &workstationIp);
        json reassignTask(const Session &actor, const json &payload, const std::string &workstationIp);
        json logInteraction(const Session &actor, const json &payload, const std::string &workstationIp);

        json softDeleteCustomer(const Session &actor, const json &payload, const std::string &workstationIp);
        json restoreCustomer(const Session &actor, const json &payload, const std::string &workstationIp);
        json listDeletedCustomers(const Session &actor, const std::string &workstationIp);

        json getNotifications(const Session &actor);
        json markNotificationRead(const Session &actor, const json &payload);
        json getTeamOverview(const Session &actor, const std::string &workstationIp);
        json getAuditLogs(const Session &actor, const json &payload, const std::string &workstationIp);

        json updateWorkspaceBranding(const Session &actor, const json &payload, const std::string &workstationIp);
        json updateWorkspaceSettings(const Session &actor, const json &payload, const std::string &workstationIp);
        json importCsv(const Session &actor, const json &payload, const std::string &workstationIp);
        json exportCsv(const Session &actor, const std::string &workstationIp);
        json createBackup(const Session &actor, const std::string &workstationIp);
        json restoreBackup(const Session &actor, const json &payload, const std::string &workstationIp);

    private:
        WorkspaceState loadWorkspace() const;
        json buildBootState() const;
        json queryCustomers(const Session &actor, const json &payload);
        bool shouldMaskFinancials(const Session &actor, const WorkspaceState &ws) const;
        std::string formatCurrency(double amount, const std::string &currencyCode) const;
        std::string formatMasked(const std::string &currencyCode) const;
        json formatMoneyValue(double amount, const Session &actor, const WorkspaceState &ws) const;
        json defaultStatusesForPreset(const std::string &preset) const;
        std::string nextCustomerCode() const;
        void seedSampleDataset(const WorkspaceState &ws, std::int64_t ownerId);

        Database &db_;
        AuthManager &auth_;
        AppPaths paths_;
        mutable std::shared_mutex serviceMutex_;
    };

}