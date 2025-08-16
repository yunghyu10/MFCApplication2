#pragma once
#include "afxdialogex.h"
#include "ColorStatic.h"
#include <vector>
#include <array>
#include <afxstr.h>
#include "CSQLiteManager.h"
#include "MFCApplication2Dlg.h"
#include "PanelDataStruct.h"
#include "CommonUtil.h"
#include "StatusDefs.h"
#include <memory>
#include "Utils.h"
#include <afxtempl.h>    // CMap 사용을 위해 필요
#include <afxdb.h>   // CDatabase, CRecordset, CDBException
#include <afxwin.h>
#include <Windows.h>
#include "ConfigGlobals.h"
#include "ConfigUtils.h"

#define IDC_SUBTITLE30 1080

#define TIMER_ANALYZE     1   // DetailDialog용
#define TIMER_DISPLAY     2   // MFCApplication2Dlg용
#define TIMER_FAKE_DATA   2

// CDetailDialog 대화 상자



class CMFCApplication2Dlg;

class CDetailDialog : public CDialogEx
{
	DECLARE_DYNAMIC(CDetailDialog)

public:
	CDetailDialog(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CDetailDialog();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
#endif
	enum { IDD = IDD_DETAIL_DIALOG1 };

private:
	CSQLiteManager m_db;  //  SQLite 제어 객체 선언
	float m_scaleX = 1.0f;
	float m_scaleY = 1.0f;
	CRect m_baseRect;              // 기준 다이얼로그 크기 (800x600 기준)
	CRect m_origRects[110];        // STATIC_STATUS1D0 ~ 10D10 (110개)
	CRect m_itemRects[11];         // STATIC_ITEM10 ~ STATIC_ITEM20 (11개)
	CRect m_titleRects[10];        // SUBTITLE30 ~ SUBTITLE39 (10개)
	CRect m_datetimeRect;          // IDC_STATIC_DATETIME
	CRect m_titleMainRect;
	CFont m_ctrlFonts[133];
	int m_baseWidth = 0;   // 디자인 시 다이얼로그 너비
	int m_baseHeight = 0;  // 디자인 시 다이얼로그 높이

protected:
	CColorStatic* pCtrl;
	void UpdatePanelRawDataDisplay();
	CStatic m_detailStatusCtrls[PANEL_COUNT][ITEM_DETAIL_COUNT];  // 상황판용
	CStatic m_detailStatic[PANEL_COUNT][ITEM_DETAIL_COUNT];
	// ✅ 상태 표시용 스타일 맵 (컨트롤 ID → 스타일)
	CMap<UINT, UINT, StatusStyle, StatusStyle> m_statusStyleMap; 
	PanelData m_panelData[PANEL_COUNT];
	CMFCApplication2Dlg* m_pMainDlg = nullptr;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	CRect m_detailRects[PANEL_COUNT][ITEM_DETAIL_COUNT]; // 상태 STATIC 위치 저장용
	HICON m_hIcon;
	CRect m_origDetailTitleRect;
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	DECLARE_MESSAGE_MAP()

public:
	CString AnalyzePanelData(const PanelData& data);
	CSize m_lastSize = CSize(0,0);
	virtual BOOL PreTranslateMessage(MSG* pMsg) override;
	bool OpenDatabase(const CString& dbPath);   // ✅ 인스턴스 멤버 함수
	static sqlite3* GetDB();
	std::map<int, COLORREF> m_detailTextColorMap;
	void UpdatePanelStatusDisplay(int panelIndex);
	bool LoadPanelDataFromDB(int panelIndex, PanelData& panelOut);
	CSize m_baseSize;
	//std::pair<std::array<StatusType, ITEM_DETAIL_COUNT>, CString> AnalyzePanelData(const PanelRawData& rawData);
	CMFCApplication2Dlg* GetMainDlg();
	void PostNcDestroy();
	const PanelData* GetPanelDataArray() const { return m_panelData; };
//	CStatic m_detailStatusCtrls[PANEL_COUNT][ITEM_DETAIL_COUNT];
	CStatic m_subtitleCtrls[PANEL_COUNT];
	CFont m_scaledFont;  // 클래스 멤버로 선언
	CFont m_scaledBoldFont;     // ✅ 볼드 폰트
	CFont* m_pBoldFont = nullptr; 
	CString m_detailStatusText[PANEL_COUNT][ITEM_DETAIL_COUNT];
//	std::vector<StatusType> ExtractStatusTypesFromResultText(const CString& resultText);
	void SetMainDlg(CMFCApplication2Dlg* pDlg) { m_pMainDlg = pDlg; }
	void LoadAllPanelData();                     // 전체 데이터 로딩
	void DisplayPanelDataRow(int panelNo, const PanelData& data); // 개별 표시
	// DetailDialog.h 안에 선언되어야 함
	void AdjustControlLayout(int cx, int cy);
	virtual BOOL OnInitDialog();
	void MoveScaledCtrl(int ctrlID, const CRect& orig, int fontIndex);
	CFont m_fontBold;
	CFont m_fontNormal;
	CFont m_fontSmall;
	CFont m_sharedFont;				//공통폰트
	COLORREF m_textColors[PANEL_COUNT][ITEM_DETAIL_COUNT];
	void InitCustomFont();
	void ApplyItemFonts();
	void RecreateFonts(float scale);
	void SetPanelStatus(CStatic& ctrl, StatusType status);
	CString GetPanelStatusDetail(const std::vector<double>& data);
	CString GetFinalPanelStatus(const std::array<StatusType, ITEM_DETAIL_COUNT>& values);
	void UpdateStatusFromDB();
	COLORREF m_detailBgColors[PANEL_COUNT][ITEM_DETAIL_COUNT];  // 배경색 저장
	StatusType m_detailStatusValues[PANEL_COUNT][ITEM_DETAIL_COUNT];  // [10][11]
	void AnalyzeAndUpdateMainDlg();
	CString AnalyzePanelData(const std::vector<double>& values, bool doorOpen);
	std::vector<double> ParseSensorData(const CString& data);
	CString EscapeSingleQuote(const CString& str);
	CString GenerateResultText(const PanelData& data);
	const std::array<PanelData, 10>& GetPanelData() const;
	void DisplayPanelData(int panelIndex, const PanelData& data);
	void InitDetailColors();
	void ResizeControls();
	void InitDetailBrushesFromStyles();
	PanelRawData rawData;
};
