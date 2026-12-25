// EcologyKit.exe "Map" property page (class CWeatherPage): colours each room of a small map of Albia by one
// environment variable (temperature, light, nutrients ...) read from the game. Class declaration: src/weather_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CWeatherPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040a0b0 scalar deleting destructor; the catch funclets 0x0040a5ff
// (Refresh) and 0x0040a77e (OnInitDialog); 0x0040a61d, Refresh's code after its catch block (Ghidra splits it off as a
// function because the funclet returns into it).
// Identical-code folding (rows by object file, the folded-body rule): the class record's base getter is
// CBasePage::GetRuntimeClass 0x00402030 (base_page.obj's row) and the message map's base getter is
// CLocationPage::_GetBaseMessageMap 0x004087b0 (location_page.obj's row): this unit keeps file-static copies without rows.
// DestroyWindow 0x0040a8e0 (`jmp CWnd::DestroyWindow`) lies in this object: CWeatherPage's row (CLocationPage's vtable
// +0x60 is folded into it; location_page.cpp keeps a copy without a row). The six radio-button handlers
// (0x0040a910 to 0x0040a960) store the variable and tail-jump to Refresh 0x0040a4b0 (targets checked in the disassembly).
#include <windows.h>
#include <string.h>
#include "weather_page.h"
#include "ecology_sheet.h"
#include "game_link.h"
#include "macro_reply.h"
#include "kit.h"

// RE_CLASS(CWeatherPage)
// RE_HOOK(CreateObject, 0x00409f10)
// RE_HOOK(GetRuntimeClass, 0x00409f70)
// RE_HOOK(CWeatherPage, 0x00409f80)
// RE_HOOK(~CWeatherPage, 0x0040a0d0)
// RE_HOOK(DoDataExchange, 0x0040a1c0)
// RE_HOOK(GetMessageMap, 0x0040a260)
// RE_HOOK(SetSheet, 0x0040a270)
// RE_HOOK(OnPaint, 0x0040a290)
// RE_HOOK(OnTimer, 0x0040a480)
// RE_HOOK(Refresh, 0x0040a4b0)
// RE_HOOK(OnInitDialog, 0x0040a640)
// RE_HOOK(LoadIcons, 0x0040a790)
// RE_HOOK(DestroyWindow, 0x0040a8e0)
// RE_HOOK(OnDestroy, 0x0040a8f0)
// RE_HOOK(OnTemperature, 0x0040a910)
// RE_HOOK(OnLight, 0x0040a920)
// RE_HOOK(OnOrganicNutrient, 0x0040a930)
// RE_HOOK(OnAirPressure, 0x0040a940)
// RE_HOOK(OnRadiation, 0x0040a950)
// RE_HOOK(OnInorganicNutrients, 0x0040a960)
// RE_HOOK(OnKillActive, 0x0040a970)
// RE_HOOK(OnSetActive, 0x0040a990)
// RE_HOOK(EnableTimer, 0x0040a9b0)

enum {
    IDD_MAP = 0x82,                  // DIALOG 0x82 "Map" (6 languages): group boxes "Key" / "Variables", six radio buttons
    IDC_KEY = 0x3ec,                 // static (SS_LEFTNOWORDWRAP | SS_SUNKEN): the CLevelBar key, labels Low / Med / High
    IDC_TEMPERATURE = 0x3f5,         // radio buttons (BS_AUTORADIOBUTTON; "Light" starts the group)
    IDC_AIR_PRESSURE = 0x3f6,
    IDC_LIGHT = 0x3f7,
    IDC_RADIATION = 0x3f8,
    IDC_ORGANIC_NUTRIENT = 0x3f9,
    IDC_INORGANIC_NUTRIENTS = 0x3fa,
    IDC_TEMPERATURE_ICON = 0x3fb,    // icon statics (SS_ICON, icon 0xa9 in the template too)
    IDC_AIR_PRESSURE_ICON = 0x3fc,
    IDC_LIGHT_ICON = 0x3fd,
    IDC_RADIATION_ICON = 0x3fe,
    IDC_ORGANIC_ICON = 0x3ff,
    IDC_INORGANIC_ICON = 0x400,
    IDI_VARIABLE = 0xa9,             // the icon LoadIcons puts into all six statics
    IDB_KEY = 0x87,                  // BITMAP 0x87: the colour key
};
enum {  // the game's "getb allr" variable numbers the radio buttons choose
    VARIABLE_ORGANIC_NUTRIENT = 6,
    VARIABLE_INORGANIC_NUTRIENTS = 7,
    VARIABLE_TEMPERATURE = 8,
    VARIABLE_AIR_PRESSURE = 9,
    VARIABLE_LIGHT = 12,
    VARIABLE_RADIATION = 13,
};
static const int kAppletDataDirectory = 3;             // CBaseSheet::GetDirectory: "Applet Data"
static const char kMapFile[] = "SmallBackground.bmp";  // 0x0041176c
static const int kLevelStep = 25;                      // a value / 25 picks the room's colour
static const int kUnexploredShift = 2;                 // Dib::Darken: unexplored rooms at a quarter brightness
static const UINT kRefreshTimer = 2;
static const UINT kRefreshPeriod = 3000;               // ms

static CRuntimeClass* __stdcall CWeatherPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass (0x00402030)
{
    return RUNTIME_CLASS(CBasePage);
}

static const AFX_MSGMAP* __stdcall CWeatherPage_GetBaseMessageMap()  // folded into CLocationPage::_GetBaseMessageMap (0x004087b0)
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CWeatherPage::classCWeatherPage = {
    "CWeatherPage", sizeof(CWeatherPage), 0xFFFF, &CWeatherPage::CreateObject, &CWeatherPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CWeatherPage::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CWeatherPage::OnPaint},
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CWeatherPage::OnTimer},
    {WM_DESTROY, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CWeatherPage::OnDestroy},
    {WM_COMMAND, (WORD)BN_CLICKED, IDC_TEMPERATURE, IDC_TEMPERATURE, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CWeatherPage::OnTemperature},
    {WM_COMMAND, (WORD)BN_CLICKED, IDC_LIGHT, IDC_LIGHT, 12 /* AfxSig_vv */, (AFX_PMSG)&CWeatherPage::OnLight},
    {WM_COMMAND, (WORD)BN_CLICKED, IDC_ORGANIC_NUTRIENT, IDC_ORGANIC_NUTRIENT, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CWeatherPage::OnOrganicNutrient},
    {WM_COMMAND, (WORD)BN_CLICKED, IDC_AIR_PRESSURE, IDC_AIR_PRESSURE, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CWeatherPage::OnAirPressure},
    {WM_COMMAND, (WORD)BN_CLICKED, IDC_RADIATION, IDC_RADIATION, 12 /* AfxSig_vv */, (AFX_PMSG)&CWeatherPage::OnRadiation},
    {WM_COMMAND, (WORD)BN_CLICKED, IDC_INORGANIC_NUTRIENTS, IDC_INORGANIC_NUTRIENTS, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CWeatherPage::OnInorganicNutrients},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CWeatherPage::messageMap = {&CWeatherPage_GetBaseMessageMap, &CWeatherPage::_messageEntries[0]};

// Creates a page object for MFC's dynamic creation.
// 0x00409f10
CObject* __stdcall CWeatherPage::CreateObject()
{
    return new CWeatherPage;
}

// Returns the class record (MFC run-time type information).
// 0x00409f70
CRuntimeClass* CWeatherPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CWeatherPage);
}

// Constructs the page from dialog template 0x82, with no timer.
// 0x00409f80
CWeatherPage::CWeatherPage()
    : CBasePage(IDD_MAP), m_timerId(0)
{
    // FIXED (was ORIGINAL QUIRK): initialise m_values, m_game, m_icon and m_variable
    m_sheet = NULL;
    memset(m_values, 0, sizeof(m_values));
    m_game = NULL;
    m_icon = NULL;
    m_variable = VARIABLE_TEMPERATURE;
}

// Destructor.
// 0x0040a0d0
CWeatherPage::~CWeatherPage()
{
    // FIXED (was ORIGINAL BUG): destroy the icon loaded by LoadIcons
    if (m_icon != NULL)
    {
        ::DestroyIcon(m_icon);
        m_icon = NULL;
    }
}

// Binds the colour key and the six icon statics to their members.
// 0x0040a1c0
void CWeatherPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);  // a call to the empty body 0x004055c0 (folded, CDisastersPage's object)
    DDX_Control(pDX, IDC_KEY, m_key);
    DDX_Control(pDX, IDC_RADIATION_ICON, m_radiationIcon);
    DDX_Control(pDX, IDC_AIR_PRESSURE_ICON, m_airPressureIcon);
    DDX_Control(pDX, IDC_ORGANIC_ICON, m_organicIcon);
    DDX_Control(pDX, IDC_LIGHT_ICON, m_lightIcon);
    DDX_Control(pDX, IDC_INORGANIC_ICON, m_inorganicIcon);
    DDX_Control(pDX, IDC_TEMPERATURE_ICON, m_temperatureIcon);
}

// Returns the page's message map.
// 0x0040a260
const AFX_MSGMAP* CWeatherPage::GetMessageMap() const
{
    return &CWeatherPage::messageMap;
}

// Connects the page to the sheet and the game.
// 0x0040a270: called by CEcologySheet::OnGameConnected before it adds the page
void CWeatherPage::SetSheet(CEcologySheet* sheet, GameLink* game)
{
    m_sheet = sheet;
    m_game = game;
}

// Paints the map with each room coloured by its value (blue low, red high).
// 0x0040a290: the map, every explored room blended with the colour of its value, every other room darkened
void CWeatherPage::OnPaint()
{
    CPaintDC dc(this);
    m_map.BlitTo(&m_view, 0, 0, 0, 0, -1, -1);
    if (m_sheet != NULL)
    {
        int roomCount = m_sheet->GetRoomCount();
        for (int i = 0; i < roomCount; i++)
        {
            Room* room = m_sheet->GetRoom(i);
            if (room == NULL)
                continue;
            if (room->m_type == 0)
            {
                m_view.Darken(room->m_rect.left, room->m_rect.top, room->m_rect.right - room->m_rect.left,
                              room->m_rect.bottom - room->m_rect.top, kUnexploredShift);
                continue;
            }
            // FIXED (was ORIGINAL BUG): bounds-check room->m_id against [0, MAX_ROOM_IDS) before indexing m_values
            if (room->m_id < 0 || room->m_id >= MAX_ROOM_IDS)
                continue;
            COLORREF colour;
            switch (m_values[room->m_id] / kLevelStep)  // (a jump table; negative levels take the default)
            {
            case 0: colour = RGB(0, 0, 255); break;
            case 1: colour = RGB(0, 125, 255); break;
            case 2: colour = RGB(0, 255, 255); break;
            case 3: colour = RGB(0, 255, 125); break;
            case 4: colour = RGB(0, 255, 0); break;
            case 5: colour = RGB(125, 255, 0); break;
            case 6: colour = RGB(200, 255, 0); break;
            case 7: colour = RGB(255, 200, 0); break;
            case 8: colour = RGB(255, 125, 0); break;
            default: colour = RGB(255, 0, 0); break;
            }
            m_view.Blend(room->m_rect.left, room->m_rect.top, room->m_rect.right - room->m_rect.left,
                         room->m_rect.bottom - room->m_rect.top, colour);
        }
    }
    // FIXED (was ORIGINAL QUIRK & ORIGINAL BUG): paint directly through CPaintDC instead of GetDC/ReleaseDC (which dereferenced NULL if GetDC failed)
    m_view.Paint(&dc, 0, 0, 0, 0, -1, -1);
}

// Refresh timer: rereads the values.
// 0x0040a480
void CWeatherPage::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == m_timerId)
        Refresh();
    CBasePage::OnTimer(nIDEvent);
}

// Reads explored rooms and the chosen variable from the game and repaints affected rooms.
// 0x0040a4b0: unless the game is paused: mark the rooms the game reports as visited, read the chosen variable for every
// room id, invalidate the affected rooms (WM_PAINT recolours the map), restart the timer
void CWeatherPage::Refresh()
{
    if (m_sheet == NULL || m_game == NULL || m_sheet->m_paused)
        return;
    try
    {
        EnableTimer(false);
        CString macro("inst,dde: getb newv,endm");
        LPCSTR reply = m_game->SendMacro(macro);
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
                    InvalidateRect(&room->m_rect, FALSE);
                    break;
                }
            }
        }

        macro.Format("inst,dde: getb allr %d,endm", m_variable);
        reply = m_game->SendMacro(macro);
        if (reply != NULL)
        {
            for (int id = 0; id < MAX_ROOM_IDS; id++)
            {
                int previous = m_values[id];
                m_values[id] = ReadReplyInt(&reply);
                // FIXED (was ORIGINAL BUG): skip repaint when the value did NOT change (original test was inverted)
                if (previous == m_values[id])
                    continue;
                for (int i = 0; i < roomCount; i++)
                {
                    Room* room = m_sheet->GetRoom(i);
                    if (room != NULL && id == room->m_id)
                    {
                        InvalidateRect(&room->m_rect, FALSE);
                        break;
                    }
                }
            }
        }
        EnableTimer(true);
    }
    catch (CKitException e)
    {
        // FIXED (was ORIGINAL QUIRK): keep the timer stopped after an error instead of restarting it right below
        EnableTimer(false);
        e.Show();
    }
}

// Sets up the page: wallpaper, map bitmap, icons and key, then reads the temperatures and selects "Temperature".
// 0x0040a640
BOOL CWeatherPage::OnInitDialog()
{
    CBasePage::OnInitDialog();
    if (m_sheet == NULL)
        return TRUE;
    try
    {
        SetBackground(m_sheet->m_background.hBitmap);
        m_map.LoadBmp(m_sheet->GetDirectory(kAppletDataDirectory) + kMapFile);
        m_view.CopyFrom(&m_map, TRUE);
        m_variable = VARIABLE_TEMPERATURE;
        LoadIcons();
        CheckDlgButton(IDC_TEMPERATURE, BST_CHECKED);
        // FIXED (was ORIGINAL QUIRK): avoid querying temperatures twice; only fetch directly if paused (when Refresh returns early)
        if (m_sheet->m_paused)
        {
            if (m_game != NULL)
            {
                CString macro;
                macro.Format("inst,dde: getb allr %d,endm", m_variable);
                LPCSTR reply = m_game->SendMacro(macro);
                if (reply != NULL)
                {
                    for (int id = 0; id < MAX_ROOM_IDS; id++)
                        m_values[id] = ReadReplyInt(&reply);
                }
            }
        }
        else
        {
            OnTemperature();
        }
    }
    catch (CKitException e)
    {
        e.Show();
    }
    return TRUE;
}

// Loads the variable icons and the colour key picture.
// 0x0040a790: the same icon into each of the six icon statics, the key's picture
void CWeatherPage::LoadIcons()
{
    // FIXED (was ORIGINAL BUG): load the icon once (freeing any previous handle) and reuse it for all six statics; destroyed in ~CWeatherPage
    if (m_icon != NULL)
        ::DestroyIcon(m_icon);
    m_icon = (HICON)::LoadImage(AfxGetResourceHandle(), MAKEINTRESOURCE(IDI_VARIABLE), IMAGE_ICON, 0, 0, 0);
    m_temperatureIcon.SetIcon(m_icon);
    m_inorganicIcon.SetIcon(m_icon);
    m_lightIcon.SetIcon(m_icon);
    m_organicIcon.SetIcon(m_icon);
    m_airPressureIcon.SetIcon(m_icon);
    m_radiationIcon.SetIcon(m_icon);
    m_keyImage.LoadBmp((UINT)IDB_KEY);
    m_key.SetImages(&m_keyImage, &m_keyImage);  // one picture for both parts: the key shows the whole colour scale
}

// Destroys the window (default behaviour).
// 0x0040a8e0 (CLocationPage's vtable +0x60 is folded into this body)
BOOL CWeatherPage::DestroyWindow()
{
    // ORIGINAL QUIRK: an override that only calls the base class
    return CBasePage::DestroyWindow();
}

// On destruction: stops the refresh timer.
// 0x0040a8f0
void CWeatherPage::OnDestroy()
{
    EnableTimer(false);
    CBasePage::OnDestroy();
}

// "Temperature" chosen: shows it at once.
// 0x0040a910
void CWeatherPage::OnTemperature()
{
    m_variable = VARIABLE_TEMPERATURE;
    Refresh();
}

// "Light" chosen: shows it at once.
// 0x0040a920
void CWeatherPage::OnLight()
{
    m_variable = VARIABLE_LIGHT;
    Refresh();
}

// "Organic Nutrient" chosen: shows it at once.
// 0x0040a930
void CWeatherPage::OnOrganicNutrient()
{
    m_variable = VARIABLE_ORGANIC_NUTRIENT;
    Refresh();
}

// "Air Pressure" chosen: shows it at once.
// 0x0040a940
void CWeatherPage::OnAirPressure()
{
    m_variable = VARIABLE_AIR_PRESSURE;
    Refresh();
}

// "Radiation" chosen: shows it at once.
// 0x0040a950
void CWeatherPage::OnRadiation()
{
    m_variable = VARIABLE_RADIATION;
    Refresh();
}

// "Inorganic Nutrients" chosen: shows it at once.
// 0x0040a960
void CWeatherPage::OnInorganicNutrients()
{
    m_variable = VARIABLE_INORGANIC_NUTRIENTS;
    Refresh();
}

// Page hidden: stops refreshing.
// 0x0040a970
BOOL CWeatherPage::OnKillActive()
{
    BOOL inactive = CBasePage::OnKillActive();
    if (inactive)
        EnableTimer(false);
    return inactive;
}

// Page shown: starts refreshing every 3 seconds.
// 0x0040a990
BOOL CWeatherPage::OnSetActive()
{
    BOOL active = CBasePage::OnSetActive();
    if (active)
        EnableTimer(true);
    return active;
}

// Starts or stops the 3-second refresh timer.
// 0x0040a9b0
void CWeatherPage::EnableTimer(bool enable)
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
