#include "core/AuthManager.hpp"
#include "core/Config.hpp"
#include "core/CryptoEngine.hpp"

#include <chrono>
#include <stdexcept>

using namespace std;

namespace nexus
{

    AuthManager::AuthManager(Database &db) : db_(db) {}

    int64_t AuthManager::nowUnix()
    {
        return chrono::duration_cast<chrono::seconds>(
                   chrono::system_clock::now().time_since_epoch())
            .count();
    }

    bool AuthManager::isValidRole(const string &role)
    {
        return role == "FRONTLINE" || role == "TEAM_LEAD" || role == "OPS_MANAGER" || role == "IT_ADMIN" || role == "OWNER";
    }

    bool AuthManager::canManageRole(const string &actorRole, const string &targetRole) const
    {
        if (actorRole == "OWNER")
            return true;
        if (actorRole == "IT_ADMIN")
        {
            return targetRole != "OWNER" && targetRole != "IT_ADMIN";
        }
        return false;
    }

    void AuthManager::revokeUserSessions(int64_t userId)
    {
        lock_guard<mutex> lock(sessionsMutex_);

        for (auto it = sessions_.begin(); it != sessions_.end();)
        {
            if (it->second.userId == userId)
            {
                it = sessions_.erase(it);
            }
            else
            {
                ++it;
            }
        }
    }

    void AuthManager::revokeAllSessions()
    {
        lock_guard<mutex> lock(sessionsMutex_);
        sessions_.clear();
    }

    Session AuthManager::loginPassword(const string &username, const string &password, const string &workstationIp)
    {
        return authenticate(username, password, false, workstationIp);
    }

    Session AuthManager::loginPin(const string &username, const string &pin, const string &workstationIp)
    {
        return authenticate(username, pin, true, workstationIp);
    }

    Session AuthManager::authenticate(
        const string &username,
        const string &secret,
        bool usePin,
        const string &workstationIp)
    {
        int64_t now = nowUnix();
        Statement stmt = db_.prepare(
            "SELECT id, full_name, username, password_hash, pin_hash, salt, role, team_id, "
            "is_active, failed_attempts, locked_until "
            "FROM users WHERE username = ?;");
        stmt.bindText(1, username);

        if (!stmt.step())
        {
            writeAudit(0, "Unknown", "NONE", "LOGIN_FAILED", "USER", username, workstationIp, "Unknown username");
            throw runtime_error("Invalid credentials");
        }

        int64_t id = stmt.columnInt64(0);
        string fullName = stmt.columnText(1);
        string uname = stmt.columnText(2);
        string passwordHash = stmt.columnText(3);
        string pinHash = stmt.columnIsNull(4) ? "" : stmt.columnText(4);
        string salt = stmt.columnText(5);
        string role = stmt.columnText(6);
        int64_t teamId = stmt.columnIsNull(7) ? 0 : stmt.columnInt64(7);
        bool isActive = stmt.columnInt(8) != 0;
        int failedAttempts = stmt.columnInt(9);
        int64_t lockedUntil = stmt.columnInt64(10);

        if (!isActive)
        {
            writeAudit(id, fullName, role, "LOGIN_FAILED", "USER", uname, workstationIp, "Disabled account");
            throw runtime_error("Account is disabled");
        }

        if (lockedUntil > now)
        {
            int64_t waitSec = lockedUntil - now;
            throw runtime_error("Too many failed attempts. Try again in " + to_string(waitSec) + "s");
        }

        const string &expectedHash = usePin ? pinHash : passwordHash;
        if (expectedHash.empty() || !CryptoEngine::verifySecret(secret, salt, expectedHash))
        {
            int nextAttempts = failedAttempts + 1;
            int64_t nextLockedUntil = 0;

            if (nextAttempts >= MAX_LOGIN_ATTEMPTS)
            {
                nextAttempts = 0;
                nextLockedUntil = now + LOCKOUT_SECONDS;
            }

            Statement upd = db_.prepare("UPDATE users SET failed_attempts = ?, locked_until = ? WHERE id = ?;");
            upd.bindInt(1, nextAttempts);
            upd.bindInt64(2, nextLockedUntil);
            upd.bindInt64(3, id);
            upd.exec();

            if (nextLockedUntil > 0)
            {
                writeAudit(id, fullName, role, "LOGIN_LOCKOUT", "USER", uname, workstationIp, "5 failed attempts, locked 60s");
                throw runtime_error("Too many failed attempts. Try again in " + to_string(LOCKOUT_SECONDS) + "s");
            }

            writeAudit(id, fullName, role, "LOGIN_FAILED", "USER", uname, workstationIp, usePin ? "Invalid PIN" : "Invalid password");
            throw runtime_error("Invalid credentials");
        }

        Statement reset = db_.prepare("UPDATE users SET failed_attempts = 0, locked_until = 0 WHERE id = ?;");
        reset.bindInt64(1, id);
        reset.exec();

        Session session;
        session.token = CryptoEngine::toHex(CryptoEngine::randomBytes(32));
        session.userId = id;
        session.fullName = fullName;
        session.username = uname;
        session.role = role;
        session.teamId = teamId;
        session.createdAt = now;

        {
            lock_guard<mutex> lock(sessionsMutex_);
            sessions_[session.token] = session;
        }

        writeAudit(id, fullName, role, "LOGIN_SUCCESS", "USER", uname, workstationIp, usePin ? "PIN login" : "Password login");
        return session;
    }

    void AuthManager::logout(const string &token)
    {
        lock_guard<mutex> lock(sessionsMutex_);
        sessions_.erase(token);
    }

    void AuthManager::lockSession(const string &token, const string &workstationIp)
    {
        Session existing;
        bool found = false;
        {
            lock_guard<mutex> lock(sessionsMutex_);
            auto it = sessions_.find(token);
            if (it != sessions_.end())
            {
                existing = it->second;
                sessions_.erase(it);
                found = true;
            }
        }
        if (found)
        {
            writeAudit(existing.userId, existing.fullName, existing.role, "SESSION_LOCKED", "USER", existing.username, workstationIp, "Screen locked");
        }
    }

    Session AuthManager::requireSession(const string &token)
    {
        if (token.empty())
        {
            throw runtime_error("Authentication required");
        }
        lock_guard<mutex> lock(sessionsMutex_);
        auto it = sessions_.find(token);
        if (it == sessions_.end())
        {
            throw runtime_error("Session expired or invalid");
        }
        return it->second;
    }

    void AuthManager::requireRole(
        const Session &session,
        const vector<string> &allowedRoles,
        const string &targetType,
        const string &targetId,
        const string &workstationIp)
    {
        for (const auto &role : allowedRoles)
        {
            if (session.role == role)
                return;
        }

        writeAudit(
            session.userId,
            session.fullName,
            session.role,
            "CLEARANCE_DENIED",
            targetType,
            targetId,
            workstationIp,
            "Role " + session.role + " denied");
        throw runtime_error("Clearance required");
    }

    vector<UserSummary> AuthManager::listUsers() const
    {
        Statement stmt = db_.prepare(
            "SELECT u.id, u.full_name, u.username, u.role, u.team_id, COALESCE(t.name, ''), "
            "u.is_active, u.failed_attempts, u.locked_until, u.created_at "
            "FROM users u "
            "LEFT JOIN teams t ON t.id = u.team_id "
            "ORDER BY u.full_name ASC;");

        vector<UserSummary> out;
        while (stmt.step())
        {
            UserSummary u;
            u.id = stmt.columnInt64(0);
            u.fullName = stmt.columnText(1);
            u.username = stmt.columnText(2);
            u.role = stmt.columnText(3);
            u.teamId = stmt.columnIsNull(4) ? 0 : stmt.columnInt64(4);
            u.teamName = stmt.columnText(5);
            u.isActive = stmt.columnInt(6) != 0;
            u.failedAttempts = stmt.columnInt(7);
            u.lockedUntil = stmt.columnInt64(8);
            u.createdAt = stmt.columnInt64(9);
            out.push_back(u);
        }
        return out;
    }

    int64_t AuthManager::createUser(
        const Session &actor,
        const string &fullName,
        const string &username,
        const string &password,
        const string &pin,
        const string &role,
        int64_t teamId,
        const string &workstationIp)
    {
        requireRole(actor, {"IT_ADMIN", "OWNER"}, "USER", username, workstationIp);

        if (fullName.empty() || username.empty() || password.empty())
        {
            throw runtime_error("Full name, username, and password are required");
        }
        if (!isValidRole(role))
        {
            throw runtime_error("Invalid clearance role");
        }
        if (!canManageRole(actor.role, role))
        {
            writeAudit(actor.userId, actor.fullName, actor.role, "CLEARANCE_DENIED", "USER", username, workstationIp, "Cannot assign role " + role);
            throw runtime_error("Clearance required");
        }

        string salt = CryptoEngine::toHex(CryptoEngine::randomBytes(16));
        string pwHash = CryptoEngine::hashSecret(password, salt);
        string pinHash = pin.empty() ? "" : CryptoEngine::hashSecret(pin, salt);

        Statement stmt = db_.prepare(
            "INSERT INTO users (full_name, username, password_hash, pin_hash, salt, role, team_id, created_at) "
            "VALUES (?, ?, ?, ?, ?, ?, ?, ?);");
        stmt.bindText(1, fullName);
        stmt.bindText(2, username);
        stmt.bindText(3, pwHash);
        if (pinHash.empty())
        {
            stmt.bindNull(4);
        }
        else
        {
            stmt.bindText(4, pinHash);
        }
        stmt.bindText(5, salt);
        stmt.bindText(6, role);
        if (teamId > 0)
        {
            stmt.bindInt64(7, teamId);
        }
        else
        {
            stmt.bindNull(7);
        }
        stmt.bindInt64(8, nowUnix());
        stmt.exec();

        int64_t newId = db_.lastInsertRowId();
        writeAudit(actor.userId, actor.fullName, actor.role, "USER_UPDATED", "USER", username, workstationIp, "Created with role " + role);
        return newId;
    }

    void AuthManager::updateUserRole(
        const Session &actor,
        int64_t targetUserId,
        const string &newRole,
        int64_t teamId,
        const string &workstationIp)
    {
        requireRole(actor, {"IT_ADMIN", "OWNER"}, "USER", to_string(targetUserId), workstationIp);

        if (!isValidRole(newRole))
        {
            throw runtime_error("Invalid clearance role");
        }

        Statement cur = db_.prepare("SELECT username, role, is_active FROM users WHERE id = ?;");
        cur.bindInt64(1, targetUserId);
        if (!cur.step())
        {
            throw runtime_error("User not found");
        }

        string targetUsername = cur.columnText(0);
        string currentRole = cur.columnText(1);
        bool isActive = cur.columnInt(2) != 0;

        if (!canManageRole(actor.role, currentRole) || !canManageRole(actor.role, newRole))
        {
            writeAudit(actor.userId, actor.fullName, actor.role, "CLEARANCE_DENIED", "USER", targetUsername, workstationIp, "Role change denied");
            throw runtime_error("Clearance required");
        }

        if (currentRole == "OWNER" && newRole != "OWNER" && isActive)
        {
            Statement owners = db_.prepare("SELECT COUNT(*) FROM users WHERE role = 'OWNER' AND is_active = 1;");
            owners.step();
            if (owners.columnInt(0) <= 1)
            {
                throw runtime_error("Cannot demote the last active Business Owner");
            }
        }

        Statement upd = db_.prepare("UPDATE users SET role = ?, team_id = ? WHERE id = ?;");
        upd.bindText(1, newRole);
        if (teamId > 0)
        {
            upd.bindInt64(2, teamId);
        }
        else
        {
            upd.bindNull(2);
        }
        upd.bindInt64(3, targetUserId);
        upd.exec();

        {
            lock_guard<mutex> lock(sessionsMutex_);
            for (auto &entry : sessions_)
            {
                if (entry.second.userId == targetUserId)
                {
                    entry.second.role = newRole;
                    entry.second.teamId = teamId > 0 ? teamId : 0;
                }
            }
        }

        writeAudit(actor.userId, actor.fullName, actor.role, "USER_UPDATED", "USER", targetUsername, workstationIp, currentRole + " -> " + newRole);
    }

    void AuthManager::resetUserCredentials(
        const Session &actor,
        int64_t targetUserId,
        const string &newPassword,
        const string &newPin,
        const string &workstationIp)
    {
        requireRole(actor, {"IT_ADMIN", "OWNER"}, "USER", to_string(targetUserId), workstationIp);

        if (newPassword.empty() && newPin.empty())
        {
            throw runtime_error("Provide a new password, a new PIN, or both");
        }

        Statement cur = db_.prepare("SELECT username, role, password_hash, pin_hash, salt FROM users WHERE id = ?;");
        cur.bindInt64(1, targetUserId);
        if (!cur.step())
        {
            throw runtime_error("User not found");
        }

        string targetUsername = cur.columnText(0);
        string targetRole = cur.columnText(1);
        string pwHash = cur.columnText(2);
        string pinHash = cur.columnIsNull(3) ? "" : cur.columnText(3);
        string salt = cur.columnText(4);

        if (!canManageRole(actor.role, targetRole))
        {
            writeAudit(actor.userId, actor.fullName, actor.role, "CLEARANCE_DENIED", "USER", targetUsername, workstationIp, "Credential reset denied");
            throw runtime_error("Clearance required");
        }

        // Keep existing salt when only one secret changes so the other stays valid.
        if (!newPassword.empty() && !newPin.empty())
        {
            salt = CryptoEngine::toHex(CryptoEngine::randomBytes(16));
        }
        if (!newPassword.empty())
        {
            pwHash = CryptoEngine::hashSecret(newPassword, salt);
        }
        if (!newPin.empty())
        {
            pinHash = CryptoEngine::hashSecret(newPin, salt);
        }

        Statement upd = db_.prepare(
            "UPDATE users SET password_hash = ?, pin_hash = ?, salt = ?, failed_attempts = 0, locked_until = 0 "
            "WHERE id = ?;");
        upd.bindText(1, pwHash);
        if (pinHash.empty())
        {
            upd.bindNull(2);
        }
        else
        {
            upd.bindText(2, pinHash);
        }
        upd.bindText(3, salt);
        upd.bindInt64(4, targetUserId);
        upd.exec();

        revokeUserSessions(targetUserId);
        writeAudit(actor.userId, actor.fullName, actor.role, "USER_UPDATED", "USER", targetUsername, workstationIp, "Credentials reset");
    }

    void AuthManager::deactivateUser(
        const Session &actor,
        int64_t targetUserId,
        int64_t reassignTasksToUserId,
        const string &workstationIp)
    {
        requireRole(actor, {"IT_ADMIN", "OWNER"}, "USER", to_string(targetUserId), workstationIp);

        if (actor.userId == targetUserId)
        {
            throw runtime_error("Cannot deactivate your own account");
        }

        Statement cur = db_.prepare("SELECT username, role, is_active FROM users WHERE id = ?;");
        cur.bindInt64(1, targetUserId);
        if (!cur.step())
        {
            throw runtime_error("User not found");
        }

        string targetUsername = cur.columnText(0);
        string targetRole = cur.columnText(1);
        bool isActive = cur.columnInt(2) != 0;

        if (!canManageRole(actor.role, targetRole))
        {
            writeAudit(actor.userId, actor.fullName, actor.role, "CLEARANCE_DENIED", "USER", targetUsername, workstationIp, "Deactivation denied");
            throw runtime_error("Clearance required");
        }

        if (targetRole == "OWNER" && isActive)
        {
            Statement owners = db_.prepare("SELECT COUNT(*) FROM users WHERE role = 'OWNER' AND is_active = 1;");
            owners.step();
            if (owners.columnInt(0) <= 1)
            {
                throw runtime_error("Cannot deactivate the last active Business Owner");
            }
        }

        int reassignedCount = 0;
        db_.inTransaction([&]()
                          {
        // Team-routed tasks (routed_to_user_id IS NULL) stay with the team.
        Statement cnt = db_.prepare(
            "SELECT COUNT(*) FROM tasks WHERE routed_to_user_id = ? AND status = 'OPEN';"
        );
        cnt.bindInt64(1, targetUserId);
        cnt.step();
        int openCount = cnt.columnInt(0);

        if (openCount > 0) {
            if (reassignTasksToUserId <= 0 || reassignTasksToUserId == targetUserId) {
                throw runtime_error("Select an active teammate to receive open tasks");
            }

            Statement target = db_.prepare("SELECT id FROM users WHERE id = ? AND is_active = 1;");
            target.bindInt64(1, reassignTasksToUserId);
            if (!target.step()) {
                throw runtime_error("Reassignment recipient must be active");
            }

            Statement notify = db_.prepare(
                "INSERT INTO notifications (user_id, customer_id, message, created_at) "
                "SELECT ?, customer_id, ?, ? FROM tasks "
                "WHERE routed_to_user_id = ? AND status = 'OPEN';"
            );
            notify.bindInt64(1, reassignTasksToUserId);
            notify.bindText(2, "Reassigned from " + targetUsername);
            notify.bindInt64(3, nowUnix());
            notify.bindInt64(4, targetUserId);
            notify.exec();

            Statement move = db_.prepare(
                "UPDATE tasks SET routed_to_user_id = ?, version = version + 1 "
                "WHERE routed_to_user_id = ? AND status = 'OPEN';"
            );
            move.bindInt64(1, reassignTasksToUserId);
            move.bindInt64(2, targetUserId);
            move.exec();
            reassignedCount = db_.changes();
        }

        Statement off = db_.prepare("UPDATE users SET is_active = 0 WHERE id = ?;");
        off.bindInt64(1, targetUserId);
        off.exec(); });

        revokeUserSessions(targetUserId);
        writeAudit(
            actor.userId,
            actor.fullName,
            actor.role,
            "USER_UPDATED",
            "USER",
            targetUsername,
            workstationIp,
            "Deactivated; reassigned " + to_string(reassignedCount) + " tasks");
    }

    void AuthManager::writeAudit(
        int64_t actorId,
        const string &actorName,
        const string &actorRole,
        const string &action,
        const string &targetType,
        const string &targetId,
        const string &workstationIp,
        const string &details) const
    {
        Statement stmt = db_.prepare(
            "INSERT INTO audit_logs "
            "(timestamp, actor_id, actor_name, actor_role, action, target_type, target_id, workstation_ip, details) "
            "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?);");
        stmt.bindInt64(1, nowUnix());
        if (actorId > 0)
        {
            stmt.bindInt64(2, actorId);
        }
        else
        {
            stmt.bindNull(2);
        }
        stmt.bindText(3, actorName);
        stmt.bindText(4, actorRole);
        stmt.bindText(5, action);
        stmt.bindText(6, targetType);
        stmt.bindText(7, targetId);
        stmt.bindText(8, workstationIp);
        stmt.bindText(9, details);
        stmt.exec();
    }

}