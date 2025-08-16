#include "pch.h"
#include "Utils.h"
#include "StatusDefs.h"    // StatusTypeToString 등 (중복 포함해도 문제 없음)
#include "CommonUtil.h"   // 기준값 상수들 (VoltageRef 등)

#include <algorithm>       // std::copy_n

std::array<StatusType, ITEM_COUNT> ExtractSummaryStatus(const std::array<StatusType, ITEM_DETAIL_COUNT>& detailStatus)
{
    std::array<StatusType, ITEM_COUNT> summary{};
    std::copy_n(detailStatus.begin(), ITEM_COUNT, summary.begin());
    return summary;
}

CString JoinCStringArray(const CStringArray& array, const CString& delimiter)
{
    CString result;
    int count = array.GetSize();
    for (int i = 0; i < count; ++i)
    {
        result += array[i];
        if (i < count - 1)
            result += delimiter;
    }
    return result;
}

StatusType AnalyzeTemperature(const PanelRawData& rawData)
{
    const auto& v = rawData.values;

    // 데이터가 부족해도 정상으로 간주
    if (v.size() < 9)
        return STATUS_NORMAL;

    if (v[3] > HTempRef) return STATUS_L1_OVERHEAT;
    if (v[4] > HTempRef) return STATUS_L2_OVERHEAT;
    if (v[5] > HTempRef) return STATUS_L3_OVERHEAT;

    if (v[6] > TmpHRiseRef) return STATUS_L1_RISE_FAST;
    if (v[7] > TmpHRiseRef) return STATUS_L2_RISE_FAST;
    if (v[8] > TmpHRiseRef) return STATUS_L3_RISE_FAST;

    return STATUS_NORMAL;
}

StatusType AnalyzeVoltage(const PanelRawData& rawData)
{
    const auto& v = rawData.values;

    if (v.size() < 3)
        return STATUS_NORMAL;  // 부족 시 정상 간주

    if (v[0] < 1.0 && v[1] < 1.0 && v[2] < 1.0)
        return STATUS_ALL_OFF;

    if (v[0] < VoltageLowLimit) return STATUS_L1_UNDER;
    if (v[1] < VoltageLowLimit) return STATUS_L2_UNDER;
    if (v[2] < VoltageLowLimit) return STATUS_L3_UNDER;

    return STATUS_NORMAL;
}

StatusType AnalyzeHumidity(const PanelRawData& rawData)
{
    const auto& v = rawData.values;

    if (v.size() <= 9)
        return STATUS_NORMAL;

    return (v[9] >= g_config.HHumidityRef) ? STATUS_HUMIDITY_HIGH : STATUS_NORMAL;
}

StatusType AnalyzeWorkStatus(const PanelRawData& rawData)
{
    const auto& v = rawData.values;

    if (v.size() < 3)
        return STATUS_NORMAL;

    bool allOff = (v[0] < 1.0 && v[1] < 1.0 && v[2] < 1.0);
    if (allOff && rawData.doorOpen)
        return STATUS_WORKING;

    return STATUS_NORMAL;
}


StatusType AnalyzeDoorStatus(const PanelRawData& rawData)
{
    return rawData.doorOpen ? STATUS_DOOR_OPEN : STATUS_DOOR_CLOSED;
}
