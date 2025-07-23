// CSQLiteManager.cpp
#include "pch.h"  //
#include "CSQLiteManager.h"
#include <sstream>
#include <iomanip>
#include <afx.h>
#include <atlconv.h>
#include <iostream>
#include"CommonUtil.h"

//sqlite3* CSQLiteManager::m_db = nullptr;  // static 멤버 초기화

CSQLiteManager::CSQLiteManager() : m_db(nullptr)
{
}

CSQLiteManager::~CSQLiteManager()
{
    CloseDatabase();
}

bool CSQLiteManager::OpenDatabase(const CString& dbPath)
{
    if (m_db)  // 이미 열려 있으면 닫고 다시 열어도 됨
        sqlite3_close(m_db);
    CT2A pathAnsi(dbPath);  // CString → const char*
    int rc = sqlite3_open(pathAnsi, &m_db);
    if (rc != SQLITE_OK)
    {
        std::cerr << "Cannot open database: " << sqlite3_errmsg(m_db) << std::endl;
        m_db = nullptr;
        return false;
    }
    TRACE(_T("DB 열기 성공: %s\n"), dbPath);
  //  m_pDB = m_db;  // ✅ static 멤버에 저장
    return true;
}

void CSQLiteManager::CloseDatabase()
{
    if (m_db)
    {
        sqlite3_close(m_db);
        m_db = nullptr;
    }
}

bool CSQLiteManager::ExecuteSQL(const char* sql)
{
    int rc = sqlite3_open("PanelData.db", &m_db);
    if (rc != SQLITE_OK) {
        AfxMessageBox(_T("DB 열기 실패: ") + CString(CA2W(sqlite3_errmsg(m_db))));
        return false;
    }
    char* errMsg = nullptr;
    rc = sqlite3_exec(m_db, sql, nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK)
    {
        CString errStrW;
        if (errMsg != nullptr)
            errStrW = CString(CA2W(errMsg, CP_UTF8));
        else
            errStrW = _T("(null)");

        CString dbMsgW(CA2W(sqlite3_errmsg(m_db), CP_UTF8));

        CString msg;
        msg.Format(_T("SQL 실행 실패\n쿼리: %S\nerrMsg: %s\nsqlite3_errmsg: %s"),
            sql, errStrW, dbMsgW);
        AfxMessageBox(msg);

        sqlite3_free(errMsg);
    }
    return true;
}

bool CSQLiteManager::InsertPanelData(int panelNo, const CString& itemName, const CString& data, const CString& timestamp, const CString& resultText)
{
    std::vector<double> parsedValues = ParseSensorData(data);  // 9개 항목 (voltage, temp, humidity 등)

    if (parsedValues.size() < 9)
        return false;

    double voltageL1 = parsedValues[0];
    double voltageL2 = parsedValues[1];
    double voltageL3 = parsedValues[2];

    double tempL1 = parsedValues[3];
    double tempL2 = parsedValues[4];
    double tempL3 = parsedValues[5];

    double humidity = parsedValues[6];
    double panelInT = parsedValues[7];
    int doorOpen = (parsedValues[8] > 0.5 ? 1 : 0);  // 예시

    // Trise 계산은 별도로 필요 (예: 이전 값 기억 또는 임시값 사용)
    double TriseL1 = 1.0, TriseL2 = 1.0, TriseL3 = 1.0;  // 예시값

    CString sql;
    sql.Format(_T("INSERT INTO PanelData (timestamp, panelNo, ")
        _T("voltageL1, voltageL2, voltageL3, ")
        _T("tempL1, tempL2, tempL3, ")
        _T("TriseL1, TriseL2, TriseL3, ")
        _T("humidity, panelInT, doorOpen, resultText) ")
        _T("VALUES ('%s', %d, %f, %f, %f, %f, %f, %f, %f, %f, %f, %f, %d, '%s');"),
        timestamp, panelNo,
        voltageL1, voltageL2, voltageL3,
        tempL1, tempL2, tempL3,
        TriseL1, TriseL2, TriseL3,
        humidity, panelInT, doorOpen, resultText);

    USES_CONVERSION;
    CW2A ansi(sql);
    return ExecuteSQL(ansi);
}
sqlite3* CSQLiteManager::GetDB() const
{
    return m_db;  // 실제 연결된 DB 포인터 반환
}
CSQLiteManager& CSQLiteManager::GetInstance()
{
    static CSQLiteManager instance;
    return instance;
}
