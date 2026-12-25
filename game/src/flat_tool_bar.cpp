// Creatures2.exe flat toolbar (CFlatToolBar). Class declaration: src/flat_tool_bar.h.
//
// Turns on the common control's flat style, paints the non-client border and a gripper itself, keeps checked buttons
// looking pressed, and lays out buttons with or without captions. The captions come from one string resource with
// the texts separated by newlines. The approach follows the well-known "flat toolbar" sample code of the time.
//
// IMPLEMENT_DYNAMIC(CFlatToolBar, CToolBar) and its message map are expanded by hand (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0041f190 scalar deleting destructor (the destructor is
// CToolBar's).
#include <windows.h>
#include "flat_tool_bar.h"

// RE_CLASS(CFlatToolBar)
// RE_HOOK(GetRuntimeClass, 0x00404d10)
// RE_HOOK(GetMessageMap, 0x00404d50)
// RE_HOOK(CFlatToolBar, 0x0041f130)
// RE_HOOK(LoadToolBar, 0x0041f1b0)
// RE_HOOK(LoadToolBar, 0x0041f210)
// RE_HOOK(LoadBitmap, 0x0041f240)
// RE_HOOK(LoadButtonText, 0x0041f270)
// RE_HOOK(SetButtonTexts, 0x0041f300)
// RE_HOOK(SetButtonText, 0x0041f480)
// RE_HOOK(DrawGripper, 0x0041f560)
// RE_HOOK(EraseNonClient, 0x0041f670)
// RE_HOOK(OnUpdateCmdUI, 0x0041f770)
// RE_HOOK(OnWindowPosChanging, 0x0041f890)
// RE_HOOK(OnPaint, 0x0041f8a0)
// RE_HOOK(OnNcPaint, 0x0041f8c0)
// RE_HOOK(OnNcCalcSize, 0x0041f8d0)
// RE_HOOK(SetButtonInfo, 0x0041f920)
// RE_HOOK(ShowText, 0x0041f9b0)
// RE_HOOK(CalcSizes, 0x0041fa20)
// RE_HOOK(CalcDynamicLayout, 0x0041fac0)
// RE_HOOK(UpdateSizes, 0x0041fb10)

static CRuntimeClass* __stdcall CFlatToolBar_GetBaseClass()  // 0x0041f120
{
    return RUNTIME_CLASS(CToolBar);
}

const CRuntimeClass CFlatToolBar::classCFlatToolBar = {"CFlatToolBar", sizeof(CFlatToolBar), 0xFFFF, NULL, &CFlatToolBar_GetBaseClass, NULL};

static const AFX_MSGMAP* __stdcall CFlatToolBar_GetBaseMessageMap()  // 0x0041f110
{
    return &CToolBar::messageMap;
}

// 0x00463f78: ON_WM_WINDOWPOSCHANGING, ON_WM_PAINT, ON_WM_NCPAINT, ON_WM_NCCALCSIZE (signatures AfxSig_vPOS 36, AfxSig_vv 12,
// AfxSig_vv 12, AfxSig_vCalc 37)
static const AFX_MSGMAP_ENTRY CFlatToolBar_messageEntries[] = {
    {WM_WINDOWPOSCHANGING, 0, 0, 0, 36, (AFX_PMSG)(void (CWnd::*)(LPWINDOWPOS))(void (CFlatToolBar::*)(LPWINDOWPOS))&CFlatToolBar::OnWindowPosChanging},
    {WM_PAINT, 0, 0, 0, 12, (AFX_PMSG)(void (CWnd::*)())(void (CFlatToolBar::*)())&CFlatToolBar::OnPaint},
    {WM_NCPAINT, 0, 0, 0, 12, (AFX_PMSG)(void (CWnd::*)())(void (CFlatToolBar::*)())&CFlatToolBar::OnNcPaint},
    {WM_NCCALCSIZE, 0, 0, 0, 37,
     (AFX_PMSG)(void (CWnd::*)(BOOL, NCCALCSIZE_PARAMS*))(void (CFlatToolBar::*)(BOOL, NCCALCSIZE_PARAMS*))&CFlatToolBar::OnNcCalcSize},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CFlatToolBar::messageMap = {&CFlatToolBar_GetBaseMessageMap, CFlatToolBar_messageEntries};

// MFC run-time type information: this class's CRuntimeClass.
// 0x00404d10
CRuntimeClass* CFlatToolBar::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CFlatToolBar::classCFlatToolBar;
}

// MFC message map lookup: this class's map.
// 0x00404d50
const AFX_MSGMAP* CFlatToolBar::GetMessageMap() const
{
    return &CFlatToolBar::messageMap;
}

// All sizes zero, captions off, the minimum caption width 30 pixels and no gap between rows.
// 0x0041f130
CFlatToolBar::CFlatToolBar()
{
    m_buttonWidth = 30;
    m_textHeight = 0;
    m_imageSize.cx = 0;
    m_imageSize.cy = 0;
    m_textButtonSize.cx = 0;
    m_textButtonSize.cy = 0;
    m_buttonSize.cx = 0;
    m_buttonSize.cy = 0;
    m_showText = FALSE;
    m_textId = 0;
    m_cxDefaultGap = 0;
}

// Loads toolbar resource `id`, its captions from string `textId`, and works out the button sizes for pictures of
// `imageSize`. Returns TRUE when both loaded.
// 0x0041f1b0
BOOL CFlatToolBar::LoadToolBar(UINT id, UINT textId, const SIZE& imageSize)
{
    m_imageSize = imageSize;
    m_textId = textId;
    const BOOL loaded = LoadToolBar(MAKEINTRESOURCE(id));
    const BOOL texts = LoadButtonText(textId);
    CalcSizes();
    // FIXED (was ORIGINAL QUIRK): combine boolean results with && instead of bitwise &.
    return loaded && texts;
}

// Loads a toolbar resource and switches on the flat style.
// 0x0041f210
BOOL CFlatToolBar::LoadToolBar(LPCSTR resource)
{
    if (!CToolBar::LoadToolBar(resource)) {
        return FALSE;
    }
    ModifyStyle(0, TBSTYLE_FLAT);
    return TRUE;
}

// Loads the button pictures and switches on the flat style.
// 0x0041f240
BOOL CFlatToolBar::LoadBitmap(LPCSTR resource)
{
    if (!CToolBar::LoadBitmap(resource)) {
        return FALSE;
    }
    ModifyStyle(0, TBSTYLE_FLAT);
    return TRUE;
}

// Loads the captions from string resource `id` (newline separated). FALSE if the string is missing.
// 0x0041f270
BOOL CFlatToolBar::LoadButtonText(UINT id)
{
    CString text;
    if (!text.LoadString(id)) {
        return FALSE;
    }
    return SetButtonTexts((LPCSTR)text);
}

// Hands out the newline-separated `texts` to the plain buttons in order, skipping separators; buttons left over get
// an empty caption. Always returns TRUE.
// 0x0041f300
BOOL CFlatToolBar::SetButtonTexts(LPCSTR texts)
{
    CString rest(texts);
    int count = (int)SendMessage(m_hWnd, TB_BUTTONCOUNT, 0, 0);
    CString text;
    int index = 0;
    int found = 0;
    // one text per plain button, taken from the newline-separated list; separators get none
    while (rest.GetLength() != 0 && found != -1 && index < count) {
        if (GetButtonStyle(index) == TBBS_BUTTON) {
            // LOGIC NOTE: only buttons whose style is exactly TBBS_BUTTON (0) take a text (see the test above), so a check-box
            // button does not use one up. When the last text is reached `found` is -1 and Right(length) keeps the whole remainder; the loop then stops.
            found = rest.Find('\n');
            if (found == -1) {
                text = rest;
            } else {
                text = rest.Left(found);
            }
            rest = rest.Right(rest.GetLength() - found - 1);
            SetButtonText(index, text);
        }
        index++;
    }
    // the buttons past the end of the list get empty texts
    for (; index < count; index++) {
        SetButtonText(index, "");
    }
    return TRUE;
}

// Sets the caption of button `index` (plain buttons only) and widens or heightens the caption area to fit it. Texts
// 60 pixels wide or more are not allowed to widen the buttons.
// FIXED (was ORIGINAL BUG): release the window DC taken with GetDC after restoring the old font.
// 0x0041f480
BOOL CFlatToolBar::SetButtonText(int index, LPCSTR text)
{
    if (text == NULL) {
        text = "";
    }
    BOOL result = FALSE;
    if (GetButtonStyle(index) == TBBS_BUTTON) {
        result = CToolBar::SetButtonText(index, text);
        HDC hDC = ::GetDC(m_hWnd);
        if (hDC != NULL) {
            CDC* dc = CDC::FromHandle(hDC);
            if (dc != NULL) {
                HGDIOBJ hFont = (HGDIOBJ)SendMessage(m_hWnd, WM_GETFONT, 0, 0);
                CFont* font = (hFont != NULL) ? (CFont*)CGdiObject::FromHandle(hFont) : NULL;
                CFont* oldFont = (font != NULL) ? dc->SelectObject(font) : NULL;
                SIZE size = {0, 0};
                CString string(text);
                GetTextExtentPoint32(dc->m_hAttribDC, string, string.GetLength(), &size);
                if (size.cx > m_buttonWidth && size.cx < 60) {
                    m_buttonWidth = size.cx;
                }
                if (size.cy > m_textHeight) {
                    m_textHeight = size.cy;
                }
                if (oldFont != NULL) {
                    dc->SelectObject(oldFont);
                }
            }
            ::ReleaseDC(m_hWnd, hDC);
        }
    }
    return result;
}

// Draws the gripper (two raised bars) at the start of a docked toolbar and moves `rect` past it: on the left of a
// horizontal toolbar, at the top of a vertical one. Floating toolbars have none.
// 0x0041f560
void CFlatToolBar::DrawGripper(CDC* dc, RECT* rect)
{
    if (dc == NULL || rect == NULL) {
        return;
    }
    RECT gripper;
    gripper.left = rect->left;
    gripper.top = rect->top;
    gripper.right = rect->right;
    gripper.bottom = rect->bottom;
    InflateRect(&gripper, -1, -1);
    // m_dwStyle is the CControlBar field at this+0x68 (per the class 153 notes). The binary tests the literal mask
    // 0x1, which is CBRS_FLOATING (OnNcCalcSize below uses the name); it is kept as a literal here to match the
    // shape of the reconstructed source.
    if ((m_dwStyle & 1) == 0) {
        // 0xa000 is the literal mask the binary tests (CBRS_ALIGN_TOP | CBRS_ALIGN_BOTTOM, i.e. CBRS_ORIENT_HORZ).
        if ((m_dwStyle & 0xa000) != 0) {
            gripper.right = gripper.left + 3;
            COLORREF shadow = GetSysColor(COLOR_BTNSHADOW);
            COLORREF highlight = GetSysColor(COLOR_BTNHIGHLIGHT);
            dc->Draw3dRect(&gripper, highlight, shadow);
            OffsetRect(&gripper, 4, 0);
            shadow = GetSysColor(COLOR_BTNSHADOW);
            highlight = GetSysColor(COLOR_BTNHIGHLIGHT);
            dc->Draw3dRect(&gripper, highlight, shadow);
            rect->left = rect->left + 8;
            return;
        }
        gripper.bottom = gripper.top + 3;
        COLORREF shadow = GetSysColor(COLOR_BTNSHADOW);
        COLORREF highlight = GetSysColor(COLOR_BTNHIGHLIGHT);
        dc->Draw3dRect(&gripper, highlight, shadow);
        OffsetRect(&gripper, 0, 4);
        shadow = GetSysColor(COLOR_BTNSHADOW);
        highlight = GetSysColor(COLOR_BTNHIGHLIGHT);
        dc->Draw3dRect(&gripper, highlight, shadow);
        rect->top = rect->top + 8;
    }
}

// Paints the toolbar's non-client area: the borders, the background behind them and the gripper. Called after every
// WM_PAINT because WM_NCPAINT is ignored.
// 0x0041f670
void CFlatToolBar::EraseNonClient()
{
    CWindowDC dc(this);
    RECT client;
    ::GetClientRect(m_hWnd, &client);
    RECT window;
    ::GetWindowRect(m_hWnd, &window);
    ScreenToClient(&window);
    OffsetRect(&client, -window.left, -window.top);
    dc.ExcludeClipRect(&client);
    OffsetRect(&window, -window.left, -window.top);
    DrawBorders(&dc, window);
    dc.IntersectClipRect(&window);
    SendMessage(m_hWnd, WM_ERASEBKGND, (WPARAM)dc.m_hDC, 0);
    DrawGripper(&dc, &window);
}

// Idle-time command update (enable / check state of each button). MFC's own update clears the "pressed" look of a
// checked check-box button, which flat buttons need to look pushed in, so it is put back afterwards. The bar is
// repainted only if some button's style actually changed.
// LOGIC NOTE: the saved styles live in a function-level static array shared by every flat toolbar. That is safe only
// because the updates run one after another on the UI thread.
// 0x0041f770
void CFlatToolBar::OnUpdateCmdUI(CFrameWnd* target, BOOL disableIfNoHandler)
{
    static CUIntArray styles;
    int count = (int)DefWindowProc(TB_BUTTONCOUNT, 0, 0);
    int i = 0;
    if (0 < count) {
        do {
            UINT style = GetButtonStyle(i);
            styles.SetAtGrow(i, style);
            i = i + 1;
        } while (i < count);
    }
    CToolBar::OnUpdateCmdUI(target, disableIfNoHandler);
    i = 0;
    if (0 < count) {
        do {
            UINT style = GetButtonStyle(i);
            if (((style & TBBS_DISABLED) == 0) && ((style & TBBS_CHECKBOX) != 0)) {
                UINT checked;
                if ((style & TBBS_CHECKED) == 0) {
                    UINT old = styles[i];
                    if (((old & TBBS_CHECKED) == 0) && ((old & TBBS_PRESSED) != 0)) {
                        checked = style | TBBS_PRESSED;
                    } else {
                        checked = style & 0xfffdffff;  // TBBS_PRESSED (0x00020000) cleared
                    }
                } else {
                    checked = style | TBBS_PRESSED;
                }
                if (style != checked) {
                    SetButtonStyle(i, checked);
                }
            }
            i = i + 1;
        } while (i < count);
    }
    i = 0;
    if (0 < count) {
        while (true) {
            UINT style = GetButtonStyle(i);
            if (styles[i] != style) {
                break;
            }
            i = i + 1;
            if (count <= i) {
                return;
            }
        }
        ::InvalidateRect(m_hWnd, NULL, TRUE);
    }
}

// WM_WINDOWPOSCHANGING: passed straight to CToolBar.
// 0x0041f890
void CFlatToolBar::OnWindowPosChanging(LPWINDOWPOS position)
{
    CToolBar::OnWindowPosChanging(position);
}

// WM_PAINT: the normal toolbar painting, then the borders and gripper.
// 0x0041f8a0
void CFlatToolBar::OnPaint()
{
    CToolBar::OnPaint();
    EraseNonClient();
}

// WM_NCPAINT: ignored; EraseNonClient paints the non-client area after each WM_PAINT instead.
// 0x0041f8c0
void CFlatToolBar::OnNcPaint()
{
}

// WM_NCCALCSIZE: makes room for the gripper on a docked toolbar.
// ORIGINAL QUIRK: the client area is shifted rather than shrunk (both edges move by 2 or 4 pixels), so its far edge ends
// up under the border. This matches the sample code it came from.
// 0x0041f8d0
void CFlatToolBar::OnNcCalcSize(BOOL calcValidRects, NCCALCSIZE_PARAMS* params)
{
    CToolBar::OnNcCalcSize(calcValidRects, params);
    if (params == NULL || (m_dwStyle & CBRS_FLOATING)) {
        return;
    }
    if (m_dwStyle & CBRS_ORIENT_HORZ) {
        params->rgrc[0].left += 2;
        params->rgrc[0].right += 2;
        return;
    }
    params->rgrc[0].top += 4;
    params->rgrc[0].bottom += 4;
}

// Like CToolBar::SetButtonInfo, but an index past the last button appends a new button instead (CToolBar would
// fail). Used by CBetterToolBar to add separators.
// 0x0041f920
void CFlatToolBar::SetButtonInfo(int index, UINT id, UINT style, int image)
{
    if (index < (int)SendMessage(m_hWnd, TB_BUTTONCOUNT, 0, 0)) {
        CToolBar::SetButtonInfo(index, id, style, image);
        return;
    }
    TBBUTTON button;
    button.iBitmap = image;
    button.idCommand = id;
    button.fsStyle = (BYTE)style;
    button.dwData = 0;
    button.fsState = TBSTATE_ENABLED;
    button.bReserved[0] = 0;
    button.bReserved[1] = 0;
    button.iString = 0;
    SendMessage(m_hWnd, TB_INSERTBUTTON, index, (LPARAM)&button);
}

// Turns the button captions on or off by switching between the two precomputed button sizes.
// 0x0041f9b0
void CFlatToolBar::ShowText(BOOL show)
{
    m_showText = show;
    if (!show) {
        SetSizes(m_buttonSize, m_imageSize);
        UpdateSizes();
        return;
    }
    SetSizes(m_textButtonSize, m_imageSize);
    UpdateSizes();
}

// Works out the button size with captions (wide enough for the widest caption, tall enough for picture, caption and
// borders) and without (the picture plus 7 by 6 pixels), then applies the current choice.
// 0x0041fa20
void CFlatToolBar::CalcSizes()
{
    int width = m_imageSize.cx;
    if (width <= m_buttonWidth) {
        width = m_buttonWidth + 10 + GetSystemMetrics(SM_CXBORDER) * 2;
    }
    const int imageHeight = m_imageSize.cy;
    m_textButtonSize.cx = width;
    m_textButtonSize.cy = m_textHeight + (GetSystemMetrics(SM_CYBORDER) + m_cxDefaultGap) * 2 + m_cyBottomBorder + 3 + imageHeight;
    // at least 7 pixels wider than the picture, like the size without captions
    const int extra = m_textButtonSize.cx - m_imageSize.cx;
    if (extra < 7) {
        m_textButtonSize.cx = m_textButtonSize.cx - extra + 7;
    }
    m_buttonSize.cx = m_imageSize.cx + 7;
    m_buttonSize.cy = imageHeight + 6;
    ShowText(m_showText);
}

// MFC's layout for a docking or floating toolbar, after pushing the current button sizes to the control. With captions
// on, the bar is made m_cxDefaultGap taller, except when mode bit 0x08 is set.
// 0x0041fac0
CSize CFlatToolBar::CalcDynamicLayout(int length, DWORD mode)
{
    // MSVC 5: no NRVO. The base fills a temporary (0x0041fad2), whose cx / cy are then copied into the return
    // slot (0x0041fb01); clang would hand the return slot itself to the base call
    CSize base = CToolBar::CalcDynamicLayout(length, mode);
    int cx = base.cx;
    int cy = base.cy;
    UpdateSizes();
    if (m_showText && !(mode & 8)) {  // RECONSTRUCTION NOTE: in MFC 4.2 afxwin.h 0x08 is LM_HORZDOCK (mfc_app.h names it LM_VERTDOCK)
        cy += m_cxDefaultGap;
    }
    CSize size;
    size.cx = cx;
    size.cy = cy;
    return size;
}

// Tells the toolbar control the picture size and the current button size, lets it resize itself, and has the frame
// lay out its bars again.
// FIXED (was ORIGINAL QUIRK): pass MAKELONG(width, width) to TB_SETBUTTONWIDTH (min and max width) instead of (width, height).
// 0x0041fb10
void CFlatToolBar::UpdateSizes()
{
    const SIZE& button = m_showText ? m_textButtonSize : m_buttonSize;
    const int width = button.cx;
    const int height = button.cy;
    SendMessage(m_hWnd, TB_SETBITMAPSIZE, 0, MAKELONG(m_imageSize.cx, m_imageSize.cy));
    SendMessage(m_hWnd, TB_SETBUTTONSIZE, 0, MAKELONG(width, height));
    SendMessage(m_hWnd, TB_SETBUTTONWIDTH, 0, MAKELONG(width, width));
    SendMessage(m_hWnd, TB_AUTOSIZE, 0, 0);
    CFrameWnd* frame = GetParentFrame();
    if (frame != NULL) {
        frame->RecalcLayout();
    }
}
