
// MFCApplication2Dlg.h: 헤더 파일
//

#pragma once

#include "pch.h"
#include <afxwin.h>
#include "CBLEScanner.h"  // CBLEScanner 클래스 정의가 들어있는 파일
#include "SQLite.h"      // CSQLite 클래스 정의가 들어있는 파일

// 전압 상태, 온도 상태 등 여러 상태에 대한 열거형
enum StatusType
{
	STATUS_ON,         // 통전
	STATUS_OFF,        // 정전
	STATUS_OVERHEAT,   // 과열
	STATUS_HUMIDITY,   // 과습
	STATUS_NORMAL,     // 정상
	STATUS_WORKING,    // 작업중
	STATUS_DOOROPEN,       // 개
	STATUS_DOORCLOSE,      // 폐
	STATUS_COUNT
};

// 각 상태에 대한 텍스트와 배경색, 컨트롤 ID, 위치 정보
struct StatusStyle
{
	CString text;         // 상태에 대한 텍스트
	COLORREF bgColor;     // 배경색
};

// 리소스 ID 매핑
const int m_statusIDs[5][10] = {
	{1016, 1021, 1026, 1031, 1036, 1041, 1046, 1051, 1056, 1061},
	{1017, 1022, 1027, 1032, 1037, 1042, 1047, 1052, 1057, 1062},
	{1018, 1023, 1028, 1033, 1038, 1043, 1048, 1053, 1058, 1063},
	{1019, 1024, 1029, 1034, 1039, 1044, 1049, 1054, 1059, 1064},
	{1020, 1025, 1030, 1035, 1040, 1045, 1050, 1055, 1060, 1065},
};
#define PANEL_COUNT 10
#define ITEM_COUNT 5
#define IDC_STATIC_STATUS11 1016 // 기준 ID 값 
// CMFCApplication2Dlg 대화 상자
class CMFCApplication2Dlg : public CDialogEx
{
// 생성입니다.
public:
	CMFCApplication2Dlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MFCAPPLICATION2_DIALOG };
#endif

	protected:


// 구현입니다.
protected:
	HICON m_hIcon;
	CFont m_fontStatus;                                // 상태 폰트 객체
	StatusStyle m_statusStyles[STATUS_COUNT];          // 상태 정의 배열
	CBrush m_brushes[5][10];                    // 배경색 브러시 캐시

	// 생성된 메시지 맵 함수
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnTimer(UINT_PTR nIDEvent);  //  타이머 핸들러 선언
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnSize(UINT nType, int cx, int cy); // 창 크기 변경 시 처리
DECLARE_MESSAGE_MAP()

private:
	CListCtrl m_listCtrl;
	CBLEScanner m_bleScanner;
	CSQLite m_db;
	CBrush m_dlgBrush = CBrush(RGB(255, 255, 255)); //다이얼로드 배경색 흰색

public:
	CStatic m_staticText;
	CStatic m_staticStatus[5][10];	//[항목][패널]
	CStatic m_staticItemLabel[5];	//항목명
	CStatic m_staticSubtitle[10];	//패널명
	COLORREF m_statusColor[5][10];  // 각 셀의 배경색 저장
	CFont m_sharedFont;				//공통폰트
	int m_lastFontSize = 0;  // 폰트 재생성 중복 방지용
	CBrush m_statusBrushes[STATUS_COUNT];
	StatusType m_statusValues[5][10];
	bool m_blinkState[5][10] = {};
	int margin = 10;
	int labelHeight = 30;
	int labelWidth = 80;
	int cellWidth = 0;
	int cellHeight = 0;
	int fontSize = 12;
	int TITLE_HEIGHT = 30;

	CFont m_fontText;
//	CFont m_fontStatus;
	CFont m_Titlefont;
	CFont m_Subtitlefont;
	CRect m_initialClientRect;
	bool m_bIsStatusOK = true; // true: 정상, false: 오류
	// 상태를 설정하고 UI를 갱신하는 함수
	void SetStatus(int row, int col, StatusType type);
	void ToggleBlinking();
	void ResizeControls();
};
