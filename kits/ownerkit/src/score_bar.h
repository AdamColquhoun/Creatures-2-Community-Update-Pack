// OwnerKit.exe score bar (ChroniclesKit.exe's statistics page control CScoreBar, unused here): a CWnd that
// shows a score as a row of sprites over a background picture, with the number drawn on top. OwnerKit.exe links its object
// file but uses none of it: the linker kept only what the message map 0x00410cf0 references (OnPaint 0x0040c0c0 and the
// base-map getter 0x0040c0b0); the constructor, destructor, Create, SetScore, Render, GetMessageMap and the vtable were
// discarded. Layout from ChroniclesKit.exe's class; OwnerKit.exe's OnPaint evidences m_image +0x4c, m_score +0x6c and
// m_textX +0x70. Members are in src/score_bar.cpp; the DECLARE_MESSAGE_MAP members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dib.h"
#include "sprite.h"

// A score shown as a bar of sprites with the number on top (only its painting code survives in OwnerKit.exe).
class CScoreBar : public CWnd {
public:
    Dib* m_background;        // +0x40 (ChroniclesKit.exe)
    Sprite* m_sprite;         // +0x44 (ChroniclesKit.exe)
    Sprite* m_overflowSprite; // +0x48 (ChroniclesKit.exe)
    Dib m_image;              // +0x4c the rendered bar
    int m_score;              // +0x6c the number shown
    int m_textX;              // +0x70 x of the number (its shadow is drawn one pixel right and down)

    void OnPaint();  // WM_PAINT

    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x00410cf8
    static const AFX_MSGMAP messageMap;               // 0x00410cf0
    // 0x0040c0b0: returns &CWnd::messageMap; shared by identical-code folding with the base-map getters of CNameEdit
    // (map 0x0040fef8), the photo page's film strip (0x00410920) and CIconLabel (0x00410bf8): the kept copy is this unit's
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
};
// no VALIDATE_SIZE: nothing in OwnerKit.exe allocates or embeds a CScoreBar (ChroniclesKit.exe: 0x74)
VALIDATE_OFFSET(CScoreBar, m_image, 0x4c);
VALIDATE_OFFSET(CScoreBar, m_score, 0x6c);
VALIDATE_OFFSET(CScoreBar, m_textX, 0x70);
