// ChroniclesKit.exe statistics page: a CBasePage (dialog 0x82) showing the running game's time
// ("n days, n hours, n mins") and six scores as CScoreBar sprite rows. While the page is active a
// 10-second timer polls the game through CAOS macros (GameLink::SendMacro) unless the game is paused.
// What each of the six scores ("scor 0" .. "scor 5") measures is decided by the game, not this page.
// Members are in src/statistics_page.cpp; the DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP members are written out.
#pragma once
#include "base_page.h"
#include "base_sheet.h"
#include "dib.h"
#include "sprite_file.h"
#include "stats_controls.h"

class CStatisticsPage : public CBasePage {  // vtable 0x0040c510, CRuntimeClass 0x0040c4c0
public:
    CIconLabel m_label3f2;   // +0x9c  control 0x3f2
    CIconLabel m_label3f4;   // +0xec  control 0x3f4
    CIconLabel m_label3f3;   // +0x13c control 0x3f3
    CIconLabel m_label3f5;   // +0x18c control 0x3f5
    CIconLabel m_label3f0;   // +0x1dc control 0x3f0
    CIconLabel m_label3f6;   // +0x22c control 0x3f6
    CIconLabel m_label3f1;   // +0x27c control 0x3f1
    CStatic m_timeText;      // +0x2cc control 0x3e8 (vtable 0x0040c608): the game time
    CScoreBar m_score1;      // +0x30c over control 0x3ea, "scor 1"
    CScoreBar m_score3;      // +0x380 over control 0x3ec, "scor 3"
    CScoreBar m_score0;      // +0x3f4 over control 0x3eb, "scor 0"
    CScoreBar m_score4;      // +0x468 over control 0x3ed, "scor 4"
    CScoreBar m_score2;      // +0x4dc over control 0x3ee, "scor 2"
    CScoreBar m_score5;      // +0x550 over control 0x3e9, "scor 5"
    UINT_PTR m_timer;        // +0x5c4 SetTimer id, 0 = not running
    CBaseSheet* m_sheet;     // +0x5c8 the owning sheet (set by SetSheet)
    Dib m_background;        // +0x5cc StatBack.bmp
    SpriteFile m_sprites;    // +0x5ec StatSprites.s16 (images.m_pData at +0x5f0)

    CStatisticsPage();
    virtual ~CStatisticsPage();
    void SetSheet(CBaseSheet* sheet);
    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c
    virtual BOOL OnInitDialog();                      // vtable +0xc4
    virtual BOOL OnSetActive();                       // vtable +0xe0
    virtual BOOL OnKillActive();                      // vtable +0xe4
    void OnTimer(UINT nIDEvent);                      // WM_TIMER
    void EnableTimer(BOOL enable);
    void UpdateTime();
    void UpdateScores();

    static CObject* __stdcall CreateObject();
    static const CRuntimeClass classCStatisticsPage;  // 0x0040c4c0 (its _GetBaseClass is CBasePage::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040c4e0
    static const AFX_MSGMAP messageMap;               // 0x0040c4d8 (its _GetBaseMessageMap is CBasePage::GetMessageMap, folded)
};
VALIDATE_SIZE(CStatisticsPage, 0x600);
VALIDATE_OFFSET(CStatisticsPage, m_label3f2, 0x9c);
VALIDATE_OFFSET(CStatisticsPage, m_timeText, 0x2cc);
VALIDATE_OFFSET(CStatisticsPage, m_score1, 0x30c);
VALIDATE_OFFSET(CStatisticsPage, m_score5, 0x550);
VALIDATE_OFFSET(CStatisticsPage, m_timer, 0x5c4);
VALIDATE_OFFSET(CStatisticsPage, m_sheet, 0x5c8);
VALIDATE_OFFSET(CStatisticsPage, m_background, 0x5cc);
VALIDATE_OFFSET(CStatisticsPage, m_sprites, 0x5ec);
