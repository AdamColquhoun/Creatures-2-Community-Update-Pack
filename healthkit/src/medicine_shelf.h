// HealthKit.exe medicine shelves (code range 0x004048d0..0x00405850, constructor 0x00404b40; the same code as
// BreedersKit.exe's): a CWnd-derived control. It is CDoctorsPage's medicine cabinet (member +0x168, created over
// Shelves.bmp by CDoctorsPage::OnInitDialog 0x00407d60, which adds three shelves). It shows the medicines of a
// MedicineCabinet standing on shelves drawn in the background picture (or scattered at random when no shelf was added),
// painted double-buffered: the background, then each medicine faded (alpha 200 when it can be given, 64 when not), the
// selected one opaque in a red box, the one under the mouse opaque; a medicine that is not ready shows the time left
// ("mm:ss", the last ten seconds as plain seconds) in red. Moving the mouse over a medicine that can be given highlights
// it; a click makes the highlighted medicine the selection and tells the parent (WM_MEDICINE_SELECTED); UseSelected gives
// the selected medicine to the creature. A one-second timer repaints (the times left count down).
// No DECLARE_DYNAMIC (vtable slot 0 is CWnd::GetRuntimeClass); DECLARE_MESSAGE_MAP written out: vtable 0x00410c00 (CWnd's
// 48 slots: the destructor +0x04, GetMessageMap +0x30, PreCreateWindow +0x64, and the new Create at +0xc0), message map
// 0x00410b68 (base CWnd's through the folded 0x0040d830). 0x28c bytes (CDoctorsPage +0x168 .. +0x3f4).
// Layout from the constructor 0x00404b40, AddShelf 0x00405770 and the member accesses of every member function; members
// are in src/medicine_shelf.cpp.
#pragma once
#include "mfc_app.h"
#include "mfc_gdi.h"
#include "dib.h"
#include "medicine.h"
#include "layout_check.h"

class GameLink;

// Message to the parent (CDoctorsPage): the selection changed (it reads GetSelection)
enum { WM_MEDICINE_SELECTED = WM_APP + 0xd };

class CMedicineShelf : public CWnd {  // 0x28c bytes
public:
    enum { kMaxShelves = 32 };
    enum { kDefault = -1 };           // AddShelf / Create: use the default value

    // One shelf: the medicines stand on its line y, from x = left on, as long as they end before right
    struct Shelf {
        int y;                        // +0x00 the medicines' bottom edge
        int left;                     // +0x04 the first medicine's x
        int right;                    // +0x08 no medicine reaches past it
        int gap;                      // +0x0c between two medicines
    };

    CArray<CPoint, CPoint> m_positions;  // +0x40 each medicine's top-left corner (vtable 0x00410cc4)
    MedicineCabinet* m_cabinet;          // +0x54 the medicines shown, NULL = none
    Dib* m_background;                   // +0x58 the shelves picture (Create)
    Dib m_buffer;                        // +0x5c the paint buffer
    UINT m_timerId;                      // +0x7c the repaint timer (OnCreate)
    int m_selected;                      // +0x80 selected medicine, -1 = none
    int m_hover;                         // +0x84 highlighted medicine (under the mouse), -1 = none
    Shelf m_shelves[kMaxShelves];        // +0x88
    int m_shelfCount;                    // +0x288

    CMedicineShelf();                                              // 0x00404b40
    virtual ~CMedicineShelf();                                     // 0x00404be0 (scalar deleting destructor 0x00404bc0)
    // vtable +0xc0 (0x004053f0): a child window on the given background; style -1 = WS_CHILD | WS_VISIBLE
    virtual BOOL Create(Dib* background, const RECT& rect, CWnd* pParentWnd, UINT nID, DWORD dwStyle,
                        LPCSTR lpszWindowName, CCreateContext* pContext);
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);                // vtable +0x64 0x00405430

    void SetMedicines(MedicineCabinet* cabinet);                   // 0x00404c70 lays them out, NULL = none
    void GetItemRect(int index, LPRECT rect);                      // 0x00404f60
    Medicine* GetSelection();                                      // 0x00404fa0 NULL = none
    void UseSelected(GameLink* game);                              // 0x00404fc0 gives it and clears the selection
    void Render();                                                 // 0x00405180 draws everything into m_buffer
    void SelectHighlighted(CPoint point);                          // 0x00405520
    void TrackMouse(CPoint point);                                 // 0x004055f0 highlights the medicine under point
    // 0x00405770: a shelf at y; the medicines from left on, up to the background's width - rightMargin
    void AddShelf(int y, int left = kDefault, int rightMargin = kDefault, int gap = kDefault);

    void OnPaint();                                                // WM_PAINT 0x00405010
    int OnCreate(LPCREATESTRUCT lpCreateStruct);                   // WM_CREATE 0x00405320
    void OnMouseMove(UINT nFlags, CPoint point);                   // WM_MOUSEMOVE 0x004054e0
    void OnLButtonDown(UINT nFlags, CPoint point);                 // WM_LBUTTONDOWN 0x00405500
    void OnTimer(UINT nIDEvent);                                   // WM_TIMER 0x00405730

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30 0x00404c60
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x00410b70
    static const AFX_MSGMAP messageMap;               // 0x00410b68 (its _GetBaseMessageMap is CIconLabel's 0x0040d830, folded)
};
VALIDATE_SIZE(CMedicineShelf::Shelf, 0x10);
VALIDATE_OFFSET(CMedicineShelf::Shelf, y, 0x0);
VALIDATE_OFFSET(CMedicineShelf::Shelf, left, 0x4);
VALIDATE_OFFSET(CMedicineShelf::Shelf, right, 0x8);
VALIDATE_OFFSET(CMedicineShelf::Shelf, gap, 0xc);
VALIDATE_SIZE(CMedicineShelf, 0x28c);
VALIDATE_OFFSET(CMedicineShelf, m_positions, 0x40);
VALIDATE_OFFSET(CMedicineShelf, m_cabinet, 0x54);
VALIDATE_OFFSET(CMedicineShelf, m_background, 0x58);
VALIDATE_OFFSET(CMedicineShelf, m_buffer, 0x5c);
VALIDATE_OFFSET(CMedicineShelf, m_timerId, 0x7c);
VALIDATE_OFFSET(CMedicineShelf, m_selected, 0x80);
VALIDATE_OFFSET(CMedicineShelf, m_hover, 0x84);
VALIDATE_OFFSET(CMedicineShelf, m_shelves, 0x88);
VALIDATE_OFFSET(CMedicineShelf, m_shelfCount, 0x288);
