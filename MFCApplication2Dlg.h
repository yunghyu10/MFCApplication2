
// MFCApplication2Dlg.h: 헤더 파일
//

#pragma once

#include "pch.h"
#include "ColorStatic.h"
#include <afxwin.h>
#include "CBLEScanner.h"  // CBLEScanner 클래스 정의가 들어있는 파일
#include "SQLite.h"      // CSQLite 클래스 정의가 들어있는 파일
#include "CSQLiteDialog.h"
#include "PanelDataStruct.h"
#include "StatusDefs.h"
#include "CommonUtil.h"
#include "resource.h"


#define TIMER_ANALYZE     1   // DetailDialog용
#define TIMER_DISPLAY     2   // MFCApplication2Dlg용
#define TIMER_BLINK 3  // 사용하지 않는 타이머 ID 아무 숫자나 지정 가능


// 각 상태에 대한 텍스트와 배경색, 컨트롤 ID, 위치 정보

#define PANEL_COUNT 10
#define ITEM_COUNT 5
#define IDC_STATIC_STATUS11 1116 // 기준 ID 값 

extern const int topIDs[4];  // 선언만
class CDetailDialog; // 전방 선언만

class CMFCApplication2Dlg : public CDialogEx
{
// 생성입니다.
public:
	CMFCApplication2Dlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.
/* {
		InitializeStatusStyleMap();  // 상태 스타일 맵 초기화
	}*/
	virtual ~CMFCApplication2Dlg();  //  소멸자 선언 추가
// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MFCAPPLICATION2_DIALOG };
#endif

	protected:
		int m_statusIDs[5][10];  // 선언만!

// 구현입니다.
protected:
	CString m_statusText[PANEL_COUNT][ITEM_COUNT];
	HICON m_hIcon;
	CFont m_fontStatus;                                // 상태 폰트 객체
	CBrush m_brushes[5][10];                    // 배경색 브러시 캐시
	CDetailDialog* m_pdetailDialog = nullptr;
	CColorStatic m_staticStatus[PANEL_COUNT][ITEM_COUNT];
	bool m_blinkTarget[PANEL_COUNT][ITEM_COUNT] = {};                  // 점멸 대상 여부
	bool m_blinkVisible[PANEL_COUNT][ITEM_COUNT] = {};                 // 점멸 On/Off 표시용
	bool m_isBlinkOn = true;
	// 생성된 메시지 맵 함수
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnTimer(UINT_PTR nIDEvent);  //  타이머 핸들러 선언
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnSize(UINT nType, int cx, int cy); // 창 크기 변경 시 처리
	afx_msg void OnBnClickedButtonDetail();
	afx_msg void OnBnClickedButtonSqlite();
	afx_msg LRESULT OnDetailDialogClosed(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

private:
	CListCtrl m_listCtrl;
	CBLEScanner m_bleScanner;
	CSQLite m_db;
	CBrush m_dlgBrush = CBrush(RGB(255, 255, 255)); //다이얼로드 배경색 흰색
	void InitializeStatusIDs();
	int m_baseWidth = 0;   // 디자인 시 다이얼로그 너비
	int m_baseHeight = 0;  // 디자인 시 다이얼로그 높이
	CDetailDialog* m_pDetailDialog = nullptr;
	const PanelData* m_pSharedPanelData = nullptr;

public:
	CSize m_lastDetailSize = CSize(1200, 800);         // ✅ 상세정보창 마지막 크기 저장
	CDetailDialog* m_pDetailDlg = nullptr;
	void InitPanelStatusToNormal();
	void InitPanelStatus();
	bool IsBlinkTarget(StatusType type);
	CSize m_baseSize;
	StatusType GetStatusTypeFromText(const CString& text);
	void RefreshStatusBoard();
	PanelData m_panelData[PANEL_COUNT];
	virtual BOOL OnInitDialog();
	CStatic m_staticText;
	CStatic m_staticItemLabel[ITEM_COUNT];	//항목명
	CStatic m_staticSubtitle[PANEL_COUNT];	//패널명
	CStatic m_staticDateTime;
	COLORREF m_statusColor[PANEL_COUNT][ITEM_COUNT];  // 각 셀의 배경색 저장
	CFont m_sharedFont;				//공통폰트
	CFont m_scaledFont;  // 클래스 멤버로 선언
	CFont m_BoldFont;
	int m_lastFontSize = 0;  // 폰트 재생성 중복 방지용
	StatusType m_statusValues[PANEL_COUNT][ITEM_COUNT];
	StatusType status;
	bool m_blinkState[PANEL_COUNT][ITEM_COUNT] = {};
	CFont* m_pBoldFont = nullptr;  // 볼드 폰트 멤버
	BOOL PreTranslateMessage(MSG* pMsg);
	void OnToggleDetailDialog();
	CButton m_btnSQLite;
	CButton m_btnDetail;

	// 전역 혹은 다이얼로그 내에서 static 선언
	std::map<int, StatusStyle> g_statusControlStyleMap;  // key: 컨트롤 ID
	static std::map<COLORREF, CBrush> brushMap;

	CBrush m_brushNormal;  // 회색 등 기본 배경

	int margin = 10;
	int labelHeight = 30;
	int labelWidth = 80;
	int cellWidth = 0;
	int cellHeight = 0;
	int fontSize = 12;
	int TITLE_HEIGHT = 30;
	double dlgHdml = 1.0;
	
	CRect m_origItemRects[5];  // 항목명 5개: 전압, 온도, 습도, 작업, 도어
	CRect m_origRects[10][5];         // 상태 값 STATIC 위치
	CRect m_origSubTitleRects[10];    // 배전반 번호 STATIC 위치
	CRect m_origTopRects[4];          // 상단 컨트롤 (시간, 제목, 버튼 2개)

	CFont m_fontText;
//	CFont m_fontStatus;
	CFont m_Titlefont;
	CFont m_Subtitlefont;
	CRect m_initialClientRect;
	bool m_bIsStatusOK = true; // true: 정상, false: 오류
	//bool m_blinkVisible[5] = { true, true, true, true, true };     // 현재 보이는지 여부
	//bool m_blinkTarget[5] = { false, false, false, false, false }; // 점멸 대상 여부
	bool m_shouldBlink[10] = { false }; // 10개 배전반 각각 점멸 여부 

	bool ShouldBlink(const StatusType statusArray[ITEM_COUNT]);
	
	// 상태를 설정하고 UI를 갱신하는 함수
	void ToggleBlinking();
	void ResizeControls();
	void UpdatePanelStatus(int panelNo, const PanelData& data);
	void ParseAndDisplayResultText(int panelIndex, const CString& resultText);
	void UpdateFromDetailData();
	void ParseAndSetStatusValues(int panelIndex, const CString& resultText);
	//void SplitCString(const CString& str, const CString& delimiter, CStringArray& outArray);
	void SetStatusStyle(int controlId, StatusType type);
	void SetStatus(int panelIndex, int itemIndex, StatusType status);
	void ApplyResultTextToPanel(int panelIndex, const CString& resultText);
	StatusType StringToStatusType(const CString& text);
	void UpdateSummaryStatusDisplay();
	
};
