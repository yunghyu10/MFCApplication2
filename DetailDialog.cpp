// DetailDialog.cpp: 구현 파일
//

#include "pch.h"
#include "ConfigGlobals.h"
#include "MFCApplication2.h"
#include "afxdialogex.h"
#include "DetailDialog.h"
#include "SQLite.h"
#include "CSQLiteManager.h"
#include <vector>
#include <array>
#include "MFCApplication2Dlg.h"
#include "CommonUtil.h"
#include "StatusDefs.h"
#include "PanelDataStruct.h"
#include "Utils.h"
#include "ConfigUtils.h"



// CDetailDialog 대화 상자

IMPLEMENT_DYNAMIC(CDetailDialog, CDialogEx)

CDetailDialog::CDetailDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DETAIL_DIALOG1, pParent)
{

}

CDetailDialog::~CDetailDialog()
{
}

/*void CDetailDialog::UpdatePanelRawDataDisplay()
{
    for (int panel = 0; panel < PANEL_COUNT; ++panel)
    {
        const auto& raw = m_panelData[panel].rawValues;

        for (int item = 0; item < ITEM_DETAIL_COUNT; ++item)
        {
            CString text;
            if (item < raw.size())
                text.Format(_T("%.1f"), raw[item]);  // 실측값 표시
            else
                text = _T("-");

            m_detailStatusCtrls[panel][item].SetWindowText(text);
          //  m_detailStatusCtrls[panel][item].SetShouldBlink(false);

            // 이상 여부에 따라 색상 설정 (detailStatus 기반)
            StatusType type = m_panelData[panel].detailStatus[item];
          //  const StatusStyle& style = g_statusControlStyleMap[type];

         //   m_detailStatusCtrls[panel][item].SetBkColor(style.bgColor);
            // ✅ 비정상 항목은 글자색 빨강으로
            bool isAbnormal = !(type == STATUS_NORMAL || type == STATUS_DOOR_CLOSED || type == STATUS_WORKING);
          //  COLORREF textColor = isAbnormal ? RGB(255, 0, 0) : RGB(0, 0, 0);
           // m_detailStatusCtrls[panel][item].SetWindowText(StatusTypeToString(type));
            //  m_detailStatusCtrls[panel][item].SetTextColor(style.textColor);
            m_textColors[panel][item] = isAbnormal ? RGB(255, 0, 0) : RGB(0, 0, 0);
        }

        // 도어 상태는 상세정보판에는 표시하지 않음
    }
}
*/
void CDetailDialog::UpdatePanelRawDataDisplay()
{
    for (int panel = 0; panel < PANEL_COUNT; ++panel)
    {
        const auto& raw = m_panelData[panel].rawValues;

        for (int item = 0; item < ITEM_DETAIL_COUNT; ++item)
        {
            CString text;
            if (item < raw.size())
                text.Format(_T("%.1f"), raw[item]);  // 실측값 표시
            else
                text = _T("");

            m_detailStatusCtrls[panel][item].SetWindowText(text);

            // ✅ 이상 여부 판정
            bool isAbnormal = false;
            double value = (item < raw.size()) ? raw[item] : 0;

            if (item == 0 || item == 1 || item == 2) // L1~L3 전압
                isAbnormal = (value == 0 || value < g_config.VoltageRef - g_config.VoltageLowDelta);
            else if (item == 3 || item == 4 || item == 5) // 온도
                isAbnormal = (value > g_config.HTempRef);
            else if (item == 6 || item == 7 || item == 8) // 온도 상승률
                isAbnormal = (value > g_config.TmpHRiseRef);
            else if (item == 9) // 습도
                isAbnormal = (value > g_config.HHumidityRef);
            else if (item == 10) // 내부 온도
                isAbnormal = (value > g_config.InTmpRef);

            // ✅ 텍스트 색상 저장
            m_textColors[panel][item] = isAbnormal ? RGB(255, 0, 0) : RGB(0, 0, 0);

            // ✅ 색상 반영 위해 다시 그리기 요청
            m_detailStatusCtrls[panel][item].Invalidate();
        }
        Invalidate();
    }
}

void CDetailDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CDetailDialog, CDialogEx)
    ON_WM_SIZE()
    ON_WM_TIMER() 
    ON_WM_CTLCOLOR()
	ON_WM_SHOWWINDOW()
 END_MESSAGE_MAP()

std::vector<StatusType> ExtractStatusTypesFromResultText(const CString& resultText)
{
    std::vector<StatusType> result;

    struct MatchEntry {
        CString keyword;
        StatusType type;
    };

    const MatchEntry matches[] = {
        { _T("정상"), STATUS_NORMAL },
        { _T("정전"), STATUS_ALL_OFF },
        { _T("L1 전압부족"), STATUS_L1_UNDER },
        { _T("L2 전압부족"), STATUS_L2_UNDER },
        { _T("L3 전압부족"), STATUS_L3_UNDER },
        { _T("L1 결상"), STATUS_L1_LOSS },
        { _T("L2 결상"), STATUS_L2_LOSS },
        { _T("L3 결상"), STATUS_L3_LOSS },
        { _T("L1 과열"), STATUS_L1_OVERHEAT },
        { _T("L2 과열"), STATUS_L2_OVERHEAT },
        { _T("L3 과열"), STATUS_L3_OVERHEAT },
        { _T("L1 급상승"), STATUS_L1_RISE_FAST },
        { _T("L2 급상승"), STATUS_L2_RISE_FAST },
        { _T("L3 급상승"), STATUS_L3_RISE_FAST },
        { _T("과습"), STATUS_HUMIDITY_HIGH },
        { _T("작업중"), STATUS_WORKING },
        { _T("개"), STATUS_DOOR_OPEN },
        { _T("폐"), STATUS_DOOR_CLOSED },
    };

    for (const auto& entry : matches)
    {
        if (resultText.Find(entry.keyword) != -1)
            result.push_back(entry.type);
    }

    if (result.empty())
        result.push_back(StringToStatusType(_T("미분석")));

    return result;
}

void CDetailDialog::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CDialogEx::OnShowWindow(bShow, nStatus);

    if (bShow && m_lastSize.cx > 0 && m_lastSize.cy > 0)
    {
        CRect rect;
        GetWindowRect(&rect);
        int x = rect.left;
        int y = rect.top;

        SetWindowPos(nullptr, x, y, m_lastSize.cx, m_lastSize.cy, SWP_NOZORDER | SWP_NOACTIVATE);
    }
  //  CString msg;
  //  msg.Format(_T("전달된 크기: %d x %d"), m_lastSize.cx, m_lastSize.cy);
  //  AfxMessageBox(msg);  // 한 번만 띄워서 확인

}

bool CDetailDialog::LoadPanelDataFromDB(int panelIndex, PanelData& panelOut)
{
    panelOut = PanelData(); // 초기화

    CString query;
    query.Format(_T("SELECT voltageL1, voltageL2, voltageL3, ")
        _T("tempL1, tempL2, tempL3, ")
        _T("TriseL1, TriseL2, TriseL3, ")
        _T("humidity, panelInT, doorOpen, resultText, timestamp ")
        _T("FROM PanelData WHERE panelNo = %d ORDER BY timestamp DESC LIMIT 1"),
        panelIndex + 1);

    TRACE(_T("실행 쿼리: %s\n"), query);

    sqlite3_stmt* stmt = nullptr;
    sqlite3* db = CSQLiteManager::GetInstance().GetDB();
    if (!db)
    {
        AfxMessageBox(_T("DB 핸들이 NULL입니다."));
        return false;
    }

    int rc = sqlite3_prepare_v2(db, CT2A(query, CP_UTF8), -1, &stmt, nullptr);
    if (rc != SQLITE_OK)
    {
        CString errMsg;
        errMsg.Format(_T("쿼리 준비 실패: %s"), CA2W(sqlite3_errmsg(db)));
        AfxMessageBox(errMsg);
        return false;
    }

    rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW)
    {
        panelOut.panelId = panelIndex + 1;

        panelOut.voltL1 = sqlite3_column_double(stmt, 0);
        panelOut.voltL2 = sqlite3_column_double(stmt, 1);
        panelOut.voltL3 = sqlite3_column_double(stmt, 2);

        panelOut.tempL1 = sqlite3_column_double(stmt, 3);
        panelOut.tempL2 = sqlite3_column_double(stmt, 4);
        panelOut.tempL3 = sqlite3_column_double(stmt, 5);

        panelOut.TriseL1 = sqlite3_column_double(stmt, 6);
        panelOut.TriseL2 = sqlite3_column_double(stmt, 7);
        panelOut.TriseL3 = sqlite3_column_double(stmt, 8);

        panelOut.humidity = sqlite3_column_double(stmt, 9);
        panelOut.panelInT = sqlite3_column_double(stmt, 10);

        panelOut.doorOpen = sqlite3_column_int(stmt, 11) ==1;

        const unsigned char* resultText = sqlite3_column_text(stmt, 12);
        panelOut.resultText = resultText ? CString((LPCSTR)resultText) : CString(_T(""));


        const unsigned char* timestamp = sqlite3_column_text(stmt, 13);
        panelOut.timestamp = timestamp ? CString((LPCSTR)timestamp) : CString(_T(""));

        // ✅ rawValues에도 저장 (표시용)
        panelOut.rawValues = {
            panelOut.voltL1, panelOut.voltL2, panelOut.voltL3,
            panelOut.tempL1, panelOut.tempL2, panelOut.tempL3,
            panelOut.TriseL1, panelOut.TriseL2, panelOut.TriseL3,
            panelOut.humidity, panelOut.panelInT
        };
    /*    TRACE(_T("rawValues size: %d\n"), panelOut.rawValues.size());
        for (int i = 0; i < panelOut.rawValues.size(); ++i)
            TRACE(_T("raw[%d] = %.2f\n"), i, panelOut.rawValues[i]);*/

        sqlite3_finalize(stmt);
        return true;
    }
    else
    {
        TRACE(_T("데이터 없음 또는 step 실패\n"));
        sqlite3_finalize(stmt);
        return false;
    }
}



void CDetailDialog::LoadAllPanelData()
{
    for (int panelIndex = 0; panelIndex < PANEL_COUNT; ++panelIndex)
    {
        PanelData panel;
        bool ok = LoadPanelDataFromDB(panelIndex, panel);
        if (!ok)
        {
            TRACE(_T("패널 %d 데이터 로드 실패\n"), panelIndex + 1);
            continue;
        }

        // 패널 구조체 저장
        m_panelData[panelIndex] = panel;

        // 온도 상승율 계산 (필요 시)
        CalculateTriseValues(m_panelData[panelIndex]);

        // rawValues 저장 (순서: 전압 3 + 온도 3 + 상승율 3 + 습도 + 내부온도)
        m_panelData[panelIndex].rawValues = {
            panel.voltL1, panel.voltL2, panel.voltL3,
            panel.tempL1, panel.tempL2, panel.tempL3,
            panel.TriseL1, panel.TriseL2, panel.TriseL3,
            panel.humidity, panel.panelInT
        };
    }

    // ✅ 상세정보 화면에 실제 센서 데이터 표시
    UpdatePanelRawDataDisplay();
}



void CDetailDialog::DisplayPanelDataRow(int panelNo, const PanelData& data)
{
    int panelIndex = panelNo;

    for (int i = 0; i < ITEM_DETAIL_COUNT; ++i)
    {
        StatusType type = data.summaryStatus[i];

        // 상태 텍스트 설정
        CString statusStr = StatusTypeToString(type);
        m_detailStatusCtrls[panelIndex][i].SetWindowText(statusStr);

        // 스타일 정보 저장 → OnCtlColor에서 사용
        m_detailStatusValues[panelIndex][i] = type;
    }

    // 패널 제목 표시
    CString subtitle;
    subtitle.Format(_T("배전반 %d"), data.panelId);
    m_subtitleCtrls[panelIndex].SetWindowText(subtitle);
}

void CDetailDialog::InitDetailColors()
{
    for (int p = 0; p < PANEL_COUNT; ++p)
    {
        for (int i = 0; i < ITEM_DETAIL_COUNT; ++i)
        {
            m_detailBgColors[p][i] = RGB(220, 220, 220); // 초기 색상
        }
    }
}

BOOL CDetailDialog::OnInitDialog()
{
    CDialogEx::OnInitDialog();

      // ⬛ 아이콘 설정 (필요 시)
    SetIcon(m_hIcon, TRUE);
    SetIcon(m_hIcon, FALSE);

    // ⬛ 기준 다이얼로그 크기 저장 (비율 계산용)
    CRect clientRect;
    GetClientRect(&clientRect);
    m_baseWidth = clientRect.Width();
    m_baseHeight = clientRect.Height();

    // ⬛ 공통 폰트 생성
	m_fontBold.DeleteObject();
    m_pBoldFont = CreateCustomFont(9, true);
    m_sharedFont.DeleteObject();
    m_sharedFont.CreatePointFont(90, _T("맑은 고딕"));
    m_pBoldFont = CreateCustomFont(9, true);  // 9pt 굵은 글꼴 생성
  

    // ✅ [1] 상단 날짜 시간 컨트롤 위치 저장
    {
        CWnd* pWnd = GetDlgItem(IDC_STATIC_DETAIL_DATETIME);
        if (pWnd)
        {
            pWnd->GetWindowRect(&m_datetimeRect);
            ScreenToClient(&m_datetimeRect);
        }
    }
    // ✅ [1] 상단 타이틀 위치 저장
    CWnd* pTitle = GetDlgItem(IDC_STATIC_DETAILTITLE);
    if (pTitle && ::IsWindow(pTitle->GetSafeHwnd()))
    {
        pTitle->GetWindowRect(&m_origDetailTitleRect);
        ScreenToClient(&m_origDetailTitleRect);
        pTitle->SetFont(&m_fontBold);
    }

    // ② 서브타이틀 컨트롤 초기화 (m_subtitleCtrls)
    for (int i = 0; i < PANEL_COUNT; ++i)
    {
        m_subtitleCtrls[i].SubclassDlgItem(SUBTITLE_DETAIL_ID[i], this);
    }

    // ✅ [2] 항목명 컨트롤 위치 저장 (ITEM_DETAIL_ID)
    for (int i = 0; i < ITEM_DETAIL_COUNT; ++i)
    {
        int ctrlID = ITEM_DETAIL_ID[i];
        CWnd* pWnd = GetDlgItem(ctrlID);
        if (pWnd)
        {
            pWnd->GetWindowRect(&m_itemRects[i]);
            ScreenToClient(&m_itemRects[i]);
            // 👉 볼드 폰트 적용
            pWnd->SetFont(&m_fontBold);
        }
    }

    // ✅ [3] 서브타이틀 컨트롤 위치 저장 (SUBTITLE_DETAIL_ID)
    for (int i = 0; i < PANEL_COUNT; ++i)
    {
        int ctrlID = SUBTITLE_DETAIL_ID[i];
        CWnd* pWnd = GetDlgItem(ctrlID);
        if (pWnd)
        {
            pWnd->GetWindowRect(&m_titleRects[i]);
            ScreenToClient(&m_titleRects[i]);
            // 👉 볼드 폰트 적용
            pWnd->SetFont(&m_fontBold);

        }
    }

    // ✅ [4] 상태 STATIC 컨트롤 위치 저장 + Subclass
    for (int i = 0; i < PANEL_COUNT; ++i)
    {
        for (int j = 0; j < ITEM_DETAIL_COUNT; ++j)
        {
            UINT ctrlID = DETAIL_STATUS_ID[i][j];
            CWnd* pWnd = GetDlgItem(ctrlID);

            if (!pWnd || !::IsWindow(pWnd->GetSafeHwnd()))
            {
                CString msg;
                msg.Format(_T("❌ GetDlgItem 실패: i=%d, j=%d, id=%d"), i, j, ctrlID);
                AfxMessageBox(msg);
                continue;
            }

            if (!m_detailStatusCtrls[i][j].SubclassDlgItem(ctrlID, this))
            {
                CString msg;
                msg.Format(_T("❌ SubclassDlgItem 실패: i=%d, j=%d, id=%d"), i, j, ctrlID);
                AfxMessageBox(msg);
                continue;
            }

            // 위치 저장
            pWnd->GetWindowRect(&m_detailRects[i][j]);
            ScreenToClient(&m_detailRects[i][j]);

            // 폰트 적용
            m_detailStatusCtrls[i][j].SetFont(&m_sharedFont);
            m_textColors[i][j] = RGB(0, 0, 0); // 기본 검정

         //   m_detailStatusCtrls[i][j].SetShouldBlink(FALSE);
          //  m_detailStatusCtrls[i][j].SetBlinkState(FALSE);  // 이 줄도 추가
        }
    }

    CRect initRect;
    GetClientRect(&initRect);
    m_baseSize = initRect.Size();  // 기준 크기 저장

    // ✅ 상단 날짜/시간 표시
    CTime now = CTime::GetCurrentTime();
    CString strTime = now.Format(_T("%Y-%m-%d %H:%M:%S"));
    SetDlgItemText(IDC_STATIC_DETAIL_DATETIME, strTime);
    // ✅ 볼드 폰트 적용
    CWnd* pTimeWnd = GetDlgItem(IDC_STATIC_DETAIL_DATETIME);
    if (pTimeWnd) pTimeWnd->SetFont(&m_fontBold);

 //   UpdateStatusFromDB();
 //   AnalyzeAndUpdateMainDlg();
    //CSQLiteManager mgr;
    CSQLiteManager& mgr = CSQLiteManager::GetInstance();
    CString dbPath = _T("D:\\Project\\TheOneEco\\MFCApplication2\\panelData.db");
    if (!mgr.OpenDatabase(dbPath))
    {
        AfxMessageBox(_T("DB 열기 실패"));
        return FALSE;
    }
    sqlite3* db = mgr.GetDB();
    if (!db) {
        AfxMessageBox(L"DB 핸들이 NULL입니다.");
        return FALSE;
    }
 
    CString emsg;
    if (!LoadConfig(db, g_config, &emsg)) {
        if (emsg.IsEmpty()) emsg = L"[Config] 설정값 로드 실패";
        AfxMessageBox(emsg);
        return FALSE; // 또는 적절히 중단
    }
    emsg.Format(_T("VoltRef=%.1f\nLowDelta=%.1f\nLowLimit=%.1f\nUnderRef=%.1f"),
        g_config.VoltageRef,
        g_config.VoltageLowDelta,
        g_config.VoltageLowLimit,
        UnderVoltRef()); // 헬퍼 있으면
    AfxMessageBox(emsg);
    UpdatePanelRawDataDisplay();  // ✅ 상세정보판에 rawValues 표시용

    pCtrl = (CColorStatic*)GetDlgItem(IDC_STATIC_STATUS110);  // 리소스 ID는 예시입니다.
    ASSERT(pCtrl != nullptr);  // 이 줄이 어서션 걸릴 수 있는 부분
   // if (pCtrl)
   //     pCtrl->SetShouldBlink(false);

        // ✅ 원하는 다이얼로그 크기로 조정 (예: 1200x800)
    if (m_lastSize.cx > 0 && m_lastSize.cy > 0)
    {
        CRect winRect;
        GetWindowRect(&winRect);

        int x = winRect.left;
        int y = winRect.top;

        MoveWindow(x, y, m_lastSize.cx, m_lastSize.cy);
    }

    SetTimer(1, 1000, nullptr);  // ID=1, 500ms 간격

    return TRUE;
}

CString CDetailDialog::AnalyzePanelData(const PanelData& data)
{// DetailDialog.cpp 또는 별도 구현 파일
   
        const auto& values = data.rawValues;
        const bool doorOpen = data.doorOpen;

        CString result;

        // 1. 전압 상태 분석
        int zeroCount = 0, underCount = 0;
        if (values[0] == 0) zeroCount++; else if (values[0] < g_config.VoltageRef - g_config.VoltageLowDelta) underCount++;
        if (values[1] == 0) zeroCount++; else if (values[1] < g_config.VoltageRef - g_config.VoltageLowDelta) underCount++;
        if (values[2] == 0) zeroCount++; else if (values[2] < g_config.VoltageRef - g_config.VoltageLowDelta) underCount++;

        if (zeroCount == 3)
            result += _T("정전, ");
        else if (zeroCount > 0)
            result += _T("결상, ");
        else if (underCount > 0)
            result += _T("전압부족, ");
        else
            result += _T("통전, ");

        // 2. 온도 상태 분석
        bool isOverheat = false;
        for (int i = 3; i <= 5; ++i)
        {
            if (values[i] > g_config.HTempRef)
                isOverheat = true;
        }
        if (isOverheat)
            result += _T("과열, ");
        else if (values[6] > g_config.TmpHRiseRef || values[7] > g_config.TmpHRiseRef || values[8] > g_config.TmpHRiseRef)
            result += _T("급상승, ");
        else
            result += _T("정상, ");

        // 3. 습도
        result += (values[9] > g_config.HHumidityRef) ? _T("과습, ") : _T("정상, ");

        // 4. 작업 여부
        bool isAllOff = (zeroCount == 3);
        bool isWorkable = (isAllOff && doorOpen);
        result += isWorkable ? _T("작업중, ") : _T("정상, ");

        // 5. 도어
        result += doorOpen ? _T("개") : _T("폐");

        return result;
    
}

BOOL CDetailDialog::PreTranslateMessage(MSG* pMsg)
{
    if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_F4)
    {
        ShowWindow(SW_HIDE);  // 또는 DestroyWindow()
        return TRUE;
    }
    return CDialogEx::PreTranslateMessage(pMsg);
}


void CDetailDialog::ResizeControls()
{
    CRect clientRect;
    GetClientRect(&clientRect);
    GetClientRect(&clientRect);
    int clientWidth = clientRect.Width();
    int clientHeight = clientRect.Height();

    int baseWidth = m_baseSize.cx;
    int baseHeight = m_baseSize.cy;

  //  double ratioX = (double)clientRect.Width() / m_baseWidth;
  //  double ratioY = (double)clientRect.Height() / m_baseHeight;
    double ratioX = (baseWidth > 0) ? (double)clientWidth / baseWidth : 1.0;
    double ratioY = (baseHeight > 0) ? (double)clientHeight / baseHeight : 1.0;
    double scale = min(ratioX, ratioY);

    // ✅ 폰트 재생성
 /*   m_scaledFont.DeleteObject();
    int baseFontSize = 90;  // 9pt = 90
    int scaledFontSize = static_cast<int>(baseFontSize * scale);
    m_scaledFont.CreatePointFont(scaledFontSize, _T("맑은 고딕"));
    // ✅ 볼드 폰트 재생성
    m_scaledBoldFont.DeleteObject();
    baseFontSize = 9;  // 기준 pt
    int scaledPtSize = static_cast<int>(baseFontSize * scale);  // 비율 적용
    m_pBoldFont = CreateCustomFont(scaledPtSize, true);  // ⏫ 크기 조정됨
    m_scaledBoldFont.CreateFont(
        scaledFontSize / 10, 0, 0, 0,
        FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE, _T("맑은 고딕"));*/
    if (m_pBoldFont)
    {
        m_pBoldFont->DeleteObject();
        delete m_pBoldFont;
        m_pBoldFont = nullptr;
    }

    int basePtSize = 9;
    int scaledPtSize = static_cast<int>(basePtSize * scale);
    scaledPtSize = std::clamp(scaledPtSize, 8, 24);  // 너무 작거나 큰 경우 방지

    m_pBoldFont = CreateCustomFont(scaledPtSize, true);  // CommonUtil 함수 사용
    // ✅ [1] 상태 STATIC 컨트롤 위치 조정 및 폰트 적용
    for (int i = 0; i < PANEL_COUNT; ++i)
    {
        for (int j = 0; j < ITEM_DETAIL_COUNT; ++j)
        {
            CRect orig = m_detailRects[i][j];
            CRect newRect(
                (int)(orig.left * ratioX),
                (int)(orig.top * ratioY),
                (int)(orig.right * ratioX),
                (int)(orig.bottom * ratioY)
            );

            CWnd* pWnd = GetDlgItem(DETAIL_STATUS_ID[i][j]);
            if (pWnd && ::IsWindow(pWnd->GetSafeHwnd()))
            {
                pWnd->MoveWindow(newRect);
                pWnd->SetFont(m_pBoldFont);
                pWnd->Invalidate();
            }
        }
    }

    // ✅ [2] 배전반 제목 (SUBTITLE_DETAIL_ID)
    for (int i = 0; i < PANEL_COUNT; ++i)
    {
        CRect orig = m_titleRects[i];
        CRect newRect(
            (int)(orig.left * ratioX),
            (int)(orig.top * ratioY),
            (int)(orig.right * ratioX),
            (int)(orig.bottom * ratioY)
        );

        CWnd* pWnd = GetDlgItem(SUBTITLE_DETAIL_ID[i]);
        if (pWnd && ::IsWindow(pWnd->GetSafeHwnd()))
        {
            pWnd->MoveWindow(newRect);
            pWnd->SetFont(m_pBoldFont);
        }
    }

    // ✅ [3] 항목명 (ITEM_DETAIL_ID)
    for (int i = 0; i < ITEM_DETAIL_COUNT; ++i)
    {
        CRect orig = m_itemRects[i];
        CRect newRect(
            (int)(orig.left * ratioX),
            (int)(orig.top * ratioY),
            (int)(orig.right * ratioX),
            (int)(orig.bottom * ratioY)
        );

        CWnd* pWnd = GetDlgItem(ITEM_DETAIL_ID[i]);
        if (pWnd && ::IsWindow(pWnd->GetSafeHwnd()))
        {
            pWnd->MoveWindow(newRect);
            pWnd->SetFont(m_pBoldFont);
        }
    }

    // ✅ [4] 상단 날짜/시간
    {
        CRect orig = m_datetimeRect;
        CRect newRect(
            (int)(orig.left * ratioX),
            (int)(orig.top * ratioY),
            (int)(orig.right * ratioX),
            (int)(orig.bottom * ratioY)
        );

        CWnd* pWnd = GetDlgItem(IDC_STATIC_DETAIL_DATETIME);
        if (pWnd && ::IsWindow(pWnd->GetSafeHwnd()))
        {
            pWnd->MoveWindow(newRect);
            pWnd->SetFont(m_pBoldFont);
        }
    }
    // ✅ [5] 상단 제목
    CWnd* pTitle = GetDlgItem(IDC_STATIC_DETAILTITLE);
    if (pTitle && ::IsWindow(pTitle->GetSafeHwnd()))
    {
        CRect newRect;
        newRect.left = (int)(m_origDetailTitleRect.left * ratioX);
        newRect.top = (int)(m_origDetailTitleRect.top * ratioY);
        newRect.right = (int)(m_origDetailTitleRect.right * ratioX);
        newRect.bottom = (int)(m_origDetailTitleRect.bottom * ratioY);
        pTitle->MoveWindow(&newRect);
        pTitle->SetFont(m_pBoldFont);  // ⚠️ 이 줄이 꼭 있어야 폰트가 적용됨
    }
    Invalidate();       // 전체 영역 무효화
    UpdateWindow();     // 즉시 다시 그리기

}


void CDetailDialog::OnSize(UINT nType, int cx, int cy)
{
    CDialogEx::OnSize(nType, cx, cy);
    if (m_hWnd) {
        ResizeControls(); // 👈 꼭 필요!
    }
}

void CDetailDialog::AdjustControlLayout(int cx, int cy)
{
   
    CRect currentRect;
    GetClientRect(&currentRect);  // 현재 창 크기
    m_scaleX = (float)currentRect.Width() / m_baseRect.Width();
    m_scaleY = (float)currentRect.Height() / m_baseRect.Height();

     // 1. 데이터 값 STATIC_STATUS1D0 ~ 10D10 (110개)
     for (int i = 0; i < 110; ++i)
     {
         int id = IDC_STATIC_STATUS_BASE + i;
         MoveScaledCtrl(id, m_origRects[i], i); // font index 0~109
     }

     // 2. 항목명 STATIC_ITEM10 ~ STATIC_ITEM20 (11개)
     for (int i = 0; i < 11; ++i)
     {
         int id = IDC_STATIC_ITEM_BASE + i;
         MoveScaledCtrl(id, m_itemRects[i], 110 + i); // font index 110~120
     }

     // 3. 판넬 제목 SUBTITLE30 ~ SUBTITLE39 (10개)
     for (int i = 0; i < 10; ++i)
     {
         int id = IDC_SUBTITLE30 + i;
         MoveScaledCtrl(id, m_titleRects[i], 121 + i); // font index 121~130
     }

     // 4. DATETIME
     MoveScaledCtrl(IDC_STATIC_DETAIL_DATETIME, m_datetimeRect, 131); // font index 131
  
     // Title
     MoveScaledCtrl(IDC_STATIC, m_titleMainRect, 132);  // font index 132

}

void CDetailDialog::MoveScaledCtrl(int ctrlID, const CRect& orig, int fontIndex)
{
    CWnd* pCtrl = GetDlgItem(ctrlID);
    if (!pCtrl) return;

    // 원래 크기 계산
    int origWidth = orig.Width();
    int origHeight = orig.Height();

    // 새 위치 및 크기 계산 (좌표 * 스케일)
    CRect scaled;
    scaled.left = static_cast<int>(orig.left * m_scaleX);
    scaled.top = static_cast<int>(orig.top * m_scaleY);
    scaled.right = scaled.left + static_cast<int>(origWidth * m_scaleX);
    scaled.bottom = scaled.top + static_cast<int>(origHeight * m_scaleY);
    TRACE(_T("Ctrl %d 위치: (%d,%d,%d,%d)\n"), ctrlID,
        scaled.left, scaled.top, scaled.right, scaled.bottom);
    // 크기 이상 방어
    if (scaled.Width() <= 0 || scaled.Height() <= 0) {
        TRACE(_T(" 무시됨: 크기 오류 (width=%d, height=%d)\n"),
            scaled.Width(), scaled.Height());
        return;
    }

    // 컨트롤 이동
    pCtrl->MoveWindow(&scaled);
    pCtrl->Invalidate();
    pCtrl->UpdateWindow();

    // 폰트 크기 계산 (비율 기반)
    int fontSize = static_cast<int>(scaled.Height() * 0.6 / m_scaleY);
    if (fontSize < 8) fontSize = 8;

    // 항목명(STATIC_ITEM10~20) 및 SUBTITLE30~39은 한 단계 작게
    if (fontIndex >= 110 && fontIndex <= 130)
    {
        fontSize -= 2;  //  한 단계 작게
        if (fontSize < 8) fontSize = 8;
    }

    if (fontSize > 20) fontSize = 20;

    // 폰트 재생성
    m_ctrlFonts[fontIndex].DeleteObject();
    m_ctrlFonts[fontIndex].CreatePointFont(fontSize * 10, _T("맑은 고딕"));

    // 폰트 적용
    pCtrl->SetFont(&m_ctrlFonts[fontIndex]);
}
void CDetailDialog::InitCustomFont()
{
    LOGFONT lf = {};
    _tcscpy_s(lf.lfFaceName, _T("맑은 고딕"));
    lf.lfEscapement = 0;
    lf.lfOrientation = 0;
    lf.lfCharSet = HANGEUL_CHARSET;

    // 보통
   /* lf.lfHeight = -14;
    lf.lfWeight = FW_NORMAL;
    m_fontNormal.CreateFontIndirect(&lf);*/

    // 볼드
   lf.lfWeight = FW_BOLD;
   if (m_fontBold.GetSafeHandle())
        m_fontBold.DeleteObject();  
    m_fontBold.CreateFontIndirect(&lf);

    // 작고 보통
    lf.lfHeight = -12;
    lf.lfWeight = FW_NORMAL;
    if (m_fontSmall.GetSafeHandle())
        m_fontSmall.DeleteObject();
    m_fontSmall.CreateFontIndirect(&lf);
}

void CDetailDialog::ApplyItemFonts()
{
    // 볼드 폰트 적용할 항목들
    std::vector<int> boldItemIDs = {
        IDC_STATIC_ITEM10, // L1 전압
        IDC_STATIC_ITEM11, // L2 전압
        IDC_STATIC_ITEM12, // L3 전압
        IDC_STATIC_ITEM13, // L3 온도
        IDC_STATIC_ITEM14, // L3 온도
        IDC_STATIC_ITEM15, // L3 온도
        IDC_STATIC_ITEM19  // 습도
    };
    // 작고 보통 글꼴로 할 항목 (온도상승율)
    std::vector<int> smallIDs = {
        IDC_STATIC_ITEM16, IDC_STATIC_ITEM17, IDC_STATIC_ITEM18, // L1~L3 온도상승율
        IDC_STATIC_ITEM20  // 배전반내 온도
    };
    // 노멀 폰트 적용할 항목들
 /*   std::vector<int> normalItemIDs = {
        IDC_STATIC_ITEM16, // L1 온도 상승율
        IDC_STATIC_ITEM17, // L2 온도 상승율
        IDC_STATIC_ITEM18, // L3 온도 상승율
        IDC_STATIC_ITEM20 // 배전반 내부 온도
    };*/

    for (int id : boldItemIDs)
    {
        CWnd* pCtrl = GetDlgItem(id);
        if (pCtrl) pCtrl->SetFont(&m_fontBold);
    }
    for (int id : smallIDs)
    {
        if (CWnd* pCtrl = GetDlgItem(id))
            pCtrl->SetFont(&m_fontSmall);
    }
    /*for (int id : normalItemIDs)
    {
        CWnd* pCtrl = GetDlgItem(id);
        if (pCtrl) pCtrl->SetFont(&m_fontNormal);
    }*/
}

void CDetailDialog::RecreateFonts(float scale)
{
    // 기존 삭제
    if (m_fontBold.GetSafeHandle()) m_fontBold.DeleteObject();
    if (m_fontSmall.GetSafeHandle()) m_fontSmall.DeleteObject();
    if (m_fontNormal.GetSafeHandle()) m_fontNormal.DeleteObject();

    LOGFONT lf = {};
    _tcscpy_s(lf.lfFaceName, _T("맑은 고딕"));
    lf.lfCharSet = HANGEUL_CHARSET;

    // 노말
    lf.lfHeight = static_cast<LONG>(-14 * scale);
    lf.lfWeight = FW_NORMAL;
    m_fontNormal.CreateFontIndirect(&lf);

    // 볼드
    lf.lfWeight = FW_BOLD;
    m_fontBold.CreateFontIndirect(&lf);

    // 작은 글씨
    lf.lfHeight = static_cast<LONG>(-12 * scale);
    lf.lfWeight = FW_NORMAL;
    m_fontSmall.CreateFontIndirect(&lf);
}


void CDetailDialog::SetPanelStatus(CStatic& ctrl, StatusType status)
{
    if (status < 0 || status >= STATUS_COUNT)
    {
        TRACE(_T("⚠️ 잘못된 status 인덱스: %d\n"), status);
        if (::IsWindow(ctrl.GetSafeHwnd()))
            ctrl.SetWindowText(_T("오류"));
        return;
    }

    const auto it = g_statusControlStyleMap.find(static_cast<int>(status));
    if (it != g_statusControlStyleMap.end())
    {
        const StatusStyle& style = it->second;
        if (::IsWindow(ctrl.GetSafeHwnd()))
        {
            ctrl.SetWindowText(style.text);
            ctrl.Invalidate(); // 색상 적용을 위해 강제 리페인트
        }
    }
    else
    {
        TRACE(_T("⛔ 알 수 없는 상태 스타일입니다: %d\n"), status);
    }
}


CString CDetailDialog::GetPanelStatusDetail(const std::vector<double>& data)
{
    CString result;

    double V1 = data[0], V2 = data[1], V3 = data[2];
    CString voltageStatus;
    if (V1 == 0 && V2 == 0 && V3 == 0)
        voltageStatus = _T("정전");
    else if (V1 == 0 || V2 == 0 || V3 == 0)
        voltageStatus = _T("결상");
    else if (V1 < g_config.VoltageRef - g_config.VoltageLowDelta && V2 < g_config.VoltageRef - g_config.VoltageLowDelta && V3 < g_config.VoltageRef - g_config.VoltageLowDelta)
        voltageStatus = _T("부족전압");
    else
        voltageStatus = _T("통전");

    double T1 = data[3], T2 = data[4], T3 = data[5];
    CString tempStatus = (T1 > g_config.HTempRef || T2 > g_config.HTempRef || T3 > g_config.HTempRef) ? _T("과열") : _T("정상");

    double R1 = data[6], R2 = data[7], R3 = data[8];
    CString riseStatus = (R1 > g_config.TmpHRiseRef || R2 > g_config.TmpHRiseRef || R3 > g_config.TmpHRiseRef) ? _T("급상승") : _T("정상");

    double humidity = data[9];
    CString humidityStatus = (humidity > g_config.HHumidityRef) ? _T("과습") : _T("정상");

    double inTemp = data[10];
    CString inTempStatus = (inTemp > g_config.InTmpRef) ? _T("고온") : _T("정상");

    result.Format(_T("전압:%s, 온도:%s, 상승율:%s, 습도:%s, 내온도:%s"),
        voltageStatus, tempStatus, riseStatus, humidityStatus, inTempStatus);

    return result;
}

CString CDetailDialog::GetFinalPanelStatus(const std::array<StatusType, ITEM_DETAIL_COUNT>& values)
{
    // data[0~2] : 전압 L1, L2, L3
    for (int i = 0; i < 3; ++i)
    {
        if (values[i] <= g_config.VoltageLowLimit)
            return _T("주의: 전압 부족");
    }

    // data[3~5] : 온도 L1, L2, L3
    for (int i = 3; i < 6; ++i)
    {
        if (values[i] > g_config.HTempRef)
            return _T("주의: 과열");
    }

    // data[6~8] : 온도 상승률
    for (int i = 6; i < 9; ++i)
    {
        if (values[i] > g_config.TmpHRiseRef)
            return _T("주의: 온도 급상승");
    }

    // data[9] : 습도
    if (values[9] > g_config.HHumidityRef)
        return _T("주의: 과습");

    // data[10] : 내부 온도
    if (values[10] > g_config.InTmpRef)
        return _T("주의: 내부 고온");

    return _T("정상");
}
/*void CDetailDialog::UpdateStatusFromDB()
{
    TRACE(_T("✅ UpdateStatusFromDB() 진입\n"));  // ✅ [1] 함수 호출 여부 확인

    LoadAllPanelData();  // DB에서 데이터를 m_panelData 배열에 로딩

    // 패널 0번의 전압 데이터 테스트 출력
    CString msg;
    msg.Format(_T("패널 0 전압: L1=%.1f, L2=%.1f, L3=%.1f"),
        m_panelData[0].rawValues[0],
        m_panelData[0].rawValues[1],
        m_panelData[0].rawValues[2]);
    AfxMessageBox(msg);  // ✅ DB에서 전압 3개 제대로 가져오는지 확인

    for (int panel = 0; panel < PANEL_COUNT; ++panel)
    {
        CString result = GetFinalPanelStatus(m_panelData[panel].summaryStatus);
        m_panelData[panel].resultText = result;

        for (int item = 0; item < ITEM_DETAIL_COUNT; ++item)
        {
            StatusType type = m_panelData[panel].summaryStatus[item];
            m_detailStatusValues[panel][item] = type;

            CString key = StatusTypeToString(type);  // 🔹 이 줄 추가!

            if (type >= 0 && type < STATUS_COUNT)
            {
                const StatusStyle& style = g_statusControlStyleMap[type];
                // ✅ [2] 상태 스타일 매핑 확인
                TRACE(_T("▶ panel=%d, item=%d, type=%d, text=%s\n"),
                    panel, item, type, style.text);

                m_detailStatusCtrls[panel][item].SetWindowText(style.text);
                m_detailStatusCtrls[panel][item].SetBkColor(style.bgColor);
                m_detailStatusCtrls[panel][item].SetTextColor(style.textColor);

                m_detailStatic[panel][item].Invalidate();
                m_detailStatic[panel][item].UpdateWindow();
            }
            else
            {
                TRACE(_T("❌ 잘못된 StatusType: %d (%s)\n"), type, key);
                m_detailStatic[panel][item].SetWindowText(_T("미정"));
            }
        }
    }

    Invalidate();     // 다시 그리기
    UpdateWindow();   // 창 갱신
}
*/
void CDetailDialog::UpdateStatusFromDB()
{
    LoadAllPanelData();  // DB에서 m_panelData 배열에 raw data와 door 상태 로딩

    for (int panel = 0; panel < PANEL_COUNT; ++panel)
    {
        m_panelData[panel].resultText = GetFinalPanelStatus(m_panelData[panel].summaryStatus);
    }

    // ✅ 센서 값 표시 (새로 추가한 함수)
    UpdatePanelRawDataDisplay();
}

void CDetailDialog::UpdatePanelStatusDisplay(int panelIndex)
{
   // pCtrl->SetShouldBlink(false);

    if (panelIndex < 0 || panelIndex >= PANEL_COUNT)
        return;

    for (int itemIndex = 0; itemIndex < ITEM_DETAIL_COUNT; ++itemIndex)
    {
        StatusType status = m_panelData[panelIndex].summaryStatus[itemIndex];
        CString text = StatusTypeToString(status);

        m_detailStatusCtrls[panelIndex][itemIndex].SetWindowText(text);
    }

    Invalidate(); // 색상 적용은 OnCtlColor에서 처리됨
}



/*std::pair<std::array<StatusType, ITEM_DETAIL_COUNT>, CString> CDetailDialog::AnalyzePanelData(const PanelRawData& rawData)
{
    std::array<StatusType, ITEM_DETAIL_COUNT> statusArray;
    CStringArray resultTokens;

    // 0: 전압 상태 분석
    statusArray[0] = AnalyzeVoltage(rawData);
    resultTokens.Add(StatusTypeToString(statusArray[0]));

    // 1: 온도 상태 분석
    statusArray[1] = AnalyzeTemperature(rawData);
    resultTokens.Add(StatusTypeToString(statusArray[1]));

    // 2: 습도 상태 분석
    statusArray[2] = AnalyzeHumidity(rawData);
    resultTokens.Add(StatusTypeToString(statusArray[2]));

    // 3: 작업 상태 분석
    statusArray[3] = AnalyzeWorkStatus(rawData);
    resultTokens.Add(StatusTypeToString(statusArray[3]));

    // 4: 도어 상태 분석
    statusArray[4] = AnalyzeDoorStatus(rawData);
    resultTokens.Add(StatusTypeToString(statusArray[4]));

    // 나머지 상세 항목은 기본값으로 초기화
    for (int i = 5; i < ITEM_DETAIL_COUNT; ++i)
        statusArray[i] = STATUS_UNKNOWN;

    CString resultText = JoinCStringArray(resultTokens, _T(","));
    return std::make_pair(statusArray, resultText);
}*/

CMFCApplication2Dlg* CDetailDialog::GetMainDlg()
{
    CWnd* pMainWnd = AfxGetMainWnd();
    return dynamic_cast<CMFCApplication2Dlg*>(pMainWnd);
}

void CDetailDialog::AnalyzeAndUpdateMainDlg()
{
    for (int col = 0; col < PANEL_COUNT; ++col)
    {
        // ⬛ resultText 생성: 각 상태를 종합하여 텍스트 요약 생성
        CString result = GetFinalPanelStatus(m_panelData[col].summaryStatus);
        m_panelData[col].resultText = result;

        // ⬛ CMFCApplication2Dlg에 전달 (상황판에 표시될 데이터)
        CMFCApplication2Dlg* pMainDlg = GetMainDlg(); // 적절한 방식으로 가져와야 함
        if (pMainDlg)
        {
            pMainDlg->UpdatePanelStatus(col, m_panelData[col]);
        }
        CString dbg;
        dbg.Format(_T("Analyze: Panel %d result = %s"), col, result);
        OutputDebugString(dbg + _T("\n"));

    }
}

/*CString CDetailDialog::AnalyzePanelData(const std::vector<double>& values, bool doorOpen)
{
    // [0~2]: voltageL1~3, [3~5]: tempL1~3, [6~8]: TriseL1~3, [9]: humidity, [10]: panelInT
    StatusType voltageStatus = STATUS_NORMAL;
    StatusType tempStatus = STATUS_NORMAL;
    StatusType humidityStatus = STATUS_NORMAL;
    StatusType workStatus = STATUS_NORMAL;
    StatusType doorStatus = doorOpen ? STATUS_DOOR_OPEN : STATUS_DOOR_CLOSED;

    // 전압 판단
    int lossCount = 0, underCount = 0;
    for (int i = 0; i < 3; ++i)
    {
        double v = values[i];
        if (v == 0) lossCount++;
        else if (v < VoltageRef - 10) underCount++;
    }

    if (lossCount == 3)
        voltageStatus = STATUS_ALL_OFF;
    else if (underCount > 0)
    {
        if (values[0] < VoltageRef - 10) voltageStatus = STATUS_L1_UNDER;
        if (values[1] < VoltageRef - 10) voltageStatus = STATUS_L2_UNDER;
        if (values[2] < VoltageRef - 10) voltageStatus = STATUS_L3_UNDER;
    }

    // 온도 판단
    for (int i = 0; i < 3; ++i)
    {
        if (values[3 + i] > HTempRef)
        {
            switch (i)
            {
            case 0: tempStatus = STATUS_L1_OVERHEAT; break;
            case 1: tempStatus = STATUS_L2_OVERHEAT; break;
            case 2: tempStatus = STATUS_L3_OVERHEAT; break;
            }
        }
        else if (values[6 + i] > TmpHRiseRef)
        {
            switch (i)
            {
            case 0: tempStatus = STATUS_L1_RISE_FAST; break;
            case 1: tempStatus = STATUS_L2_RISE_FAST; break;
            case 2: tempStatus = STATUS_L3_RISE_FAST; break;
            }
            tempStatus = static_cast<StatusType>(STATUS_L1_OVERHEAT + i);
            break; // 우선순위 높으므로 즉시 결정
        }
        if (tempStatus == STATUS_NORMAL)
        {
            for (int i = 0; i < 3; ++i)
            {
                if (values[6 + i] > TmpHRiseRef)
                {
                    tempStatus = static_cast<StatusType>(STATUS_L1_RISE_FAST + i);
                    break;
                }
            }
        }
    }

    // 습도
    if (values[9] > HHumidityRef)
        humidityStatus = STATUS_HUMIDITY_HIGH;

    // 작업 중 여부: 정전 + 문 열림
    if (voltageStatus == STATUS_ALL_OFF && doorOpen)
        workStatus = STATUS_WORKING;

    // 기본: 정상
    if (voltageStatus == STATUS_NORMAL) voltageStatus = STATUS_NORMAL;
    if (tempStatus == STATUS_NORMAL && humidityStatus == STATUS_NORMAL && workStatus == STATUS_NORMAL)
        tempStatus = STATUS_NORMAL;

    // 최종 결과 조합
    CString result;
    result.Format(_T("%s, %s, %s, %s, %s"),
        StatusTypeToString(voltageStatus),
        StatusTypeToString(tempStatus),
        StatusTypeToString(humidityStatus),
        StatusTypeToString(workStatus),
        StatusTypeToString(doorStatus));

    return result;
}*/


std::vector<double> CDetailDialog::ParseSensorData(const CString& data)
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

CString CDetailDialog::EscapeSingleQuote(const CString& str)
{
    CString result = str;
    result.Replace(_T("'"), _T("''"));  // 작은따옴표 → 2개로 변경
    return result;
}

CString CDetailDialog::GenerateResultText(const PanelData& data)
{
    CStringList resultList;

    // ① 전압 판단
    bool isPowerOn = (data.summaryStatus[0] > g_config.VoltageRef && data.summaryStatus[1] > g_config.VoltageRef && data.summaryStatus[2] > g_config.VoltageRef);
    if (!isPowerOn)
    {
        if (data.summaryStatus[0] == 0 || data.summaryStatus[1] == 0 || data.summaryStatus[2] == 0)
            resultList.AddTail(_T("정전"));
        else if (data.summaryStatus[0] < g_config.VoltageRef - g_config.VoltageLowDelta || data.summaryStatus[1] < g_config.VoltageRef - g_config.VoltageLowDelta || data.summaryStatus[2] < g_config.VoltageRef - g_config.VoltageLowDelta)
            resultList.AddTail(_T("전압부족"));
        else
            resultList.AddTail(_T("결상"));
    }
    else
    {
        resultList.AddTail(_T("통전"));
    }

    // ② 온도 판단
    bool overheat = (data.summaryStatus[3] > g_config.HTempRef || data.summaryStatus[4] > g_config.HTempRef || data.summaryStatus[5] > g_config.HTempRef);
    bool rapidRise = (data.summaryStatus[6] > g_config.TmpHRiseRef || data.summaryStatus[7] > g_config.TmpHRiseRef || data.summaryStatus[8] > g_config.TmpHRiseRef);
    if (overheat)
        resultList.AddTail(_T("과열"));
    else if (rapidRise)
        resultList.AddTail(_T("급상승"));
    else
        resultList.AddTail(_T("정상"));

    // ③ 습도 판단
    if (data.summaryStatus[9] > g_config.HHumidityRef)
        resultList.AddTail(_T("과습"));
    else
        resultList.AddTail(_T("정상"));

    // ④ 작업 여부 (정전이면서 도어 개방이면 작업중)
    if (!isPowerOn && data.doorOpen)
        resultList.AddTail(_T("작업중"));
    else
        resultList.AddTail(_T("정상"));

    // ⑤ 도어 상태
    resultList.AddTail(data.doorOpen ? _T("개") : _T("폐"));

    // resultText 구성
    CString resultText;
    POSITION pos = resultList.GetHeadPosition();
    while (pos)
    {
        resultText += resultList.GetNext(pos);
        if (pos) resultText += _T(", ");
    }

    return resultText;
}


void CDetailDialog::OnTimer(UINT_PTR nIDEvent)
{
    // TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
    if (nIDEvent == TIMER_ANALYZE)
    {
        LoadAllPanelData();         // ① DB에서 rawData 로드
        AnalyzeAndUpdateMainDlg();  // ② 분석 후 MainDlg에 전달
    }
    
   
    CDialogEx::OnTimer(nIDEvent);
}

/*const std::array<PanelData, 10>& CDetailDialog::GetPanelData() const
{
    return m_panelData;
}
*/
void CDetailDialog::DisplayPanelData(int panelIndex, const PanelData& data)
{
        for (int item = 0; item < ITEM_DETAIL_COUNT; ++item)
        {
            StatusType status = data.summaryStatus[item];
            CString text = StatusTypeToString(status);
            COLORREF color = StatusTypeToColor(status);

            m_detailStatusCtrls[panelIndex][item].SetWindowText(text);
            SetStaticColor(&m_detailStatusCtrls[panelIndex][item], color);
        }
}

HBRUSH CDetailDialog::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    if (nCtlColor == CTLCOLOR_STATIC)
    {
        for (int i = 0; i < PANEL_COUNT; ++i)
        {
            for (int j = 0; j < ITEM_DETAIL_COUNT; ++j)
            {
                if (pWnd->GetSafeHwnd() == m_detailStatusCtrls[i][j].GetSafeHwnd())
                {
                  //  COLORREF textColor = m_textColors[i][j];
                    pDC->SetBkMode(TRANSPARENT);
                    pDC->SetTextColor(m_textColors[i][j]);  // ✅ 텍스트 색상만 지정
                  //  static CBrush whiteBrush(RGB(255, 255, 255));  // 공유 브러시

                    return (HBRUSH)::GetStockObject(NULL_BRUSH);  // 배경 없음
                }
            }
        }
    }

    return CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
}

void CDetailDialog::OnDestroy()
{
    CRect rect;
    GetWindowRect(&rect);
    m_lastSize = rect.Size();

    if (m_pBoldFont)
    {
        delete m_pBoldFont;
        m_pBoldFont = nullptr;
    }

    CDialogEx::OnDestroy();
}

void CDetailDialog::PostNcDestroy()
{
    CDialogEx::PostNcDestroy();
    /*CWnd* pParent = GetParent();
    if (pParent && ::IsWindow(pParent->GetSafeHwnd()))
    {
        ::PostMessage(pParent->GetSafeHwnd(), WM_USER + 1, 0, 0);
    }*/

    delete this;  // 반드시 마지막에 호출
}




