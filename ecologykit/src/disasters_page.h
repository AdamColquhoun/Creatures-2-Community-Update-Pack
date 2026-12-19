// EcologyKit.exe "Disasters" property page (the name is the dialog template's caption): an unfinished feature, an empty
// ClassWizard page, a CPropertyPage subclass (not a CBasePage: its class record's base getter returns
// RUNTIME_CLASS(CPropertyPage)). CEcologySheet constructs it (member +0x4bcc) but never adds it to the sheet. Members are in
// src/disasters_page.cpp; IMPLEMENT_DYNCREATE (CRuntimeClass 0x0040ddc0) and DECLARE_MESSAGE_MAP (map 0x0040ddd8, no
// entries) are written out.
// Layout from the constructor 0x00405560 (CPropertyPage(0x85, 0), one dword at +0x90) and the class record's size 0x94
// (= CreateObject's `new` 0x94).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDisastersPage : public CPropertyPage {  // vtable 0x0040ddf8 (62 slots), CRuntimeClass 0x0040ddc0; 0x94 bytes
public:
    int m_unused;  // +0x90 set to 0 by the constructor, never read

    CDisastersPage();                                  // 0x00405560
    virtual ~CDisastersPage();                         // 0x004055b0 (scalar deleting destructor 0x00405590)
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x8c 0x004055c0

    static CObject* __stdcall CreateObject();          // 0x004054f0
    static const CRuntimeClass classCDisastersPage;    // 0x0040ddc0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00 0x00405550

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x004055d0
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30 0x004055e0
    static const AFX_MSGMAP_ENTRY _messageEntries[];   // 0x0040dde0 (the terminator only)
    static const AFX_MSGMAP messageMap;                // 0x0040ddd8
};
VALIDATE_SIZE(CDisastersPage, 0x94);
VALIDATE_OFFSET(CDisastersPage, m_unused, 0x90);
