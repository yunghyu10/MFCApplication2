
// MFCApplication2Dlg.h: 헤더 파일
//

#pragma once

#include "pch.h"
#include <afxwin.h>
#include "CBLEScanner.h"  // CBLEScanner 클래스 정의가 들어있는 파일
#include "SQLite.h"      // CSQLite 클래스 정의가 들어있는 파일

// 전압 상태, 온도 상태 등 여러 상태에 대한 열거형
enum STATUS_TYPE
{
	STATUS_ON,         // 통전
	STATUS_OFF,        // 정전
	STATUS_OVERHEAT,   // 과열
	STATUS_HUMIDITY,   // 과습
	STATUS_NORMAL,     // 정상
	STATUS_OPEN,       // 개
	STATUS_CLOSE,      // 폐
	STATUS_WORKING,    // 작업중
	STATUS_COUNT
};

// 각 상태에 대한 텍스트와 배경색, 컨트롤 ID, 위치 정보
struct StatusStyle
{
	CString text;         // 상태에 대한 텍스트
	COLORREF bgColor;     // 배경색
	UINT controlID;       // 해당 상태에 연결된 Static 컨트롤 ID
	CPoint position;      // 다이얼로그 상에서 위치 (선택 사항)
};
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
	CFont m_fontStatus;                                // 상태 폰트 객체
	STATUS_TYPE m_statusStates[8];                     // 현재 컨트롤 상태 배열
	UINT m_statusIDs[8];                               // 각 상태에 대응하는 컨트롤 ID 배열
	StatusStyle m_statusStyles[STATUS_COUNT];          // 상태 정의 배열
	CBrush m_brushes[STATUS_COUNT];                    // 배경색 브러시 캐시

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnTimer(UINT_PTR nIDEvent);  //  타이머 핸들러 선언
	DECLARE_MESSAGE_MAP()

private:
	CListCtrl m_listCtrl;
	CBLEScanner m_bleScanner;
	CSQLite m_db;

public:
	CFont m_Titlefont;
	CFont m_Subtitlefont;
	bool m_bIsStatusOK = true; // true: 정상, false: 오류
	// 상태를 설정하고 UI를 갱신하는 함수
	void SetStatus(int index, STATUS_TYPE type);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};
