// Utils.h
#pragma once
#include "StatusDefs.h"
#include "CommonUtil.h"

#include <vector>
#include <array>
#include <afxstr.h>  // CString
#include <afxcoll.h> // CStringArray


struct PanelRawData {
    std::vector<double> values;  // 전압, 온도, 습도 등
    bool doorOpen;               // 도어 상태
};

std::array<StatusType, ITEM_COUNT> ExtractSummaryStatus(const std::array<StatusType, ITEM_DETAIL_COUNT>& detailStatus);
CString JoinCStringArray(const CStringArray& array, const CString& delimiter);
StatusType AnalyzeVoltage(const PanelRawData& rawData);
StatusType AnalyzeTemperature(const PanelRawData& rawData);
StatusType AnalyzeHumidity(const PanelRawData& rawData);
StatusType AnalyzeWorkStatus(const PanelRawData& rawData);
StatusType AnalyzeDoorStatus(const PanelRawData& rawData);
