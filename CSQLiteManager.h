#pragma once
// CSQLiteManager.h
#pragma once
#include "sqlite3.h"
#include <string>
#include <Windows.h>

class CSQLiteManager {
public:
    CSQLiteManager();
    ~CSQLiteManager();

    bool OpenDatabase(const std::string& dbPath);
    void CloseDatabase();
    bool InsertRawData(const std::string& deviceName,
        const std::string& mac,
        const std::string& payload,
        const SYSTEMTIME& timestamp);

private:
    sqlite3* m_db;
    bool ExecuteQuery(const std::string& sql);
};
