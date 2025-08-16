// ConfigStore.cpp
#include "pch.h"
#include "ConfigUtils.h"
#include "sqlite3.h"
#include <string>
#include <cmath>

/*static bool ExecSQL(sqlite3* h, const char* sql) {
    if (!h) { AfxMessageBox(L"[Config] DB 핸들이 비어있습니다."); return false; }
    char* err = nullptr;
    int rc = sqlite3_exec(h, sql, nullptr, nullptr, &err);
    if (rc != SQLITE_OK) {
            TRACE(_T("[Config][Seed] sqlite3_exec error: %S\n"), err);
      CString msg; msg.Format(L"[Config] sqlite3_exec 실패(%d): %S", rc, err ? err : "unknown");
      AfxMessageBox(msg);
        if (err) sqlite3_free(err);
        return false;
    }
    return true;
}

static bool GetDouble(sqlite3* h, const char* key, double defVal, double& out) {
    if (!h) { AfxMessageBox(L"[Config] DB가 열리지 않았습니다."); return false; }
    const char* q = "SELECT value FROM app_config WHERE key=?1;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(h, q, -1, &stmt, nullptr) != SQLITE_OK) return false;

    sqlite3_bind_text(stmt, 1, key, -1, SQLITE_STATIC);
    int rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW) {
        out = sqlite3_column_double(stmt, 0);
        sqlite3_finalize(stmt);
        return true;
    }
    sqlite3_finalize(stmt);

    // 없으면 기본값 업서트
    const char* upsert =
        "INSERT INTO app_config(key,value) VALUES(?1,?2)"
        " ON CONFLICT(key) DO UPDATE SET value=excluded.value, updated_at=CURRENT_TIMESTAMP;";
    if (sqlite3_prepare_v2(h, upsert, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(stmt, 1, key, -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, 2, defVal);
    bool ok = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);
    out = defVal;
    return ok;
}
*/

static bool TableExists(sqlite3* db, const char* name) {
    static const char* SQL =
        "SELECT 1 FROM sqlite_master WHERE type='table' AND name=? LIMIT 1;";
    sqlite3_stmt* st = nullptr;
    if (!db || sqlite3_prepare_v2(db, SQL, -1, &st, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(st, 1, name, -1, SQLITE_TRANSIENT);
    bool ok = (sqlite3_step(st) == SQLITE_ROW);
    sqlite3_finalize(st);
    return ok;
}


static bool TryGetDouble(sqlite3* db, const char* key, double& out) {
    static const char* SQL = "SELECT value FROM app_config WHERE key=?";
    sqlite3_stmt* st = nullptr;
    if (!db || sqlite3_prepare_v2(db, SQL, -1, &st, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(st, 1, key, -1, SQLITE_TRANSIENT);
    bool ok = false;
    if (sqlite3_step(st) == SQLITE_ROW) {
        out = sqlite3_column_double(st, 0);
        ok = true;
    }
    sqlite3_finalize(st);
    return ok;
}

bool LoadConfig(sqlite3* db, ConfigValues& out, CString* pErr) {
    if (!db) { if (pErr) *pErr = L"DB 핸들이 NULL입니다."; return false; }

    // 1) 현재 스키마는 "가로형" (질문에 주신 DDL)
    if (!TableExists(db, "app_config")) {
        if (pErr) *pErr = L"'app_config' 테이블이 없습니다.";
        return false;
    }

    // 2) 단 한 행을 읽음 (없으면 에러, 여러 행이면 첫 행만 — 권장: 실제로는 1행만 유지)
    const char* SQL =
        "SELECT VoltageRef, HTempRef, TmpHRiseRef, HHumidityRef, InTmpRef, "
        "       VoltageLowDelta, VoltageLowLimit "
        "FROM app_config "
        "LIMIT 1;";

    sqlite3_stmt* st = nullptr;
    if (sqlite3_prepare_v2(db, SQL, -1, &st, nullptr) != SQLITE_OK) {
        if (pErr) *pErr = L"app_config SELECT 준비 실패";
        return false;
    }
    int rc = sqlite3_step(st);
    if (rc != SQLITE_ROW) {
        sqlite3_finalize(st);
        if (pErr) *pErr = L"app_config에 설정 행이 없습니다.";
        return false;
    }

    // 3) NULL 방지(엄격)
    for (int i = 0; i < 7; ++i) {
        if (sqlite3_column_type(st, i) == SQLITE_NULL) {
            sqlite3_finalize(st);
            if (pErr) *pErr = L"app_config에 NULL 값이 포함되어 있습니다.";
            return false;
        }
    }

    out.VoltageRef = sqlite3_column_double(st, 0);
    out.HTempRef = sqlite3_column_double(st, 1);
    out.TmpHRiseRef = sqlite3_column_double(st, 2);
    out.HHumidityRef = sqlite3_column_double(st, 3);
    out.InTmpRef = sqlite3_column_double(st, 4);
    out.VoltageLowDelta = sqlite3_column_double(st, 5);
    out.VoltageLowLimit = sqlite3_column_double(st, 6);
    sqlite3_finalize(st);

    // 4) 범위/일관성 검증 (센서가 2180.0 등 deci V 가정)
    auto fail = [&](LPCWSTR m)->bool { if (pErr)*pErr = m; return false; };
    if (!(out.VoltageRef > 100.0 && out.VoltageRef < 10000.0))     return fail(L"VoltageRef 범위 오류");
    if (!(out.VoltageLowDelta > 0.0 && out.VoltageLowDelta < out.VoltageRef))
        return fail(L"VoltageLowDelta 범위 오류");
    const double eps = 1.0; // 허용 오차(deci V 스케일 기준)
    if (std::fabs((out.VoltageRef - out.VoltageLowDelta) - out.VoltageLowLimit) > eps)
        return fail(L"VoltageLowLimit != VoltageRef - VoltageLowDelta");
    if (!(out.HTempRef >= -40.0 && out.HTempRef <= 200.0))  return fail(L"HTempRef 범위 오류");
    if (!(out.TmpHRiseRef >= 0.0 && out.TmpHRiseRef <= 100.0))  return fail(L"TmpHRiseRef 범위 오류");
    if (!(out.HHumidityRef >= 0.0 && out.HHumidityRef <= 100.0))  return fail(L"HHumidityRef 범위 오류");
    if (!(out.InTmpRef >= -40.0 && out.InTmpRef <= 200.0))  return fail(L"InTmpRef 범위 오류");

    out.loaded = true;
    return true;
}
