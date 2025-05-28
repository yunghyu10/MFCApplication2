
// MFCApplication2Dlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "MFCApplication2.h"
#include "MFCApplication2Dlg.h"
#include "afxdialogex.h"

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


// CMFCApplication2Dlg 대화 상자



CMFCApplication2Dlg::CMFCApplication2Dlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_MFCAPPLICATION2_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CMFCApplication2Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	// 항목 라벨 (세로)
	for (int row = 0; row < 5; ++row)
	{
		DDX_Control(pDX, IDC_STATICITEM0 + row, m_staticItemLabel[row]);
	}

	// 배전반 제목 (가로)
	for (int col = 0; col < 10; ++col)
	{
		DDX_Control(pDX, IDC_STATICSUBTITLE20 + col, m_staticSubtitle[col]);
	}

	// 상태 STATIC 텍스트 (항목 × 패널)
	for (int row = 0; row < 5; ++row)
	{
		for (int col = 0; col < 10; ++col)
		{
			DDX_Control(pDX, m_statusIDs[row][col], m_staticStatus[row][col]);
		}
	}
}

BEGIN_MESSAGE_MAP(CMFCApplication2Dlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_TIMER()
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CMFCApplication2Dlg 메시지 처리기

BOOL CMFCApplication2Dlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.


	 // 폰트 생성
	m_sharedFont.DeleteObject();  // 기존 폰트 제거
	m_sharedFont.CreatePointFont(90, _T("맑은 고딕"));

	// 크기 재배치
	ResizeControls();


	// 상태별 텍스트 및 색상 정의 (예시)
	m_statusStyles[STATUS_ON] = { _T("통전"),    RGB(0, 255, 0) };
	m_statusStyles[STATUS_OFF] = { _T("정전"),    RGB(255, 165, 0) };
	m_statusStyles[STATUS_OVERHEAT] = { _T("과열"),    RGB(255, 0, 0) };
	m_statusStyles[STATUS_HUMIDITY] = { _T("과습"),    RGB(0, 0, 255) };
	m_statusStyles[STATUS_NORMAL] = { _T("정상"),    RGB(0, 255, 0) };
	m_statusStyles[STATUS_WORKING] = { _T("작업중"),  RGB(255, 255, 0) };
	m_statusStyles[STATUS_DOOROPEN] = { _T("도어개"),      RGB(180, 180, 180) };
	m_statusStyles[STATUS_DOORCLOSE] = { _T("도어폐"),      RGB(100, 100, 100) };

	for (int col = 0; col < 10; ++col)
	{
		HWND hWnd = m_staticSubtitle[col].GetSafeHwnd();
		TRACE(_T("Subtitle[%d] HWND: %p\n"), col, hWnd);
	}

	SetStatus(0, 4, STATUS_OFF);
	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CMFCApplication2Dlg::SetStatus(int row, int col, StatusType type)
{
	m_statusValues[row][col] = type;
	m_staticStatus[row][col].SetWindowText(m_statusStyles[type].text);
	m_staticStatus[row][col].Invalidate();
}

void CMFCApplication2Dlg::ToggleBlinking()
{
	for (int row = 0; row < 5; ++row)
	{
		for (int col = 0; col < 10; ++col)
		{
			StatusType type = m_statusValues[row][col];
			if (type == STATUS_OVERHEAT || type == STATUS_HUMIDITY || type == STATUS_WORKING)
			{
				m_blinkState[row][col] = !m_blinkState[row][col];
				m_staticStatus[row][col].ShowWindow(m_blinkState[row][col] ? SW_SHOW : SW_HIDE);
			}
		}
	}
}

void CMFCApplication2Dlg::ResizeControls()
{
	if (!::IsWindow(m_hWnd)) return;

	CRect rect;
	GetClientRect(&rect);
	int dlgW = rect.Width();
	int dlgH = rect.Height();

	int margin = 10;
	int titleHeight = dlgH * 0.1;        // 전체 높이의 10%
	int subtitleHeight = dlgH * 0.08;
	int labelWidth = dlgW * 0.12;
	int gridWidth = dlgW - labelWidth - margin * 2;
	int gridHeight = dlgH - titleHeight - subtitleHeight - margin * 3;
	int cellWidth = gridWidth / 10;
	int cellHeight = gridHeight / 5;

	//  폰트 크기 재계산
	int fontPoint = static_cast<int>(cellHeight * 1.5);  // 비례 폰트 크기
	fontPoint = max(80, min(200, fontPoint));  // 너무 작거나 크게 제한

	if (fontPoint != m_lastFontSize)
	{
		m_sharedFont.DeleteObject();
		m_sharedFont.CreatePointFont(fontPoint, _T("맑은 고딕"));
		m_lastFontSize = fontPoint;
	}

	// 타이틀 위치
	CStatic* pTitle = (CStatic*)GetDlgItem(IDC_STATIC_TITLE);
	if (pTitle && ::IsWindow(pTitle->GetSafeHwnd()))
	{
		pTitle->MoveWindow(margin, margin, dlgW - margin * 2, titleHeight);
		pTitle->SetFont(&m_sharedFont);
	}

	// 배전반 제목
	for (int col = 0; col < 10; ++col)
	{
		int x = labelWidth + margin + col * cellWidth;
		int y = titleHeight + margin;
		int width = cellWidth - 4;
		int height = subtitleHeight - 4;
	
		if (::IsWindow(m_staticSubtitle[col].GetSafeHwnd()))
		{
			m_staticSubtitle[col].MoveWindow(x, y, width, height);
			m_staticSubtitle[col].SetFont(&m_sharedFont);

		}
		else
		{
			TRACE("Subtitle col %d has no HWND!\n", col);
		}
		//m_staticSubtitle[col].MoveWindow(x, titleHeight + margin, cellWidth - 4, subtitleHeight - 4);
		//m_staticSubtitle[col].SetFont(&m_sharedFont);
	

	}

	// 항목명 + 상태값
	for (int row = 0; row < 5; ++row)
	{
		int y = titleHeight + subtitleHeight + margin * 2 + row * cellHeight;

		// 항목명
		if (::IsWindow(m_staticItemLabel[row].GetSafeHwnd()))
		{
			m_staticItemLabel[row].MoveWindow(margin, y, labelWidth - 4, cellHeight - 4);
			m_staticItemLabel[row].SetFont(&m_sharedFont);
		}
		else
		{
			TRACE(" m_staticItemLabel[%d] has no HWND!\n", row);
		}

		for (int col = 0; col < 10; ++col)
		{
			if (::IsWindow(m_staticItemLabel[row].GetSafeHwnd()))
			{
				int x = labelWidth + margin + col * cellWidth;
				m_staticStatus[row][col].MoveWindow(x, y, cellWidth - 4, cellHeight - 4);
				m_staticStatus[row][col].SetFont(&m_sharedFont);
			}
			else
			{
				TRACE(" m_staticItemLabel[%d] has no HWND!\n", row);
			}
		}
	}
}


void CMFCApplication2Dlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	ResizeControls();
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
	if (nIDEvent == 1) {
#ifdef _DEBUG
		m_bleScanner.GenerateFakeData();  // 디버그 모드에서만 호출
#endif

		auto list = m_bleScanner.GetLatestData();
		for (const auto& data : list) {
			m_db.InsertRawData(data.deviceName, data.macAddress, data.rawPayload, data.timestamp);
			// 리스트에 추가 표시
		}
	}
	CDialogEx::OnTimer(nIDEvent);
}

HBRUSH CMFCApplication2Dlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	for (int row = 0; row < 5; ++row)
	{
		for (int col = 0; col < 10; ++col)
		{
			if (pWnd->GetSafeHwnd() == m_staticStatus[row][col].GetSafeHwnd())
			{
				StatusType type = m_statusValues[row][col];
				pDC->SetBkColor(m_statusStyles[type].bgColor);
				pDC->SetTextColor(RGB(255, 255, 255));
				return m_brushes[row][col];
			}
		}
	}
	return CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
}
