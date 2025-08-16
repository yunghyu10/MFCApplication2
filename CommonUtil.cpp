

#include "pch.h"
#include "CommonUtil.h"
#include "StatusDefs.h"
#include <vector>
#include <afxstr.h>
#include "Utils.h"
#include <utility>

std::map<CString, CBrush*> m_statusBrushes;

std::vector<double> ParseSensorData(const CString& data)
{
    std::vector<double> values;
    CString token;
    int curPos = 0;

    while ((token = data.Tokenize(_T(","), curPos)) != _T(""))
    {
        values.push_back(_tstof(token));
    }

    return values;
}

CString Trim(const CString& str)
{
    CString result = str;
    result.Trim();  // 좌우 공백 제거
    return result;
}


void ClearBrushes(std::map<CString, CBrush*>& brushes)
{
    for (auto& entry : brushes)
    {
        if (entry.second)
        {
            delete entry.second;
            entry.second = nullptr;
        }
    }
    brushes.clear();
}

CFont* CreateCustomFont(int ptSize, bool bBold )
{
    LOGFONT lf = { 0 };
    lf.lfHeight = -MulDiv(ptSize, GetDeviceCaps(::GetDC(NULL), LOGPIXELSY), 72);
    lf.lfWeight = bBold ? FW_BOLD : FW_NORMAL;
    _tcscpy_s(lf.lfFaceName, _T("맑은 고딕"));

    CFont* pFont = new CFont();
    if (!pFont->CreateFontIndirect(&lf)) {
        delete pFont;
        return nullptr;
    }
    return pFont;
}

CString GetExecutableDir()
{
    TCHAR path[MAX_PATH] = { 0 };
    GetModuleFileName(NULL, path, MAX_PATH);
    PathRemoveFileSpec(path);
    return CString(path);
}

std::pair<std::array<StatusType, ITEM_DETAIL_COUNT>, CString> AnalyzePanelDataWithResultText(
    const std::vector<double>& values, bool doorOpen)
{
        std::array<StatusType, ITEM_DETAIL_COUNT> statusArray{};
        CStringArray tokens;

        double v1 = values[0], v2 = values[1], v3 = values[2];
        double t1 = values[3], t2 = values[4], t3 = values[5];
        double tr1 = values[6], tr2 = values[7], tr3 = values[8];
        double humidity = values[9];
        double inTemp = values[10];

        PanelData data;
        data.voltL1 = v1; data.voltL2 = v2; data.voltL3 = v3;
        data.tempL1 = t1; data.tempL2 = t2; data.tempL3 = t3;
        data.TriseL1 = tr1; data.TriseL2 = tr2; data.TriseL3 = tr3;
        data.humidity = humidity;
        data.panelInT = inTemp;
        data.doorOpen = doorOpen;

        // 1. 전압
        statusArray[0] = AnalyzeVoltageStatusDetailed(v1, v2, v3, tokens);

        // 2. 온도
        statusArray[1] = AnalyzeTemperatureStatusDetailed(t1, t2, t3, tr1, tr2, tr3, tokens);

        // 3. 습도
        if (humidity > g_config.HHumidityRef) {
            tokens.Add(_T("과습"));
            statusArray[2] = STATUS_HUMIDITY_HIGH;
        }
        else {
            tokens.Add(_T("정상"));
            statusArray[2] = STATUS_NORMAL;
        }

        // 4. 작업 가능 여부 (정전 + 도어 개방)
        if (statusArray[0] == STATUS_ALL_OFF && doorOpen) {
            tokens.Add(_T("작업중"));
            statusArray[3] = STATUS_WORKING;
        }
        else {
            tokens.Add(_T("작업불가"));
            statusArray[3] = STATUS_NORMAL;
        }

        // 5. 도어
        if (doorOpen) {
            tokens.Add(_T("도어 개방"));
            statusArray[4] = STATUS_DOOR_OPEN;
        }
        else {
            tokens.Add(_T("도어 폐쇄"));
            statusArray[4] = STATUS_DOOR_CLOSED;
        }

        // 조합
        CString resultText = JoinCStringArray(tokens, _T(", "));
        return std::make_pair(statusArray, resultText);
}


COLORREF StatusTypeToColor(StatusType status)
{
    switch (status)
    {
    case STATUS_L1_UNDER:
    case STATUS_L2_UNDER:
    case STATUS_L3_UNDER:
        return RGB(255, 165, 0); // 주황

    case STATUS_L1_LOSS:
    case STATUS_L2_LOSS:
    case STATUS_L3_LOSS:
    case STATUS_ALL_OFF:
        return RGB(255, 0, 0);   // 빨강

    case STATUS_L1_OVERHEAT:
    case STATUS_L2_OVERHEAT:
    case STATUS_L3_OVERHEAT:
        return RGB(255, 69, 0);  // 진한 빨강 (과열)

    case STATUS_L1_RISE_FAST:
    case STATUS_L2_RISE_FAST:
    case STATUS_L3_RISE_FAST:
        return RGB(255, 140, 0); // 주황빛

    case STATUS_HUMIDITY_HIGH:
        return RGB(0, 0, 255);   // 파랑

    case STATUS_WORKING:
        return RGB(255, 255, 0); // 노랑

    case STATUS_DOOR_OPEN:
        return RGB(169, 169, 169); // 회색

    case STATUS_DOOR_CLOSED:
        return RGB(0, 200, 0); // 초록

    case STATUS_NORMAL:
        return RGB(0, 200, 0); // 초록

    default:
        return RGB(211, 211, 211); // 밝은 회색
    }
}
void SetStaticColor(CStatic* pStatic, COLORREF bgColor)
{
    pStatic->ModifyStyle(0, SS_OWNERDRAW);
    pStatic->Invalidate();

    // 배경색을 적용하는 WM_CTLCOLOR 처리도 필요합니다.
    // CDetailDialog::OnCtlColor에서 static ID에 맞게 brush 설정
}

void CalculateTriseValues(PanelData& panel)
{
   
        if (panel.prevTempL1 < -273.0 || panel.prevTempL1 == 0.0) // 임계값 또는 초기값 체크
            panel.TriseL1 = 0.0;
        else
            panel.TriseL1 = panel.tempL1 - panel.prevTempL1;

        if (panel.prevTempL2 < -273.0 || panel.prevTempL2 == 0.0)
            panel.TriseL2 = 0.0;
        else
            panel.TriseL2 = panel.tempL2 - panel.prevTempL2;

        if (panel.prevTempL3 < -273.0 || panel.prevTempL3 == 0.0)
            panel.TriseL3 = 0.0;
        else
            panel.TriseL3 = panel.tempL3 - panel.prevTempL3;
   

}
void SplitCommaSeparatedText(const CString& input, CStringArray& output)
{
    output.RemoveAll();
    int cur = 0;
    while (true)
    {
        CString token = input.Tokenize(_T(","), cur);
        if (token.IsEmpty() && cur == -1) break;
        output.Add(token.Trim());
    }
}

CString GetAppDir()
{
    TCHAR path[MAX_PATH];
    GetModuleFileName(NULL, path, MAX_PATH);
    CString strPath(path);
    strPath = strPath.Left(strPath.ReverseFind('\\'));
    return strPath;
}


void AnalyzeResultText(const CString& resultText, std::array<StatusType, ITEM_DETAIL_COUNT>& outStatus)
{
    CStringArray items;
    SplitCommaSeparatedText(resultText, items);  // 이 함수도 commonUtil 내에 있어야 함

    for (int i = 0; i < ITEM_DETAIL_COUNT; ++i)
    {
        if (i < items.GetCount())
            outStatus[i] = StringToStatusType(items[i].Trim());
        
    }
}
StatusType AnalyzeVoltageStatusDetailed(double v1, double v2, double v3, CStringArray& tokens)
{
    int zeroCount = 0;
    int underCount = 0;

    // L1
    if (v1 == 0) { tokens.Add(_T("L1 결상")); zeroCount++; }
    else if (v1 <= g_config.VoltageLowLimit) { tokens.Add(_T("L1 전압부족")); underCount++; }

    // L2
    if (v2 == 0) { tokens.Add(_T("L2 결상")); zeroCount++; }
    else if (v2 <= g_config.VoltageLowLimit ) { tokens.Add(_T("L2 전압부족")); underCount++; }

    // L3
    if (v3 == 0) { tokens.Add(_T("L3 결상")); zeroCount++; }
    else if (v3 <= g_config.VoltageLowLimit) { tokens.Add(_T("L3 전압부족")); underCount++; }

    // 요약 상태 판단
    if (zeroCount == 3) {
        tokens.Add(_T("정전"));
        return STATUS_ALL_OFF;
    }
    else if (zeroCount > 0) {
        tokens.Add(_T("결상"));
        return STATUS_LOSS;
    }
    else if (underCount > 0) {
        tokens.Add(_T("전압부족"));
        return STATUS_UNDER;
    }
    else {
        tokens.Add(_T("통전"));
        return STATUS_NORMAL;
    }
}
StatusType AnalyzeTemperatureStatusDetailed(double t1, double t2, double t3, double tr1, double tr2, double tr3, CStringArray& tokens)
{
    bool overheat = false;
    bool riseFast = false;

    // 과열
    if (t1 > g_config.HTempRef) { tokens.Add(_T("L1 과열")); overheat = true; }
    if (t2 > g_config.HTempRef) { tokens.Add(_T("L2 과열")); overheat = true; }
    if (t3 > g_config.HTempRef) { tokens.Add(_T("L3 과열")); overheat = true; }

    // 급상승
    if (tr1 > g_config.TmpHRiseRef) { tokens.Add(_T("L1 급상승")); riseFast = true; }
    if (tr2 > g_config.TmpHRiseRef) { tokens.Add(_T("L2 급상승")); riseFast = true; }
    if (tr3 > g_config.TmpHRiseRef) { tokens.Add(_T("L3 급상승")); riseFast = true; }

    if (overheat || riseFast) {
        tokens.Add(_T("과열"));  // 요약 상태
        return STATUS_OVERHEAT;
    }

    tokens.Add(_T("정상"));
    return STATUS_NORMAL;
}

void SplitCString(const CString& input, const CString& delimiter, CStringArray& output)
{
    output.RemoveAll();

    int start = 0;
    int end = 0;

    while ((end = input.Find(delimiter, start)) != -1)
    {
        CString token = input.Mid(start, end - start);
        token.Trim(); // 공백 제거
        output.Add(token);
        start = end + delimiter.GetLength();
    }

    // 마지막 토큰 처리
    CString lastToken = input.Mid(start);
    lastToken.Trim();
    if (!lastToken.IsEmpty())
        output.Add(lastToken);
}

void InitBrushesFromStyles(
    const std::map<CString, StatusStyle>& styles,
    std::map<CString, std::unique_ptr<CBrush>>& brushes)
{
    brushes.clear();

    for (const auto& [key, style] : styles)
    {
        auto brush = std::make_unique<CBrush>();
        brush->CreateSolidBrush(style.bgColor);
        brushes[key] = std::move(brush);
    }
}
