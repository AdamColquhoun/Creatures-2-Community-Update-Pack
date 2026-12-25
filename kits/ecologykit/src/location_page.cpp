// EcologyKit.exe "Location" property page: a small map of Albia that marks every object of a chosen plant kind and
// lets the user click a room to move the game's camera there. Class declaration: src/location_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CLocationPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004086b0 scalar deleting destructor; the catch funclets 0x00408a21
// (OnInitDialog), 0x00408b77 (OnDestroy), 0x00408ee3 (OnTimer), 0x004092d7 (OnCloseupKindList), 0x00409415 (OnLButtonDown);
// after this object (0x004094c0..0x00409840) the out-of-line CArray<CPoint, CPoint> members (SetSize 0x004094c0,
// ~CArray 0x004095f0, Serialize 0x00409650, its scalar deleting destructor 0x004097d0, ConstructElements 0x004097f0: MFC's
// afxtempl.h template, src/mfc_min.h) and CComboBox's scalar deleting destructor 0x00409820 (its vtable copy is emitted
// here because the combo box is constructed inline).
// Identical-code folding (rows by object file, the folded-body rule): the class record's base getter is
// CBasePage::GetRuntimeClass 0x00402030 (base_page.obj's row; this unit keeps a file-static copy without a row).
// The body at 0x004087b0 (`mov eax, &CBasePage::messageMap`) lies in this object, so CLocationPage::_GetBaseMessageMap is
// its row (CBasePage::GetMessageMap, CCoverPage's and CWeatherPage's map base getters are folded into it: copies without
// rows). The body at 0x00409150 (`ret`) lies in this object: the row is OnAdvanced, the first map entry using it
// (OnSelchangeKindList / OnDropdownKindList and CBaseSheet::OnMessage9 share the body: copies without rows).
// DestroyWindow 0x0040a8e0 (`jmp CWnd::DestroyWindow`) lies in CWeatherPage's object, which overrides it the same way:
// this unit's copy has no row.
#include <windows.h>
#include "location_page.h"
#include "ecology_sheet.h"
#include "agent_schema.h"
#include "game_link.h"
#include "macro_reply.h"
#include "kit.h"

// RE_CLASS(CLocationPage)
// RE_HOOK(CreateObject, 0x00408590)
// RE_HOOK(GetRuntimeClass, 0x004085f0)
// RE_HOOK(CLocationPage, 0x00408600)
// RE_HOOK(~CLocationPage, 0x004086d0)
// RE_HOOK(DoDataExchange, 0x00408780)
// RE_HOOK(_GetBaseMessageMap, 0x004087b0)
// RE_HOOK(GetMessageMap, 0x004087c0)
// RE_HOOK(SetSheet, 0x004087d0)
// RE_HOOK(OnInitDialog, 0x00408800)
// RE_HOOK(FillKindList, 0x00408a40)
// RE_HOOK(OnDestroy, 0x00408b20)
// RE_HOOK(DrawMap, 0x00408b90)
// RE_HOOK(OnPaint, 0x00408c50)
// RE_HOOK(OnTimer, 0x00408ce0)
// RE_HOOK(ReadObjects, 0x00408f30)
// RE_HOOK(OnAdvanced, 0x00409150)
// RE_HOOK(OnCloseupKindList, 0x00409160)
// RE_HOOK(OnLButtonDown, 0x004092f0)
// RE_HOOK(OnKillActive, 0x00409430)
// RE_HOOK(OnSetActive, 0x00409450)
// RE_HOOK(EnableTimer, 0x00409470)

enum {
    IDD_LOCATION = 0x83,     // DIALOG 0x83 "Location" (6 languages): group box "Monitor", combo box, "Advanced..." button
    IDC_KIND_LIST = 0x3e8,   // combo box (CBS_DROPDOWNLIST | CBS_SORT | WS_VSCROLL)
    IDC_ADVANCED = 0x3e9,    // button "Advanced..." (WS_DISABLED and not WS_VISIBLE in every language's template)
};
static const int kAppletDataDirectory = 3;             // CBaseSheet::GetDirectory: "Applet Data"
static const char kMapFile[] = "SmallBackground.bmp";  // 0x0041176c
static const float kMapScale = 16.0f;                  // game coordinates per map pixel (float 0x0040e728)
static const int kRoomMargin = 2;                      // CEcologySheet::ReadRooms adds 2 to every room edge
static const int kMapWidth = 502;                      // clicks inside 1..501 x 1..145 (after the margin) move the camera
static const int kMapHeight = 146;
static const int kObjectGrowBy = 25;
static const int kMarkSize = 5;                        // object mark: 5x5 pixels
static const COLORREF kMarkColour = RGB(0, 255, 0);
static const int kUnexploredShift = 2;                 // Dib::Darken: unexplored rooms at a quarter brightness
static const UINT kRefreshTimer = 1;
static const UINT kRefreshPeriod = 1000;               // ms
static const int kFieldSize = 0x100;

struct ScopedWindowDC {
    CWnd* m_wnd;
    CDC* m_dc;
    explicit ScopedWindowDC(CWnd* wnd) : m_wnd(wnd), m_dc(wnd != NULL ? wnd->GetDC() : NULL) {}
    ~ScopedWindowDC()
    {
        if (m_dc != NULL)
            m_wnd->ReleaseDC(m_dc);
    }
};

static CRuntimeClass* __stdcall CLocationPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass (0x00402030)
{
    return RUNTIME_CLASS(CBasePage);
}

const CRuntimeClass CLocationPage::classCLocationPage = {
    "CLocationPage", sizeof(CLocationPage), 0xFFFF, &CLocationPage::CreateObject, &CLocationPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CLocationPage::_messageEntries[] = {
    {WM_COMMAND, (WORD)BN_CLICKED, IDC_ADVANCED, IDC_ADVANCED, 12 /* AfxSig_vv */, (AFX_PMSG)&CLocationPage::OnAdvanced},
    {WM_COMMAND, (WORD)CBN_SELCHANGE, IDC_KIND_LIST, IDC_KIND_LIST, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CLocationPage::OnSelchangeKindList},
    {WM_COMMAND, (WORD)CBN_DROPDOWN, IDC_KIND_LIST, IDC_KIND_LIST, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CLocationPage::OnDropdownKindList},
    {WM_DESTROY, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CLocationPage::OnDestroy},
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CLocationPage::OnPaint},
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CLocationPage::OnTimer},
    {WM_COMMAND, (WORD)CBN_CLOSEUP, IDC_KIND_LIST, IDC_KIND_LIST, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CLocationPage::OnCloseupKindList},
    {WM_LBUTTONDOWN, 0, 0, 0, 49 /* AfxSig_vwp */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CLocationPage::OnLButtonDown},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CLocationPage::messageMap = {&CLocationPage::_GetBaseMessageMap, &CLocationPage::_messageEntries[0]};

// Creates a page object for MFC's dynamic creation.
// 0x00408590
CObject* __stdcall CLocationPage::CreateObject()
{
    return new CLocationPage;
}

// Returns the class record (MFC run-time type information).
// 0x004085f0
CRuntimeClass* CLocationPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CLocationPage);
}

// Constructs the page from dialog template 0x83, with no timer.
// 0x00408600
CLocationPage::CLocationPage()
    : CBasePage(IDD_LOCATION), m_timerId(0)
{
    // FIXED (was ORIGINAL QUIRK): initialise m_game and m_schema to NULL
    m_sheet = NULL;
    m_game = NULL;
    m_schema = NULL;
}

// Destructor.
// 0x004086d0
CLocationPage::~CLocationPage()
{
    // Intentionally empty: the compiler destroys the members in reverse declaration order (m_view, m_map, m_objects
    // (CArray's inline destructor: vtable 0x0040e920, delete m_pData, CObject's vtable), m_kindList) and the CBasePage base.
}

// Binds the combo box to m_kindList.
// 0x00408780
void CLocationPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);  // a call to the empty body 0x004055c0 (folded, CDisastersPage's object)
    DDX_Control(pDX, IDC_KIND_LIST, m_kindList);
}

// Message map plumbing (MFC macros written out): base map is CBasePage's.
// 0x004087b0
const AFX_MSGMAP* __stdcall CLocationPage::_GetBaseMessageMap()
{
    return &CBasePage::messageMap;
}

// Returns the page's message map.
// 0x004087c0
const AFX_MSGMAP* CLocationPage::GetMessageMap() const
{
    return &CLocationPage::messageMap;
}

// Connects the page to the sheet, the agent schema and the game.
// 0x004087d0: called by CEcologySheet::OnGameConnected before it adds the page
void CLocationPage::SetSheet(CEcologySheet* sheet, AgentSchema* schema, GameLink* game)
{
    m_sheet = sheet;
    m_schema = schema;
    m_game = game;
}

// folded copy (no row here): EcologyKit.exe's body is 0x0040a8e0 (`jmp CWnd::DestroyWindow`), in CWeatherPage's object
// (link order), whose override is the same: CWeatherPage's row. Destroys the window.
BOOL CLocationPage::DestroyWindow()
{
    // ORIGINAL QUIRK: an override that only calls the base class
    return CBasePage::DestroyWindow();
}

// Sets up the page: wallpaper, map bitmap, the list of plant kinds and the first drawing of the map.
// 0x00408800
BOOL CLocationPage::OnInitDialog()
{
    CBasePage::OnInitDialog();
    if (m_sheet == NULL)
        return TRUE;
    try
    {
        SetBackground(m_sheet->m_background.hBitmap);
        m_map.LoadBmp(m_sheet->GetDirectory(kAppletDataDirectory) + kMapFile);
        m_view.CopyFrom(&m_map, TRUE);
        // FIXED (was ORIGINAL QUIRK): set grow-by without allocating and immediately freeing kObjectCapacity entries
        m_objects.SetSize(0, kObjectGrowBy);
        FillKindList();
        DrawMap();
    }
    catch (CKitException e)
    {
        e.Show();
    }
    return TRUE;
}

// Fills the combo box with the plant kinds of the schema.
// 0x00408a40: the names of the agent schema's entries, in schema order (the combo box sorts them), the first selected
void CLocationPage::FillKindList()
{
    m_kindList.ResetContent();
    if (m_schema == NULL)
        return;
    int index = 0;
    POSITION pos = m_schema->m_entries.GetHeadPosition();
    CString name;
    while (pos != NULL)
    {
        name = m_schema->m_entries.GetNext(pos)->GetName();
        m_kindList.InsertString(index, name.GetBuffer(1));
        name.ReleaseBuffer();
        index++;
    }
    m_kindList.SetCurSel(0);
}

// On destruction: stops the timer and saves the agent schema file.
// 0x00408b20
void CLocationPage::OnDestroy()
{
    try
    {
        EnableTimer(false);
        if (m_schema != NULL)
            m_schema->Write();
    }
    catch (CKitException e)
    {
        e.Show();
    }
    CBasePage::OnDestroy();
}

// Rebuilds the map image.
// 0x00408b90: m_view = the map, a green mark per object, every room not yet explored (m_type 0) darkened
void CLocationPage::DrawMap()
{
    m_map.BlitTo(&m_view, 0, 0, 0, 0, -1, -1);
    int objectCount = m_objects.GetSize();
    for (int i = 0; i < objectCount; i++)
    {
        CPoint& point = m_objects[i];
        // ORIGINAL QUIRK: the mark lies up-left of the position (x - 5 .. x - 1), and the positions lack the rooms' +2 margin
        m_view.FillRect(point.x - kMarkSize, point.y - kMarkSize, kMarkSize, kMarkSize, kMarkColour);
    }
    if (m_sheet == NULL)
        return;
    int roomCount = m_sheet->GetRoomCount();
    for (int i = 0; i < roomCount; i++)
    {
        Room* room = m_sheet->GetRoom(i);
        if (room != NULL && room->m_type == 0)
            m_view.Darken(room->m_rect.left, room->m_rect.top, room->m_rect.right - room->m_rect.left,
                          room->m_rect.bottom - room->m_rect.top, kUnexploredShift);
    }
}

// Paints the prepared map image.
// 0x00408c50
void CLocationPage::OnPaint()
{
    CPaintDC dc(this);
    // FIXED (was ORIGINAL QUIRK & ORIGINAL BUG): paint directly through CPaintDC instead of GetDC/ReleaseDC (which dereferenced NULL if GetDC failed)
    m_view.Paint(&dc, 0, 0, 0, 0, -1, -1);
}

// Refresh timer: updates explored rooms and object positions, then repaints.
// 0x00408ce0: once a second while the game runs: mark the rooms the game reports as visited, then locate the chosen kind
void CLocationPage::OnTimer(UINT nIDEvent)
{
    try
    {
        if (nIDEvent == m_timerId && m_sheet != NULL && m_game != NULL && m_schema != NULL && !m_sheet->m_paused)
        {
            EnableTimer(false);
            LPCSTR reply = m_game->SendMacro("inst,dde: getb newv,endm");
            int roomCount = m_sheet->GetRoomCount();
            while (reply != NULL && *reply != '\0')
            {
                int id = ReadReplyInt(&reply);
                for (int i = 0; i < roomCount; i++)
                {
                    Room* room = m_sheet->GetRoom(i);
                    if (room != NULL && id == room->m_id)
                    {
                        room->m_type = 1;
                        break;
                    }
                }
            }

            CString name;
            m_kindList.GetWindowText(name);
            // FIXED (was ORIGINAL BUG): initialise classifier and skip macro if combo box text is not in the schema
            // FIXED (was ORIGINAL QUIRK): removed unused variable `index`
            int family = 0, genus = 0, species = 0;
            BOOL found = FALSE;
            POSITION pos = m_schema->m_entries.GetHeadPosition();
            while (pos != NULL)
            {
                SchemaEntry* entry = m_schema->m_entries.GetNext(pos);
                if (name == entry->GetName())  // (no break: the last entry of the name wins)
                {
                    family = entry->m_family;
                    genus = entry->m_genus;
                    species = entry->m_species;
                    found = TRUE;
                }
            }
            if (found)
            {
                CString macro;
                macro.Format("inst,dde: getb lvob %d %d %d,endm", family, genus, species);
                ReadObjects(m_game->SendMacro(macro));
            }
            else
            {
                m_objects.RemoveAll();
            }
            DrawMap();
            {
                ScopedWindowDC dc(this);
                if (dc.m_dc != NULL)
                    m_view.Paint(dc.m_dc, 0, 0, 0, 0, -1, -1);
            }
            EnableTimer(true);
        }
    }
    catch (CKitException e)
    {
        // LOGIC NOTE: after an error the timer stays off until the page is shown again.
        EnableTimer(false);
        e.Show();
    }
    CBasePage::OnTimer(nIDEvent);
}

// Parses object positions from the game into map coordinates.
// 0x00408f30: m_objects from a "getb lvob" reply: per object x | y | fields up to one starting with '&' (or an empty one)
void CLocationPage::ReadObjects(LPCSTR reply)
{
    m_objects.RemoveAll();
    if (reply == NULL)
        return;
    while (*reply != '\0')
    {
        // RECONSTRUCTION NOTE: x87 code (fild / fdiv dword / _ftol) under MSVCRT's 53-bit precision, as CEcologySheet::ReadRooms (without its
        // margin): the integer is divided by the float constant as a double, then truncated
        CPoint point;
        point.x = (int)((double)ReadReplyInt(&reply) / kMapScale);
        point.y = (int)((double)ReadReplyInt(&reply) / kMapScale);
        m_objects.Add(point);  // (inlined)
        char field[kFieldSize];
        while (ReadReplyField(&reply, field, kFieldSize) != 0 && field[0] != '&')
        {
        }
    }
}

// "Advanced..." button: does nothing.
// 0x00409150
void CLocationPage::OnAdvanced()
{
    // ORIGINAL QUIRK: empty, and its button is hidden and disabled in the dialog template (CAdvancedDialog is dead code)
}

// folded copy (no row here): EcologyKit.exe's body is 0x00409150, OnAdvanced's row
void CLocationPage::OnSelchangeKindList()
{
    // ORIGINAL QUIRK: an empty ClassWizard handler (the choice takes effect at CBN_CLOSEUP and on the timer)
}

// folded copy (no row here): EcologyKit.exe's body is 0x00409150, OnAdvanced's row
void CLocationPage::OnDropdownKindList()
{
    // ORIGINAL QUIRK: an empty ClassWizard handler
}

// A plant kind was chosen: locates its objects at once.
// 0x00409160: locate the chosen kind at once (the timer's second half)
void CLocationPage::OnCloseupKindList()
{
    if (m_schema == NULL || m_game == NULL)
        return;
    try
    {
        CString name;
        m_kindList.GetWindowText(name);
        // FIXED (was ORIGINAL BUG): initialise classifier and skip macro if combo box text is not in the schema
        // FIXED (was ORIGINAL QUIRK): removed unused variable `index`
        int family = 0, genus = 0, species = 0;
        BOOL found = FALSE;
        POSITION pos = m_schema->m_entries.GetHeadPosition();
        while (pos != NULL)
        {
            SchemaEntry* entry = m_schema->m_entries.GetNext(pos);
            if (name == entry->GetName())  // (no break: the last entry of the name wins)
            {
                family = entry->m_family;
                genus = entry->m_genus;
                species = entry->m_species;
                found = TRUE;
            }
        }
        if (found)
        {
            CString macro;
            macro.Format("inst,dde: getb lvob %d %d %d,endm", family, genus, species);
            ReadObjects(m_game->SendMacro(macro));
        }
        else
        {
            m_objects.RemoveAll();
        }
        DrawMap();
        {
            ScopedWindowDC dc(this);
            if (dc.m_dc != NULL)
                m_view.Paint(dc.m_dc, 0, 0, 0, 0, -1, -1);
        }
    }
    catch (CKitException e)
    {
        e.Show();
    }
}

// Click on the map: moves the game's camera.
// 0x004092f0: a click inside the map on an explored room centres the game's camera on the clicked point
void CLocationPage::OnLButtonDown(UINT nFlags, CPoint point)
{
    try
    {
        int x = point.x - kRoomMargin;
        int y = point.y - kRoomMargin;
        if (m_sheet != NULL && m_game != NULL && x < kMapWidth && y < kMapHeight && x > 0 && y > 0)
        {
            int roomCount = m_sheet->GetRoomCount();
            for (int i = 0; i < roomCount; i++)
            {
                Room* room = m_sheet->GetRoom(i);
                if (room == NULL)
                    continue;
                CPoint mapPoint;
                mapPoint.x = x;
                mapPoint.y = y;
                if (::PtInRect(&room->m_rect, mapPoint))
                {
                    if (room->m_type != 0)
                    {
                        CString macro;
                        int scale = (int)kMapScale;
                        macro.Format("inst,sys: cmra %d %d,endm", x * scale, y * scale);
                        m_game->SendMacro(macro);
                    }
                    break;  // the first room containing the point decides
                }
            }
        }
    }
    catch (CKitException e)
    {
        e.Show();
    }
    CBasePage::OnLButtonDown(nFlags, point);
}

// Page hidden: stops refreshing.
// 0x00409430
BOOL CLocationPage::OnKillActive()
{
    BOOL inactive = CBasePage::OnKillActive();
    if (inactive)
        EnableTimer(false);
    return inactive;
}

// Page shown: starts refreshing once a second.
// 0x00409450
BOOL CLocationPage::OnSetActive()
{
    BOOL active = CBasePage::OnSetActive();
    if (active)
        EnableTimer(true);
    return active;
}

// Starts or stops the one-second refresh timer.
// 0x00409470
void CLocationPage::EnableTimer(bool enable)
{
    if (enable)
    {
        if (m_timerId == 0)
            m_timerId = SetTimer(kRefreshTimer, kRefreshPeriod, NULL);
    }
    else if (m_timerId != 0)
    {
        KillTimer(m_timerId);
        m_timerId = 0;
    }
}
