// ChroniclesKit.exe statistics page controls: CIconLabel, a static text control that can draw an icon in
// front of or after its text in the parent's font, and CScoreBar, a child window that shows a score as a
// row of sprites on a copy of the page background with the number drawn over it. Members are in
// src/icon_label.cpp and src/score_bar.cpp; the DECLARE_MESSAGE_MAP members are written out.
#pragma once
#include "mfc_app.h"
#include "dib.h"
#include "sprite.h"
#include "layout_check.h"

class CIconLabel : public CStatic {  // vtable 0x0040c400 (GetRuntimeClass is CStatic's)
public:
    int m_iconAlign;    // +0x40 1 = icon at the left of the text, otherwise at the right
    HICON m_hIcon;      // +0x44 NULL when constructed = no icon
    int m_iconWidth;    // +0x48
    int m_value4c;      // +0x4c not used by the class itself

    CIconLabel();
    virtual ~CIconLabel();
    void OnPaint();  // WM_PAINT

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040c3d0
    static const AFX_MSGMAP messageMap;               // 0x0040c3c8 (its _GetBaseMessageMap is CScoreBar's, folded)
};
VALIDATE_SIZE(CIconLabel, 0x50);
VALIDATE_OFFSET(CIconLabel, m_iconAlign, 0x40);
VALIDATE_OFFSET(CIconLabel, m_hIcon, 0x44);
VALIDATE_OFFSET(CIconLabel, m_iconWidth, 0x48);

class CScoreBar : public CWnd {  // vtable 0x0040c700 (GetRuntimeClass is CWnd's)
public:
    Dib* m_background;        // +0x40 the page's background the bar is cut from
    Sprite* m_sprite;         // +0x44 one unit of the score
    Sprite* m_overflowSprite; // +0x48 drawn after a single m_sprite when the units do not fit
    Dib m_image;              // +0x4c the bar's own surface (info at +0x64)
    int m_score;              // +0x6c
    int m_textX;              // +0x70 x of the score text (100 once a score is drawn)

    CScoreBar();
    virtual ~CScoreBar();
    virtual BOOL Create(Dib* background, Sprite* sprite, Sprite* overflowSprite, const RECT& rect, CWnd* pParentWnd,
                        DWORD dwStyle = (DWORD)-1, UINT nID = 0, CCreateContext* pContext = NULL);  // vtable +0xc0
    void SetScore(int score);
    void Render();
    void OnPaint();  // WM_PAINT

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040c6d0
    static const AFX_MSGMAP messageMap;               // 0x0040c6c8
};
VALIDATE_SIZE(CScoreBar, 0x74);
VALIDATE_OFFSET(CScoreBar, m_background, 0x40);
VALIDATE_OFFSET(CScoreBar, m_image, 0x4c);
VALIDATE_OFFSET(CScoreBar, m_score, 0x6c);
VALIDATE_OFFSET(CScoreBar, m_textX, 0x70);
