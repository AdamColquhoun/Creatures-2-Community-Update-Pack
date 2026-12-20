// BreedersKit.exe cover page (shared kit code, ported from ObservationKit.exe / ChroniclesKit.exe, all members identical):
// the first page of the sheet, shown before the game is connected. A CBasePage (tiled wallpaper) with one picture from
// the game's Applet Data directory (here "SexCover.bmp") centred on it. Members are in src/cover_page.cpp; the
// DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP members are written out.
#pragma once
#include "base_page.h"
#include "base_sheet.h"
#include "dib.h"

class CCoverPage : public CBasePage {  // vtable 0x00410068, CRuntimeClass 0x00410000
public:
    CBaseSheet* m_sheet;   // +0x9c the owning sheet (set by Init)
    Dib m_image;           // +0xa0 the cover bitmap
    CString m_imageFile;   // +0xc0 its file name in the Applet Data directory

    CCoverPage();
    virtual ~CCoverPage();
    void Init(CBaseSheet* sheet, UINT nIDTemplate, LPCSTR imageFile);
    int OnCreate(LPCREATESTRUCT lpCreateStruct);   // WM_CREATE
    void OnPaint();                                // WM_PAINT
    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c

    static CObject* __stdcall CreateObject();
    static const CRuntimeClass classCCoverPage;       // 0x00410000 (its _GetBaseClass is CBasePage::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // ObservationKit.exe 0x0040be88
    static const AFX_MSGMAP messageMap;               // 0x00410018 (its _GetBaseMessageMap is CBasePage::GetMessageMap, folded)
};
VALIDATE_SIZE(CCoverPage, 0xc4);
VALIDATE_OFFSET(CCoverPage, m_sheet, 0x9c);
VALIDATE_OFFSET(CCoverPage, m_image, 0xa0);
VALIDATE_OFFSET(CCoverPage, m_imageFile, 0xc0);
