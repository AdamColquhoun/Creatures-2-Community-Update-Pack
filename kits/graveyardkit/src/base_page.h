// GraveyardKit.exe: base class for the kit's property pages (shared with the other kits): a
// CPropertyPage that tiles a background bitmap over its client area.
// Members are in src/base_page.cpp; the DECLARE_DYNCREATE
// and DECLARE_MESSAGE_MAP members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// Base for every page of the Graveyard kit's tabbed window.
class CBasePage : public CPropertyPage {  // vtable 0x0040c598, CRuntimeClass 0x0040c548
public:
    HBITMAP m_hBackground;  // +0x90 tile bitmap, NULL = default erase (none)
    int m_tileWidth;        // +0x94 x step and BitBlt width; SetBackground stores BITMAP::bmHeight here (see ORIGINAL BUG there)
    int m_tileHeight;       // +0x98 y step and BitBlt height; SetBackground stores BITMAP::bmWidth here

    CBasePage();
    CBasePage(UINT nIDTemplate, UINT nIDCaption = 0);
    virtual ~CBasePage();
    void SetBackground(HBITMAP hBitmap);
    BOOL OnEraseBkgnd(CDC* pDC);           // WM_ERASEBKGND
    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c
    virtual void BeginModalState();         // vtable +0x90
    virtual void EndModalState();           // vtable +0x94

    static CObject* __stdcall CreateObject();
    static CRuntimeClass* __stdcall _GetBaseClass();
    static const CRuntimeClass classCBasePage;        // 0x0040c548
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // ObservationKit.exe 0x0040bb00
    static const AFX_MSGMAP messageMap;               // 0x0040c560
};
VALIDATE_SIZE(CBasePage, 0x9c);
VALIDATE_OFFSET(CBasePage, m_hBackground, 0x90);
VALIDATE_OFFSET(CBasePage, m_tileWidth, 0x94);
VALIDATE_OFFSET(CBasePage, m_tileHeight, 0x98);
