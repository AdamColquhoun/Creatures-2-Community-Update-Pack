// OwnerKit.exe photo film strip: the photo page's "m_wndPhoto" (CPhotoPage member at +0x1e4,
// created over the dialog's IDC_PHOTOWND_PLACEHOLDER static: both names are in the page's error messages; the class name
// itself is not in the binary). A CWnd that draws the creature's photos (120 x 140 pixel sprites) side by side as a strip
// of film: each photo between two 8-pixel black bars, with film.s16's edge sprites above and below it (the selected
// photo's own pair of edges), centred vertically. The strip is dragged sideways with the mouse; a click selects a photo
// (and tells the parent with WM_PHOTO_SELECTED), a double click selects and centres it.
// Layout from the constructor 0x0040a180 / destructor 0x0040a230 (member order and offsets) and the page's layout (the
// member spans 0x9c bytes up to CPhotoPage +0x280). No DECLARE_DYNAMIC (GetRuntimeClass is CWnd's).
// Members are in src/photo_wnd.cpp; the DECLARE_MESSAGE_MAP members are written out.
#pragma once
#include "mfc_app.h"
#include "mfc_gdi.h"
#include "layout_check.h"
#include "dib.h"
#include "sprite_file.h"

// Posted to the parent when a click selects a photo (CPhotoPage's map: OnPhotoSelected).
static const UINT WM_PHOTO_SELECTED = WM_APP + 0x48;

// The film strip of the photo page: shows, scrolls and selects the album's photos.
class CPhotoWnd : public CWnd {  // vtable 0x00410a18 (GetRuntimeClass is CWnd's); 0x9c bytes
public:
    SpriteFile* m_photos;  // +0x40 the album shown (the page's), NULL = none
    Dib m_canvas;          // +0x44 the strip, rendered by Render and painted by OnPaint
    UINT m_timer;          // +0x64 the scroll timer (SetTimer), 0 = none
    int m_selection;       // +0x68 the selected photo, kNoSelection = none
    int m_scroll;          // +0x6c strip x at the window's left edge
    BOOL m_dragging;       // +0x70 the left button is down (mouse captured)
    CPoint m_dragPoint;    // +0x74 the mouse position of the last drag step
    int m_scrollTarget;    // +0x7c where OnTimer moves m_scroll to
    int m_scrollSpeed;     // +0x80 OnTimer's step (it grows by one each tick)
    CString m_directory;   // +0x84 the Applet Data directory (given to Create)
    SpriteFile m_frame;    // +0x88 film.s16: the film's edges (0 / 1 bottom / top, 2 / 3 the selected photo's)

    enum { kNoSelection = -1 };

    CPhotoWnd();
    virtual ~CPhotoWnd();
    virtual BOOL Create(const RECT& rect, CWnd* pParentWnd, UINT nID, LPCSTR directory);  // vtable +0xc0 (new)
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);                                        // vtable +0x64
    void SetPhotos(SpriteFile* photos);    // shows an album (NULL: none), nothing selected, scrolled to the start
    void Select(int index, BOOL scroll);   // selects a photo (kNoSelection: none); scroll: centre it
    int GetSelection() const { return m_selection; }
    void SelectNext();
    void SelectPrevious();
    int HitTest(const CPoint& point);      // the photo under a client x, kNoSelection when none
    void Render();                         // draws the strip into m_canvas

    void OnPaint();                                                // WM_PAINT
    int OnCreate(LPCREATESTRUCT lpCreateStruct);                   // WM_CREATE
    void OnTimer(UINT nIDEvent);                                   // WM_TIMER
    void OnDestroy();                                              // WM_DESTROY
    void OnLButtonDown(UINT nFlags, CPoint point);                 // WM_LBUTTONDOWN
    void OnLButtonUp(UINT nFlags, CPoint point);                   // WM_LBUTTONUP
    void OnMouseMove(UINT nFlags, CPoint point);                   // WM_MOUSEMOVE
    BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);     // WM_SETCURSOR
    void OnLButtonDblClk(UINT nFlags, CPoint point);               // WM_LBUTTONDBLCLK

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x00410928
    static const AFX_MSGMAP messageMap;               // 0x00410920
    // folded into CScoreBar::_GetBaseMessageMap 0x0040c0b0 (that row's): returns &CWnd::messageMap
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
};
VALIDATE_SIZE(CPhotoWnd, 0x9c);
VALIDATE_OFFSET(CPhotoWnd, m_photos, 0x40);
VALIDATE_OFFSET(CPhotoWnd, m_canvas, 0x44);
VALIDATE_OFFSET(CPhotoWnd, m_timer, 0x64);
VALIDATE_OFFSET(CPhotoWnd, m_selection, 0x68);
VALIDATE_OFFSET(CPhotoWnd, m_scroll, 0x6c);
VALIDATE_OFFSET(CPhotoWnd, m_dragging, 0x70);
VALIDATE_OFFSET(CPhotoWnd, m_dragPoint, 0x74);
VALIDATE_OFFSET(CPhotoWnd, m_scrollTarget, 0x7c);
VALIDATE_OFFSET(CPhotoWnd, m_scrollSpeed, 0x80);
VALIDATE_OFFSET(CPhotoWnd, m_directory, 0x84);
VALIDATE_OFFSET(CPhotoWnd, m_frame, 0x88);
