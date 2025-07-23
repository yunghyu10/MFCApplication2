#pragma once

#include"StatusDefs.h"
#include <vector>
#include <array>
#include <afxstr.h>  // CString 사용을 위한 헤더
//#include"CommonUtil.h"

// 상태 종류 enum (상황판에서 사용)
// MFCApplication2Dlg.h 또는 별도 헤더에 정의


// 판넬 데이터 구조체

struct PanelData
{
    int panelId;
    double voltL1, voltL2, voltL3;

    double tempL1, tempL2, tempL3;
    double prevTempL1, prevTempL2, prevTempL3;
    double TriseL1, TriseL2, TriseL3;

    double humidity;
    double panelInT;
    bool doorOpen;

    CString resultText;
    CString timestamp;

    std::array<StatusType, ITEM_DETAIL_COUNT> summaryStatus;
    std::array<StatusType, ITEM_DETAIL_COUNT> detailStatus;

    std::vector<double> rawValues;
    bool highlightData[ITEM_DETAIL_COUNT] = { false };  // 각 항목의 비정상 여부

};

