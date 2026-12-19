// GraveyardKit.exe: the gravestone window, the child window both the Graveyard page (CGraveyardPage
// +0x180) and the New Deaths page (CSnuffedItPage +0x1f0) show. The name is the pages' own error message "Internal error
// (CGraveWnd::Create() failed)" (0x004103dc); the class has no CRuntimeClass (GetRuntimeClass is CWnd's).
// It draws Grave.bmp (a gravestone) with the dead creature's photo, name, "Born: <date>" / "Died: <date>" and epitaph
// engraved on it (each text three times: a light copy one pixel lower, a black copy one pixel higher and the grey text: a
// chiselled look). While editable (the New Deaths page with "Preview" unchecked) the epitaph is a multi-line edit box over
// the stone and two buttons beside the photo step through the creature's photo album (History\Photo_<moniker>.s16).
// Layout from the constructor 0x00405320 / destructor 0x004054d0 (member order and offsets, the inline CFont and
// SpriteFile constructors) and the pages (the member spans 0x1bc bytes: CGraveyardPage +0x180..+0x33c, its register
// pointer follows at +0x33c). Members are in src/grave_wnd.cpp; the DECLARE_MESSAGE_MAP members are written out.
#pragma once
#include "mfc_app.h"
#include "mfc_gdi.h"
#include "layout_check.h"
#include "dib.h"
#include "sprite_file.h"
#include "creature_register.h"

// Child control ids (the window's own message map: EN_CHANGE of the epitaph, BN_CLICKED of the buttons)
static const UINT IDC_EPITAPH = 0x63;
static const UINT IDC_NEXT_PHOTO = 0x64;
static const UINT IDC_PREVIOUS_PHOTO = 0x65;

// The gravestone picture with the creature's photo, name, dates and epitaph; optionally editable.
class CGraveWnd : public CWnd {  // vtable 0x0040cbf0 (GetRuntimeClass is CWnd's); 0x1bc bytes
public:
    CString m_imageDir;          // +0x40 the Applet Data directory (Grave.bmp), given to Create
    CString m_photoDir;          // +0x44 the History directory (the photo albums), given to Create
    Dib m_background;            // +0x48 Grave.bmp as loaded
    Dib m_canvas;                // +0x68 Grave.bmp with the photo drawn on it (painted by OnPaint)
    CRect m_area;                // +0x88 the rectangle given to Create: OnCreate centres the window in it
    CFont m_font;                // +0x98 16-pixel bold font of the engraving and the epitaph box
    CCreatureRegister* m_record; // +0xa0 the creature shown (the page's register), NULL = an empty stone
    CRect m_epitaphRect;         // +0xa4 where the epitaph is engraved (and the edit box goes)
    CRect m_nameRect;            // +0xb4 the name
    CRect m_datesRect;           // +0xc4 "Born: ..." (the "Died: ..." line is drawn 16 pixels lower)
    CRect m_photoRect;           // +0xd4 the photo (120 x 140 pixels)
    BOOL m_editable;             // +0xe4 epitaph box and photo buttons shown (SetEditable)
    CEdit m_epitaph;             // +0xe8 IDC_EPITAPH (vtable copy 0x0040ccc8)
    CButton m_next;              // +0x128 ">" right of the photo, IDC_NEXT_PHOTO (vtable copy 0x0040c890)
    CButton m_previous;          // +0x168 "<" left of the photo, IDC_PREVIOUS_PHOTO
    SpriteFile m_photos;         // +0x1a8 the creature's photo album

    CGraveWnd();
    virtual ~CGraveWnd();
    // vtable +0xc0 (new): a child window over rect; the directories are kept for OnCreate / LoadPhotos
    virtual BOOL Create(LPCSTR imageDir, LPCSTR photoDir, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);  // vtable +0x64
    void SetRecord(CCreatureRegister* record);       // shows a creature (NULL: none) and loads its album
    void SetEditable(BOOL editable);                 // the epitaph box and the photo buttons on or off
    void LoadPhotos();                               // m_photos = the record's album (empty when there is none)
    void UpdateControls();                           // shows / hides the edit box and the buttons

    int OnCreate(LPCREATESTRUCT lpCreateStruct);   // WM_CREATE
    void OnPaint();                                // WM_PAINT
    void OnMouseMove(UINT nFlags, CPoint point);   // WM_MOUSEMOVE
    void OnEpitaphChange();                        // EN_CHANGE IDC_EPITAPH
    void OnNextPhoto();                            // BN_CLICKED IDC_NEXT_PHOTO
    void OnPreviousPhoto();                        // BN_CLICKED IDC_PREVIOUS_PHOTO

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040cb48
    static const AFX_MSGMAP messageMap;               // 0x0040cb40
    // folded into CIconLabel::_GetBaseMessageMap 0x0040a030 (that row's): returns &CWnd::messageMap
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
};
VALIDATE_SIZE(CGraveWnd, 0x1bc);
VALIDATE_OFFSET(CGraveWnd, m_imageDir, 0x40);
VALIDATE_OFFSET(CGraveWnd, m_photoDir, 0x44);
VALIDATE_OFFSET(CGraveWnd, m_background, 0x48);
VALIDATE_OFFSET(CGraveWnd, m_canvas, 0x68);
VALIDATE_OFFSET(CGraveWnd, m_area, 0x88);
VALIDATE_OFFSET(CGraveWnd, m_font, 0x98);
VALIDATE_OFFSET(CGraveWnd, m_record, 0xa0);
VALIDATE_OFFSET(CGraveWnd, m_epitaphRect, 0xa4);
VALIDATE_OFFSET(CGraveWnd, m_nameRect, 0xb4);
VALIDATE_OFFSET(CGraveWnd, m_datesRect, 0xc4);
VALIDATE_OFFSET(CGraveWnd, m_photoRect, 0xd4);
VALIDATE_OFFSET(CGraveWnd, m_editable, 0xe4);
VALIDATE_OFFSET(CGraveWnd, m_epitaph, 0xe8);
VALIDATE_OFFSET(CGraveWnd, m_next, 0x128);
VALIDATE_OFFSET(CGraveWnd, m_previous, 0x168);
VALIDATE_OFFSET(CGraveWnd, m_photos, 0x1a8);
