#pragma once
// CSQLiteManager.h
#pragma once
#include <afx.h>
#include <string>
#include "sqlite3.h"

class CSQLiteManager
{
public:
    CSQLiteManager();
    ~CSQLiteManager();

    // 데이터베이스 열기 및 닫기
    bool OpenDatabase(const CString& dbPath);
    void CloseDatabase();
    static CSQLiteManager& GetInstance();
    sqlite3* GetDB() const;                          // ✅ 정적 DB 핸들 반환
    // SQL 실행
    bool ExecuteSQL(const char* sql);

     // 데이터 삽입 예제 함수
    bool InsertPanelData(int panelNo, const CString& itemName, const CString& data, const CString& timestamp, const CString& resultText);


private:
    sqlite3* m_db;  // SQLite 데이터베이스 포인터
  //  static sqlite3* m_pDB;    // SQLite 연결 객체

public:
    sqlite3* GetHandle() const { return m_db; }
};