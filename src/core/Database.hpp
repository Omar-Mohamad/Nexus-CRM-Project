#pragma once

#include <cstdint>
#include <filesystem>
#include <functional>
#include <mutex>
#include <string>
#include <vector>

#include "sqlite3.h"

namespace nexus
{

    class Statement
    {
    public:
        Statement(sqlite3 *db, std::recursive_mutex &mutex, const std::string &sql);
        ~Statement();

        Statement(const Statement &) = delete;
        Statement &operator=(const Statement &) = delete;

        Statement(Statement &&other) noexcept;
        Statement &operator=(Statement &&other) noexcept;

        void bindInt(int index, int value);
        void bindInt64(int index, std::int64_t value);
        void bindText(int index, const std::string &value);
        void bindBlob(int index, const std::vector<std::uint8_t> &value);
        void bindNull(int index);

        bool step();
        void exec();

        int columnInt(int col) const;
        std::int64_t columnInt64(int col) const;
        std::string columnText(int col) const;
        std::vector<std::uint8_t> columnBlob(int col) const;
        bool columnIsNull(int col) const;

    private:
        std::unique_lock<std::recursive_mutex> lock_;
        sqlite3 *db_ = nullptr;
        sqlite3_stmt *stmt_ = nullptr;
    };

    class Database
    {
    public:
        Database() = default;
        ~Database();

        Database(const Database &) = delete;
        Database &operator=(const Database &) = delete;

        std::unique_lock<std::recursive_mutex> lock() const
        {
            return std::unique_lock<std::recursive_mutex>(dbMutex_);
        }

        void open(const std::filesystem::path &dbPath);
        void close();
        void initSchema();

        Statement prepare(const std::string &sql) const;
        void exec(const std::string &sql) const;
        void inTransaction(const std::function<void()> &fn);

        std::int64_t lastInsertRowId() const;
        int changes() const;
        sqlite3 *raw() const { return db_; }

    private:
        mutable std::recursive_mutex dbMutex_;
        sqlite3 *db_ = nullptr;
        int txDepth_ = 0;
    };

}