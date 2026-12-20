// Creatures2.exe flat toolbar (CFlatToolBar).
//
// An MFC CToolBar drawn in the flat (Internet Explorer 4) style, with a gripper to drag it by, and optional captions
// under the button pictures (ShowText). The button sizes are recalculated from the picture and caption sizes. All
// the game's toolbars are built on it: the main, kit and pointer toolbars directly, the speech toolbar through
// CBetterToolBar (src/better_tool_bar.h). Part of the UI library at the bottom of the image. Members are in
// src/flat_tool_bar.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// A flat-style toolbar with a gripper and optional button captions.
class CFlatToolBar : public CToolBar {  // vtable 0x00464014, CRuntimeClass 0x00463ff0 (IMPLEMENT_DYNAMIC, base CToolBar), 0xc8 bytes
public:
    // DECLARE_DYNAMIC members first
    static const CRuntimeClass classCFlatToolBar;     // 0x00463ff0 (its _GetBaseClass 0x0041f120 returns RUNTIME_CLASS(CToolBar))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, (class 153) 0x00404d10

    BOOL m_showText;        // +0xa0 the buttons show their texts (ShowText)
    int m_buttonWidth;      // +0xa4 the widest text (30 at first; texts of 60 pixels or more are ignored)
    int m_textHeight;       // +0xa8 the tallest text
    SIZE m_imageSize;       // +0xac the button pictures' size
    SIZE m_textButtonSize;  // +0xb4 with the texts
    SIZE m_buttonSize;      // +0xbc without them
    UINT m_textId;          // +0xc4 the string resource of the button texts

    CFlatToolBar();                                   // (class 153) 0x0041f130 the sizes 0, button width 30, no gap
    // (class 153) 0x0041f1b0 the toolbar resource, its texts (string textId, "\n" separated), the sizes: TRUE when both loaded
    BOOL LoadToolBar(UINT id, UINT textId, const SIZE& imageSize);
    BOOL LoadToolBar(LPCSTR resource);                // (class 153) 0x0041f210 TBSTYLE_FLAT added
    BOOL LoadBitmap(LPCSTR resource);                 // (class 153) 0x0041f240 TBSTYLE_FLAT added
    BOOL LoadButtonText(UINT id);                     // (class 153) 0x0041f270 (CException reported)
    BOOL SetButtonTexts(LPCSTR texts);                // (class 153) 0x0041f300 the buttons' texts in order, the rest ""
    // (class 153) 0x0041f480 the text, and the widest / tallest text measured in the bar's font (ORIGINAL BUG: its DC is not released)
    BOOL SetButtonText(int index, LPCSTR text);
    void DrawGripper(CDC* dc, RECT* rect);            // (class 153) 0x0041f560 two 3D bars unless floating; rect moved past them
    void EraseNonClient();                            // (class 153) 0x0041f670 the borders, background and gripper
    // (class 153) vtable +0xd8? 0x0041f770 MFC's update, then checked check boxes stay pressed; redrawn when a style changed
    virtual void OnUpdateCmdUI(CFrameWnd* target, BOOL disableIfNoHandler);
    void OnWindowPosChanging(LPWINDOWPOS position);   // (class 153) 0x0041f890 CToolBar's
    void OnPaint();                                   // (class 153) 0x0041f8a0 CToolBar's, then EraseNonClient
    void OnNcPaint();                                 // (class 153) 0x0041f8c0 nothing (EraseNonClient paints)
    // (class 153) 0x0041f8d0 CToolBar's, then room for the gripper unless floating
    void OnNcCalcSize(BOOL calcValidRects, NCCALCSIZE_PARAMS* params);
    // (class 153) 0x0041f920 past the button count a new button (TB_INSERTBUTTON), else CToolBar's
    void SetButtonInfo(int index, UINT id, UINT style, int image);
    virtual void ShowText(BOOL show);                 // (class 153) vtable +0xec 0x0041f9b0 the button size with / without texts
    void CalcSizes();                                 // (class 153) 0x0041fa20 both button sizes from the image and text sizes
    // (class 153) vtable +0xc8? 0x0041fac0 CToolBar's, the sizes refreshed, the gap added under the texts (unless mode bit 0x08)
    virtual CSize CalcDynamicLayout(int length, DWORD mode);
    void UpdateSizes();                               // (class 153) 0x0041fb10 the toolbar control's sizes, the frame laid out

    // DECLARE_MESSAGE_MAP (0x00463f70: WM_WINDOWPOSCHANGING, WM_PAINT, WM_NCPAINT, WM_NCCALCSIZE)
    static const AFX_MSGMAP messageMap;
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30, (class 153) 0x00404d50
};
VALIDATE_SIZE(CFlatToolBar, 0xc8);
VALIDATE_OFFSET(CFlatToolBar, m_showText, 0xa0);
VALIDATE_OFFSET(CFlatToolBar, m_textId, 0xc4);
