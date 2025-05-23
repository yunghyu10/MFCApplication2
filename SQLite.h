#pragma once
// SQLite.h
#pragma once

#include "sqlite3.h"
#include <string>
#include <Windows.h>

class CSQLite {
public:
    CSQLite();
    ~CSQLite();

    // DB 열기 및 닫기
    bool OpenDatabase(const std::string& dbPath);
    void CloseDatabase();

    // 로(raw) 데이터 저장
    bool InsertRawData(const std::string& name,
        const std::string& mac,
        const std::string& payload,
        const SYSTEMTIME& time);

private:
    sqlite3* m_db; // SQLite 핸들

    // 내부 쿼리 실행 함수
    bool ExecuteSQL(const std::string& sql);
};
