#pragma once
#include"PanelDataStruct.h"
#include "afxdialogex.h"
#include "CSQLiteManager.h"
#include "ConfigGlobals.h"
#include "ConfigUtils.h"

// CSQLiteDialog 대화 상자

class CSQLiteDialog : public CDialogEx
{
	DECLARE_DYNAMIC(CSQLiteDialog)

public:
	CSQLiteDialog(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CSQLiteDialog();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SQLITE_DIALOG1 };
#endif

private:
	CSQLiteManager m_db;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnInitDialog();

public:
	afx_msg void OnClickedButtonCreatetable();
	afx_msg void OnSelchangeCombo1();
	afx_msg void OnBnClickedScenarioSetbutton();
	

	void InsertTestDataForScenario(int scenarioIndex);
	void AnalyzePanelStatus(PanelData& data);
	CString GetCurrentTimestamp();
	CComboBox m_scenarioCombo;
	bool SavePanelDataToDB(const PanelData& data);
	int scenarioIndex;
	void EnsurePanelDataTableExists();
	bool LoadPreviousTempFromDB(int panelId, float& prevL1, float& prevL2, float& prevL3);
};
