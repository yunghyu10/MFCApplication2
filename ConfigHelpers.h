// ConfigHelpers.h
#pragma once
#include "ConfigGlobals.h" // extern ConfigValues g_config;

inline double VoltLimit() {
    return g_config.VoltageRef - g_config.VoltageLowDelta;
}
// raw가 0.1V 단위일 때를 대비해 V로 정규화
inline double ToVolts(double x) { return (x > 1000.0) ? (x / 10.0) : x; }

inline bool IsVoltAbnormalRaw(double rawV) {
    double v = ToVolts(rawV);
    return (v > 0.0) && (v <= VoltLimit());
}
inline bool IsTempAbnormal(double t) {
    return t > g_config.HTempRef;
}
inline bool IsTempRiseAbnormal(double r) {
    return r > g_config.TmpHRiseRef;
}
inline bool IsHumidAbnormal(double h) {
    return h > g_config.HHumidityRef;
}
inline bool IsInTempAbnormal(double t) {
    return t > g_config.InTmpRef;
}
inline bool IsPanelAbnormal(int p,
    const StatusType summaryStatus[PANEL_COUNT][ITEM_COUNT])
{
    auto isVoltageBad = [](StatusType s) {
        switch (s) {
        case STATUS_ALL_OFF:
        case STATUS_L1_UNDER: case STATUS_L2_UNDER: case STATUS_L3_UNDER:
        case STATUS_L1_LOSS:  case STATUS_L2_LOSS:  case STATUS_L3_LOSS:
            return true;
        default: return false;
        }
        };
    auto isTempBad = [](StatusType s) {
        switch (s) {
        case STATUS_L1_OVERHEAT: case STATUS_L2_OVERHEAT: case STATUS_L3_OVERHEAT:
        case STATUS_L1_RISE_FAST: case STATUS_L2_RISE_FAST: case STATUS_L3_RISE_FAST:
            return true;
        default: return false;
        }
        };
    auto isHumidityBad = [](StatusType s) { return s == STATUS_HUMIDITY_HIGH; };
    auto isDoorBad = [](StatusType s) { return s == STATUS_DOOR_OPEN; };
    auto isWorkBad = [](StatusType s) { return s == STATUS_WORKING; };

    const StatusType v = summaryStatus[p][0]; // 전압
    const StatusType t = summaryStatus[p][1]; // 온도
    const StatusType h = summaryStatus[p][2]; // 습도
    const StatusType w = summaryStatus[p][3]; // 작업
    const StatusType d = summaryStatus[p][4]; // 도어

    return isVoltageBad(v) || isTempBad(t) || isHumidityBad(h) || isWorkBad(w) || isDoorBad(d);
}


inline bool ParseResultTextToSummary(const CString& resultText, StatusType out[ITEM_COUNT])
{
    // 기본값: 전부 정상
    for (int i = 0; i < ITEM_COUNT; ++i)
        out[i] = STATUS_NORMAL;

    CString text = resultText;
    CString parts[ITEM_COUNT];
    int idx = 0, start = 0;
    while (idx < ITEM_COUNT) {
        int pos = text.Find(',', start);
        CString token = (pos == -1) ? text.Mid(start) : text.Mid(start, pos - start);
        token.Trim();
        parts[idx++] = token;
        if (pos == -1) break;
        start = pos + 1;
    }
    if (idx < ITEM_COUNT) return false;

    // 매핑 규칙
    if (parts[0] == _T("통전"))   out[0] = STATUS_VOLTAGE_OK;
    else if (parts[0] == _T("정전"))   out[0] = STATUS_ALL_OFF;
    else if (parts[0] == _T("부족전압")) out[0] = STATUS_L1_UNDER;
    else if (parts[0] == _T("결상"))   out[0] = STATUS_L1_LOSS;

    if (parts[1] == _T("정상"))   out[1] = STATUS_NORMAL;
    else if (parts[1] == _T("과열"))   out[1] = STATUS_L1_OVERHEAT;
    else if (parts[1] == _T("급상승")) out[1] = STATUS_L1_RISE_FAST;

    if (parts[2] == _T("정상"))   out[2] = STATUS_NORMAL;
    else if (parts[2] == _T("과습"))   out[2] = STATUS_HUMIDITY_HIGH;

    if (parts[3] == _T("정상"))   out[3] = STATUS_NORMAL;
    else if (parts[3] == _T("작업중")) out[3] = STATUS_WORKING;

    if (parts[4] == _T("폐"))     out[4] = STATUS_DOOR_CLOSED;
    else if (parts[4] == _T("개"))     out[4] = STATUS_DOOR_OPEN;

    return true;
}

