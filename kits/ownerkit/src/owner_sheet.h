// OwnerKit.exe's own property sheet, the kit's main window: a CBaseSheet holding the cover page, the five kit pages
// (Owner, Family, Life, Birth, Photo) and the tab icons. Members are in src/owner_sheet.cpp; IMPLEMENT_DYNAMIC (CRuntimeClass 0x004105d0, no
// CreateObject) and DECLARE_MESSAGE_MAP (map 0x004105e8) are written out.
// Layout from the constructor 0x00408d80 (member construction order and offsets), the destructor 0x00408e90, the size in
// the class record (0xfa8, = COwnerKitApp::InitInstance's `new`) and the member offsets OnGameConnected 0x00409060 uses.
// BreedersKit.exe's CBreedersSheet with five pages instead of two.
#pragma once
#include "base_sheet.h"
#include "cover_page.h"
#include "owner_page.h"
#include "life_span_page.h"
#include "family_page.h"
#include "certificate_page.h"
#include "photo_page.h"
#include "layout_check.h"

// The Owner's Kit window; it refreshes its pages when the game reports a change.
class COwnerSheet : public CBaseSheet {  // vtable 0x00410650, CRuntimeClass 0x004105d0; 0xfa8 bytes
public:
    CCoverPage m_cover;              // +0x19c page "Owner.bmp" (added by the constructor)
    COwnerPage m_owner;              // +0x260 the other pages are added once the game is connected
    CLifeSpanPage m_lifeSpan;        // +0x894
    CFamilyPage m_family;            // +0x9a8
    CCertificatePage m_certificate;  // +0xab0
    CPhotoPage m_photo;              // +0xd04
    CImageList m_images;             // +0xfa0 the tab icons (bitmap 0x89)

    COwnerSheet(LPCSTR pszCaption, CWnd* pParentWnd);  // 0x00408d80
    virtual ~COwnerSheet();                            // 0x00408e90 (scalar deleting destructor 0x00408e70)

    virtual BOOL OnInitDialog();                    // vtable +0xc8 0x00408f60: the applet menu
    virtual BOOL OnGameConnected(GameLink* game);   // vtable +0xcc 0x00409060: adds the pages and the tab icons
    virtual void SetPaused(BOOL paused);            // vtable +0xd4 0x004092b0
    virtual void OnMessage6();                      // vtable +0xd8 0x004092c0: the pages follow the selected creature
    virtual void OnMessage7();                      // vtable +0xdc 0x00409360
    virtual void OnMessage9();                      // vtable +0xe0 0x00409390
    virtual void OnMessage8();                      // vtable +0xe4 0x00409310

    void OnInitMenu(CMenu* pMenu);                  // WM_INITMENU 0x004093b0
    void OnOnTop();                                 // command 0x8008 (applet menu "Keep on top") 0x004093e0

    static const CRuntimeClass classCOwnerSheet;       // 0x004105d0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00 0x00408d70

    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30 0x00408f50
    static const AFX_MSGMAP_ENTRY _messageEntries[];   // 0x004105f0
    static const AFX_MSGMAP messageMap;                // 0x004105e8
};
VALIDATE_SIZE(COwnerSheet, 0xfa8);
VALIDATE_OFFSET(COwnerSheet, m_cover, 0x19c);
VALIDATE_OFFSET(COwnerSheet, m_owner, 0x260);
VALIDATE_OFFSET(COwnerSheet, m_lifeSpan, 0x894);
VALIDATE_OFFSET(COwnerSheet, m_family, 0x9a8);
VALIDATE_OFFSET(COwnerSheet, m_certificate, 0xab0);
VALIDATE_OFFSET(COwnerSheet, m_photo, 0xd04);
VALIDATE_OFFSET(COwnerSheet, m_images, 0xfa0);
