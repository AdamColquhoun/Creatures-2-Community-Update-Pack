// EcologyKit.exe: the Ecology Kit window. Adds the cover, weather-map and object-location tabs, loads the agent schema
// and reads the game's room layout for the maps. Builds on CBaseSheet (src/base_sheet.cpp).
// Class declaration: src/ecology_sheet.h.
// Expanded from IMPLEMENT_DYNAMIC(CEcologySheet, CBaseSheet) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00405d50 scalar deleting destructor, the catch funclet 0x00406142
// (OnGameConnected's catch (CKitException)); Room's implicit constructor 0x00409ed0 and the CRT's eh vector constructor /
// destructor iterators 0x0040b231 / 0x0040b13d (the m_rooms array).
// Identical-code folding (rows by object file): the class record's base getter is CBaseSheet::GetRuntimeClass 0x004022e0
// (base_sheet.obj's row), while this object holds _GetBaseMessageMap 0x00405e60, whose bytes CBaseSheet::GetMessageMap
// shares (base_sheet.cpp keeps that copy without a row).
// Differences from the relatives' sheets (OwnerKit.exe's COwnerSheet, BreedersKit.exe's CBreedersSheet): no OnInitDialog /
// OnInitMenu / OnOnTop (no applet menu: the message map is empty), OnGameConnected loads the agent schema inside a
// try / catch and reads the room table, OnMessage6 / OnMessage8 only forward to the base, and two of the four kit pages are
// constructed but never added.
#include <windows.h>
#include "ecology_sheet.h"
#include "agent_schema.h"
#include "kit.h"
#include "locale_file.h"
#include "macro_reply.h"

// RE_CLASS(CEcologySheet)
// RE_HOOK(GetRuntimeClass, 0x00405c40)
// RE_HOOK(CEcologySheet, 0x00405c50)
// RE_HOOK(~CEcologySheet, 0x00405d70)
// RE_HOOK(_GetBaseMessageMap, 0x00405e60)
// RE_HOOK(GetMessageMap, 0x00405e70)
// RE_HOOK(OnGameConnected, 0x00405e80)
// RE_HOOK(OnMessage6, 0x00406180)
// RE_HOOK(OnMessage8, 0x00406190)
// RE_HOOK(ReadRooms, 0x004061a0)
// RE_HOOK(GetRoom, 0x00406300)
// RE_HOOK(GetRoomCount, 0x00406330)

// Resource ids (EcologyKit.exe resources).
enum {
    IDD_COVER = 0x81,      // the cover page's dialog template
    IDB_TAB_ICONS = 0x88   // the 16x16 tab icons, green background
};
static const char kCoverImage[] = "EcologyCover.bmp";
static const char kSettingsKey[] = "EcologyKit";
static const char kSettingsVersion[] = "1.0";
static const char kSchemaName[] = "AgentSchema";  // <Applet Data>\AgentSchema<language>.txt (FindLocalisedFile)
static const char kSchemaExtension[] = ".txt";
static const char kRoomsMacro[] = "inst,dde: getb rrct,endm";
static const int APPLET_DATA_DIRECTORY = 3;   // CBaseSheet::GetDirectory: "Applet Data"
static const int SCHEMA_CAPACITY = 200;       // AgentSchema's (unused) capacity argument
static const COLORREF TAB_ICON_MASK = RGB(0x00, 0xff, 0x00);
static const int TAB_ICON_SIZE = 16;
static const int TAB_ICON_GROW = 8;
static const int TAB_COUNT = 3;               // the cover, weather and location pages
static const float ROOM_SCALE = 16.0f;        // game coordinates per map unit (float 0x0040e100)
static const int ROOM_MARGIN = 2;             // added to every scaled coordinate
static const char ROOM_END = '&';             // the field that closes a room's record in the reply
static const int FIELD_LENGTH = 0x100;

static CRuntimeClass* __stdcall CEcologySheet_GetBaseClass()  // folded into CBaseSheet::GetRuntimeClass (0x004022e0)
{
    return RUNTIME_CLASS(CBaseSheet);
}

const CRuntimeClass CEcologySheet::classCEcologySheet = {
    "CEcologySheet", sizeof(CEcologySheet), 0xFFFF, NULL, &CEcologySheet_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CEcologySheet::_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CEcologySheet::messageMap = {&CEcologySheet::_GetBaseMessageMap, &CEcologySheet::_messageEntries[0]};

// Returns the class record (MFC run-time type information).
// 0x00405c40
CRuntimeClass* CEcologySheet::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CEcologySheet);
}

// Constructor: settings key "EcologyKit\\1.0" and the cover page.
// 0x00405c50: only the cover page is added here; the others follow in OnGameConnected
CEcologySheet::CEcologySheet(LPCSTR pszCaption, CWnd* pParentWnd)
    : CBaseSheet(pszCaption, pParentWnd, kSettingsKey, kSettingsVersion)
{
    // FIXED (was ORIGINAL BUG): initialise m_schema, m_roomCount and m_unused so the destructor never deletes garbage
    m_roomCount = 0;
    m_unused = 0;
    m_schema = NULL;
    m_cover.Init(this, IDD_COVER, kCoverImage);
    AddPage(&m_cover);
}

// Deletes the agent schema.
// 0x00405d70
CEcologySheet::~CEcologySheet()
{
    if (m_schema != NULL) {
        delete m_schema;
        m_schema = NULL;
    }
}

// Message map plumbing (MFC macros written out): base map is CBaseSheet's.
// 0x00405e60
const AFX_MSGMAP* __stdcall CEcologySheet::_GetBaseMessageMap()
{
    return &CBaseSheet::messageMap;
}

// Returns the sheet's (empty) message map.
// 0x00405e70
const AFX_MSGMAP* CEcologySheet::GetMessageMap() const
{
    return &CEcologySheet::messageMap;
}

// Called once the game is connected: sets up the pages, tab icons and room table.
// 0x00405e80: loads the agent schema (a missing file is reported and the connection fails: FALSE), adds the weather and
// location pages, the tab icons and reads the game's rooms. Every failure of the image list leaves the icons out and skips
// the rooms, still TRUE.
BOOL CEcologySheet::OnGameConnected(GameLink* game)
{
    TCITEM item;
    item.mask = TCIF_IMAGE;  // (the binary stores the mask again just before the first TCM_SETITEM)
    CBitmap bitmap;

    try {
        m_roomCount = 0;
        m_weather.SetSheet(this, game);

        CString path;
        if (!FindLocalisedFile(GetDirectory(APPLET_DATA_DIRECTORY), kSchemaName, kSchemaExtension, path)) {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatString(buffer, "Error loading AgentSchema"));
        }
        if (m_schema != NULL) {
            delete m_schema;
            m_schema = NULL;
        }
        m_schema = new AgentSchema(path, SCHEMA_CAPACITY);
        m_schema->Load();
        m_location.SetSheet(this, m_schema, game);

        // ORIGINAL QUIRK: m_growth and m_disasters are constructed but never added: only three tabs exist
        AddPage(&m_weather);
        AddPage(&m_location);

        if (m_images.Create(TAB_ICON_SIZE, TAB_ICON_SIZE, ILC_COLOR24 | ILC_MASK, 0, TAB_ICON_GROW)) {
            if (bitmap.LoadBitmap(IDB_TAB_ICONS)) {
                if (ImageList_AddMasked(m_images.m_hImageList, (HBITMAP)bitmap.GetSafeHandle(), TAB_ICON_MASK) != -1) {
                    CWnd* tab = CWnd::FromHandle((HWND)::SendMessage(m_hWnd, PSM_GETTABCONTROL, 0, 0));
                    if (tab != NULL) {
                        CImageList::FromHandle((HIMAGELIST)::SendMessage(tab->m_hWnd, TCM_SETIMAGELIST, 0,
                                                                         (LPARAM)m_images.GetSafeHandle()));
                        for (int page = 0; page < TAB_COUNT; ++page) {
                            item.iImage = page;
                            ::SendMessage(tab->m_hWnd, TCM_SETITEM, page, (LPARAM)&item);
                        }
                    }
                    ReadRooms(m_game.SendMacro(kRoomsMacro));
                }
            }
        }
        return TRUE;
    } catch (CKitException e) {
        e.Show();
    }
    return FALSE;
}

// Game event 6: handled by the base class.
// 0x00406180: a tail jump to the base (jump target checked: CBaseSheet::OnMessage6 0x004037f0)
void CEcologySheet::OnMessage6()
{
    CBaseSheet::OnMessage6();  // ORIGINAL QUIRK: an override that only forwards to the base
}

// Game event 8: handled by the base class.
// 0x00406190: a tail jump to the base (jump target checked: CBaseSheet::OnMessage8 0x004038d0)
void CEcologySheet::OnMessage8()
{
    CBaseSheet::OnMessage8();  // ORIGINAL QUIRK: an override that only forwards to the base
}

// Parses the game's room list into m_rooms, scaled down to map coordinates.
// 0x004061a0: the "getb rrct" reply is "count|" then per room "id|top|left|bottom|right|type|...|&|" (the coordinates in
// that order: the code stores the second value in the top edge); every coordinate is scaled to the map (/ 16 + 2) and the
// rectangle normalised. Fields after the type are skipped up to the "&" field (or an empty field / the end of the reply).
void CEcologySheet::ReadRooms(LPCSTR reply)
{
    char field[FIELD_LENGTH];

    if (reply == NULL) {
        m_roomCount = 0;
        return;
    }

    // FIXED (was ORIGINAL BUG): clamp room count to [0, MAX_ROOMS] so replies with more rooms do not write past m_rooms
    int count = ReadReplyInt(&reply);
    if (count < 0)
        count = 0;
    if (count > MAX_ROOMS)
        count = MAX_ROOMS;
    m_roomCount = count;
    for (int i = 0; i < m_roomCount; ++i) {
        if (*reply == '\0') {
            m_roomCount = i;
            break;
        }
        Room* room = &m_rooms[i];
        room->m_id = ReadReplyInt(&reply);
        // RECONSTRUCTION NOTE: x87 code (fild / fdiv dword / _ftol) under MSVCRT's 53-bit precision: the integer is divided by the float constant
        // as a double, exact for every 32-bit value, then truncated
        room->m_rect.top = (int)((double)ReadReplyInt(&reply) / ROOM_SCALE) + ROOM_MARGIN;
        room->m_rect.left = (int)((double)ReadReplyInt(&reply) / ROOM_SCALE) + ROOM_MARGIN;
        room->m_rect.bottom = (int)((double)ReadReplyInt(&reply) / ROOM_SCALE) + ROOM_MARGIN;
        room->m_rect.right = (int)((double)ReadReplyInt(&reply) / ROOM_SCALE) + ROOM_MARGIN;
        room->m_type = ReadReplyInt(&reply);
        room->m_rect.NormalizeRect();
        while (ReadReplyField(&reply, field, FIELD_LENGTH) != 0 && field[0] != ROOM_END) {
        }
    }
}

// Returns a room record by index (NULL past the array).
// 0x00406300
Room* CEcologySheet::GetRoom(int index)
{
    // FIXED (was ORIGINAL BUG): reject negative indices and indices >= m_roomCount (bounded by MAX_ROOMS)
    if (index >= 0 && index < m_roomCount && index < MAX_ROOMS) {
        return &m_rooms[index];
    }
    return NULL;
}

// Number of rooms read from the game.
// 0x00406330
int CEcologySheet::GetRoomCount()
{
    return m_roomCount;
}
