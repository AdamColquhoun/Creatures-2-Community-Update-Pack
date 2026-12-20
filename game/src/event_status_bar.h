// Creatures2.exe event status bar (CEventStatusBar).
//
// The main window's status bar. Besides the date, weather and health panes (built in src/main_frame.cpp) it keeps a
// short list of recent "events": a creature born, a creature dead, or an egg laid. Each event gets its own pane with a
// picture and a word; double clicking it scrolls the world view to that object (and, for a new or dead creature,
// offers the matching kit). The oldest event drops off when the list is full. Built on CBetterStatusBar
// (src/better_status_bar.h), with CPane panes (src/status_pane.h). Members are in src/event_status_bar.cpp.
//
// The game's scripts and objects reach it as g_list481e2c (ObjectList in src/object.h: Remove is RemoveEvent).
#pragma once
#include "better_status_bar.h"
#include "creature.h"
#include "layout_check.h"

class Object;

// The status bar with the birth / death / egg event panes.
class CEventStatusBar : public CBetterStatusBar {  // vtable 0x00463d24, CRuntimeClass 0x004716b8 (schema 1), 0xc0 bytes
public:
    // DECLARE_SERIAL members first
    static CObject* __stdcall CreateObject();         // 0x0041dfd0 new CEventStatusBar
    static const CRuntimeClass classCEventStatusBar;  // 0x004716b8 (its _GetBaseClass is folded with 0x00402580)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0041e030

    int m_count;        // +0xac the events shown (the newest last)
    Object** m_events;  // +0xb0 the event objects, oldest first (m_capacity entries; new[] by SetEventPanes)
    int m_firstPane;    // +0xb4 the status bar index of the last event pane
    int m_lastPane;     // +0xb8 the status bar index of the first event pane (event i is at m_lastPane - i)
    int m_capacity;     // +0xbc m_lastPane - m_firstPane + 1

    CEventStatusBar();                                // 0x0041df10 the members zeroed
    // vtable +0x04 (scalar deleting 0x0041df50), body 0x0041df70: the event array deleted, then CBetterStatusBar's
    virtual ~CEventStatusBar();
    // vtable +0x08 0x0041e670 the count and the objects (WriteObject / operator>>(Object*&)); loading a file older than
    // version 2 skips two more DWORDs. CBetterStatusBar::Serialize is not called.
    virtual void Serialize(CArchive& ar);
    // 0x0041e070 paneCount separator indicators (id 0x75), panes first .. last (from last down) empty CPane(4) panes
    // (SBPS_DISABLED | SBPS_NOBORDERS), the event array allocated
    void SetEventPanes(int paneCount, int first, int last);
    // 0x0041e160 a creature that is not a norn is ignored; an object shown already is not added again; a full bar drops its
    // oldest event first (RemoveEvent(oldest, TRUE)); the panes refreshed
    void AddEvent(Object* object);
    // 0x0041e1e0 the object's last entry removed and the panes refreshed (nothing when it is not shown); with notify, a dead
    // creature found queues its kit event (m_value218), the kit events are sent and the main view is redrawn
    void RemoveEvent(Object* object, BOOL notify);
    // 0x0041e2b0 event panes: DEATH / BIRTH for creatures (dead: m_value44e4; bitmaps 0xbf / 0xc0), EGG for other objects
    // (bitmap 0xc1), SBPS_POPOUT; the unused panes SBPS_DISABLED | SBPS_NOBORDERS; the window invalidated
    void UpdatePanes();
    void ClearEvents();                               // 0x0041e410 no events, the doc's kit event count 0, the panes refreshed
    // DECLARE_MESSAGE_MAP (0x00463ce8: WM_LBUTTONDBLCLK)
    static const AFX_MSGMAP messageMap;
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30, 0x0041e060
    // 0x0041e430 (WM_LBUTTONDBLCLK, AfxSig_vwp) the pane under the point: the view scrolled to centre its object (Slota0 /
    // Slota4) and the event removed. A dead creature: only when kit 3 can open (it is selected, its kit event sent); an
    // unnamed creature: selected and kit 1 opened while fewer kits than MaxKits (registry, default 3) are open, else
    // nothing. Then CControlBar::OnLButtonDblClk.
    void OnLButtonDblClk(UINT flags, CPoint point);
};
VALIDATE_SIZE(CEventStatusBar, 0xc0);
VALIDATE_OFFSET(CEventStatusBar, m_count, 0xac);
VALIDATE_OFFSET(CEventStatusBar, m_events, 0xb0);
VALIDATE_OFFSET(CEventStatusBar, m_firstPane, 0xb4);
VALIDATE_OFFSET(CEventStatusBar, m_lastPane, 0xb8);
VALIDATE_OFFSET(CEventStatusBar, m_capacity, 0xbc);

// Declared only (the main frame, the document and the kit module)
// Kit 1 is the one OnLButtonDblClk opens for a newborn; see src/kits.cpp for the numbering.
BOOL __cdecl OpenKit(LPCSTR file, int unused, int kit);  // 0x0045bd50 (src/kits.cpp) opens kit `kit`, or (file non-NULL) launches file from the main directory
