
// MFCApplication2Dlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "StatusDefs.h"
#include "MFCApplication2.h"
#include "MFCApplication2Dlg.h"
#include "afxdialogex.h"
#include "DetailDialog.h"
#include "CommonUtil.h"
#include "resource.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()

enum TopItemIndex {
	TOP_DATETIME = 0,
	TOP_TITLE,
	TOP_DB_BUTTON,
	TOP_DETAIL_BUTTON
};

// CMFCApplication2Dlg 대화 상자
CMFCApplication2Dlg::CMFCApplication2Dlg(CWnd* pParent /*=nullptr*/)
 : CDialogEx(IDD_MFCAPPLICATION2_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	//InitializeStatusStyleMap();
}

CMFCApplication2Dlg::~CMFCApplication2Dlg()
{
	if (m_pdetailDialog)
	{
		delete m_pdetailDialog;
		m_pdetailDialog = nullptr;
	}
}

void CMFCApplication2Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	// 항목 라벨 (세로)
	for (int row = 0; row < 5; ++row)
	{
		//DDX_Control(pDX, IDC_STATICITEM0 + row, m_staticItemLabel[row]);
	}

	// 배전반 제목 (가로)
	for (int col = 0; col < 10; ++col)
	{
		//DDX_Control(pDX, IDC_STATICSUBTITLE20 + col, m_staticSubtitle[col]);
	}

	// 상태 STATIC 텍스트 (항목 × 패널)
	for (int col = 0; col < 10; ++col)
	{
		for (int row = 0; row < 5; ++row)
		{
		//	DDX_Control(pDX, m_statusIDs[row][col], m_staticStatus[row][col]);
		}
	}

	//DDX_Control(pDX, IDC_BUTTON_SQLITE, m_btnSQLite);
	//DDX_Control(pDX, IDC_BUTTON_DETAIL, m_btnDetail);
	DDX_Control(pDX, IDC_STATIC_DATETIME, m_staticDateTime);


}

BEGIN_MESSAGE_MAP(CMFCApplication2Dlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_TIMER()
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BUTTON_DETAIL, &CMFCApplication2Dlg::OnBnClickedButtonDetail)
	ON_BN_CLICKED(IDC_BUTTON_SQLITE, &CMFCApplication2Dlg::OnBnClickedButtonSqlite)
	ON_MESSAGE(WM_USER + 1, &CMFCApplication2Dlg::OnDetailDialogClosed)
END_MESSAGE_MAP()

void CMFCApplication2Dlg::InitializeStatusIDs()
{
	int base = IDC_STATIC_STATUS11;
	for (int col = 0; col < 10; ++col)
	{
		for (int row = 0; row < 5; ++row)
		{
			int ctrlID = base + col * 5 + row;
			m_statusIDs[row][col] = ctrlID;
		}
	}
}


// CMFCApplication2Dlg 메시지 처리기

void CMFCApplication2Dlg::InitPanelStatusToNormal()
{
	for (int i = 0; i < PANEL_COUNT; ++i)
	{
		for (int j = 0; j < ITEM_COUNT; ++j)
		{
			StatusType type = STATUS_NORMAL; // 초기 상태 가정
			StatusStyle style = GetStatusStyle(type);
			m_staticStatus[i][j].SetBoldFont();  // ✅ 볼드 폰트 적용
			SetFont(&m_BoldFont);

			m_staticStatus[i][j].SetBkColor(style.bgColor);
			m_staticStatus[i][j].SetWindowText(StatusTypeToString(type));
		}
	}

	CString initialResultText = _T("통전, 정상, 정상, 작업중, 폐");

	for (int row = 0; row < PANEL_COUNT; ++row)
	{
		m_panelData[row].resultText = initialResultText;
		ApplyResultTextToPanel(row, initialResultText);
	}

	TRACE(_T("▶ 모든 패널 초기화 완료: 상태 = %s\n"), initialResultText);
}

void CMFCApplication2Dlg::InitPanelStatus()
{
	for (int row = 0; row < PANEL_COUNT; ++row)
	{
		for (int col = 0; col < ITEM_COUNT; ++col)
		{
			// 초기 상태는 모두 STATUS_NORMAL (정상)
			StatusType type = STATUS_NORMAL;
			const StatusStyle& style = GetStatusStyle(type);

			// 텍스트 및 색상 초기화
			m_staticStatus[row][col].SetWindowText(StatusTypeToString(type));
			m_staticStatus[row][col].SetBkColor(style.bgColor);
			m_staticStatus[row][col].SetTextColor(style.textColor);
			m_staticStatus[row][col].SetShouldBlink(false);
		}
	}
}


bool CMFCApplication2Dlg::IsBlinkTarget(StatusType type)
{
	
		switch (type)
		{
			// 점멸 대상 아님
			case STATUS_NORMAL:
			case STATUS_DOOR_CLOSED:
			//case STATUS_WORKABLE:      // 사용 안 한다면 제외
				return false;

			// 점멸 대상
			case STATUS_ALL_OFF:
			case STATUS_LOSS:
			case STATUS_UNDER:
			case STATUS_L1_UNDER:
			case STATUS_L2_UNDER:
			case STATUS_L3_UNDER:
			case STATUS_L1_LOSS:
			case STATUS_L2_LOSS:
			case STATUS_L3_LOSS:
			case STATUS_L1_OVERHEAT:
			case STATUS_L2_OVERHEAT:
			case STATUS_L3_OVERHEAT:
			case STATUS_L1_RISE_FAST:
			case STATUS_L2_RISE_FAST:
			case STATUS_L3_RISE_FAST:
			case STATUS_OVERHEAT:
			case STATUS_HUMIDITY_HIGH:
			case STATUS_WORKING:
			case STATUS_DOOR_OPEN:
				return true;

			// 정의되지 않은 상태는 점멸 안 함 (또는 true로 바꿔도 됨)
			default:
				return false;
		}
	
}

StatusType CMFCApplication2Dlg::GetStatusTypeFromText(const CString& text)
{
	for (const auto& pair : g_statusStyleMap)
	{
		if (pair.second.text == text)
			return pair.first;
	}
	return STATUS_UNDEFINED;
}

void CMFCApplication2Dlg::RefreshStatusBoard()
{
	if (!m_pSharedPanelData)
		return;

	for (int i = 0; i < PANEL_COUNT; ++i)
	{
		const CString& result = m_pSharedPanelData[i].resultText;
		ApplyResultTextToPanel(i, result);
	}
}

BOOL CMFCApplication2Dlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// ⬛ 시스템 메뉴에 "정보..." 메뉴 항목 추가
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		CString strAboutMenu;
		if (strAboutMenu.LoadString(IDS_ABOUTBOX) && !strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}
	
	m_brushNormal.CreateSolidBrush(RGB(240, 240, 240));  // 시스템 배경색과 유사

	InitializeStatusStyleMap();

	// ⬛ 아이콘 설정
	SetIcon(m_hIcon, TRUE);   // 큰 아이콘
	SetIcon(m_hIcon, FALSE);  // 작은 아이콘

	// ⬛ 기준 다이얼로그 크기 저장 (비율 계산용)
	CRect clientRect;
	GetClientRect(&clientRect);
	m_baseWidth = clientRect.Width();
	m_baseHeight = clientRect.Height();

	// ⬛ 공통 폰트 생성
	m_sharedFont.DeleteObject();
	m_sharedFont.CreatePointFont(90, _T("맑은 고딕"));

	// ⬛ 상태 스타일 및 브러시 초기화


	// ✅ [1] 상단 컨트롤 위치 저장 (시간, 타이틀, 버튼들)
	int topIDs[4] = { IDC_STATIC_DATETIME, IDC_STATIC_TITLE, IDC_BUTTON_SQLITE, IDC_BUTTON_DETAIL };
	for (int i = 0; i < 4; ++i)
	{
		CWnd* pWnd = GetDlgItem(topIDs[i]);
		if (pWnd)
		{
			pWnd->GetWindowRect(&m_origTopRects[i]);
			ScreenToClient(&m_origTopRects[i]);
		}
	}

	// ✅ [2] 항목명 (세로 라벨: 전압~도어)
	for (int j = 0; j < ITEM_COUNT; ++j)
	{
		int ctrlID = ITEM_ID[j];
		CWnd* pWnd = GetDlgItem(ctrlID);
		if (pWnd)
		{
			pWnd->GetWindowRect(&m_origItemRects[j]);
			ScreenToClient(&m_origItemRects[j]);
		}
	}

	// ✅ [3] 배전반 제목 (SUBTITLE20~29)
	for (int i = 0; i < PANEL_COUNT; ++i)
	{
		int ctrlID = SUBTITLE_ID[i];
		CWnd* pWnd = GetDlgItem(ctrlID);
		if (pWnd)
		{
			pWnd->GetWindowRect(&m_origSubTitleRects[i]);
			ScreenToClient(&m_origSubTitleRects[i]);
		}
	}

	// ✅ [4] 배전반 상태 STATIC 컨트롤 (STATUS11~105)
	for (int i = 0; i < PANEL_COUNT; ++i)
	{
		for (int j = 0; j < ITEM_COUNT; ++j)
		{
			int ctrlID = STATUS_ID[i][j];
			CWnd* pWnd = GetDlgItem(ctrlID);
			if (pWnd)
			{
				pWnd->GetWindowRect(&m_origRects[i][j]);
				ScreenToClient(&m_origRects[i][j]);
			}
		}
	}

	// ⬛ 상태판 좌측 제목 TRACE (디버깅 용도)
	for (int col = 0; col < 10; ++col)
	{
		HWND hWnd = m_staticSubtitle[col].GetSafeHwnd();
		TRACE(_T("Subtitle[%d] HWND: %p\n"), col, hWnd);
	}

	// ⬛ 상단 날짜/시간 텍스트 설정
	CTime now = CTime::GetCurrentTime();
	CString strTime = now.Format(_T("%Y-%m-%d %H:%M:%S"));
	m_staticDateTime.SetWindowText(strTime);

	for (int i = 0; i < PANEL_COUNT; ++i)
	{
		for (int j = 0; j < ITEM_COUNT; ++j)
		{
			UINT ctrlID = STATUS_ID[i][j];
			CWnd* pWnd = GetDlgItem(ctrlID);

			if (!pWnd || !::IsWindow(pWnd->GetSafeHwnd()))
			{
				CString msg;
				msg.Format(_T("❌ GetDlgItem 실패: i=%d, j=%d, id=%d"), i, j, ctrlID);
				AfxMessageBox(msg);  // 여기까지는 ASSERT 발생 안 함
				continue;
			}
			if (!m_staticStatus[i][j].SubclassDlgItem(ctrlID, this))
			{
					CString msg;
					msg.Format(_T("❌ SubclassDlgItem 실패: i=%d, j=%d, id=%d"), i, j, ctrlID);
					AfxMessageBox(msg);			
			}
			else
			{
				TRACE(_T("✅ SubclassDlgItem 성공: i=%d, j=%d, id=%d\n"), i, j, ctrlID);
			}
			StatusType type = STATUS_NORMAL;  // 초기 상태를 "정상"으로 가정
			const StatusStyle& style = GetStatusStyle(type);

			m_staticStatus[i][j].SetWindowText(StatusTypeToString(type));
			m_staticStatus[i][j].SetBkColor(style.bgColor);
			//m_staticStatus[i][j].SetShouldBlink(false);
		}
	}
	
	InitPanelStatusToNormal();  // ✅ 여기서 먼저 초기화

	CRect initRect;
	GetClientRect(&initRect);
	m_baseSize = initRect.Size();  // 기준 크기 저장


	// ⬛ 점멸 및 시계 타이머 설정
	SetTimer(TIMER_DISPLAY, 1000, nullptr);  // 1초 주기 시계 갱신
	SetTimer(TIMER_BLINK, 500, nullptr);  // 500ms 간격으로 점멸

	InitializeStatusIDs();  //  이 한 줄만 추가

	return TRUE; // TRUE 반환 시 포커스를 시스템이 자동 설정
}

BOOL CMFCApplication2Dlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_F4)
	{
		if (m_pDetailDlg && ::IsWindow(m_pDetailDlg->GetSafeHwnd()))
		{
			// 👉 상세정보창이 열려 있으면 닫는다
			m_lastDetailSize = m_pDetailDlg->m_lastSize;  // ✅ 현재 크기 저장
			m_pDetailDlg->DestroyWindow();  // 이때 PostNcDestroy()에서 delete this;
			m_pDetailDlg = nullptr;
		}
		else
		{
			// 👉 상세정보창이 없으면 연다
			m_pDetailDlg = new CDetailDialog(this);

			// 전체 화면 크기
			int screenW = ::GetSystemMetrics(SM_CXSCREEN);
			int screenH = ::GetSystemMetrics(SM_CYSCREEN);

			// 클라이언트 영역이 전체화면이 되도록 보정
			RECT rc = { 0, 0, screenW, screenH };
			DWORD style = WS_OVERLAPPEDWINDOW;
			DWORD exStyle = WS_EX_APPWINDOW;
			::AdjustWindowRectEx(&rc, style, FALSE, exStyle);

			// 다이얼로그에 크기 정보 전달
			m_pDetailDlg->m_lastSize = CSize(rc.right - rc.left, rc.bottom - rc.top);

			// 다이얼로그 생성
			m_pDetailDlg->Create(IDD_DETAIL_DIALOG1, this);

			// 보정된 위치/크기로 설정
			m_pDetailDlg->SetWindowPos(
				nullptr,
				rc.left, rc.top,
				rc.right - rc.left,
				rc.bottom - rc.top,
				SWP_NOZORDER | SWP_NOACTIVATE
			);

			m_pDetailDlg->ShowWindow(SW_SHOW);
		}
		
		return TRUE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}

void CMFCApplication2Dlg::OnToggleDetailDialog()
{
	if (m_pDetailDlg && ::IsWindow(m_pDetailDlg->GetSafeHwnd()))
	{
		// 이미 열려 있으면 닫기
		m_pDetailDlg->DestroyWindow();
		delete m_pDetailDlg;
		m_pDetailDlg = nullptr;
	}
	else
	{
		// 새로 열기
		m_pDetailDlg = new CDetailDialog();
		m_pDetailDlg->Create(IDD_DETAIL_DIALOG1, this);  // 모달이 아닌 modeless
		m_pDetailDlg->ShowWindow(SW_SHOW);
	}
}



void CMFCApplication2Dlg::SetStatus(int panelIndex, int itemIndex, StatusType status)
{
	if (panelIndex < 0 || panelIndex >= PANEL_COUNT || itemIndex < 0 || itemIndex >= ITEM_COUNT)
		return;

	UINT ctrlId = STATUS_ID[panelIndex][itemIndex];
	CColorStatic* pCtrl = (CColorStatic*)GetDlgItem(ctrlId);
	if (pCtrl)
	{
		const StatusStyle& style = g_statusStyleMap[status];
		pCtrl->SetWindowText(StatusTypeToString(status));
		pCtrl->SetBkColor(style.bgColor);
		pCtrl->SetTextColor(style.textColor);
	}
}

void CMFCApplication2Dlg::ApplyResultTextToPanel(int panelIndex, const CString& resultText)
{
	if (panelIndex < 0 || panelIndex >= PANEL_COUNT)
		return;

	CStringArray tokens;
	CString temp = resultText;
	int pos = 0;

	// CSV 파싱: "정전, 과열, 정전, 정상, 개"
	while ((pos = temp.Find(_T(","))) != -1)
	{
		CString token = temp.Left(pos).Trim();
		tokens.Add(token);
		temp = temp.Mid(pos + 1);
	}
	tokens.Add(temp.Trim()); // 마지막 항목 추가

	for (int itemIndex = 0; itemIndex < ITEM_COUNT && itemIndex < tokens.GetSize(); ++itemIndex)
	{
		const CString& text = tokens[itemIndex];

		int ctrlId = STATUS_ID[panelIndex][itemIndex];
		CColorStatic& ctrl = m_staticStatus[panelIndex][itemIndex];

		// 텍스트 → StatusType 변환
		StatusType type = StringToStatusType(text);

		// 통합된 방식으로 한 번에 스타일 적용 및 invalidate 처리
		ctrl.SetStatusType(type);

		// 텍스트도 업데이트 (style.text가 아닌 실제 DB의 상태 표시를 유지하려면)
		ctrl.SetWindowText(text);

		ATLTRACE(_T("✅ StringToStatus: panelIndex=%d, itemIndex=%d, type=%d\n"), panelIndex, itemIndex, type);
	
	}
}


void CMFCApplication2Dlg::ToggleBlinking()
{
	for (int row = 0; row < PANEL_COUNT; ++row)
	{
		for (int col = 0; col < ITEM_COUNT; ++col)
		{
			StatusType type = m_statusValues[row][col];

			// 점멸 대상 상태
			if (IsBlinkTarget(status))
			{
				m_blinkState[row][col] = !m_blinkState[row][col];
				m_staticStatus[row][col].ShowWindow(m_blinkState[row][col] ? SW_SHOW : SW_HIDE);
			}
			else
			{
				// 점멸 대상이 아니면 항상 표시
				m_staticStatus[row][col].ShowWindow(SW_SHOW);
				m_blinkState[row][col] = false;
			}
		}
	}
}

void CMFCApplication2Dlg::ResizeControls()
{
	ATLTRACE(_T("▶ ResizeControls called\n"));

	// 현재 클라이언트 크기 기준 비율 계산
	CRect clientRect;
	GetClientRect(&clientRect);

	int clientWidth = clientRect.Width();
	int clientHeight = clientRect.Height();

	int baseWidth = m_baseSize.cx;
	int baseHeight = m_baseSize.cy;

	double ratioX = (baseWidth > 0) ? (double)clientWidth / baseWidth : 1.0;
	double ratioY = (baseHeight > 0) ? (double)clientHeight / baseHeight : 1.0;


	ATLTRACE(_T("Client size: %d x %d | Base size: %d x %d\n"),
		clientRect.Width(), clientRect.Height(), m_baseWidth, m_baseHeight);
	ATLTRACE(_T("RatioX: %.3f, RatioY: %.3f\n"), ratioX, ratioY);

	// ===================== 폰트 스케일 적용 =====================
	LOGFONT lf = { 0 };
	m_scaledFont.DeleteObject();
	//int baseFontSize = 90;  // 9pt 기준 (단위: 1/10 pt)
	int baseFontSize = 9;  // 기본 폰트 크기 (pt)
	int scaledFontSize = static_cast<int>(baseFontSize * ratioY);
	// ✔️ 폰트 크기
//	lf.lfHeight = -MulDiv(scaledFontSize, GetDeviceCaps(::GetDC(NULL), LOGPIXELSY), 72);
	// pt → pixel 변환
	lf.lfHeight = -MulDiv(scaledFontSize, GetDeviceCaps(::GetDC(NULL), LOGPIXELSY), 72);
	

	lf.lfWeight = FW_BOLD;  // ✅ 볼드체 지정
	//m_scaledFont.CreatePointFont(scaledFontSize, _T("맑은 고딕"));
	// ✔️ 폰트 이름 지정
	_tcscpy_s(lf.lfFaceName, _T("맑은 고딕"));
	m_scaledFont.CreateFontIndirect(&lf);
	// ===================== STATUS 영역 =====================
	for (int i = 0; i < PANEL_COUNT; ++i)
	{
		for (int j = 0; j < ITEM_COUNT; ++j)
		{
			CWnd* pWnd = GetDlgItem(STATUS_ID[i][j]);
			if (pWnd)
			{
				TRACE(_T("SetFont to STATUS_ID[%d][%d]\n"), i, j);
				CRect origRect = m_origRects[i][j];
				CRect newRect(
					(int)(origRect.left * ratioX),
					(int)(origRect.top * ratioY),
					(int)(origRect.right * ratioX),
					(int)(origRect.bottom * ratioY));
				pWnd->MoveWindow(newRect);
				pWnd->SetFont(&m_scaledFont);
				pWnd->Invalidate();            // ✅ 적용된 내용 즉시 반영
			}
		}
	}

	// ===================== 서브타이틀 (배전반 번호) =====================
	for (int i = 0; i < PANEL_COUNT; ++i)
	{
		CWnd* pWnd = GetDlgItem(SUBTITLE_ID[i]);
		if (pWnd)
		{
			CRect origRect = m_origSubTitleRects[i];
			CRect newRect(
				(int)(origRect.left * ratioX),
				(int)(origRect.top * ratioY),
				(int)(origRect.right * ratioX),
				(int)(origRect.bottom * ratioY));
			pWnd->MoveWindow(newRect);
			pWnd->SetFont(&m_scaledFont);
		}
	}

	// ===================== 항목명 (항목 설명: 전압, 온도 등) =====================
	for (int j = 0; j < ITEM_COUNT; ++j)
	{
		CWnd* pWnd = GetDlgItem(ITEM_ID[j]);
		if (pWnd)
		{
			CRect origRect = m_origItemRects[j];
			CRect newRect(
				(int)(origRect.left * ratioX),
				(int)(origRect.top * ratioY),
				(int)(origRect.right * ratioX),
				(int)(origRect.bottom * ratioY));
			pWnd->MoveWindow(newRect);
			pWnd->SetFont(&m_scaledFont);
		}
	}

	// ===================== 상단 정보 영역 (날짜, 타이틀, 버튼 등) =====================
	const int topIDs[4] = { IDC_STATIC_DATETIME, IDC_STATIC_TITLE, IDC_BUTTON_SQLITE, IDC_BUTTON_DETAIL };

	for (int i = 0; i < 4; ++i)
	{
		CWnd* pWnd = GetDlgItem(topIDs[i]);
		if (pWnd)
		{
			CRect origRect = m_origTopRects[i];
			CRect newRect(
				(int)(origRect.left * ratioX),
				(int)(origRect.top * ratioY),
				(int)(origRect.right * ratioX),
				(int)(origRect.bottom * ratioY));
			pWnd->MoveWindow(newRect);
			pWnd->SetFont(&m_scaledFont);
		}
	}
}

void CMFCApplication2Dlg::UpdatePanelStatus(int panelNo, const PanelData& data)
{
	TRACE(_T("🔄 UpdatePanelStatus 호출됨: panel %d\n"), panelNo);
	StatusType newStatuses[ITEM_COUNT];

	// 1~5개 항목 상태 판단
	newStatuses[0] = DetermineVoltageStatusSimple(data);
	newStatuses[1] = DetermineTemperatureStatusSimple(data);
	newStatuses[2] = (data.humidity > g_config.HHumidityRef) ? STATUS_HUMIDITY_HIGH : STATUS_NORMAL;
	newStatuses[3] = DetermineWorkStatusSimple(data);
	newStatuses[4] = data.doorOpen ? STATUS_DOOR_OPEN : STATUS_DOOR_CLOSED;

	// 6. UI 갱신
	for (int item = 0; item < ITEM_COUNT; ++item)
	{
		StatusType newType = newStatuses[item];
		StatusType& oldType = m_statusValues[panelNo][item];
		//const StatusStyle& style = GetStatusStyle(newType); // 이 줄이 없거나 오류

		/*if (newType != oldType)
		{
			oldType = newType;
			m_statusText[panelNo][item] = StatusTypeToString(newType);
			m_staticStatus[panelNo][item].SetStatusType(newType);  // ✅ 핵심
		}
		else
		{
			// 💡 상태가 같더라도 화면이 초기화되지 않았을 수 있음 → 다시 한 번 적용
			m_staticStatus[panelNo][item].SetStatusType(newType);
		}*/
		HWND hwnd = m_staticStatus[panelNo][item].GetSafeHwnd();
		TRACE(_T("▶ STATIC[%d][%d] HWND = 0x%08X\n"), panelNo, item, hwnd);

		m_staticStatus[panelNo][item].SetStatusType(newStatuses[item]);
		m_staticStatus[panelNo][item].SetBlink(IsBlinkTarget(newStatuses[item]));
		//m_staticStatus[panelNo][item].SetBlink(IsBlinkTarget(newType));  // ✅ 점멸 여부 설정

	}
}


void CMFCApplication2Dlg::ParseAndDisplayResultText(int panelIndex, const CString& resultText)
{
	CStringArray tokens;
	if (resultText.IsEmpty()) {
		TRACE(_T("[경고] resultText가 비어 있습니다. 분석 불가\n"));
	}

	SplitCString(resultText, _T(","), tokens);  // 콤마 기준 분리

	for (int row = 0; row < ITEM_COUNT; ++row)
	{
		int ctrlId = STATUS_ID[panelIndex][row];  // ✅ 매핑 배열 사용

		CString text;
		if (row < tokens.GetSize())
		{
			text = tokens[row];
			text.Trim();
		}
		else
		{
			text = _T("정상");
		}

		// ✅ 점멸 여부
		m_blinkTarget[panelIndex][row] = (text != _T("정상") && text != _T("작업가능"));
		m_blinkVisible[panelIndex][row] = true;

		// ✅ 상태 적용 - 인덱스 순서 주의
		StatusType type = StringToStatusType(text);
		SetStatus(panelIndex, row, type);  // ✅ row가 첫 번째!
	}
}



void CMFCApplication2Dlg::UpdateFromDetailData()
{
	if (m_pDetailDialog == nullptr) return;

	//const auto& panelDataArray = m_pdetailDialog->GetPanelData();
	const PanelData* pData = m_pDetailDialog->GetPanelDataArray();  // ✅ OK
	for (int col = 0; col < PANEL_COUNT; ++col)
	{
		CString result = pData[col].resultText;  // ✅ 수정된 부분
		TRACE(_T("Panel %d resultText: %s\n"), col + 1, result);  // ✅ 여기에 찍히는지 확인
		UpdatePanelStatus(col, pData[col]);  // ✅ 직접 호출
		//UpdateSummaryStatusDisplay();  // 여기에서 호출
	}
}


void CMFCApplication2Dlg::ParseAndSetStatusValues(int panelIndex, const CString& resultText)
{
	TRACE(_T("▶ panel %d resultText = %s\n"), panelIndex + 1, resultText);
	CStringArray tokens;
	SplitCString(resultText, _T(","), tokens);  // 문자열을 콤마 기준으로 분리

	for (int i = 0; i < ITEM_COUNT; ++i)
	{
		CString token;
		if (i < tokens.GetSize())
		{
			token = tokens[i];
			token.Trim();
		}
		else
		{
			token = _T("정상");
		}

		StatusType status = StringToStatusType(token);  // 문자열 → enum 매핑
		m_statusValues[panelIndex][i] = status;         // [패널번호][항목] 형식

		TRACE(_T("  - item %d token = %s → status = %d\n"), i, token, status);

	}
}





void CMFCApplication2Dlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	if (!m_hWnd) return; // 창이 완전히 생성되기 전에는 무시

	// 현재 클라이언트 크기 가져오기
	CRect clientRect;
	GetClientRect(&clientRect);

	int clientWidth = clientRect.Width();
	int clientHeight = clientRect.Height();

	int baseWidth = m_baseSize.cx;
	int baseHeight = m_baseSize.cy;

	// 👉 ratioY 계산
	/*double ratioY = (baseHeight > 0) ? (double)clientHeight / baseHeight : 1.0;

	// ===================== 폰트 스케일 적용 =====================
	m_scaledFont.DeleteObject();

	LOGFONT lf = { 0 };
	int baseFontSize = 90;  // 9pt × 10
	int scaledFontSize = static_cast<int>(baseFontSize * ratioY);

	// 디바이스 DPI 기준 폰트 크기 계산
	lf.lfHeight = -MulDiv(scaledFontSize, GetDeviceCaps(::GetDC(NULL), LOGPIXELSY), 72);
	_tcscpy_s(lf.lfFaceName, _T("맑은 고딕"));
	lf.lfWeight = FW_BOLD;  // ✅ 볼드체 지정

	m_scaledFont.CreateFontIndirect(&lf);*/

	if (m_hWnd) {
		ResizeControls(); // 👈 꼭 필요!
	}
}

void CMFCApplication2Dlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CMFCApplication2Dlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}

}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CMFCApplication2Dlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CMFCApplication2Dlg::OnTimer(UINT_PTR nIDEvent)
{
	static bool bBlink = false;

	
	if (nIDEvent == TIMER_BLINK)
	{
		//ToggleBlinking();  // 점멸 상태 토글
		for (int row = 0; row < PANEL_COUNT; ++row)
		{
			for (int col = 0; col < ITEM_COUNT; ++col)
			{
				m_staticStatus[row][col].ToggleBlink(); // ⚠️ 개별 객체가 알아서 점멸 여부 판단
			}
		}
	}
	if (nIDEvent == TIMER_DISPLAY)
	{
		UpdateFromDetailData();
	}

	CDialogEx::OnTimer(nIDEvent);
}

HBRUSH CMFCApplication2Dlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_STATIC)
	{
		for (int i = 0; i < PANEL_COUNT; ++i)
		{
			for (int j = 0; j < ITEM_DETAIL_COUNT; ++j)
			{
				if (pWnd->GetSafeHwnd() == m_staticStatus[i][j].GetSafeHwnd())
				{
					StatusType type = m_statusValues[i][j];

					// 🔶 1. "알수없음" 또는 "미정" 상태는 무조건 회색 처리
					if (type == STATUS_UNDEFINED)
					{
						pDC->SetBkMode(OPAQUE);
						pDC->SetBkColor(GRAY_COLOR);
						pDC->SetTextColor(RGB(0, 0, 0));

						static CBrush grayBrush(GRAY_COLOR);
						return (HBRUSH)grayBrush.GetSafeHandle();
					}

					// 🔷 2. 나머지 상태는 스타일 맵에서 색상 설정
					auto it = g_statusStyleMap.find(type);
					if (it != g_statusStyleMap.end())
					{
						const StatusStyle& style = it->second;

						pDC->SetBkMode(OPAQUE);
						pDC->SetBkColor(style.bgColor);

						// ✅ 텍스트 깜빡임 처리
						if (style.shouldBlink && !m_isBlinkOn)
							pDC->SetTextColor(style.bgColor);  // 텍스트 안 보이게
						else
							pDC->SetTextColor(style.textColor);

						// 브러시 반환
						auto brushIt = g_statusBrushes.find(static_cast<int>(type));
						if (brushIt != g_statusBrushes.end())
						{
							return (HBRUSH)brushIt->second->GetSafeHandle();
						}
					}
					// 🔸 3. 스타일이 없는 경우 기본 설정
					pDC->SetBkMode(OPAQUE);
					pDC->SetBkColor(RGB(255, 255, 255)); // 흰색
					pDC->SetTextColor(RGB(0, 0, 0));
					static CBrush defaultBrush(RGB(255, 255, 255));
					return (HBRUSH)defaultBrush.GetSafeHandle();
				}
			}
		}
	}

	return CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
}


void CMFCApplication2Dlg::OnBnClickedButtonDetail()
{
	if (!m_pDetailDialog)
	{
		m_pDetailDialog = new CDetailDialog;

		if (!m_pDetailDialog->Create(IDD_DETAIL_DIALOG1, this))
		{
			AfxMessageBox(_T("상세정보 다이얼로그 생성 실패"));
			delete m_pDetailDialog;
			m_pDetailDialog = nullptr;
			return;
		}

		m_pDetailDialog->ShowWindow(SW_SHOW);
	}
	else
	{
		m_pDetailDialog->ShowWindow(SW_SHOW); // 이미 생성된 경우만 보이게
		m_pDetailDialog->SetForegroundWindow();
	}

	// ✅ 데이터 포인터 갱신
	const PanelData* src = m_pDetailDialog->GetPanelDataArray();
	if (src != nullptr)
	{
		memcpy(m_panelData, src, sizeof(PanelData) * PANEL_COUNT);
	}
	RefreshStatusBoard(); // 상황판 갱신
}

void CMFCApplication2Dlg::OnBnClickedButtonSqlite()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CSQLiteDialog dlg;
	if (dlg.DoModal() == IDOK)
	{
		AfxMessageBox(_T("SQLite 설정 완료"));
	}
}

LRESULT CMFCApplication2Dlg::OnDetailDialogClosed(WPARAM wParam, LPARAM lParam)
{
	TRACE(_T("✅ 상세정보 다이얼로그가 닫혔습니다\n"));
	m_pDetailDialog = nullptr;
	return 0; 
}



/*void CMFCApplication2Dlg::SplitCString(const CString& str, const CString& delimiter, CStringArray& outArray)
{
	int start = 0;
	int end = 0;
	while ((end = str.Find(delimiter, start)) != -1)
	{
		CString token = str.Mid(start, end - start).Trim();
		outArray.Add(token);
		start = end + delimiter.GetLength();
	}
	CString lastToken = str.Mid(start).Trim();
	if (!lastToken.IsEmpty())
		outArray.Add(lastToken);
}
*/
void CMFCApplication2Dlg::SetStatusStyle(int controlId, StatusType type)
{
	auto it = g_statusStyleMap.find(type);
	if (it != g_statusStyleMap.end())
	{
		const StatusStyle& style = it->second;

		CWnd* pWnd = GetDlgItem(controlId);
		if (pWnd != nullptr)
		{
			CColorStatic* pStatic = dynamic_cast<CColorStatic*>(pWnd);
			if (pStatic)
			{
				TRACE(_T("🎯 CColorStatic 캐스팅 성공: id=%d\n"), controlId);
				pStatic->SetText(style.text);
				pStatic->SetTextColor(style.textColor);
				pStatic->SetBkColor(style.bgColor);
				//pStatic->SetBlink(style.shouldBlink);
			}
			else
			{
				// fallback: 기본 텍스트만 설정
				TRACE(_T("⚠️ 캐스팅 실패: id=%d\n"), controlId);
				pWnd->SetWindowText(style.text);
			}
		}
	}
}


 

StatusType CMFCApplication2Dlg::StringToStatusType(const CString& text)
{
	for (const auto& pair : g_statusStyleMap)
	{
		if (pair.second.text == text)
			return pair.first;
	}
	return STATUS_UNDEFINED;
}


void CMFCApplication2Dlg::UpdateSummaryStatusDisplay()
{
	for (int i = 0; i < PANEL_COUNT; ++i)
	{
		for (int j = 0; j < ITEM_COUNT; ++j)
		{
			StatusType type = m_statusValues[i][j];  // ✅ 변경
			const StatusStyle& style = GetStatusStyle(type);
			m_staticStatus[i][j].SetWindowText(style.text);
			m_staticStatus[i][j].SetBkColor(style.bgColor);
			m_staticStatus[i][j].SetTextColor(style.textColor);
			TRACE(_T("[SetBkColor] panel=%d, item=%d, newColor=0x%06X\n"), i, j, style.bgColor);

			TRACE(_T("**UpdateSummaryStatusDisplay: panel %d, item %d = %s\n"),
				i, j, style.text);

		}
	}
}


bool CMFCApplication2Dlg::ShouldBlink(const StatusType statusArray[ITEM_COUNT])
{
	// 예외 조건: 정전 + 도어 열림 → 작업중 상태는 점멸 제외
	if (statusArray[0] == STATUS_ALL_OFF &&
		statusArray[4] == STATUS_DOOR_OPEN)
	{
		return false;
	}

	// 하나라도 STATUS_NORMAL이 아니면 점멸
	for (int i = 0; i < ITEM_COUNT; ++i)
	{
		if (statusArray[i] != STATUS_NORMAL)
			return true;
	}

	return false;
}

