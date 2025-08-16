// CommonUtils.h
#pragma once

#include "StatusDefs.h"
#include "pch.h"
#include <vector>
#include <afxstr.h>  // CString
#include <atlstr.h>  // CString 변환용 (CT2A 등)
#include <afx.h>
#include <map>
#include <afxwin.h>
#include <memory>  // ✅ 이걸 반드시 추가하세요
#include <utility>   // std::pair
#include <array>     // std::array
#include "PanelDataStruct.h"
#include "ConfigGlobals.h"  // g_config

#define NUM_PANELS 10
#define NUM_ITEMS_PER_PANEL 11
#define IDC_STATIC_STATUS_BASE 1190
#define IDC_STATIC_SUBTITLE_BASE 1180
#define IDC_STATIC_ITEM_BASE 1169
#define PANEL_COUNT 10
#define ITEM_DETAIL_COUNT 11
#define IDC_STATIC_ITEM10 1169
#define IDC_STATIC_ITEM11 1170
#define IDC_STATIC_ITEM12 1171
#define IDC_STATIC_ITEM13 1172
#define IDC_STATIC_ITEM14 1173
#define IDC_STATIC_ITEM15 1174
#define IDC_STATIC_ITEM16 1175
#define IDC_STATIC_ITEM17 1176
#define IDC_STATIC_ITEM18 1177
#define IDC_STATIC_ITEM19 1178
#define IDC_STATIC_ITEM20 1179

const double VoltageRef =   g_config.VoltageRef;	//전압기준값
const double HTempRef   =    g_config.HTempRef;  // 과열 기준 온도
const double TmpHRiseRef =   g_config.TmpHRiseRef;   // 급 상승 기준
const double HHumidityRef=   g_config.HHumidityRef;   // 과습 기준 습도
const double InTmpRef    =   g_config.InTmpRef;   // 내부온도 기준
const double VoltageLowLimit = g_config.VoltageLowLimit;

std::vector<double> ParseSensorData(const CString& data);

CString Trim(const CString& str);  // 예시 유틸
CString StatusTypeToString(StatusType type);
COLORREF StatusTypeToColor(StatusType status);
void SetStaticColor(CStatic* pStatic, COLORREF bgColor);
void InitBrushesFromStyles(
    const std::map<CString, StatusStyle>& styles,
    std::map<CString, std::unique_ptr<CBrush>>& brushes   // ✅ 수정됨
);
extern std::map<CString, CBrush*> m_statusBrushes;
void ClearBrushes(std::map<CString, CBrush*>& brushes);
//StatusType StringToStatusType(const CString& str);
void CalculateTriseValues(PanelData& panel);
void SplitCommaSeparatedText(const CString& input, CStringArray& output);
CString GetAppDir();
void SplitCString(const CString& input, const CString& delimiter, CStringArray& output);

// 상태 분석 함수
std::pair<std::array<StatusType, ITEM_DETAIL_COUNT>, CString> AnalyzePanelDataWithResultText(
    const std::vector<double>& values, bool doorOpen);

inline int GetDetailStatusCtrlId(int panelIndex, int itemIndex)
{
    return IDC_STATIC_STATUS_BASE + panelIndex * NUM_ITEMS_PER_PANEL + itemIndex;
}

inline int GetPanelSubtitleCtrlId(int panelIndex)
{
    return IDC_STATIC_SUBTITLE_BASE + panelIndex; // ex: Panel 0 → 1180
}

inline int GetItemLabelCtrlId(int itemIndex)
{
    return IDC_STATIC_ITEM_BASE + itemIndex; // ex: Item 0 → 1169
}
//CFont* pFont;
CFont* CreateCustomFont(int ptSize, bool bBold = false);
CString GetExecutableDir();

void AnalyzeResultText(const CString& resultText, std::array<StatusType, ITEM_DETAIL_COUNT>& outStatus);
StatusType AnalyzeVoltageStatusDetailed(double v1, double v2, double v3, CStringArray& tokens);
StatusType AnalyzeTemperatureStatusDetailed(double t1, double t2, double t3,double tr1, double tr2, double tr3,
    CStringArray& tokens);