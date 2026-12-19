// NornVerter.exe's copy of the Creatures2.exe event status bar declaration (addresses are Creatures2.exe's): the game
// main frame's lower status bar, whose panes show the latest births, deaths and eggs as CPanes (a text and a bitmap).
// Double clicking a pane scrolls the view to the object. Members are in Creatures2.exe's src/event_status_bar.cpp.
// The objects call it as g_list481e2c (ObjectList in src/object.h: Remove is RemoveEvent).
#pragma once
#include "better_status_bar.h"
#include "creature.h"
#include "layout_check.h"

class Object;

class CEventStatusBar : public CBetterStatusBar {  // vtable Creatures2.exe 0x00463d24, CRuntimeClass Creatures2.exe 0x004716b8 (schema 1), 0xc0 bytes
public:
    // DECLARE_SERIAL members first
    static CObject* __stdcall CreateObject();         // Creatures2.exe 0x0041dfd0 new CEventStatusBar
    static const CRuntimeClass classCEventStatusBar;  // Creatures2.exe 0x004716b8 (its _GetBaseClass is folded with Creatures2.exe 0x00402580)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, Creatures2.exe 0x0041e030

    int m_count;        // +0xac the events shown (the newest last)
    Object** m_events;  // +0xb0 the event objects (m_capacity entries; new[] by SetEventPanes)
    int m_firstPane;    // +0xb4 the status bar index of the last event pane
    int m_lastPane;     // +0xb8 the status bar index of the first event pane (event i is at m_lastPane - i)
    int m_capacity;     // +0xbc m_lastPane - m_firstPane + 1

    CEventStatusBar();                                // Creatures2.exe 0x0041df10 the members zeroed
    // vtable +0x04 (scalar deleting Creatures2.exe 0x0041df50), body Creatures2.exe 0x0041df70: the event array deleted, then CBetterStatusBar's
    virtual ~CEventStatusBar();
    // vtable +0x08 Creatures2.exe 0x0041e670 the count and the objects (WriteObject / operator>>(Object*&)); loading a file older than
    // version 2 skips two more DWORDs. CBetterStatusBar::Serialize is not called.
    virtual void Serialize(CArchive& ar);
    // Creatures2.exe 0x0041e070 paneCount separator indicators (id 0x75), panes first .. last (from last down) empty CPane(4) panes
    // (SBPS_DISABLED | SBPS_NOBORDERS), the event array allocated
    void SetEventPanes(int paneCount, int first, int last);
    // Creatures2.exe 0x0041e160 a creature that is not a norn is ignored; an object shown already is not added again; a full bar drops its
    // oldest event first (RemoveEvent(oldest, TRUE)); the panes refreshed
    void AddEvent(Object* object);
    // Creatures2.exe 0x0041e1e0 the object's last entry removed and the panes refreshed (nothing when it is not shown); with notify, a dead
    // creature found queues its kit event (m_value218), the kit events are sent and the main view is redrawn
    void RemoveEvent(Object* object, BOOL notify);
    // Creatures2.exe 0x0041e2b0 event panes: DEATH / BIRTH for creatures (dead: m_value44e4; bitmaps 0xbf / 0xc0), EGG for other objects
    // (bitmap 0xc1), SBPS_POPOUT; the unused panes SBPS_DISABLED | SBPS_NOBORDERS; the window invalidated
    void UpdatePanes();
    void ClearEvents();                               // Creatures2.exe 0x0041e410 no events, the doc's kit event count 0, the panes refreshed
    // DECLARE_MESSAGE_MAP (Creatures2.exe 0x00463ce8: WM_LBUTTONDBLCLK)
    static const AFX_MSGMAP messageMap;
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30, Creatures2.exe 0x0041e060
    // Creatures2.exe 0x0041e430 (WM_LBUTTONDBLCLK, AfxSig_vwp) the pane under the point: the view scrolled to centre its object (Slota0 /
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
BOOL __cdecl OpenKit(LPCSTR file, int unused, int kit);  // Creatures2.exe 0x0045bd50 (src/kits.cpp) opens kit `kit`, or (file non-NULL) launches file from the main directory
