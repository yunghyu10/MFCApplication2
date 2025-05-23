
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
}

BEGIN_MESSAGE_MAP(CMFCApplication2Dlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_TIMER()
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
	UINT subtitleID[] = {
	IDC_STATICSUBTITLE20,
	IDC_STATICSUBTITLE21,
	IDC_STATICSUBTITLE22,
	IDC_STATICSUBTITLE23,
	IDC_STATICSUBTITLE24,
	IDC_STATICSUBTITLE25,
	IDC_STATICSUBTITLE26,
	IDC_STATICSUBTITLE27,
	IDC_STATICSUBTITLE28,
	IDC_STATICSUBTITLE29
	};
	UINT itemtitleID[] = {
	IDC_STATICITEM0,
	IDC_STATICITEM1,
	IDC_STATICITEM2,
	IDC_STATICITEM3,
	IDC_STATICITEM4
	};
	
	m_Titlefont.CreateFontW(
		28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
		DEFAULT_CHARSET, OUT_OUTLINE_PRECIS,
		CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
		VARIABLE_PITCH, _T("Malgun Gothic") // 또는 원하는 글꼴
	);
	m_Subtitlefont.CreateFontW(
		20, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
		DEFAULT_CHARSET, OUT_OUTLINE_PRECIS,
		CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
		VARIABLE_PITCH, _T("Malgun Gothic") // 또는 원하는 글꼴
	);
	GetDlgItem(IDC_STATICTITLE)->SetFont(&m_Titlefont);
	//GetDlgItem(IDC_STATICSUBTITLE)->SetFont(&m_Subtitlefont);

	for (int i = 0; i < _countof(subtitleID); ++i)
	{
		CWnd* pWnd = GetDlgItem(subtitleID[i]);
		if (pWnd) pWnd->SetFont(&m_Subtitlefont);
	}
	for (int i = 0; i < _countof(itemtitleID); ++i)
	{
		CWnd* pWnd = GetDlgItem(itemtitleID[i]);
		if (pWnd) pWnd->SetFont(&m_Subtitlefont);
	}

	// 상태 폰트 생성
	m_fontStatus.CreateFontW(20, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
		VARIABLE_PITCH, _T("Malgun Gothic"));

	m_statusStyles[STATUS_ON] = { _T("통전"),    RGB(0, 255, 0),    IDC_STATIC_STATUS1, CPoint(20, 20) };
	m_statusStyles[STATUS_OFF] = { _T("정전"),    RGB(255, 165, 0),  IDC_STATIC_STATUS2, CPoint(20, 60) };
	m_statusStyles[STATUS_OVERHEAT] = { _T("과열"),    RGB(255, 165, 0),  IDC_STATIC_STATUS3, CPoint(20, 100) };
	m_statusStyles[STATUS_HUMIDITY] = { _T("과습"),    RGB(255, 165, 0),  IDC_STATIC_STATUS4, CPoint(20, 140) };
	m_statusStyles[STATUS_NORMAL] = { _T("정상"),    RGB(0, 255, 0),    IDC_STATIC_STATUS5, CPoint(20, 180) };
	m_statusStyles[STATUS_OPEN] = { _T("개"),      RGB(255, 165, 0),  IDC_STATIC_STATUS6, CPoint(20, 220) };
	m_statusStyles[STATUS_CLOSE] = { _T("폐"),      RGB(0, 255, 0),    IDC_STATIC_STATUS7, CPoint(20, 260) };
	m_statusStyles[STATUS_WORKING] = { _T("작업중"),  RGB(255, 165, 0),  IDC_STATIC_STATUS8, CPoint(20, 300) };

	for (int i = 0; i < STATUS_COUNT; ++i)
	{
		CWnd* pWnd = GetDlgItem(m_statusStyles[i].controlID);
		if (pWnd)
		{
			// 위치 조정
			CRect rect;
			pWnd->GetWindowRect(&rect);
			ScreenToClient(&rect);
			int width = rect.Width();
			int height = rect.Height();

			pWnd->SetWindowPos(nullptr,
				m_statusStyles[i].position.x,
				m_statusStyles[i].position.y,
				width, height,
				SWP_NOZORDER);

			// 텍스트 및 폰트 설정
			pWnd->SetFont(&m_fontStatus);
			pWnd->SetWindowText(m_statusStyles[i].text);
		}
	}


	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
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


void CMFCApplication2Dlg::SetStatus(int index, STATUS_TYPE type)
{
	{
		if (index < 0 || index >= _countof(m_statusStates))
			return;

		// 상태를 업데이트
		m_statusStates[index] = type;

		// 컨트롤 ID 가져오기
		UINT ctrlID = m_statusIDs[index];
		CWnd* pWnd = GetDlgItem(ctrlID);
		if (pWnd)
		{
			// 텍스트 업데이트
			pWnd->SetWindowText(m_statusStyles[type].text);
			pWnd->Invalidate(); // 다시 그려서 OnCtlColor 호출 유도
		}
	}
}

HBRUSH CMFCApplication2Dlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.
	for (int i = 0; i < STATUS_COUNT; ++i)
	{
		if (pWnd->GetDlgCtrlID() == m_statusStyles[i].controlID)
		{
			pDC->SetTextColor(RGB(0, 0, 0));
			pDC->SetBkColor(m_statusStyles[i].bgColor);

			if (!m_brushes[i].GetSafeHandle())
				m_brushes[i].CreateSolidBrush(m_statusStyles[i].bgColor);

			return m_brushes[i];
		}
	}

	return hbr;
}
