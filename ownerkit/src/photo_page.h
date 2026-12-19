// OwnerKit.exe photo page: the "Photo" tab (dialog 0x8a), a CBasePage (tiled sheet wallpaper)
// with the selected creature's photo album: Photo_<moniker>.s16 in the game's History directory, shown in a film strip
// (CPhotoWnd, src/photo_wnd.h) with "< Prev" / "Next >" / "Delete Photo" / "Take Photo" / "Export..." buttons and an
// "<n> (Of <count>)" counter. "Take Photo" asks the game for a 120 x 140 picture of the creature (CAOS "pic2" into a
// temporary .s16 file in the main directory) and adds it to the album; "Export..." saves the selected photo as a 24-bit
// .bmp.
// Layout from the constructor 0x004094e0 / destructor 0x00409620 (member order and offsets), the class record's size
// (0x29c, = CreateObject's `new`) and DoDataExchange 0x00409710 (control ids).
// Members are in src/photo_page.cpp; the DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP members are written out.
#pragma once
#include "base_page.h"
#include "photo_wnd.h"
#include "sprite_file.h"

class COwnerSheet;

// The "Photo" tab: browse, take, delete and export photos of the selected creature.
class CPhotoPage : public CBasePage {  // vtable 0x00410828, CRuntimeClass 0x00410760; 0x29c bytes
public:
    CButton m_export;          // +0x9c id 0x3fd "Export..."
    CStatic m_counter;         // +0xdc id 0x3ff "<n> (Of <count>)" or "-" (CStatic's vtable copy 0x00410510)
    CButton m_previous;        // +0x11c id 0x3f9 "< Prev"
    CButton m_next;            // +0x15c id 0x3f8 "Next >"
    CButton m_delete;          // +0x19c id 0x3fb "Delete Photo"
    COwnerSheet* m_sheet;      // +0x1dc the owning sheet (set by SetSheet; NULL when constructed)
    int m_unused;              // +0x1e0 0 when constructed, never used
    CPhotoWnd m_wndPhoto;      // +0x1e4 the film strip (window id 0xb0)
    SpriteFile m_photos;       // +0x280 the album (implicit constructor: its CArray's vtable 0x004101e0 and zeros)
    CString m_directory;       // +0x294 the History directory (OnInitDialog)
    CString m_fileName;        // +0x298 "Photo_<moniker>.s16", empty without a creature

    CPhotoPage();
    virtual ~CPhotoPage();
    void SetSheet(COwnerSheet* sheet);
    void Update();             // the selected creature's album
    void UpdateControls();     // the buttons and the counter for the strip's selection
    void OnPrevious();         // BN_CLICKED 0x3f9
    void OnNext();             // BN_CLICKED 0x3f8
    void OnDelete();           // BN_CLICKED 0x3fb
    void OnTakePhoto();        // BN_CLICKED 0x3fa
    void OnExport();           // BN_CLICKED 0x3fd
    LRESULT OnPhotoSelected(WPARAM wParam, LPARAM lParam);  // WM_PHOTO_SELECTED (from the strip)
    virtual void DoDataExchange(CDataExchange* pDX);        // vtable +0x8c
    virtual BOOL OnInitDialog();                            // vtable +0xc4

    static CObject* __stdcall CreateObject();
    static const CRuntimeClass classCPhotoPage;       // 0x00410760 (its _GetBaseClass is CBasePage::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x00410780
    static const AFX_MSGMAP messageMap;               // 0x00410778 (its _GetBaseMessageMap is CBasePage::GetMessageMap, folded)
};
VALIDATE_SIZE(CPhotoPage, 0x29c);
VALIDATE_OFFSET(CPhotoPage, m_export, 0x9c);
VALIDATE_OFFSET(CPhotoPage, m_counter, 0xdc);
VALIDATE_OFFSET(CPhotoPage, m_previous, 0x11c);
VALIDATE_OFFSET(CPhotoPage, m_next, 0x15c);
VALIDATE_OFFSET(CPhotoPage, m_delete, 0x19c);
VALIDATE_OFFSET(CPhotoPage, m_sheet, 0x1dc);
VALIDATE_OFFSET(CPhotoPage, m_unused, 0x1e0);
VALIDATE_OFFSET(CPhotoPage, m_wndPhoto, 0x1e4);
VALIDATE_OFFSET(CPhotoPage, m_photos, 0x280);
VALIDATE_OFFSET(CPhotoPage, m_directory, 0x294);
VALIDATE_OFFSET(CPhotoPage, m_fileName, 0x298);
