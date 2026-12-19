// ChroniclesKit.exe historical page: a CBasePage (dialog 0x85) listing every creature that has a register
// in the game's History directory (src/game_log.h, src/creature_register.h), one list row per
// "cr_<moniker>" file: name, sex, genus, state, life stage, birth time, mother and father. Members are in
// src/historical_page.cpp; the DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP members are written out.
#pragma once
#include "base_page.h"
#include "base_sheet.h"
#include "creature_register.h"
#include "game_log.h"

class CHistoricalPage : public CBasePage {  // vtable 0x0040c1f8, CRuntimeClass 0x0040c1c0
public:
    CListCtrl m_list;      // +0x9c control 0x407 (m_hWnd at +0xbc, vtable 0x0040c2f0)
    CBaseSheet* m_sheet;   // +0xdc the owning sheet (set by SetSheet)
    CGameLog m_log;        // +0xe0 the History directory's creature registers

    CHistoricalPage();
    virtual ~CHistoricalPage();
    void SetSheet(CBaseSheet* sheet);
    void FillList();
    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c
    virtual BOOL OnInitDialog();                      // vtable +0xc4

    static CObject* __stdcall CreateObject();
    static const CRuntimeClass classCHistoricalPage;  // 0x0040c1c0 (its _GetBaseClass is CBasePage::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040c1e0 (empty)
    static const AFX_MSGMAP messageMap;               // 0x0040c1d8 (its _GetBaseMessageMap is CBasePage::GetMessageMap, folded)
};
VALIDATE_SIZE(CHistoricalPage, 0x100);
VALIDATE_OFFSET(CHistoricalPage, m_list, 0x9c);
VALIDATE_OFFSET(CHistoricalPage, m_sheet, 0xdc);
VALIDATE_OFFSET(CHistoricalPage, m_log, 0xe0);
