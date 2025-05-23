// CSQLiteManager.cpp
#include "pch.h"  //
#include "CSQLiteManager.h"
#include <sstream>
#include <iomanip>

CSQLiteManager::CSQLiteManager() : m_db(nullptr) {}

CSQLiteManager::~CSQLiteManager() {
    CloseDatabase();
}

bool CSQLiteManager::OpenDatabase(const std::string& dbPath) {
    if (sqlite3_open(dbPath.c_str(), &m_db) != SQLITE_OK)
        return false;

    std::string createTableSQL = R"(
        CREATE TABLE IF NOT EXISTS rawdata (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            device_name TEXT,
            mac_address TEXT,
            payload TEXT,
            timestamp TEXT
        );
    )";
    return ExecuteQuery(createTableSQL);
}

void CSQLiteManager::CloseDatabase() {
    if (m_db) {
        sqlite3_close(m_db);
        m_db = nullptr;
    }
}

bool CSQLiteManager::InsertRawData(const std::string& deviceName,
    const std::string& mac,
    const std::string& payload,
    const SYSTEMTIME& timestamp) {
    std::ostringstream ss;
    ss << std::setfill('0')
        << timestamp.wYear << "-"
        << std::setw(2) << timestamp.wMonth << "-"
        << std::setw(2) << timestamp.wDay << " "
        << std::setw(2) << timestamp.wHour << ":"
        << std::setw(2) << timestamp.wMinute << ":"
        << std::setw(2) << timestamp.wSecond;

    std::ostringstream sql;
    sql << "INSERT INTO rawdata (device_name, mac_address, payload, timestamp) VALUES ('"
        << deviceName << "', '"
        << mac << "', '"
        << payload << "', '"
        << ss.str() << "');";

    return ExecuteQuery(sql.str());
}

bool CSQLiteManager::ExecuteQuery(const std::string& sql) {
    char* errMsg = nullptr;
    int rc = sqlite3_exec(m_db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}
