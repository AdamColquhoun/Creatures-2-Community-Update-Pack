// Creatures2.exe event status bar (CEventStatusBar). Class declaration: src/event_status_bar.h.
//
// The game creates one, with 8 panes, events in panes 3 to 6 (SetEventPanes(8, 3, 6) in src/main_frame.cpp). Scripts
// add and remove events (src/macro.cpp); the document clears and refreshes them and saves the list with the world
// (src/sfc_doc.cpp). Each event is a pointer to the live Object it concerns.
//
// IMPLEMENT_SERIAL(CEventStatusBar, CBetterStatusBar, 1) and its message map are expanded by hand (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0041e040 / 0x0041e050 dynamic initializer (AFX_CLASSINIT ->
// AfxClassInit), 0x0041df50 scalar deleting destructor.
#include <windows.h>
#include "event_status_bar.h"
#include "status_pane.h"
#include "registry.h"
#include "better_tool_bar.h"

// RE_CLASS(CEventStatusBar)
// RE_HOOK(CreateObject, 0x0041dfd0)
// RE_HOOK(GetRuntimeClass, 0x0041e030)
// RE_HOOK(CEventStatusBar, 0x0041df10)
// RE_HOOK(~CEventStatusBar, 0x0041df70)
// RE_HOOK(Serialize, 0x0041e670)
// RE_HOOK(SetEventPanes, 0x0041e070)
// RE_HOOK(AddEvent, 0x0041e160)
// RE_HOOK(RemoveEvent, 0x0041e1e0)
// RE_HOOK(UpdatePanes, 0x0041e2b0)
// RE_HOOK(ClearEvents, 0x0041e410)
// RE_HOOK(GetMessageMap, 0x0041e060)
// RE_HOOK(OnLButtonDblClk, 0x0041e430)

static const UINT ID_EVENT_PANE = 0x75;          // the indicator id of every pane
static const UINT PANE_UNUSED = 0x4000100;       // SBPS_DISABLED | SBPS_NOBORDERS: an empty, invisible event pane
static const UINT SBPS_POPOUT_STYLE = 0x200;     // SBPS_POPOUT
static const int CLASS_CREATURE = 4;             // classifier family of creatures (the high byte of m_classifier.m_ids)
static const UINT IDS_EVENT_DEATH = 0xef1b;  // string resources for the pane words; also used as the panes' ids
static const UINT IDS_EVENT_BIRTH = 0xef1c;
static const UINT IDS_EVENT_EGG = 0xef1d;
static const int BITMAP_EVENT_DEATH = 0xbf;  // bitmap resources for the pane pictures
static const int BITMAP_EVENT_BIRTH = 0xc0;
static const int BITMAP_EVENT_EGG = 0xc1;

extern unsigned char* g_doc;  // 0x00481e04 the SFCDoc

static CRuntimeClass* __stdcall CEventStatusBar_GetBaseClass()  // folded with 0x00402580
{
    return RUNTIME_CLASS(CBetterStatusBar);
}

const CRuntimeClass CEventStatusBar::classCEventStatusBar = {
    "CEventStatusBar", sizeof(CEventStatusBar), 1, &CEventStatusBar::CreateObject, &CEventStatusBar_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CEventStatusBar(RUNTIME_CLASS(CEventStatusBar));

static const AFX_MSGMAP* __stdcall CEventStatusBar_GetBaseMessageMap()  // folded with 0x004026e0
{
    return &CBetterStatusBar::messageMap;
}

// The window messages the event status bar handles.
// 0x00463cf0: ON_WM_LBUTTONDBLCLK (signature AfxSig_vwp 0x31)
static const AFX_MSGMAP_ENTRY CEventStatusBar_messageEntries[] = {
    {WM_LBUTTONDBLCLK, 0, 0, 0, 0x31, (AFX_PMSG)(void (CWnd::*)(UINT, CPoint))(void (CEventStatusBar::*)(UINT, CPoint))&CEventStatusBar::OnLButtonDblClk},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CEventStatusBar::messageMap = {&CEventStatusBar_GetBaseMessageMap, CEventStatusBar_messageEntries};

// MFC dynamic creation (DECLARE_SERIAL): a new, empty event bar.
// 0x0041dfd0
CObject* __stdcall CEventStatusBar::CreateObject()
{
    return new CEventStatusBar;
}

// MFC run-time type information: this class's CRuntimeClass.
// 0x0041e030
CRuntimeClass* CEventStatusBar::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CEventStatusBar::classCEventStatusBar;
}

// No events and no event panes yet; SetEventPanes sets them up once the window exists.
// 0x0041df10
CEventStatusBar::CEventStatusBar()
{
    m_count = 0;
    m_events = NULL;
    m_firstPane = 0;
    m_lastPane = 0;
    m_capacity = 0;
}

// Frees the event list (the objects themselves belong to the world). The panes are freed by the base class.
// 0x0041df70
CEventStatusBar::~CEventStatusBar()
{
    // RECONSTRUCTION NOTE: m_events came from new[]. For an array of pointers MSVC 5 compiles delete[] to a bare call of
    // operator delete, as in the binary.
    operator delete(m_events); // MSVC 5: unguarded operator delete (POD)
}

// MFC message map lookup: this class's map (WM_LBUTTONDBLCLK).
// 0x0041e060
const AFX_MSGMAP* CEventStatusBar::GetMessageMap() const
{
    return &CEventStatusBar::messageMap;
}

// Gives the bar `paneCount` panes and reserves panes `first` .. `last` for events, all starting empty and hidden.
// Called once, when the main frame is created.
// 0x0041e070
void CEventStatusBar::SetEventPanes(int paneCount, int first, int last)
{
    UINT* ids = new UINT[paneCount];
    for (int i = 0; i < paneCount; i++) {
        ids[i] = ID_EVENT_PANE;
    }
    SetIndicators(ids, paneCount);
    CPane pane(4);
    for (int i = last; i >= first; i--) {
        SetPane(i, ID_EVENT_PANE, PANE_UNUSED, 0, pane);
    }
    m_lastPane = last;
    m_firstPane = first;
    m_capacity = last - first + 1;
    // ORIGINAL QUIRK: an earlier event list would be leaked here and its contents lost; the game only calls this once.
    m_events = new Object*[m_capacity];
    // RECONSTRUCTION NOTE: `ids` came from new[]; MSVC 5 compiles delete[] of a UINT array to this bare call of operator
    // delete, so the reconstruction does the same. MinGW's -Wmismatched-new-delete warning here is expected and harmless
    // with the original runtime.
    operator delete(ids); // MSVC 5: unguarded operator delete (POD)
}

// Adds an event for `object` (a creature just born or died, or an egg just laid) as the newest pane. Grendels and
// Ettins are not reported. An object already in the list is not added twice, but the panes are refreshed (a creature's
// pane shows DEATH once it has died). When the bar is full the oldest event goes first.
// 0x0041e160
void CEventStatusBar::AddEvent(Object* object)
{
    if (HIBYTE(object->m_classifier.m_ids) == 4 && !reinterpret_cast<Creature*>(object)->IsNorn()) {  // a creature, but not a Norn
        return;
    }
    int i = 0;
    if (0 < m_count) {
        Object** p = m_events;
        do {
            if (*p == object) {
                goto update;
            }
            i++;
            p++;
        } while (i < m_count);
    }
    if (m_count == m_capacity) {
        RemoveEvent(m_events[0], TRUE);
    }
    m_events[m_count] = object;
    m_count = m_count + 1;
update:
    UpdatePanes();
}

// Removes `object`'s event (if any) and closes up the list. Scripts call this when an object leaves the world.
// With `notify`, a dead creature's removal also tells the kits about it (its kit event), and the world view is redrawn.
// LOGIC NOTE: the whole list is scanned and `found` ends as the last match, so only one entry is removed. AddEvent
// never adds duplicates, so there is only ever one.
// 0x0041e1e0
void CEventStatusBar::RemoveEvent(Object* object, BOOL notify)
{
    int found = -1;
    int i = 0;
    if (0 < m_count) {
        do {
            if (m_events[i] == object) {
                found = i;
                if (notify != 0 && HIBYTE(object->m_classifier.m_ids) == 4 &&
                    reinterpret_cast<Creature*>(object)->m_value44e4 != 0) {
                    reinterpret_cast<SFCDoc*>(g_doc)->QueueKitEvent(reinterpret_cast<Creature*>(object)->m_value218);
                    reinterpret_cast<SFCDoc*>(g_doc)->SendKitEvents();
                    g_mainView->SetRedrawMode(TRUE);
                }
            }
            i++;
        } while (i < m_count);
        if (found != -1) {
            // shift the newer events down over the removed one
            if (found < m_count - 1) {
                do {
                    found++;
                    m_events[found - 1] = m_events[found];
                } while (found < m_count - 1);
            }
            m_count = m_count - 1;
            UpdatePanes();
        }
    }
}

// Rebuilds the event panes from the list: event i (0 = oldest) goes in pane m_lastPane - i, so the newest is
// leftmost. Each pane gets a word (DEATH, BIRTH or EGG) and a picture, with a raised frame. Unused event panes are
// hidden. Called after every change and after a world is loaded.
// 0x0041e2b0
void CEventStatusBar::UpdatePanes()
{
    CString unused;  // ORIGINAL QUIRK: constructed and destroyed, never used
    for (int i = 0; i < m_count; i++) {
        Object* object = m_events[i];
        UINT text;
        int bitmap;
        if (HIBYTE(object->m_classifier.m_ids) == CLASS_CREATURE) {
            if (reinterpret_cast<Creature*>(object)->m_value44e4 != 0) {  // m_value44e4: non-zero once the creature is dead
                text = IDS_EVENT_DEATH;
                bitmap = BITMAP_EVENT_DEATH;
            } else {
                text = IDS_EVENT_BIRTH;
                bitmap = BITMAP_EVENT_BIRTH;
            }
        } else {
            text = IDS_EVENT_EGG;
            bitmap = BITMAP_EVENT_EGG;
        }
        CPane pane(4);
        pane.SetItemText(pane.AddItem(), text);
        // 1 frame, transparent, not animated, rate 1, starting at frame 0: the picture
        pane.SetItemFrames(pane.AddItem(), 1, 1, 0, 1, 0, bitmap);
        // the string id doubles as the pane's command id
        SetPane(m_lastPane - i, text, SBPS_POPOUT_STYLE, 0, pane);
    }
    for (int i = m_count; i < m_capacity; i++) {
        SetPaneStyle(m_lastPane - i, PANE_UNUSED);
    }
    ::InvalidateRect(m_hWnd, NULL, TRUE);
}

// Forgets every event (a new or newly loaded world), also clearing the document's queue of kit events.
// 0x0041e410
void CEventStatusBar::ClearEvents()
{
    m_count = 0;
    reinterpret_cast<SFCDoc*>(g_doc)->m_kitEventCount = 0;
    UpdatePanes();
}

// WM_LBUTTONDBLCLK: finds the event pane under the mouse and centres the world view on its object, then drops the
// event. For a living creature this only happens if it is still called "unnamed" (string 0x18fc) and another kit
// may be opened: the creature is selected and kit 1 is opened, presumably so the player can name it. For a dead
// creature it only happens if kit 3 can be opened: the creature is selected and sent to the kit. In other cases the
// double click does nothing. Eggs and other objects are always scrolled to.
// 0x0041e430
void CEventStatusBar::OnLButtonDblClk(UINT flags, CPoint point)
{
    int k = 0;
    if (0 < m_count) {
        do {
            RECT rect;
            GetItemRect(m_lastPane - k, &rect);
            if (PtInRect(&rect, point)) {
                Object* object = m_events[k];
                // the view position that puts the object in the middle (Slota0 / Slota4 appear to be its centre in world coordinates)
                int x = object->Slota0() - (g_mainView->m_camera->m_view.right - g_mainView->m_camera->m_view.left) / 2;
                int y = object->Slota4() - (g_mainView->m_camera->m_view.bottom - g_mainView->m_camera->m_view.top) / 2;
                if (HIBYTE(object->m_classifier.m_ids) == 4) {
                    Creature* creature = reinterpret_cast<Creature*>(object);
                    if (creature->m_value44e4 == 0) {
                        int opened = 0;
                        CString name((LPCSTR)creature->m_register.m_name);
                        CString unnamed;
                        unnamed.LoadString(0x18fc);  // the default name of a newborn
                        DWORD maxKits;
                        // the registry value MaxKits (default 3) limits how many kits may be open at once; the comma expression reads it
                        // only when the name matches
                        if (_mbscmp((const unsigned char*)(LPCSTR)unnamed, (const unsigned char*)(LPCSTR)name) == 0 &&
                            (g_registry.GetDword(TRUE, "MaxKits", &maxKits, 3), g_mainFrame->m_openKits < (int)maxKits)) {
                            reinterpret_cast<SFCDoc*>(g_doc)->SelectCreature(creature, TRUE);
                            OpenKit(0, 0, 1);
                            opened = 1;
                        }
                        if (opened == 0) {
                            break;
                        }
                    } else {
                        if (g_mainFrame->CanOpenKit(3) == 0) {
                            break;
                        }
                        reinterpret_cast<SFCDoc*>(g_doc)->SelectCreature(creature, TRUE);
                        creature->SendToKit();
                        reinterpret_cast<SFCDoc*>(g_doc)->SendKitEvents();
                    }
                }
                g_mainView->m_camera->ScrollTo(x, y, 0);
                RemoveEvent(m_events[k], FALSE);
                break;
            }
            k++;
        } while (k < m_count);
    }
    CBetterStatusBar::OnLButtonDblClk(flags, point);
}

// Saves or loads the event list with the world: the count, then each object through MFC's object serialisation (so
// the event points at the loaded object). Files older than version 2 carry two more DWORDs, which are skipped. The
// panes are not refreshed here; the document calls UpdatePanes afterwards.
// 0x0041e670
void CEventStatusBar::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar << m_count;
        for (int k = 0; k < m_count; ++k) {
            ar << (CObject*)m_events[k];
        }
    } else {
        // ORIGINAL BUG: the count is not checked against m_capacity (4 in the game). A damaged or hand-made world file with
        // more events overruns m_events. Files written by the game never hold more than 4.
        ar >> m_count;
        for (int k = 0; k < m_count; ++k) {
            ar >> m_events[k];
        }
        if (!IsVersion2File()) {
            DWORD skipped;
            ar >> skipped;
            ar >> skipped;
        }
    }
}
