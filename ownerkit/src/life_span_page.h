// OwnerKit.exe life-span page: the "Life" tab (dialog 0x83), a CBasePage (tiled sheet
// wallpaper) holding a list of the selected creature's life events (date, time, details) read from the game's "GameLog"
// file in the history directory: one line per event, "<moniker>|<time>|<event letter><argument>|...".
// Layout from the constructor 0x004071b0 / destructor 0x00407270 (member order and offsets), the class record's size
// (0x114, = CreateObject's `new`) and DoDataExchange 0x00407330 (control id). Its SetSheet is CFamilyPage's 0x004062c0
// by identical-code folding (m_sheet at +0xdc in both); this unit writes its own copy without a row.
// Members are in src/life_span_page.cpp; the DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP members are written out.
#pragma once
#include "base_page.h"
#include "game_log.h"
#include "sprite_file.h"

class COwnerSheet;

// The "Life" tab: a dated list of the selected creature's life events.
class CLifeSpanPage : public CBasePage {  // vtable 0x004100e8, CRuntimeClass 0x004100b0; 0x114 bytes
public:
    CListCtrl m_list;          // +0x9c id 0x402 the events (constructed inline: CListCtrl's vtable 0x004101f4)
    COwnerSheet* m_sheet;      // +0xdc the owning sheet (NULL when constructed)
    SpriteFile m_sprites;      // +0xe0 StatSprites.s16 (loaded by OnInitDialog, never drawn)
    CGameLog m_log;            // +0xf4 the history directory's creature registers

    CLifeSpanPage();
    virtual ~CLifeSpanPage();
    void SetSheet(COwnerSheet* sheet);  // 0x004062c0 (folded into CFamilyPage::SetSheet)
    void Update();                      // the selected creature's events
    void ShowEvents(DWORD moniker);     // fills the list from the GameLog file
    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c
    virtual BOOL OnInitDialog();                      // vtable +0xc4

    static CObject* __stdcall CreateObject();
    static const CRuntimeClass classCLifeSpanPage;    // 0x004100b0 (its _GetBaseClass is CBasePage::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x004100d0 (the end marker only)
    static const AFX_MSGMAP messageMap;               // 0x004100c8 (its _GetBaseMessageMap is CBasePage::GetMessageMap, folded)
};
VALIDATE_SIZE(CLifeSpanPage, 0x114);
VALIDATE_OFFSET(CLifeSpanPage, m_list, 0x9c);
VALIDATE_OFFSET(CLifeSpanPage, m_sheet, 0xdc);
VALIDATE_OFFSET(CLifeSpanPage, m_sprites, 0xe0);
VALIDATE_OFFSET(CLifeSpanPage, m_log, 0xf4);
