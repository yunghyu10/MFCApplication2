
#include "pch.h"
#include "StatusDefs.h"
#include"CommonUtil.h"
#include <memory>       // std::unique_ptr 사용을 위한 헤더
#include <map>          // std::map
#include <afxwin.h>     // CBrush 등 MFC 기본 클래스 포함

std::map<StatusType, StatusStyle> g_statusStyleMap;
std::map<int, StatusStyle> g_statusControlStyleMap;
std::map<StatusType, std::unique_ptr<CBrush>> g_statusBrushMap;
std::map<int, std::unique_ptr<CBrush>> g_statusBrushes;

/*const StatusStyle& GetStatusStyle(StatusType type)
{
    // STATUS_NORMAL을 기본값으로 사용
    static StatusStyle defaultStyle = StatusStyle(
        STATUS_NORMAL, _T("정상"), RGB(200, 255, 200), RGB(0, 0, 0), false
    );

    auto it = g_statusStyleMap.find(type);
    if (it != g_statusStyleMap.end())
        return it->second;
    else
        return defaultStyle;
}*/

StatusStyle GetStatusStyle(StatusType type)
{
    auto it = g_statusStyleMap.find(type);
    if (it != g_statusStyleMap.end())
    {
        TRACE(_T("🎯 GetStatusStyle: 매핑된 스타일 찾음: %s\n"), StatusTypeToString(type));
        TRACE(_T("🔍 g_statusStyleMap.size() = %d\n"), (int)g_statusStyleMap.size());
        return it->second;
    }
    else
    {
        TRACE(_T("❌ GetStatusStyle: 매핑 없음, 기본값 반환: type = %d (%s)\n"), type, StatusTypeToString(type));
        TRACE(_T("🔍 g_statusStyleMap.size() = %d\n"), (int)g_statusStyleMap.size());

        return StatusStyle(STATUS_NORMAL, _T("정상"), RGB(200, 255, 200), RGB(0, 0, 0), false);
    }

}



void InitializeStatusStyleMap()
{
    g_statusStyleMap.clear();

    auto addStyle = [](StatusType type, const CString& text, COLORREF bg, COLORREF fg = RGB(0, 0, 0), bool blink = false)
        {
            g_statusStyleMap[type] = StatusStyle(type, text, bg, fg, blink);
        };

    // ✅ 전압
    addStyle(STATUS_NORMAL, _T("정상"), RGB(200, 255, 200));    // ✅ 전압 정상용
    addStyle(STATUS_ALL_OFF, _T("정전"), RGB(255, 128, 0), RGB(0, 0, 0), true);
    addStyle(STATUS_LOSS, _T("결상"), RGB(255, 64, 64), RGB(255, 255, 255), true); // 붉은색 + 흰글씨 + 점멸
    addStyle(STATUS_UNDER, _T("전압 부족"), RGB(255, 192, 64), RGB(0, 0, 0), true); // 밝은 주황 + 점멸
    addStyle(STATUS_L1_UNDER, _T("L1 전압부족"), RGB(255, 192, 0), RGB(0, 0, 0), true);
    addStyle(STATUS_L2_UNDER, _T("L2 전압부족"), RGB(255, 192, 0), RGB(0, 0, 0), true);
    addStyle(STATUS_L3_UNDER, _T("L3 전압부족"), RGB(255, 192, 0), RGB(0, 0, 0), true);
    addStyle(STATUS_L1_LOSS, _T("L1 결상"), RGB(255, 64, 64), RGB(255, 255, 255), true);
    addStyle(STATUS_L2_LOSS, _T("L2 결상"), RGB(255, 64, 64), RGB(255, 255, 255), true);
    addStyle(STATUS_L3_LOSS, _T("L3 결상"), RGB(255, 64, 64), RGB(255, 255, 255), true);

    // ✅ 온도
    addStyle(STATUS_L1_OVERHEAT, _T("L1 과열"), RGB(255, 0, 0), RGB(255, 255, 255), true);
    addStyle(STATUS_L2_OVERHEAT, _T("L2 과열"), RGB(255, 0, 0), RGB(255, 255, 255), true);
    addStyle(STATUS_L3_OVERHEAT, _T("L3 과열"), RGB(255, 0, 0), RGB(255, 255, 255), true);
    addStyle(STATUS_L1_RISE_FAST, _T("L1 급상승"), RGB(255, 128, 128), RGB(0, 0, 0), true);
    addStyle(STATUS_L2_RISE_FAST, _T("L2 급상승"), RGB(255, 128, 128), RGB(0, 0, 0), true);
    addStyle(STATUS_L3_RISE_FAST, _T("L3 급상승"), RGB(255, 128, 128), RGB(0, 0, 0), true);
    addStyle(STATUS_OVERHEAT, _T("과열"), RGB(255, 0, 0), RGB(255, 255, 255), true);  

    // ✅ 습도
    addStyle(STATUS_HUMIDITY_HIGH, _T("과습"), RGB(0, 128, 255), RGB(255, 255, 255), true);

    // ✅ 도어
    addStyle(STATUS_DOOR_OPEN, _T("개"), RGB(160, 160, 160));
    addStyle(STATUS_DOOR_CLOSED, _T("폐"), RGB(80, 80, 80), RGB(255, 255, 255));

    // ✅ 종합
    addStyle(STATUS_WORKING, _T("작업중"), RGB(255, 255, 0), RGB(0, 0, 0), true);

    addStyle(STATUS_NORMAL, _T("정상"), RGB(200, 255, 200));// ✅ 전체 정상용
    // 미분석시
    addStyle(STATUS_UNDEFINED, _T("미분석"), RGB(192, 192, 192), RGB(0, 0, 0), false);
    TRACE(_T("✅ InitializeStatusStyleMap 호출됨, 총 StatusType 등록 수 = %d\n"), (int)g_statusStyleMap.size());

    TRACE(_T("STATUS_L1_LOSS = %d\n"), STATUS_L1_LOSS); // 기대값: 3
    TRACE(_T("STATUS_LOSS = %d\n"), STATUS_LOSS);       // 기대값: 7

    for (const auto& p : g_statusStyleMap)
    {
        TRACE(_T("🧩 스타일 매핑: type=%d (%s)\n"), p.first, StatusTypeToString(p.first));
    }
}

void InitStatusBrushes() {
    for (const auto& pair : g_statusStyleMap) 
    {
        StatusType type = pair.first;
        COLORREF color = pair.second.bgColor;
        auto brush = std::make_unique<CBrush>();
        brush->CreateSolidBrush(color);
        g_statusBrushMap[type] = std::move(brush);
    }
}
CString StatusTypeToString(StatusType type)
{
    switch (type)
    {
        // 🔹 전압 요약
    case STATUS_ALL_OFF:         return _T("정전");
    case STATUS_LOSS:            return _T("결상");
    case STATUS_UNDER:           return _T("전압부족");
    case STATUS_NORMAL:          return _T("정상");
    case STATUS_VOLTAGE_OK:      return _T("통전");

        // 🔹 전압 상세
    case STATUS_L1_UNDER:        return _T("L1 전압부족");
    case STATUS_L2_UNDER:        return _T("L2 전압부족");
    case STATUS_L3_UNDER:        return _T("L3 전압부족");
    case STATUS_L1_LOSS:         return _T("L1 결상");
    case STATUS_L2_LOSS:         return _T("L2 결상");
    case STATUS_L3_LOSS:         return _T("L3 결상");

        // 🔹 온도 상세
    case STATUS_L1_OVERHEAT:     return _T("L1 과열");
    case STATUS_L2_OVERHEAT:     return _T("L2 과열");
    case STATUS_L3_OVERHEAT:     return _T("L3 과열");
    case STATUS_L1_RISE_FAST:    return _T("L1 급상승");
    case STATUS_L2_RISE_FAST:    return _T("L2 급상승");
    case STATUS_L3_RISE_FAST:    return _T("L3 급상승");

        // 🔹 온도 요약
    case STATUS_OVERHEAT:        return _T("과열");

        // 🔹 습도
    case STATUS_HUMIDITY_HIGH:   return _T("과습");

        // 🔹 도어
    case STATUS_DOOR_OPEN:       return _T("개");
    case STATUS_DOOR_CLOSED:     return _T("폐");

        // 🔹 작업 상태
    case STATUS_WORKING:         return _T("작업중");

        // 🔹 정상/기본
    case STATUS_UNDEFINED:       return _T("알수없음");

    default:                     return _T("알수없음");
    }
}

StatusType StringToStatusType(const CString& text)
{
    CString trimmed = text;
    trimmed.Trim();

    // ✅ 공통 정상 상태
    if (trimmed == _T("정상")) return STATUS_NORMAL;

    // ✅ 전압 요약 상태
    if (trimmed == _T("정전")) return STATUS_ALL_OFF;
    if (trimmed == _T("결상")) return STATUS_LOSS;
    if (trimmed == _T("전압부족")) return STATUS_UNDER;
    if (trimmed == _T("통전")) return STATUS_NORMAL;

    // ✅ 전압 세부 상태
    if (trimmed == _T("L1 전압부족")) return STATUS_L1_UNDER;
    if (trimmed == _T("L2 전압부족")) return STATUS_L2_UNDER;
    if (trimmed == _T("L3 전압부족")) return STATUS_L3_UNDER;

    if (trimmed == _T("L1 결상")) return STATUS_L1_LOSS;
    if (trimmed == _T("L2 결상")) return STATUS_L2_LOSS;
    if (trimmed == _T("L3 결상")) return STATUS_L3_LOSS;

    // ✅ 온도 세부 상태
    if (trimmed == _T("L1 과열")) return STATUS_L1_OVERHEAT;
    if (trimmed == _T("L2 과열")) return STATUS_L2_OVERHEAT;
    if (trimmed == _T("L3 과열")) return STATUS_L3_OVERHEAT;

    if (trimmed == _T("L1 급상승")) return STATUS_L1_RISE_FAST;
    if (trimmed == _T("L2 급상승")) return STATUS_L2_RISE_FAST;
    if (trimmed == _T("L3 급상승")) return STATUS_L3_RISE_FAST;

    // ✅ 온도 요약 상태
    if (trimmed == _T("과열")) return STATUS_OVERHEAT;

    // ✅ 습도
    if (trimmed == _T("과습")) return STATUS_HUMIDITY_HIGH;

    // ✅ 작업 상태
    if (trimmed == _T("작업중")) return STATUS_WORKING;
    if (trimmed == _T("작업가능")) return STATUS_NORMAL;
    if (trimmed == _T("작업불가")) return STATUS_UNDEFINED;  // 또는 STATUS_NORMAL?

    // ✅ 도어
    if (trimmed == _T("개")) return STATUS_DOOR_OPEN;
    if (trimmed == _T("폐")) return STATUS_DOOR_CLOSED;
    if (trimmed == _T("도어 개방")) return STATUS_DOOR_OPEN;
    if (trimmed == _T("도어 폐쇄")) return STATUS_DOOR_CLOSED;

    // ✅ fallback
    return STATUS_UNDEFINED;

}


StatusType DetermineVoltageSummaryStatusFromTokens(const CStringArray& tokens)
{
    bool loss[3] = { false, false, false };
    bool under[3] = { false, false, false };

    for (int i = 0; i < 3 && i < tokens.GetSize(); ++i)  // 전압 항목은 처음 3개
    {
        CString str = Trim(tokens[i]);

        if (str.Find(_T("결상")) != -1)
            loss[i] = true;
        else if (str.Find(_T("전압부족")) != -1)
            under[i] = true;
    }

    // 모두 결상이면 정전
    if (loss[0] && loss[1] && loss[2])
        return STATUS_ALL_OFF;

    // 하나라도 결상이면 결상 우선
    if (loss[0]) return STATUS_L1_LOSS;
    if (loss[1]) return STATUS_L2_LOSS;
    if (loss[2]) return STATUS_L3_LOSS;

    // 그다음 전압부족 우선
    if (under[0]) return STATUS_L1_UNDER;
    if (under[1]) return STATUS_L2_UNDER;
    if (under[2]) return STATUS_L3_UNDER;

    return STATUS_NORMAL;
}

StatusType DetermineVoltageStatusSimple(const PanelData& data)
{
    int zeroCount = 0;
    int underCount = 0;

    if (data.voltL1 == 0) zeroCount++; else if (data.voltL1 <= g_config.VoltageLowLimit) underCount++;
    if (data.voltL2 == 0) zeroCount++; else if (data.voltL2 <= g_config.VoltageLowLimit ) underCount++;
    if (data.voltL3 == 0) zeroCount++; else if (data.voltL3 <= g_config.VoltageLowLimit ) underCount++;

    StatusType result;
    if (zeroCount == 3) result =  STATUS_ALL_OFF;
    else if (zeroCount >= 1) result =  STATUS_LOSS;
    else if (underCount >= 1) result = STATUS_UNDER;
    else result = STATUS_NORMAL;
    TRACE(_T("🔌 전압 상태 리턴: %s\n"), StatusTypeToString(result));
    return result;
}
StatusType DetermineTemperatureStatusSimple(const PanelData& data)
{
    StatusType result;
    TRACE(_T("🌡️ [온도 판정 입력값] tempL1=%.1f, tempL2=%.1f, tempL3=%.1f\n"),
        data.tempL1, data.tempL2, data.tempL3);
    TRACE(_T("⬆️ [상승율] TriseL1=%.1f, TriseL2=%.1f, TriseL3=%.1f\n"),
        data.TriseL1, data.TriseL2, data.TriseL3);
    if (data.tempL1 > g_config.HTempRef || data.tempL2 > g_config.HTempRef || data.tempL3 > g_config.HTempRef)
        result = STATUS_OVERHEAT;
    else if (data.TriseL1 > g_config.TmpHRiseRef)
        result = STATUS_L1_RISE_FAST;
    else if (data.TriseL2 > g_config.TmpHRiseRef)
        result = STATUS_L2_RISE_FAST;
    else if (data.TriseL3 > g_config.TmpHRiseRef)
        result = STATUS_L3_RISE_FAST;
    else
        result = STATUS_NORMAL;

    TRACE(_T("🌡️ 온도 상태 리턴: %s\n"), StatusTypeToString(result));
    return result;
}

StatusType DetermineWorkStatusSimple(const PanelData& data)
{
    if (DetermineVoltageStatusSimple(data) == STATUS_ALL_OFF && data.doorOpen)
        return STATUS_WORKING;

    return STATUS_NORMAL;
}
