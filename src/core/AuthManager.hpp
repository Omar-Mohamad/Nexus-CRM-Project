#pragma once

#include <cstdint>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

#include "core/Database.hpp"

namespace nexus
{

    struct Session
    {
        std::string token;
        std::int64_t userId = 0;
        std::string fullName;
        std::string username;
        std::string role;
        std::int64_t teamId = 0;
        std::int64_t createdAt = 0;
    };

    struct UserSummary
    {
        std::int64_t id = 0;
        std::string fullName;
        std::string username;
        std::string role;
        std::int64_t teamId = 0;
        std::string teamName;
        bool isActive = true;
        int failedAttempts = 0;
        std::int64_t lockedUntil = 0;
        std::int64_t createdAt = 0;
    };

    class AuthManager
    {
    public:
        explicit AuthManager(Database &db);

        static std::int64_t nowUnix();
        static bool isValidRole(const std::string &role);

        Session loginPassword(const std::string &username, const std::string &password, const std::string &workstationIp);
        Session loginPin(const std::string &username, const std::string &pin, const std::string &workstationIp);
        void logout(const std::string &token);
        void lockSession(const std::string &token, const std::string &workstationIp);

        void revokeAllSessions();

        Session requireSession(const std::string &token);
        void requireRole(
            const Session &session,
            const std::vector<std::string> &allowedRoles,
            const std::string &targetType,
            const std::string &targetId,
            const std::string &workstationIp);

        std::vector<UserSummary> listUsers() const;
        std::int64_t createUser(
            const Session &actor,
            const std::string &fullName,
            const std::string &username,
            const std::string &password,
            const std::string &pin,
            const std::string &role,
            std::int64_t teamId,
            const std::string &workstationIp);
        void updateUserRole(
            const Session &actor,
            std::int64_t targetUserId,
            const std::string &newRole,
            std::int64_t teamId,
            const std::string &workstationIp);
        void resetUserCredentials(
            const Session &actor,
            std::int64_t targetUserId,
            const std::string &newPassword,
            const std::string &newPin,
            const std::string &workstationIp);
        void deactivateUser(
            const Session &actor,
            std::int64_t targetUserId,
            std::int64_t reassignTasksToUserId,
            const std::string &workstationIp);

        void writeAudit(
            std::int64_t actorId,
            const std::string &actorName,
            const std::string &actorRole,
            const std::string &action,
            const std::string &targetType,
            const std::string &targetId,
            const std::string &workstationIp,
            const std::string &details) const;

    private:
        Session authenticate(
            const std::string &username,
            const std::string &secret,
            bool usePin,
            const std::string &workstationIp);
        void revokeUserSessions(std::int64_t userId);
        bool canManageRole(const std::string &actorRole, const std::string &targetRole) const;

        Database &db_;
        mutable std::mutex sessionsMutex_;
        std::unordered_map<std::string, Session> sessions_;
    };

}