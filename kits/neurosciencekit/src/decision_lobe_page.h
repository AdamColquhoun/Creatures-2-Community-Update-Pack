// NeuroscienceKit.exe Decisions property page (dialog 0x83): eighteen level bars, two for chemicals 57 and 58 and
// sixteen for the decision-lobe neurons the game reports. Members are in src/decision_lobe_page.cpp; the
// DECLARE_DYNCREATE / DECLARE_MESSAGE_MAP members are written out.
#pragma once

#include "base_page.h"
#include "base_sheet.h"
#include "dib.h"
#include "game_link.h"
#include "layout_check.h"
#include "level_bar.h"

class CDecisionLobePage : public CBasePage {  // CRuntimeClass 0x40d2b8; 0x758 bytes
public:
    CLevelBar m_primary0;             // +0x09c chemical 57 (control 0x3ee)
    CLevelBar m_primary1;             // +0x0f4 chemical 58 (control 0x3ef)
    CLevelBar m_decisions[16];        // +0x14c, 0x58-byte stride: the decision lobe's neurons
    CBaseSheet* m_sheet;              // +0x6cc
    GameLink* m_game;                 // +0x6d0, &m_sheet->m_game
    Dib m_smallBar;                   // +0x6d4 SmallBar.bmp: filled part
    Dib m_smallBarBack;               // +0x6f4 SmallBarBack.bmp: the rest
    Dib m_smallBar2;                  // +0x714 SmallBar2.bmp: filled part of a highlighted decision
    Dib m_smallBarBack2;              // +0x734 SmallBarBack2.bmp
    UINT_PTR m_timer;                 // +0x754 refresh timer (id 0x2a, 500 ms), 0 = stopped

    CDecisionLobePage();
    virtual ~CDecisionLobePage();
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual BOOL OnSetActive();
    virtual BOOL OnKillActive();
    void OnTimer(UINT nIDEvent);
    void OnDestroy();
    void SetSheet(CBaseSheet* sheet);
    void Refresh();

    static CObject* __stdcall CreateObject();
    static const CRuntimeClass classCDecisionLobePage;
    virtual CRuntimeClass* GetRuntimeClass() const;
    virtual const AFX_MSGMAP* GetMessageMap() const;
    static const AFX_MSGMAP_ENTRY _messageEntries[];
    static const AFX_MSGMAP messageMap;
};

VALIDATE_SIZE(CDecisionLobePage, 0x758);
VALIDATE_OFFSET(CDecisionLobePage, m_primary0, 0x09c);
VALIDATE_OFFSET(CDecisionLobePage, m_primary1, 0x0f4);
VALIDATE_OFFSET(CDecisionLobePage, m_decisions, 0x14c);
VALIDATE_OFFSET(CDecisionLobePage, m_sheet, 0x6cc);
VALIDATE_OFFSET(CDecisionLobePage, m_game, 0x6d0);
VALIDATE_OFFSET(CDecisionLobePage, m_smallBar, 0x6d4);
VALIDATE_OFFSET(CDecisionLobePage, m_smallBarBack, 0x6f4);
VALIDATE_OFFSET(CDecisionLobePage, m_smallBar2, 0x714);
VALIDATE_OFFSET(CDecisionLobePage, m_smallBarBack2, 0x734);
VALIDATE_OFFSET(CDecisionLobePage, m_timer, 0x754);
