
// MFCApplication2Dlg.h: 헤더 파일
//

#pragma once

#include "pch.h"
#include <afxwin.h>
#include "CBLEScanner.h"  // CBLEScanner 클래스 정의가 들어있는 파일
#include "SQLite.h"      // CSQLite 클래스 정의가 들어있는 파일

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
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnTimer(UINT_PTR nIDEvent);  // ✅ 타이머 핸들러 선언
	DECLARE_MESSAGE_MAP()

private:
	CListCtrl m_listCtrl;
	CBLEScanner m_bleScanner;
	CSQLite m_db;
};
