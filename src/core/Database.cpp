#include "core/Database.hpp"

#include <cstring>
#include <stdexcept>
#include <utility>

using namespace std;

namespace nexus
{

    namespace
    {

        bool columnExists(sqlite3 *db, const string &table, const string &column)
        {
            string sql = "PRAGMA table_info(" + table + ");";
            sqlite3_stmt *stmt = nullptr;
            if (sqlite3_prepare_v2(db, sql.c_str(), static_cast<int>(sql.size()), &stmt, nullptr) != SQLITE_OK)
            {
                throw runtime_error(string("SQLite prepare failed: ") + sqlite3_errmsg(db));
            }
            bool found = false;
            while (sqlite3_step(stmt) == SQLITE_ROW)
            {
                const unsigned char *name = sqlite3_column_text(stmt, 1);
                if (name && column == reinterpret_cast<const char *>(name))
                {
                    found = true;
                    break;
                }
            }
            sqlite3_finalize(stmt);
            return found;
        }

        void ensureColumn(sqlite3 *db, const string &table, const string &column, const string &definition)
        {
            if (!columnExists(db, table, column))
            {
                string sql = "ALTER TABLE " + table + " ADD COLUMN " + column + " " + definition + ";";
                char *errMsg = nullptr;
                if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg) != SQLITE_OK)
                {
                    string err = errMsg ? errMsg : sqlite3_errmsg(db);
                    sqlite3_free(errMsg);
                    throw runtime_error("SQLite migration failed: " + err);
                }
            }
        }

    }

    Statement::Statement(sqlite3 *db, recursive_mutex &mutex, const string &sql)
        : lock_(mutex), db_(db), stmt_(nullptr)
    {
        if (!db_)
        {
            throw runtime_error("Database is not open");
        }
        if (sqlite3_prepare_v2(db_, sql.c_str(), static_cast<int>(sql.size()), &stmt_, nullptr) != SQLITE_OK)
        {
            throw runtime_error(string("SQLite prepare failed: ") + sqlite3_errmsg(db_));
        }
    }

    Statement::~Statement()
    {
        if (stmt_)
        {
            sqlite3_finalize(stmt_);
            stmt_ = nullptr;
        }
    }

    Statement::Statement(Statement &&other) noexcept
        : lock_(std::move(other.lock_)), db_(other.db_), stmt_(other.stmt_)
    {
        other.db_ = nullptr;
        other.stmt_ = nullptr;
    }

    Statement &Statement::operator=(Statement &&other) noexcept
    {
        if (this != &other)
        {
            if (stmt_)
            {
                sqlite3_finalize(stmt_);
            }
            lock_ = std::move(other.lock_);
            db_ = other.db_;
            stmt_ = other.stmt_;
            other.db_ = nullptr;
            other.stmt_ = nullptr;
        }
        return *this;
    }

    void Statement::bindInt(int index, int value)
    {
        if (sqlite3_bind_int(stmt_, index, value) != SQLITE_OK)
        {
            throw runtime_error(sqlite3_errmsg(db_));
        }
    }

    void Statement::bindInt64(int index, int64_t value)
    {
        if (sqlite3_bind_int64(stmt_, index, value) != SQLITE_OK)
        {
            throw runtime_error(sqlite3_errmsg(db_));
        }
    }

    void Statement::bindText(int index, const string &value)
    {
        if (sqlite3_bind_text(stmt_, index, value.c_str(), static_cast<int>(value.size()), SQLITE_TRANSIENT) != SQLITE_OK)
        {
            throw runtime_error(sqlite3_errmsg(db_));
        }
    }

    void Statement::bindBlob(int index, const vector<uint8_t> &value)
    {
        static const uint8_t emptyByte = 0;
        const void *ptr = value.empty() ? &emptyByte : value.data();
        if (sqlite3_bind_blob(stmt_, index, ptr, static_cast<int>(value.size()), SQLITE_TRANSIENT) != SQLITE_OK)
        {
            throw runtime_error(sqlite3_errmsg(db_));
        }
    }

    void Statement::bindNull(int index)
    {
        if (sqlite3_bind_null(stmt_, index) != SQLITE_OK)
        {
            throw runtime_error(sqlite3_errmsg(db_));
        }
    }

    bool Statement::step()
    {
        int rc = sqlite3_step(stmt_);
        if (rc == SQLITE_ROW)
            return true;
        if (rc == SQLITE_DONE)
            return false;
        throw runtime_error(string("SQLite step failed: ") + sqlite3_errmsg(db_));
    }

    void Statement::exec()
    {
        step();
    }

    int Statement::columnInt(int col) const
    {
        return sqlite3_column_int(stmt_, col);
    }

    int64_t Statement::columnInt64(int col) const
    {
        return sqlite3_column_int64(stmt_, col);
    }

    string Statement::columnText(int col) const
    {
        const unsigned char *raw = sqlite3_column_text(stmt_, col);
        if (!raw)
            return "";
        int len = sqlite3_column_bytes(stmt_, col);
        return string(reinterpret_cast<const char *>(raw), static_cast<size_t>(len));
    }

    vector<uint8_t> Statement::columnBlob(int col) const
    {
        const void *raw = sqlite3_column_blob(stmt_, col);
        int len = sqlite3_column_bytes(stmt_, col);
        if (!raw || len <= 0)
            return {};
        vector<uint8_t> out(static_cast<size_t>(len));
        memcpy(out.data(), raw, static_cast<size_t>(len));
        return out;
    }

    bool Statement::columnIsNull(int col) const
    {
        return sqlite3_column_type(stmt_, col) == SQLITE_NULL;
    }

    Database::~Database()
    {
        close();
    }

    void Database::open(const filesystem::path &dbPath)
    {
        lock_guard<recursive_mutex> guard(dbMutex_);
        close();
        string pathUtf8 = dbPath.u8string();
        if (sqlite3_open_v2(pathUtf8.c_str(), &db_, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX, nullptr) != SQLITE_OK)
        {
            string err = db_ ? sqlite3_errmsg(db_) : "sqlite3_open_v2 failed";
            close();
            throw runtime_error(err);
        }

        exec("PRAGMA journal_mode = WAL;");
        exec("PRAGMA synchronous = NORMAL;");
        exec("PRAGMA foreign_keys = ON;");
        exec("PRAGMA busy_timeout = 5000;");
    }

    void Database::close()
    {
        lock_guard<recursive_mutex> guard(dbMutex_);
        if (db_)
        {
            sqlite3_wal_checkpoint_v2(db_, nullptr, SQLITE_CHECKPOINT_TRUNCATE, nullptr, nullptr);
            sqlite3_close(db_);
            db_ = nullptr;
        }
    }

    Statement Database::prepare(const string &sql) const
    {
        return Statement(db_, dbMutex_, sql);
    }

    void Database::exec(const string &sql) const
    {
        lock_guard<recursive_mutex> guard(dbMutex_);
        if (!db_)
        {
            throw runtime_error("Database is not open");
        }
        char *errMsg = nullptr;
        if (sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &errMsg) != SQLITE_OK)
        {
            string err = errMsg ? errMsg : sqlite3_errmsg(db_);
            sqlite3_free(errMsg);
            throw runtime_error("SQLite exec failed: " + err);
        }
    }

    void Database::inTransaction(const function<void()> &fn)
    {
        lock_guard<recursive_mutex> guard(dbMutex_);
        const int depth = txDepth_;
        const string spName = "nexus_sp_" + to_string(depth);
        if (depth == 0)
        {
            exec("BEGIN IMMEDIATE;");
        }
        else
        {
            exec("SAVEPOINT " + spName + ";");
        }
        ++txDepth_;
        try
        {
            fn();
            if (depth == 0)
            {
                exec("COMMIT;");
            }
            else
            {
                exec("RELEASE SAVEPOINT " + spName + ";");
            }
            --txDepth_;
        }
        catch (...)
        {
            try
            {
                if (depth == 0)
                {
                    exec("ROLLBACK;");
                }
                else
                {
                    exec("ROLLBACK TO SAVEPOINT " + spName + ";");
                    exec("RELEASE SAVEPOINT " + spName + ";");
                }
            }
            catch (...)
            {
            }
            --txDepth_;
            throw;
        }
    }

    int64_t Database::lastInsertRowId() const
    {
        lock_guard<recursive_mutex> guard(dbMutex_);
        if (!db_)
        {
            throw runtime_error("Database is not open");
        }
        return sqlite3_last_insert_rowid(db_);
    }

    int Database::changes() const
    {
        lock_guard<recursive_mutex> guard(dbMutex_);
        if (!db_)
        {
            throw runtime_error("Database is not open");
        }
        return sqlite3_changes(db_);
    }

    void Database::initSchema()
    {
        lock_guard<recursive_mutex> guard(dbMutex_);
        exec(R"SQL(
        CREATE TABLE IF NOT EXISTS teams (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL UNIQUE
        );

        CREATE TABLE IF NOT EXISTS users (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            full_name TEXT NOT NULL,
            username TEXT NOT NULL UNIQUE,
            password_hash TEXT NOT NULL,
            pin_hash TEXT,
            salt TEXT NOT NULL,
            role TEXT NOT NULL CHECK(role IN ('FRONTLINE','TEAM_LEAD','OPS_MANAGER','IT_ADMIN','OWNER')),
            team_id INTEGER REFERENCES teams(id),
            is_active INTEGER NOT NULL DEFAULT 1,
            failed_attempts INTEGER NOT NULL DEFAULT 0,
            locked_until INTEGER NOT NULL DEFAULT 0,
            created_at INTEGER NOT NULL
        );

        CREATE TABLE IF NOT EXISTS workspace_config (
            id INTEGER PRIMARY KEY CHECK (id = 1),
            company_name TEXT NOT NULL,
            logo_filename TEXT,
            brand_accent_key TEXT NOT NULL DEFAULT 'cobalt'
                CHECK(brand_accent_key IN ('cobalt','emerald','indigo','charcoal','amber','crimson','teal','violet')),
            currency_code TEXT NOT NULL DEFAULT 'EGP' CHECK(currency_code IN ('EGP','SAR','AED','USD','EUR')),
            preset_type TEXT NOT NULL CHECK(preset_type IN ('orders','subscriptions','projects','services','quotes')),
            statuses_json TEXT NOT NULL,
            custom_slots_json TEXT NOT NULL,
            idle_timeout_sec INTEGER NOT NULL DEFAULT 900,
            mask_financials_for_it INTEGER NOT NULL DEFAULT 1,
            wrapped_master_key BLOB NOT NULL,
            recovery_wrapped_key BLOB NOT NULL,
            wrapped_pairing_key BLOB NOT NULL,
            pairing_key_hash TEXT NOT NULL
        );

        CREATE TABLE IF NOT EXISTS customers (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            customer_code TEXT NOT NULL UNIQUE,
            full_name TEXT NOT NULL,
            company_label TEXT,
            tier_label TEXT NOT NULL DEFAULT 'Standard',
            contact_email_enc BLOB,
            contact_phone_enc BLOB,
            email_lookup_hash TEXT,
            phone_lookup_hash TEXT,
            custom_slots_enc BLOB,
            last_handled_by TEXT NOT NULL,
            last_handled_at INTEGER NOT NULL,
            version INTEGER NOT NULL DEFAULT 1,
            is_deleted INTEGER NOT NULL DEFAULT 0,
            deleted_at INTEGER,
            deleted_by_name TEXT
        );
    )SQL");

        exec(R"SQL(
        CREATE TABLE IF NOT EXISTS tasks (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            customer_id INTEGER NOT NULL REFERENCES customers(id),
            title TEXT NOT NULL,
            handoff_note_enc BLOB,
            routed_to_user_id INTEGER REFERENCES users(id),
            routed_to_team_id INTEGER REFERENCES teams(id),
            due_at INTEGER,
            is_escalated INTEGER NOT NULL DEFAULT 0,
            status TEXT NOT NULL DEFAULT 'OPEN' CHECK(status IN ('OPEN','DONE')),
            created_by_id INTEGER NOT NULL REFERENCES users(id),
            created_by_name TEXT NOT NULL,
            created_by_role TEXT NOT NULL,
            created_at INTEGER NOT NULL,
            completed_by_name TEXT,
            completed_at INTEGER,
            version INTEGER NOT NULL DEFAULT 1
        );

        CREATE TABLE IF NOT EXISTS business_records (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            customer_id INTEGER NOT NULL REFERENCES customers(id),
            preset_type TEXT NOT NULL CHECK(preset_type IN ('orders','subscriptions','projects','services','quotes')),
            reference_code TEXT NOT NULL,
            display_date TEXT NOT NULL,
            status TEXT NOT NULL,
            total_amount_enc BLOB NOT NULL,
            items_json_enc BLOB NOT NULL,
            created_by_name TEXT NOT NULL,
            created_at INTEGER NOT NULL,
            is_voided INTEGER NOT NULL DEFAULT 0,
            voided_at INTEGER,
            voided_by_name TEXT,
            void_reason TEXT
        );

        CREATE TABLE IF NOT EXISTS recent_views (
            user_id INTEGER NOT NULL REFERENCES users(id),
            customer_id INTEGER NOT NULL REFERENCES customers(id),
            viewed_at INTEGER NOT NULL,
            PRIMARY KEY (user_id, customer_id)
        );

        CREATE TABLE IF NOT EXISTS interactions (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            customer_id INTEGER NOT NULL REFERENCES customers(id),
            author_id INTEGER NOT NULL REFERENCES users(id),
            author_name TEXT NOT NULL,
            author_role TEXT NOT NULL,
            type TEXT NOT NULL CHECK(type IN ('NOTE','CALL','HANDOFF','STATUS_CHANGE','SYSTEM')),
            body_enc BLOB NOT NULL,
            created_at INTEGER NOT NULL
        );

        CREATE TABLE IF NOT EXISTS notifications (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            user_id INTEGER NOT NULL REFERENCES users(id),
            customer_id INTEGER NOT NULL REFERENCES customers(id),
            message TEXT NOT NULL,
            is_read INTEGER NOT NULL DEFAULT 0,
            created_at INTEGER NOT NULL
        );

        CREATE TABLE IF NOT EXISTS audit_logs (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            timestamp INTEGER NOT NULL,
            actor_id INTEGER,
            actor_name TEXT NOT NULL,
            actor_role TEXT NOT NULL,
            action TEXT NOT NULL,
            target_type TEXT,
            target_id TEXT,
            workstation_ip TEXT,
            details TEXT
        );
    )SQL");

        ensureColumn(db_, "customers", "email_lookup_hash", "TEXT");
        ensureColumn(db_, "customers", "phone_lookup_hash", "TEXT");
        ensureColumn(db_, "customers", "custom_slots_enc", "BLOB");
        ensureColumn(db_, "customers", "version", "INTEGER NOT NULL DEFAULT 1");
        ensureColumn(db_, "customers", "is_deleted", "INTEGER NOT NULL DEFAULT 0");
        ensureColumn(db_, "customers", "deleted_at", "INTEGER");
        ensureColumn(db_, "customers", "deleted_by_name", "TEXT");
        ensureColumn(db_, "workspace_config", "brand_accent_key", "TEXT NOT NULL DEFAULT 'cobalt'");
        ensureColumn(db_, "workspace_config", "idle_timeout_sec", "INTEGER NOT NULL DEFAULT 900");
        ensureColumn(db_, "workspace_config", "mask_financials_for_it", "INTEGER NOT NULL DEFAULT 1");
        ensureColumn(db_, "tasks", "is_escalated", "INTEGER NOT NULL DEFAULT 0");
        ensureColumn(db_, "tasks", "version", "INTEGER NOT NULL DEFAULT 1");
        ensureColumn(db_, "business_records", "is_voided", "INTEGER NOT NULL DEFAULT 0");
        ensureColumn(db_, "business_records", "voided_at", "INTEGER");
        ensureColumn(db_, "business_records", "voided_by_name", "TEXT");
        ensureColumn(db_, "business_records", "void_reason", "TEXT");

        exec(R"SQL(
        CREATE INDEX IF NOT EXISTS idx_customers_email_hash ON customers(email_lookup_hash);
        CREATE INDEX IF NOT EXISTS idx_customers_phone_hash ON customers(phone_lookup_hash);
        CREATE INDEX IF NOT EXISTS idx_tasks_customer_status ON tasks(customer_id, status);
        CREATE INDEX IF NOT EXISTS idx_tasks_routed_user ON tasks(routed_to_user_id, status);
        CREATE INDEX IF NOT EXISTS idx_records_customer ON business_records(customer_id);
        CREATE INDEX IF NOT EXISTS idx_audit_timestamp ON audit_logs(timestamp DESC);
    )SQL");
    }

}