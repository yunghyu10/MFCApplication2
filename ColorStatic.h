#pragma once

#include <afxwin.h>
#include "StatusDefs.h"

class CColorStatic : public CStatic
{
public:
	StatusType m_currentType = STATUS_UNDEFINED;  // 현재 상태 타입
    StatusType m_lastStatusType = STATUS_UNDEFINED;
    CColorStatic();
    virtual ~CColorStatic();
    void SetText(const CString& text);
    void SetBkColor(COLORREF color);
    void SetTextColor(COLORREF color);
    void SetTextVisible(bool bShow) { m_bVisibleText = bShow; Invalidate(); }
    void SetShouldBlink(BOOL bBlink);
    void SetBlinkState(BOOL isOn);
    void ToggleBlink();
    void SetStyle(const StatusStyle& style);
    virtual void SetStatusType(StatusType type);
    void SetBlink(bool bBlink);
    COLORREF GetTextColor() const { return m_textColor; }
    COLORREF GetBkColor() const { return m_bkColor; }
    void SetBoldFont();
    CFont m_fontBold;  // 볼드 폰트 멤버

private:

protected:
    COLORREF m_bkColor = RGB(255, 255, 255);
    COLORREF m_textColor = RGB(0, 0, 0);
    CBrush m_brush;
    bool m_bVisibleText = true;
    bool m_shouldBlink = false;
    bool m_isBlinkOn = true;
    CString m_strText;


    afx_msg HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);
    afx_msg void OnPaint();
    DECLARE_MESSAGE_MAP()
};
