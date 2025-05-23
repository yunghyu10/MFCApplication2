// SQLite.cpp
#include "pch.h"  // 
#include "SQLite.h"
#include <sstream>
#include <iomanip>

CSQLite::CSQLite() : m_db(nullptr) {}

CSQLite::~CSQLite() {
    CloseDatabase();
}

bool CSQLite::OpenDatabase(const std::string& dbPath) {
    if (sqlite3_open(dbPath.c_str(), &m_db) != SQLITE_OK) {
        return false;
    }

    // 테이블 생성 (rawdata)
    const char* createTableSQL = R"(
        CREATE TABLE IF NOT EXISTS rawdata (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            device_name TEXT,
            mac_address TEXT,
            payload TEXT,
            timestamp TEXT
        );
    )";
    return ExecuteSQL(createTableSQL);
}

void CSQLite::CloseDatabase() {
    if (m_db) {
        sqlite3_close(m_db);
        m_db = nullptr;
    }
}

bool CSQLite::InsertRawData(const std::string& name,
    const std::string& mac,
    const std::string& payload,
    const SYSTEMTIME& time) {
    std::ostringstream ts;
    ts << std::setfill('0')
        << time.wYear << "-"
        << std::setw(2) << time.wMonth << "-"
        << std::setw(2) << time.wDay << " "
        << std::setw(2) << time.wHour << ":"
        << std::setw(2) << time.wMinute << ":"
        << std::setw(2) << time.wSecond;

    std::ostringstream sql;
    sql << "INSERT INTO rawdata (device_name, mac_address, payload, timestamp) VALUES ('"
        << name << "', '"
        << mac << "', '"
        << payload << "', '"
        << ts.str() << "');";

    return ExecuteSQL(sql.str().c_str());
}

bool CSQLite::ExecuteSQL(const std::string& sql) {
    char* errMsg = nullptr;
    int rc = sqlite3_exec(m_db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        if (errMsg) {
            sqlite3_free(errMsg);
        }
        return false;
    }
    return true;
}
