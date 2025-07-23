#include "pch.h"  // 또는 stdafx.h
#include "ColorStatic.h"


BEGIN_MESSAGE_MAP(CColorStatic, CStatic)
    ON_WM_CTLCOLOR_REFLECT()
    ON_WM_PAINT()
END_MESSAGE_MAP()

CColorStatic::CColorStatic()
    : m_bkColor(RGB(254, 254, 254)), m_textColor(RGB(0, 0, 0)),
    m_shouldBlink(false), m_isBlinkOn(true), m_bVisibleText(true)
{
     m_brush.CreateSolidBrush(m_bkColor);
}

CColorStatic::~CColorStatic()
{
}
void CColorStatic::SetShouldBlink(BOOL bBlink)
{
    m_shouldBlink = bBlink;
    TRACE(_T("★ SetShouldBlink(%d) - this=0x%p\n"), bBlink, this);
}
void CColorStatic::SetBlinkState(BOOL isOn)
{
    m_isBlinkOn = isOn;
}
void CColorStatic::ToggleBlink()
{
    if (m_shouldBlink)
    {
        m_isBlinkOn = !m_isBlinkOn;
        Invalidate();  // 이곳 하나면 충분
    }
}
void CColorStatic::SetText(const CString& text)
{
    if (m_strText != text)
    {
        m_strText = text;
        Invalidate();  // ✅ 텍스트가 바뀔 때만 다시 그리기
    }
}

void CColorStatic::SetStyle(const StatusStyle& style)
{
    m_strText = style.text;
    m_bkColor = style.bgColor;
    m_textColor = style.textColor;
    m_shouldBlink = style.shouldBlink;

    Invalidate();  // 다시 그리기
}

void CColorStatic::SetStatusType(StatusType type)
{
    TRACE(_T("🔁 SetStatusType 호출됨: type = %d (%s)\n"), type, StatusTypeToString(type));
    m_currentType = type;
    SetStyle(GetStatusStyle(type));

    if (m_lastStatusType == type)
        return; // 이전과 동일한 상태면 처리하지 않음

    m_lastStatusType = type;

    const StatusStyle& style = GetStatusStyle(type);

    m_strText = StatusTypeToString(type);
    m_bkColor = style.bgColor;
    m_textColor = style.textColor;

    if (m_brush.GetSafeHandle())
        m_brush.DeleteObject();
    m_brush.CreateSolidBrush(m_bkColor);

    TRACE(_T("[SetStatusType] 상태 적용: %s\n"), StatusTypeToString(type));

    SetWindowText(m_strText);
    Invalidate();
}

void CColorStatic::SetBlink(bool bBlink)
{
    if (m_shouldBlink != bBlink)
    {
        m_shouldBlink = bBlink;
        Invalidate();  // ✅ 변경되었을 때만 다시 그리기
    }
}
void CColorStatic::SetBoldFont()
{
    LOGFONT lf = { 0 };
    ::GetObject(GetStockObject(DEFAULT_GUI_FONT), sizeof(LOGFONT), &lf);

    lf.lfWeight = FW_BOLD;

    if (m_fontBold.GetSafeHandle())
        m_fontBold.DeleteObject();

    m_fontBold.CreateFontIndirect(&lf);
    SetFont(&m_fontBold);
    Invalidate();
}
void CColorStatic::SetBkColor(COLORREF color)
{
    /*if (m_bkColor != color)
    {
        m_bkColor = color;
        Invalidate(); // 배경색이 바뀌었을 때만 다시 그리기
        ATLTRACE(_T("SetBkColor() Invalidate() 호출: new=0x%06X\n"), color);
    }*/
    m_bkColor = color;

    if (m_brush.GetSafeHandle())
        m_brush.DeleteObject();
    m_brush.CreateSolidBrush(m_bkColor);
    Invalidate();  // 무조건 갱신
  
}
void CColorStatic::SetTextColor(COLORREF color)
{
    if (m_textColor != color)
    {
        m_textColor = color;
        Invalidate();

    }
}
HBRUSH CColorStatic::CtlColor(CDC* pDC, UINT nCtlColor)
{
    pDC->SetBkColor(m_bkColor);
    pDC->SetTextColor(m_textColor);
    return m_brush;
}

void CColorStatic::OnPaint()
{
    ATLTRACE(_T("▶▶▶ OnPaint 호출됨, 색상 적용 중...\n"));
        CPaintDC dc(this); // 디바이스 컨텍스트 얻기

        CRect rect;
        GetClientRect(&rect);

        if (m_brush.GetSafeHandle())
            m_brush.DeleteObject();

        if ((m_bkColor & 0xFF000000) != 0 || m_bkColor == CLR_INVALID || m_bkColor == -1)
        {
            ATLTRACE(_T("❌ 잘못된 m_bkColor = 0x%08X → 흰색 대체\n"), m_bkColor);
            m_bkColor = RGB(255, 255, 255);
        }

        VERIFY(m_brush.CreateSolidBrush(m_bkColor));

        // 배경 그리기
        dc.FillRect(&rect, &m_brush);
        ATLTRACE(_T("▶ dc.FillRect() 배경색: 0x%06X\n"), m_bkColor);

        // ✔️ 폰트 적용
        CFont* pOldFont = dc.SelectObject(GetFont());

        // ✔️ 점멸 상태일 때 텍스트 숨기기
        if (!(m_shouldBlink && !m_isBlinkOn))
        {
            dc.SetBkMode(TRANSPARENT);
            dc.SetTextColor(m_textColor);
            dc.DrawText(m_strText, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        }
      
        // ✔️ 폰트 복원
        if (pOldFont)
            dc.SelectObject(pOldFont);
}
