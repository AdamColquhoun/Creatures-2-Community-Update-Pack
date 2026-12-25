// SFCDoc: the world document. It loads and saves the .sfc world, runs the per-tick game loop (Tick and its staggered
// phases), and handles most creature, hand, favourite-place and debug menu commands. Declared in src/sfc_doc.h; the
// world window is src/sfc_view.cpp. Members marked "declared only" in the header are not part of this file.
// IMPLEMENT_DYNCREATE(SFCDoc, CDocument), its message map, an empty dispatch map and its interface map expanded (MFC 4.2,
// _AFXDLL). Compiler-generated, not reconstructed as source: 0x0044c0b0 scalar deleting destructor, 0x0044b160 ToolState's
// destructor (vector destructor), 0x0044bef0 / 0x0044bf00 the class initialiser (AfxClassInit).
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <mbstring.h>
#include "sfc_doc.h"
#include "sfc_app.h"
#include "sfc_view.h"
#include "main_frame.h"
#include "creature.h"
#include "object.h"
#include "map_data.h"
#include "entity.h"
#include "world_geometry.h"
#include "weather_effect.h"
#include "room.h"
#include "macro.h"
#include "classifier.h"
#include "eye_view.h"
#include "pointer_tool.h"
#include "simple_object.h"
#include "better_tool_bar.h"
#include "sound_manager.h"
#include "music_manager.h"
#include "random.h"
#include "registry.h"
#include "event_status_bar.h"
#include "limb.h"
#include "gallery.h"
#include "bacterium.h"
#include "status_pane.h"
#include "biochemistry.h"
#include "place_dlg.h"
#include "file_path.h"

template <class T, size_t N>
static constexpr int CountOf(const T (&)[N])
{
    return (int)N;
}

static const UINT IDS_DEFAULT_VOCABULARY = 0xd5;   // the built-in object word list ("vocab" file default)
static const UINT IDS_HOME_PLACE = 0xef31;         // the favourite place every world starts with
static const int HOME_X = 0x1130, HOME_Y = 0x286;  // its camera position
static const RECT START_ROOM = {0x10b2, 0x278, 0x13e6, 0x3a4};  // the one room of a new world
static const UINT OBJECT_HASH_SIZE = 0x3f1;        // g_objects' hash table (1009 buckets)
static const DWORD GALLERY_SYSTEM = 0x74737973;    // "syst": the pointer's sprite file
static const DWORD TEST_MONIKER = 0x74736574;      // "test": the genome of the debug creatures
static const DWORD PLANE_TOPMOST = 0x80000000;     // the pointer's plane
static const BYTE FAMILY_CREATURE = 4;             // classifier family of the creatures
static const UINT IDS_IMPORT_FAILED = 0xf5, IDS_SAVE_CREATURE_TITLE = 0xef15, IDS_EXPORT_FILTER = 0xef17,
                  IDS_IMPORT_FILTER = 0xef16, IDS_UNNAMED = 0x18fc, IDS_CREATURE_VIEW_TITLE = 0xef26;
static const UINT IDS_SAVE_FAILED = 0xef24, IDS_AUTOSAVING = 0xef23, IDS_REMOVE_PLACE = 200, IDS_OLD_FILES_RENAMED = 0xca;
static const UINT IDS_SEND_MAIL = 0xf1, AFX_IDP_FAILED_MAPI_LOAD = 0xf190, AFX_IDP_FAILED_MAPI_SEND = 0xf192;
static const UINT IDS_SPRING = 0x79, IDS_SUMMER = 0x8005, IDS_AUTUMN = 0x8007, IDS_WINTER = 0x80c9;
static const int SPEAK_INTERVAL = 10;              // ticks between two OnSpeak sayings
static const int TICKS_PER_ROOM_UPDATE = 10, TICKS_PER_MUSIC_UPDATE = 20, TICKS_PER_SEASON_STEP = 3600;
static const int MUSIC_EVENT_DELAY = 15;           // music updates an event track plays before the room music returns
static const UINT WF_STAYDISABLED = 0x0004;        // MFC CWnd::m_nFlags: keep the window disabled
// MAPI (mapi.h)
static const ULONG MAPI_LOGON_UI = 0x1, MAPI_NEW_SESSION = 0x2, MAPI_DIALOG = 0x8;
static const ULONG MAPI_E_USER_ABORT = 1, MAPI_E_FAILURE = 2, MAPI_E_LOGIN_FAILURE = 3, MAPI_E_INSUFFICIENT_MEMORY = 5,
                   MAPI_E_TOO_MANY_FILES = 9, MAPI_E_TOO_MANY_RECIPIENTS = 10, MAPI_E_ATTACHMENT_OPEN_FAILURE = 12,
                   MAPI_E_UNKNOWN_RECIPIENT = 14, MAPI_E_BAD_RECIPTYPE = 15, MAPI_E_TEXT_TOO_LARGE = 18,
                   MAPI_E_INVALID_RECIPS = 21;

// RE_CLASS(SFCDoc)
// RE_HOOK(CreateObject, 0x0044be70)
// RE_HOOK(GetRuntimeClass, 0x0044bee0)
// RE_HOOK(GetMessageMap, 0x0044bf20)
// RE_HOOK(GetDispatchMap, 0x0044bf30)
// RE_HOOK(GetInterfaceMap, 0x0044bf40)
// RE_HOOK(SFCDoc, 0x0044bf50)
// RE_HOOK(~SFCDoc, 0x0044c0d0)
// RE_HOOK(OnCreatureView, 0x0044dcd0)
// RE_HOOK(OnUpdateCreatureView, 0x0044ddb0)
// RE_HOOK(OnIndicator, 0x0044dec0)
// RE_HOOK(OnUpdateIndicator, 0x0044df10)
// RE_HOOK(OnPause, 0x0044ee10)
// RE_HOOK(OnPlay, 0x0044ef10)
// RE_HOOK(OnResetMutations, 0x0044ef60)
// RE_HOOK(SaveScreenSprite, 0x0044ef70)
// RE_HOOK(OnSelectCreature, 0x0044f290)
// RE_HOOK(OnUpdateSelectCreature, 0x0044f2b0)
// RE_HOOK(OnKill, 0x0044f520)
// RE_HOOK(OnFileSave, 0x0044f540)
// RE_HOOK(OnFileSaveAs, 0x0044f560)
// RE_HOOK(OnUpdatePause, 0x0044f580)
// RE_HOOK(OnUpdatePlay, 0x0044f5a0)
// RE_HOOK(OnUpdateLiveTarget, 0x0044f5c0)
// RE_HOOK(OnShowMap, 0x0044f600)
// RE_HOOK(OnUpdateShowMap, 0x0044f620)
// RE_HOOK(OnUpdateTargetCommand, 0x0044f640)
// RE_HOOK(OnStoreCamera, 0x0044f660)
// RE_HOOK(AddFavourite, 0x0044f730)
// RE_HOOK(RemoveFavourite, 0x0044f7c0)
// RE_HOOK(ClearFavourites, 0x0044f880)
// RE_HOOK(ResetSpeechBar, 0x0044f8f0)
// RE_HOOK(OnGoToFavourite, 0x0044f920)
// RE_HOOK(OnUpdateGoToFavourite, 0x0044f990)
// RE_HOOK(OnUpdateStoreCamera, 0x0044f9e0)
// RE_HOOK(OnUpdateLoadCreature, 0x0044fa00)
// RE_HOOK(OnNextLifeStage, 0x0044fa50)
// RE_HOOK(OnUpdateNextLifeStage, 0x0044fa60)
// RE_HOOK(OnRemoveFavourite, 0x00450420)
// RE_HOOK(OnUpdateRemoveFavourite, 0x00450550)
// RE_HOOK(QueueKitEvent, 0x00450590)
// RE_HOOK(SendKitEvents, 0x004505c0)
// RE_HOOK(SetPaused, 0x00450620)
// RE_HOOK(OnHideHand, 0x00450640)
// RE_HOOK(OnUpdateHideHand, 0x004506a0)
// RE_HOOK(OnTeachingHand, 0x004506e0)
// RE_HOOK(OnUpdateTeachingHand, 0x004506f0)
// RE_HOOK(OnPushHand, 0x00450730)
// RE_HOOK(OnUpdatePushHand, 0x00450740)
// RE_HOOK(OnNextNorn, 0x00450780)
// RE_HOOK(OnUpdateNextNorn, 0x00450830)
// RE_HOOK(OnNextExpression, 0x00450d10)
// RE_HOOK(OnUpdateNextExpression, 0x00450d30)
// RE_HOOK(OnNextGait, 0x00450d60)
// RE_HOOK(OnUpdateNextGait, 0x00450d80)
// RE_HOOK(OnInstantGoal, 0x00450db0)
// RE_HOOK(OnUpdateInstantGoal, 0x00450dc0)
// RE_HOOK(OnCommand80eb, 0x00450de0)
// RE_HOOK(OnUpdateCommand80eb, 0x00450df0)
// RE_HOOK(OnMusic, 0x00450e30)
// RE_HOOK(OnUpdateMusic, 0x00450e60)
// RE_HOOK(OnVisitAllRooms, 0x00450ed0)
// RE_HOOK(OnUpdateSaveCreature, 0x0044dba0)
// RE_HOOK(OnInfect, 0x0044f460)
// RE_HOOK(SelectCreature, 0x0044f180)
// RE_HOOK(UpdateTemperaturePane, 0x0044e9d0)
// RE_HOOK(UpdateCreaturePane, 0x0044eb40)
// RE_HOOK(OnSpeak, 0x0044de00)
// RE_HOOK(OnCommand8024, 0x0044f320)
// RE_HOOK(OnCommand8025, 0x0044f3c0)
// RE_HOOK(ExportCreature, 0x0044d780)
// RE_HOOK(ImportCreature, 0x0044d850)
// RE_HOOK(OnSaveCreature, 0x0044d9d0)
// RE_HOOK(OnLoadCreature, 0x0044dbe0)
// RE_HOOK(IsVersion2File, 0x004508a0)
// RE_HOOK(OnUpdateSendMail, 0x004511a0)
// RE_HOOK(CheckLoadingFlags, 0x004508b0)
// RE_HOOK(DeleteFiles, 0x0044faa0)
// RE_HOOK(CopyFiles, 0x0044fb90)
// RE_HOOK(RenameFiles, 0x00450930)
// RE_HOOK(BackupToTemp, 0x0044fd70)
// RE_HOOK(TempToBackup, 0x00450020)
// RE_HOOK(AutoSave, 0x004502d0)
// RE_HOOK(DeleteDeadFiles, 0x00451270)
// RE_HOOK(OnSaveDocument, 0x0044cb20)
// RE_HOOK(InstallBuiltinScripts, 0x00450ad0)
// RE_HOOK(ResetWorld, 0x0044c1f0)
// RE_HOOK(LoadVocabulary, 0x0044c2c0)
// RE_HOOK(DeleteContents, 0x0044c860)
// RE_HOOK(OnNewDocument, 0x0044c430)
// RE_HOOK(OnOpenDocument, 0x0044c650)
// RE_HOOK(OnCloseDocument, 0x0044c9f0)
// RE_HOOK(UpdateSeasonPanes, 0x0044e880)
// RE_HOOK(Tick, 0x0044df60)
// RE_HOOK(TickPhase44e310, 0x0044e310)
// RE_HOOK(TickPhase44e340, 0x0044e340)
// RE_HOOK(UpdateCreatures1, 0x0044e380)
// RE_HOOK(UpdateCreatures2, 0x0044e3d0)
// RE_HOOK(TickPhase44e860, 0x0044e860)
// RE_HOOK(TickPhase44e290, 0x0044e290)
// RE_HOOK(SubPhase44e400, 0x0044e400)
// RE_HOOK(SubPhase44e430, 0x0044e430)
// RE_HOOK(MoveCarriedObject, 0x0044edb0)
// RE_HOOK(UpdateObjects, 0x0044e150)
// RE_HOOK(TickPhase44e1f0, 0x0044e1f0)
// RE_HOOK(SubPhase44e7e0, 0x0044e7e0)
// RE_HOOK(UpdateMovement, 0x0044ed00)
// RE_HOOK(UpdateMusicMood, 0x0044e440)
// RE_HOOK(OnSendMail, 0x00450f00)
// RE_HOOK(Serialize, 0x0044cc90)
// RE_HOOK(IsModified, 0x00451360)
// RE_HOOK(SetModifiedFlag, 0x00451370)

static CRuntimeClass* __stdcall SFCDoc_GetBaseClass()  // 0x0044bed0
{
    return RUNTIME_CLASS(CDocument);
}

// Schema and registration as in the original (its record and its initialiser 0x0044bf00, IMPLEMENT_SERIAL with
// VERSIONABLE_SCHEMA | 2); was 0xFFFF and unregistered (linking).
const CRuntimeClass SFCDoc::classSFCDoc = {
    "SFCDoc", sizeof(SFCDoc), 0x80000002, &SFCDoc::CreateObject, &SFCDoc_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_SFCDoc(RUNTIME_CLASS(SFCDoc));

static const AFX_MSGMAP* __stdcall SFCDoc_GetBaseMessageMap()  // 0x0044bf10
{
    return &CDocument::messageMap;
}

#define DOC_CMD(id, fn) {WM_COMMAND, 0, id, id, 0x0c, (AFX_PMSG)&SFCDoc::fn}
#define DOC_UPD(id, fn) {WM_COMMAND, (UINT)-1, id, id, 0x2c, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::fn}
// Commands the document handles (command ID -> handler); the creature menu entries are 0x80a6 .. 0x80bb and the
// status bar indicator buttons 0xd1 .. 0xd4.
// 0x00465df0
static const AFX_MSGMAP_ENTRY SFCDoc_messageEntries[] = {
    DOC_CMD(0x8003, OnCreatureView), DOC_CMD(0x8046, OnPause), DOC_CMD(0x8045, OnPlay), DOC_UPD(0x8003, OnUpdateCreatureView),
    DOC_CMD(0xe802, OnSpeak), DOC_CMD(0x8024, OnCommand8024), DOC_CMD(0x8025, OnCommand8025), DOC_CMD(0x8027, OnInfect),
    DOC_CMD(0x8048, OnKill), DOC_CMD(0x8047, OnStoreCamera), DOC_UPD(0x8046, OnUpdatePause), DOC_UPD(0x8045, OnUpdatePlay),
    DOC_UPD(0x800c, OnUpdateTargetCommand), DOC_UPD(0x8024, OnUpdateTargetCommand), DOC_UPD(0x8025, OnUpdateTargetCommand),
    DOC_UPD(0x8027, OnUpdateLiveTarget), DOC_UPD(0x8048, OnUpdateLiveTarget), DOC_UPD(0xe145, OnUpdateTargetCommand),
    DOC_UPD(0xe802, OnUpdateTargetCommand), DOC_UPD(0xe803, OnUpdateTargetCommand), DOC_UPD(0x76, OnUpdateTargetCommand),
    DOC_UPD(0x8047, OnUpdateStoreCamera), DOC_CMD(0x805f, OnSaveCreature), DOC_CMD(0x8060, OnLoadCreature),
    DOC_UPD(0x805f, OnUpdateSaveCreature), DOC_UPD(0x8060, OnUpdateLoadCreature), DOC_CMD(0x8061, OnNextLifeStage),
    DOC_CMD(0x8063, OnRemoveFavourite), DOC_UPD(0x8063, OnUpdateRemoveFavourite), DOC_CMD(0x80d9, OnHideHand),
    DOC_UPD(0x80d9, OnUpdateHideHand), DOC_CMD(0x80da, OnTeachingHand), DOC_UPD(0x80da, OnUpdateTeachingHand),
    DOC_CMD(0x8095, OnPushHand), DOC_UPD(0x8095, OnUpdatePushHand), DOC_CMD(0x80dd, OnNextNorn), DOC_UPD(0x80dd, OnUpdateNextNorn),
    DOC_CMD(0x809f, OnGoToFavourite), DOC_UPD(0x809f, OnUpdateGoToFavourite), DOC_CMD(0x80bc, OnResetMutations),
    DOC_CMD(0x80e3, OnShowMap), DOC_UPD(0x80e3, OnUpdateShowMap), DOC_CMD(0x80e6, OnNextExpression),
    DOC_UPD(0x80e6, OnUpdateNextExpression), DOC_CMD(0x80e8, OnNextGait), DOC_UPD(0x80e8, OnUpdateNextGait),
    DOC_CMD(0x80ea, OnInstantGoal), DOC_UPD(0x80ea, OnUpdateInstantGoal), DOC_CMD(0x80eb, OnCommand80eb),
    DOC_UPD(0x80eb, OnUpdateCommand80eb), DOC_CMD(0x80ec, OnMusic), DOC_UPD(0x80ec, OnUpdateMusic),
    DOC_CMD(0x80ee, OnVisitAllRooms), DOC_CMD(0xe10c, OnSendMail), DOC_UPD(0xe10c, OnUpdateSendMail),
    DOC_UPD(0x8061, OnUpdateNextLifeStage),
    {WM_COMMAND, 0, ID_FIRST_CREATURE, 0x80bb, 0x0d, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&SFCDoc::OnSelectCreature},
    {WM_COMMAND, (UINT)-1, ID_FIRST_CREATURE, 0x80bb, 0x2c, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateSelectCreature},
    {WM_COMMAND, 0, 0xd1, 0xd4, 0x0d, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&SFCDoc::OnIndicator},
    {WM_COMMAND, (UINT)-1, 0xd1, 0xd4, 0x2c, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateIndicator},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP SFCDoc::messageMap = {&SFCDoc_GetBaseMessageMap, SFCDoc_messageEntries};

// The automation dispatch map, which exposes nothing of its own.
// 0x004663b8: no automation methods or properties (the base is CCmdTarget's)
static const AFX_DISPMAP* __stdcall SFCDoc_GetBaseDispatchMap()  // 0x0044b500 (folded with CSfcOLE's)
{
    return &CCmdTarget::dispatchMap;
}
static const AFX_DISPMAP_ENTRY SFCDoc_dispatchEntries[] = {
    {NULL, -1, NULL, 24 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
static UINT SFCDoc_dispatchEntryCount = (UINT)-1;   // 0x00473910
static DWORD SFCDoc_stockPropMask = (DWORD)-1;      // 0x00473914
const AFX_DISPMAP SFCDoc::dispatchMap = {&SFCDoc_GetBaseDispatchMap, SFCDoc_dispatchEntries, &SFCDoc_dispatchEntryCount,
                                         &SFCDoc_stockPropMask};

// {22582D68-4EE0-11D1-8791-0060B07BFA18} the document's dispatch interface (0x004663d8)
const GUID IID_ISFCDoc = {0x22582d68, 0x4ee0, 0x11d1, {0x87, 0x91, 0x00, 0x60, 0xb0, 0x7b, 0xfa, 0x18}};

// The COM interface map: the document's dispatch interface only.
// 0x004663f0: INTERFACE_PART(SFCDoc, IID_ISFCDoc, Dispatch)
static const AFX_INTERFACEMAP* __stdcall SFCDoc_GetBaseInterfaceMap()  // 0x0044b520 (folded with CSfcOLE's)
{
    return &CCmdTarget::interfaceMap;
}
static const AFX_INTERFACEMAP_ENTRY SFCDoc_interfaceEntries[] = {
    {&IID_ISFCDoc, offsetof(SFCDoc, m_xDispatch)},
    {NULL, (size_t)-1}};
const AFX_INTERFACEMAP SFCDoc::interfaceMap = {&SFCDoc_GetBaseInterfaceMap, SFCDoc_interfaceEntries};

// MFC dynamic creation: a new, empty world document.
// 0x0044be70
CObject* __stdcall SFCDoc::CreateObject()
{
    return new SFCDoc;
}

// MFC run-time type information for SFCDoc.
// 0x0044bee0
CRuntimeClass* SFCDoc::GetRuntimeClass() const
{
    return (CRuntimeClass*)&SFCDoc::classSFCDoc;
}

// The document's command map (above).
// 0x0044bf20
const AFX_MSGMAP* SFCDoc::GetMessageMap() const
{
    return &SFCDoc::messageMap;
}

// The (empty) automation dispatch map.
// 0x0044bf30
const AFX_DISPMAP* SFCDoc::GetDispatchMap() const
{
    return &SFCDoc::dispatchMap;
}

// The COM interface map (only IID_ISFCDoc).
// 0x0044bf40
const AFX_INTERFACEMAP* SFCDoc::GetInterfaceMap() const
{
    return &SFCDoc::interfaceMap;
}

// The build number's literal, in .data like every MSVC 5 literal. Clang constant-folds atoi on a const literal
// whatever -fno-builtin-atoi says; the original calls MSVCRT's atoi (seen on XP), so the text is a writable array.
// Updated from official CyberLife Executable Update v1.0.38 (Feb 1999).
static char s_buildNumberText[] = "38";  // 0x00471e4c

// Creates the one world document: registers it as g_doc, reads the build number, sizes the object table and seeds
// both random generators from the clock.
// 0x0044bf50
SFCDoc::SFCDoc()
{
    EnableAutomation();
    AfxOleLockApp();
    g_doc = reinterpret_cast<unsigned char*>(this);
    g_buildNumber = atoi(s_buildNumberText);
    g_objects.InitHashTable(OBJECT_HASH_SIZE);
    srand((unsigned int)time(NULL));
    g_randomSeed = (int)time(NULL);
    g_forcedExpression = -1;
}

// Releases the OLE lock the constructor took.
// 0x0044c0d0
SFCDoc::~SFCDoc()
{
    AfxOleUnlockApp();
}

// Puts the world settings back to their defaults before a world is created or loaded (map size, score, tools,
// favourites, music, macros), then reloads the vocabulary.
// 0x0044c1f0
void SFCDoc::ResetWorld()
{
    m_kitEventCount = 0;
    g_value48051c = 0x90;
    g_value480518 = 0x96;
    g_mapHeight = 0x3a;
    g_mapWidth = 0x10;
    g_defaultEntityField10 = 0x20a0;  // g_mapHeight * g_value48051c, as OnOpenDocument derives it
    g_defaultEntityField14 = 0x960;   // g_mapWidth * g_value480518
    m_score.Reset();
    m_valuee4 = 0;
    m_valuee8 = 0;
    m_valueec = 0;
    for (int k = 0; k < CountOf(m_tools); ++k) {
        m_tools[k].m_value04 = 0;
        m_tools[k].m_value08 = 0;
    }
    m_allNorns = FALSE;
    m_wrapWorld = FALSE;
    m_log.SetDirectory(((SFCApp*)g_app)->m_dirs[8]);
    m_placeCount = 0;
    m_value1e8 = 1;
    m_value1ec = 5;
    memset(g_macros, 0, sizeof g_macros);
    LoadVocabulary();
}

// Loads the object word list (the names in tooltips) from the "vocab" file: its first line not starting with '#'.
// With no such file or line the built-in list is used and written out as a new file.
// 0x0044c2c0
void SFCDoc::LoadVocabulary()
{
    CStdioFile file;
    CString line;
    try {
        BOOL write = TRUE;
        m_objectNames.LoadString(IDS_DEFAULT_VOCABULARY);
        if (file.Open("vocab", CFile::modeRead | CFile::typeText, NULL)) {
            while (file.ReadString(line)) {
                if (line.GetLength() > 0 && ((LPCSTR)line)[0] != '#') {
                    m_objectNames = line;
                    write = FALSE;
                    break;
                }
            }
            file.Close();
        }
        if (write && file.Open("vocab", CFile::modeCreate | CFile::modeWrite | CFile::typeText, NULL)) {
            file.WriteString("# This file contains the default word list used by C2.\n");
            file.WriteString("# You can edit this list... but keep the ordering the same!\n");
            file.WriteString("#\n");
            file.WriteString("# It is safe to delete this file - it will be recreated.\n");
            file.WriteString(m_objectNames);
            file.Close();
        }
    } catch (CFileException* e) {
        e->ReportError(MB_OK, 0);
        e->Delete();
        m_objectNames.LoadString(IDS_DEFAULT_VOCABULARY);
    }
}

// File > New: builds an empty world with one room, the "Home" favourite place, the hand and the built-in scripts.
// 0x0044c430
BOOL SFCDoc::OnNewDocument()
{
    BOOL result = TRUE;
    bool wasRunning = IsBackgroundPaused();
    DisableBackgroundUpdates();
    BOOL wasReady = g_mainView->m_camera->m_ready;
    try {
        g_mainView->m_camera->m_ready = FALSE;
        ((CEventStatusBar*)g_list481e2c)->ClearEvents();
        // FIXED (was ORIGINAL BUG): restore camera readiness and prior background-update state on early failure
        // and at exit instead of leaving the world frozen or unpausing a paused world.
        if (!CDocument::OnNewDocument()) {
            g_mainView->m_camera->m_ready = wasReady;
            if (wasRunning) {
                EnableBackgroundUpdates();
            }
            return FALSE;
        }
        ResetWorld();
        ResetImageCache();
        g_map = new MapData(TRUE);
        CRoom* room = g_map->NewRoom(0);
        RECT* rect = room->GetRect();
        *rect = START_ROOM;
        *room->GetType() = 0;
        ClearFavourites();
        CString name;
        name.LoadString(IDS_HOME_PLACE);
        AddFavourite(name, HOME_X, HOME_Y);
        CGallery* gallery = AcquireBacking(GALLERY_SYSTEM, 0, 0x12, 0);
        new PointerTool(gallery);
        ((SimpleObject*)g_pointer)->SetPlane(PLANE_TOPMOST);
        CheckLoadingFlags();
        InstallBuiltinScripts();
        BackupToTemp();
        g_macroTarget = NULL;
        UpdateSeasonPanes();
        UpdateTemperaturePane();
        UpdateCreaturePane();
        ((CMainFrame*)g_mainFrame)->UpdateTitle();
        g_mainView->m_camera->m_ready = TRUE;
    } catch (CException* e) {
        e->ReportError(MB_OK, 0);
        e->Delete();
        g_mainView->m_camera->m_ready = wasReady;
        result = FALSE;
    } catch (...) {
        AfxMessageBox("Something went wrong when creating a new world.\nGive Robin a slap and tell him to sort it out!", MB_OK, 0);
        g_mainView->m_camera->m_ready = wasReady;
        result = FALSE;
    }
    if (wasRunning) {
        EnableBackgroundUpdates();
    }
    return result;
}

// Loads a world (.sfc). Privileged (developer) sessions also reinstall the built-in scripts and reset the favourites.
// Afterwards the world size is derived, the panes refreshed and a fresh crash-recovery copy taken (BackupToTemp).
// 0x0044c650
BOOL SFCDoc::OnOpenDocument(LPCSTR lpszPathName)
{
    BOOL result = TRUE;
    bool paused = IsBackgroundPaused();
    DisableBackgroundUpdates();
    BOOL wasReady = g_mainView->m_camera->m_ready;
    try {
        g_mainView->m_camera->m_ready = FALSE;
        CheckLoadingFlags();
        ((CEventStatusBar*)g_list481e2c)->ClearEvents();
        ResetWorld();
        // FIXED (was ORIGINAL BUG): restore camera readiness and prior background-update state on failed open.
        if (!CDocument::OnOpenDocument(lpszPathName)) {
            g_autoSave = 0;
            g_mainView->m_camera->m_ready = wasReady;
            if (paused) {
                EnableBackgroundUpdates();
            }
            return FALSE;
        }
        ResetImageCache();
        if (((SFCApp*)g_app)->m_privilege != 0) {
            InstallBuiltinScripts();
            ClearFavourites();
            CString name;
            name.LoadString(IDS_HOME_PLACE);
            AddFavourite(name, HOME_X, HOME_Y);
        }
        if (m_placeCount == 1) {
            ClearFavourites();
            CString name;
            name.LoadString(IDS_HOME_PLACE);
            AddFavourite(name, HOME_X, HOME_Y);
        }
        g_defaultEntityField10 = g_mapHeight * g_value48051c;
        g_defaultEntityField14 = g_mapWidth * g_value480518;
        ((SimpleObject*)g_pointer)->SetPlane(PLANE_TOPMOST);
        m_valuee4 = g_pointer->m_flags & 0x10;
        BackupToTemp();
        UpdateSeasonPanes();
        UpdateTemperaturePane();
        ((CEventStatusBar*)g_list481e2c)->UpdatePanes();
        UpdateCreaturePane();
        ((CMainFrame*)g_mainFrame)->UpdateTitle();
        g_mainView->m_camera->m_ready = TRUE;
    } catch (CException* e) {
        e->ReportError(MB_OK, 0);
        e->Delete();
        g_autoSave = 0;
        g_mainView->m_camera->m_ready = wasReady;
        result = FALSE;
    } catch (...) {
        g_autoSave = 0;
        g_mainView->m_camera->m_ready = wasReady;
        result = FALSE;
    }
    // LOGIC NOTE: despite its name, "paused" holds IsBackgroundPaused(), which is TRUE when updates were ON.
    if (paused) {
        EnableBackgroundUpdates();
    }
    return result;
}

// Empties the world before a load or close: kills every object and creature, frees the map, galleries and lists,
// and closes the creature's-eye view.
// 0x0044c860
void SFCDoc::DeleteContents()
{
    Object::DeleteKilled(TRUE);
    if (g_eyeView != NULL) {
        g_eyeView->SavePosition();
        delete g_eyeView;
        g_eyeView = NULL;
    }
    ReleaseMacrosAndScripts();
    POSITION position = g_objects.GetStartPosition();
    while (position != NULL) {
        DWORD handle;
        Object* object;
        g_objects.GetNextAssoc(position, handle, object);
        object->Kill();
    }
    for (int k = 0; k < g_handleObjects.GetSize(); ++k) {
        ((Object*)g_handleObjects[k])->Kill();
    }
    g_updateList.SetSize(0, -1);
    delete g_map;
    g_map = NULL;
    Object::DeleteKilled(TRUE);
    g_galleries.SetSize(0, -1);
    g_entities.SetSize(0, -1);
    g_handleObjects.SetSize(0, -1);
    g_creatures.SetSize(0, -1);
    g_creatureList.SetSize(0, -1);
    g_entities.SetSize(0, 0x32);
    g_handleObjects.SetSize(0, 0x32);
    g_creatures.SetSize(0, 10);
    g_weatherEffects = NULL;
    g_value482ce4 = 0;
    CDocument::DeleteContents();
    g_object4805b0 = NULL;
    g_macroTarget = NULL;
    FreeImageCache();
}

// Closing the world: normal (unprivileged) sessions save it first unless m_crashDetector is set; the global window
// pointers are cleared.
// 0x0044c9f0
void SFCDoc::OnCloseDocument()
{
    DisableBackgroundUpdates();
    if (((SFCApp*)g_app)->m_privilege == 0 && ((SFCApp*)g_app)->m_crashDetector == 0) {
        if (!OnSaveDocument(((SFCApp*)g_app)->GetWorldName()) && g_autoSave != 0) {
            AfxMessageBox(IDS_SAVE_FAILED, MB_OK, (UINT)-1);
        }
    }
    ClearFavourites();
    g_mainToolBar = NULL;
    g_speechBar = NULL;
    g_kitToolBar = NULL;
    g_pointerToolBar = NULL;
    g_list481e2c = NULL;
    g_mainView = NULL;
    g_mainFrame = NULL;
    if (g_eyeView != NULL) {
        g_eyeView->SavePosition();
        delete g_eyeView;
        g_eyeView = NULL;
    }
    CDocument::OnCloseDocument();
}

// Saves the world (refused while g_autoSave is 0). A privileged session first strips play progress (clock, score,
// tools, favourites, visited rooms) to save a clean starter world. Success disarms the crash detector and deletes the
// image files of dead creatures.
// 0x0044cb20
BOOL SFCDoc::OnSaveDocument(LPCSTR lpszPathName)
{
    if (g_autoSave == 0) {
        return FALSE;
    }
    BOOL result = TRUE;
    Object::DeleteKilled(TRUE);
    try {
        CloseGalleryFiles();
        if (((SFCApp*)g_app)->m_privilege != 0) {
            g_tick = 0;
            ClearFavourites();
            CString name;
            name.LoadString(IDS_HOME_PLACE);
            AddFavourite(name, HOME_X, HOME_Y);
            m_score.Reset();
            m_valuee8 = 0;
            for (int k = 0; k < CountOf(m_tools); ++k) {
                m_tools[k].m_value04 = 0;
                m_tools[k].m_value08 = 0;
            }
            m_value1e8 = 1;
            m_allNorns = FALSE;
            m_wrapWorld = FALSE;
            for (int k = 0; k < CountOf(g_map->m_slots); ++k) {
                if (g_map->m_slots[k] != NULL) {
                    ((CRoom*)g_map->m_slots[k])->SetValue54cTo0();
                }
            }
        }
        if (g_cleanShutdown) {
            TempToBackup();
        }
        result &= CDocument::OnSaveDocument(lpszPathName);
        if (result) {
            ((SFCApp*)g_app)->DisarmCrashDetector();
            DeleteDeadFiles();
        }
    } catch (...) {
        result = FALSE;
    }
    return result;
}

static HWND FavouritesCombo();

// Writes or reads the whole world: map, objects, handle objects, scripts, camera, macro target, favourites, speech
// history, macros, event bar, score, tick, kit events, then (version 2 files) the extra settings.
// 0x0044cc90
void SFCDoc::Serialize(CArchive& ar)
{
    POSITION position;
    DWORD handle;
    Object* object;
    if (ar.IsStoring()) {
        ar.WriteObject(g_map);
        int count = 0;
        position = g_objects.GetStartPosition();
        while (position != NULL) {
            g_objects.GetNextAssoc(position, handle, object);
            if (object == NULL) {
                break;
            }
            if (!object->m_killed) {
                ++count;
            }
        }
        ar << count;
        position = g_objects.GetStartPosition();
        while (position != NULL) {
            g_objects.GetNextAssoc(position, handle, object);
            if (object == NULL) {
                break;
            }
            if (!object->m_killed) {
                ar.WriteObject(object);
            }
        }
        ar << g_handleObjects.GetSize();
        for (int k = 0; k < g_handleObjects.GetSize(); ++k) {
            ar.WriteObject(g_handleObjects[k]);
        }
        SaveScripts(ar);
        ar << g_mainView->m_camera->m_view.left;
        ar << g_mainView->m_camera->m_view.top;
        ar.WriteObject((Object*)g_macroTarget);
        for (int k = 0; k < CountOf(m_places); ++k) {
            m_places[k].Serialize(ar);
        }
        if (((SFCApp*)g_app)->m_privilege != 0) {
            SendMessageA(((CWnd*)((CBetterToolBar*)g_speechBar)->m_combos[0])->m_hWnd, CB_RESETCONTENT, 0, 0);
        }
        ((CBetterToolBar*)g_speechBar)->Serialize(ar);
        ar << g_macroCount;
        for (int k = 0; k < g_macroCount; ++k) {
            ar.WriteObject(g_macros[k]);
        }
        // the count of dead objects: always 0 when saving
        ar << (DWORD)0;
        ((CEventStatusBar*)g_list481e2c)->Serialize(ar);
        m_score.Serialize(ar);
        ar << (int)g_tick;
        ar << m_kitEventCount;
        for (int k = 0; k < m_kitEventCount; ++k) {
            ar << m_kitEvents[k];
        }
        ((CMainFrame*)g_mainFrame)->UpdateCreatureMenu();
        ar << g_mutationCount;
        ar << m_valuee8;
        ar << g_value48051c;
        ar << g_value480518;
        ar << g_mapHeight;
        ar << g_mapWidth;
        for (int k = 0; k < CountOf(m_tools); ++k) {
            m_tools[k].Serialize(ar);
        }
        ar << m_allNorns;
        ar << m_wrapWorld;
        ar << m_value1e8;
        ar << m_value1ec;
        return;
    }
    ar >> g_map;
    int count;
    ar >> count;
    for (int k = count; k > 0; --k) {
        ar >> object;
    }
    ar >> count;
    for (int k = count; k > 0; --k) {
        ar >> object;
    }
    LoadScripts(ar, !IsVersion2File());
    int left, top;
    ar >> left >> top;
    ar >> (Creature*&)g_macroTarget;
    g_mainView->SetRedrawMode(TRUE);
    g_mainView->m_camera->ScrollTo(left, top, FALSE);
    HWND combo = FavouritesCombo();
    for (int k = 0; k < CountOf(m_places); ++k) {
        m_places[k].Serialize(ar);
        if (_mbscmp((const unsigned char*)(LPCSTR)m_places[k].m_name, (const unsigned char*)"") != 0) {
            m_placeCount = k + 1;
            if (!IsVersion2File()) {
                SendMessageA(combo, CB_ADDSTRING, 0, (LPARAM)(LPCSTR)m_places[k].m_name);
            }
        }
    }
    ((CBetterToolBar*)g_speechBar)->Serialize(ar);
    ar >> count;
    for (int k = count; k > 0; --k) {
        Macro* macro = NULL;
        ar >> macro;
        if (g_macroCount < CountOf(g_macros)) {
            g_macros[g_macroCount++] = macro;
        } else if (macro != NULL) {
            delete macro;
        }
    }
    // dead objects stored in the file (none in files this version writes): read and thrown away
    DWORD dead;
    ar >> dead;
    for (DWORD k = dead; k != 0; --k) {
        ar >> object;
        delete object;
    }
    ((CEventStatusBar*)g_list481e2c)->Serialize(ar);
    position = g_objects.GetStartPosition();
    while (position != NULL) {
        g_objects.GetNextAssoc(position, handle, object);
        if (object == NULL) {
            break;
        }
        if (!object->m_killed) {
            object->Bump();
        }
    }
    m_score.Serialize(ar);
    int tick;
    ar >> tick;
    g_tick = tick;
    int kitCount = 0;
    ar >> kitCount;
    m_kitEventCount = 0;
    for (int k = 0; k < kitCount; ++k) {
        DWORD ev = 0;
        ar >> ev;
        if (m_kitEventCount < CountOf(m_kitEvents)) {
            m_kitEvents[m_kitEventCount++] = ev;
        }
    }
    BOOL carried = FALSE;
    position = g_objects.GetStartPosition();
    while (position != NULL) {
        g_objects.GetNextAssoc(position, handle, object);
        if (object == NULL) {
            break;
        }
        if (!object->m_killed && object->m_value14 == 1) {
            carried = TRUE;
        }
    }
    // nothing is in the hand: the pointer is sent message 4 (appears to reset its carrying state)
    if (!carried) {
        PostObjectMessage(g_pointer, g_pointer, 4, 0, 0, 0);
    }
    if (IsVersion2File()) {
        ar >> g_mutationCount;
        ar >> m_valuee8;
        ar >> g_value48051c;
        ar >> g_value480518;
        ar >> g_mapHeight;
        ar >> g_mapWidth;
        for (int k = 0; k < CountOf(m_tools); ++k) {
            m_tools[k].Serialize(ar);
        }
        ar >> m_allNorns;
        ar >> m_wrapWorld;
        ar >> m_value1e8;
        ar >> m_value1ec;
    }
}

// Writes a creature to an .exp file (the object, then its genomes) and removes it from the world.
// 0x0044d780
void SFCDoc::ExportCreature(LPCSTR path, Creature* creature)
{
    CFile file(path, CFile::modeCreate | CFile::modeWrite);
    CArchive ar(&file, CArchive::store, 0x1000, NULL);
    creature->Slot8c();
    ar.WriteObject((Object*)creature);
    if (HIBYTE(creature->m_classifier.m_ids) == FAMILY_CREATURE) {
        creature->WriteGenomes(ar);
        if (((SFCApp*)g_app)->m_privilege == 0) {
            creature->m_recordHandle = TRUE;
        }
    }
    creature->Kill();
}

// Reads a creature from an .exp file into the world, takes its moniker off the dead list (so its image files are
// kept) and deletes the file.
// 0x0044d850
void SFCDoc::ImportCreature(LPCSTR path)
{
    Object* object = NULL;
    CFile file;
    Object::DeleteKilled(TRUE);
    if (!file.Open(path, CFile::modeRead, NULL)) {
        return;
    }
    CArchive ar(&file, CArchive::load, 0x1000, NULL);
    try {
        ar >> object;
        if (object == NULL) {
            file.Close();
            m_valueec = 0;
            return;
        }
        object->Bump();
        if (HIBYTE(object->m_classifier.m_ids) == FAMILY_CREATURE) {
            Creature* creature = (Creature*)object;
            creature->ReadGenomes(ar);
            for (int i = 0; i < m_deadHandles.GetSize();) {
                if (m_deadHandles[i] == (DWORD)creature->m_value218) {
                    m_deadHandles.RemoveAt(i);
                } else {
                    ++i;
                }
            }
        }
        file.Close();
        CFile::Remove(path);
    } catch (CImportException* e) {
        AfxMessageBox(IDS_IMPORT_FAILED, MB_OK, (UINT)-1);
        operator delete(e); // MSVC 5: unguarded operator delete (POD)
    }
    m_valueec = 0;
}

// Creature > Export: asks for a file name (the creature's name + ".exp" by default) and exports the selected creature.
// 0x0044d9d0
void SFCDoc::OnSaveCreature()
{
    if (g_macroTarget == NULL) {
        return;
    }
    char path[280] = "Creature.exp";
    CString title;
    title.LoadString(IDS_SAVE_CREATURE_TITLE);
    CString filter;
    filter.LoadString(IDS_EXPORT_FILTER);
    CString name;
    name = ((Creature*)g_macroTarget)->m_register.m_name;
    CString unnamed;
    unnamed.LoadString(IDS_UNNAMED);
    if (_mbscmp((const unsigned char*)(LPCSTR)name, (const unsigned char*)(LPCSTR)unnamed) != 0) {
        name += ".exp";
        lstrcpynA(path, (LPCSTR)name, sizeof(path));
    }
    // RECONSTRUCTION NOTE: "title" goes to the filter parameter and "filter" to the title. Both dialogs load 0xef15
    // first, so 0xef15 is most likely the shared filter string and the two IDS_ names are swapped guesses.
    if (AskFileName(FALSE, path, title, "exp", filter, NULL)) {
        ExportCreature(path, (Creature*)g_macroTarget);
    }
}

// Export needs a selected creature with m_value44e4 clear (it appears to mark a dead creature), while running.
// 0x0044dba0
void SFCDoc::OnUpdateSaveCreature(CCmdUI* pCmdUI)
{
    if (g_value481e34 == 0 && g_macroTarget != NULL
        && reinterpret_cast<Creature*>(g_macroTarget)->m_value44e4 == 0) {
        pCmdUI->Enable(TRUE);
        return;
    }
    pCmdUI->Enable(FALSE);
}

// Creature > Import: asks for an .exp file and imports it; the dialog's check box goes to m_valueec.
// 0x0044dbe0
void SFCDoc::OnLoadCreature()
{
    char path[256] = "";
    CString title;
    title.LoadString(IDS_SAVE_CREATURE_TITLE);
    CString filter;
    filter.LoadString(IDS_IMPORT_FILTER);
    if (AskFileName(TRUE, path, title, "exp", filter, &m_valueec)) {
        ImportCreature(path);
    }
}

// Opens the creature's-eye view window, or closes it when open.
// 0x0044dcd0
void SFCDoc::OnCreatureView()
{
    if (g_eyeView != NULL) {
        g_eyeView->SavePosition();
        delete g_eyeView;
        g_eyeView = NULL;
        return;
    }
    g_eyeView = (EyeView*)new CEyeView;
    CString title;
    title.LoadString(IDS_CREATURE_VIEW_TITLE);
    ((CEyeView*)g_eyeView)->Open(title);
}

// The creature's-eye view needs a live selected creature while running; checked while open.
// 0x0044ddb0
void SFCDoc::OnUpdateCreatureView(CCmdUI* pCmdUI)
{
    if (g_macroTarget == NULL || reinterpret_cast<Creature*>(g_macroTarget)->m_value44e4 != 0 || g_value481e34 != 0)
    {
        pCmdUI->Enable(FALSE);
    }
    else
    {
        pCmdUI->Enable(TRUE);
    }
    pCmdUI->SetCheck(g_eyeView != NULL);
}

// Speech toolbar "speak": the hand says the typed text (at most once every 10 ticks); the text joins the history.
// 0x0044de00
void SFCDoc::OnSpeak()
{
    if (g_speechBar == NULL || g_pointer == NULL) {
        return;
    }
    if ((DWORD)g_tick >= g_nextSpeakTick) {
        CString text;
        ((CBetterToolBar*)g_speechBar)->AddToHistory(text, 0);
        char line[0x80];
        // FIXED (was ORIGINAL BUG): use lstrcpynA to prevent stack buffer overflow when text exceeds 127 chars.
        lstrcpynA(line, (LPCSTR)text, sizeof(line));
        ((PointerTool*)g_pointer)->Say(line);
        g_nextSpeakTick = g_tick + SPEAK_INTERVAL;
    }
}

// Status bar indicator buttons 0xd1 .. 0xd4: flip m_valuee8 and fire script 0 1 0 n (button n) on the selected creature.
// 0x0044dec0
void SFCDoc::OnIndicator(UINT nID)
{
    m_valuee8 = (m_valuee8 == 0);
    FireScript(reinterpret_cast<Object*>(g_macroTarget),
               reinterpret_cast<Object*>(g_macroTarget),
               CClassifier(0, 1, 0, nID - 0xd1),
               1, 0, 0);
}

// Indicator buttons: checked by m_valuee8; need a selected creature while running.
// 0x0044df10
void SFCDoc::OnUpdateIndicator(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(m_valuee8);
    if (g_macroTarget == 0 || g_value481e34 != 0) {
        pCmdUI->Enable(FALSE);
        return;
    }
    pCmdUI->Enable(TRUE);
}

// An empty slot in the tick-phase tables.
// 0x0041f8c0: an empty function (the linker folded it with CFlatToolBar::OnNcPaint)
static void __cdecl TickPhaseNothing()
{
}

// The staggered work: Tick runs one entry per tick, cycling through all 16. 44e290 and 44e310 run every 4th tick,
// 44e340 every 8th, 44e1f0 twice per cycle and 44e860 once.
// 0x00473918
void (__cdecl* g_tickPhases[16])() = {
    TickPhase44e290, TickPhase44e310, TickPhase44e340, TickPhaseNothing, TickPhase44e290, TickPhase44e310, TickPhase44e1f0,
    TickPhaseNothing, TickPhase44e290, TickPhase44e310, TickPhase44e340, TickPhaseNothing, TickPhase44e290, TickPhase44e310,
    TickPhase44e860, TickPhase44e1f0};

// One world tick (about 10 a second): the camera, the carried object, sounds, keyboard, macros, creatures, one
// staggered phase, killed objects deleted, the screen redrawn; every 10 / 20 / 3600 ticks the rooms, music and season
// (with an autosave).
// 0x0044df60
void SFCDoc::Tick()
{
    if (g_inTick != 0 || g_value480454 == 0) {
        return;
    }
    g_inTick = 1;
    while (!((SFCApp*)g_app)->OnIdle(0)) {
    }
    ((SFCView*)g_mainView)->Tick();
    if (g_object4805b0 != NULL) {
        MoveCarriedObject();
    }
    g_objectSounds->Update();
    UpdateObjects();
    ProcessKeyboardInput();
    if (g_eyeView != NULL) {
        ((CEyeView*)g_eyeView)->Track();
    }
    RunMacros();
    UpdateCreatures1();
    UpdateCreatures2();
    if (++g_tickPhase >= CountOf(g_tickPhases)) {
        g_tickPhase = 0;
    }
    g_tickPhases[g_tickPhase]();
    Object::DeleteKilled(FALSE);
    ((CursorSprite*)&g_cursorSaved)->Draw(FALSE);
    try {
        if (g_eyeView != NULL) {
            ((CEyeView*)g_eyeView)->m_camera->m_moved = TRUE;
            ((CEyeView*)g_eyeView)->m_camera->Update();
        }
        g_mainView->m_camera->Update();
    } catch (CRenderException&) {
        PostMessageA(((CWnd*)g_mainFrame)->m_hWnd, WM_CLOSE, 0, 0);
    }
    ((CBetterStatusBar*)g_list481e2c)->Update();
    UpdateMovement();
    if ((unsigned)g_tick % TICKS_PER_ROOM_UPDATE == TICKS_PER_ROOM_UPDATE - 1) {
        g_map->UpdateRooms();
        UpdateTemperaturePane();
    }
    if ((unsigned)g_tick % TICKS_PER_MUSIC_UPDATE == TICKS_PER_MUSIC_UPDATE - 1) {
        UpdateMusicMood();
    }
    if ((unsigned)g_tick % TICKS_PER_SEASON_STEP == TICKS_PER_SEASON_STEP - 1) {
        g_map->AdvanceTime();
        UpdateSeasonPanes();
        AutoSave();
    }
    g_inTick = 0;
    ++g_tick;
}

// Updates the sound of every live, active object (m_value1f5 bit 0). A NULL table entry ends the scan.
// 0x0044e150
void __cdecl UpdateObjects()
{
    POSITION position = g_objects.GetStartPosition();
    while (position != NULL) {
        DWORD handle;
        Object* object;
        g_objects.GetNextAssoc(position, handle, object);
        if (object == NULL) {
            return;
        }
        if (object->m_killed) {
            continue;
        }
        if (object->m_value1f5 & 1) {
            object->UpdateSound();
        }
    }
}

// Tick phase: calls Slotdc on every live, active object (empty for plain objects; creatures override it).
// 0x0044e1f0
void __cdecl TickPhase44e1f0()
{
    POSITION position = g_objects.GetStartPosition();
    while (position != NULL) {
        DWORD handle;
        Object* object;
        g_objects.GetNextAssoc(position, handle, object);
        if (object == NULL) {
            return;
        }
        if (object->m_killed) {
            continue;
        }
        if (object->m_value1f5 & 1) {
            object->Slotdc();
        }
    }
}

// Tick phase: delivers queued object messages, then queued stimuli to the creatures they are for.
// 0x0044e290
void __cdecl TickPhase44e290()
{
    ObjectMessage* message;
    while ((message = NextObjectMessage()) != NULL) {
        Object* to = Object::FindByHandle(message->m_to);
        if (to != NULL && (to->m_value1f5 & 1)) {
            to->Dispatch(message);
        }
    }
    Stimulus* stimulus;
    while ((stimulus = NextQueuedStimulus()) != NULL) {
        // FIXED (was ORIGINAL BUG): check stimulus->m_creature != NULL before dereferencing it.
        if (stimulus->m_creature != NULL && (stimulus->m_creature->m_value1f5 & 1)) {
            stimulus->m_creature->React(*stimulus, 0xff);
        }
    }
}

// Tick phase: Step415e30 for every active creature (stimuli from its own movement, its drives to the brain).
// 0x0044e310
void __cdecl TickPhase44e310()
{
    for (int k = 0; k < g_creatures.GetSize(); ++k) {
        Creature* creature = (Creature*)g_creatures[k];
        if (creature->m_value1f5 & 1) {
            creature->Step415e30();
        }
    }
}

// Tick phase: the creatures' senses and attention (Step416010, Step415a20, Step415d00).
// 0x0044e340
void __cdecl TickPhase44e340()
{
    for (int k = 0; k < g_creatures.GetSize(); ++k) {
        Creature* creature = (Creature*)g_creatures[k];
        if (creature->m_value1f5 & 1) {
            creature->Step416010();
            creature->Step415a20();
            creature->Step415d00();
        }
    }
}

// Every tick, half the creatures (odd and even places alternately): Step4126c0, the brain and biochemistry update.
// 0x0044e380
void __cdecl UpdateCreatures1()
{
    for (int k = g_creatureParity; k < g_creatures.GetSize(); k += 2) {
        Creature* creature = (Creature*)g_creatures[k];
        if (creature->m_value1f5 & 1) {
            creature->Step4126c0();
        }
    }
    if (++g_creatureParity == 2) {
        g_creatureParity = 0;
    }
}

// Every tick: Step412770 (instinct processing) for every active creature.
// 0x0044e3d0
void __cdecl UpdateCreatures2()
{
    for (int k = 0; k < g_creatures.GetSize(); ++k) {
        Creature* creature = (Creature*)g_creatures[k];
        if (creature->m_value1f5 & 1) {
            creature->Step412770();
        }
    }
}

// Sub-phase: Step412620 for every active creature (among other things its threat level, m_value1f4).
// 0x0044e400
void __cdecl SubPhase44e400()
{
    for (int k = 0; k < g_creatures.GetSize(); ++k) {
        Creature* creature = (Creature*)g_creatures[k];
        if (creature->m_value1f5 & 1) {
            creature->Step412620();
        }
    }
}

// Sub-phase: may infect one random creature with a bacterium of its room (MapData::Update430080).
// 0x0044e430
void __cdecl SubPhase44e430()
{
    g_map->Update430080();
}

// Every 20 ticks: chooses the music. An event track (birth, breath, near death, death) plays for 15 updates;
// otherwise the room under the selected creature or the screen centre names the track. Mood and threat come from the
// norns on screen.
// 0x0044e440
void __cdecl UpdateMusicMood()
{
    SFCDoc* doc = (SFCDoc*)g_doc;
    if (doc->m_value1e8 == 0 || g_musicManager == NULL) {
        return;
    }
    if (g_musicEventDelay != 0) {
        --g_musicEventDelay;
    }
    int onScreen = 0;
    int total = g_creatureList.GetSize();
    UINT lowest = 0xff;
    float mood = 0.0f;
    float threat = 0.0f;
    if (total == 0) {
        g_musicManager->m_field38 = 3;
        return;
    }
    for (int k = 0; k < total; ++k) {
        Creature* creature = (Creature*)g_creatureList[k];
        if (!creature->IsNorn() || creature->IsUnborn()) {
            continue;
        }
        CPoint centre = creature->GetCentre();
        if (PtInWorldRect(&g_mainView->m_camera->m_view, &centre)) {
            mood += creature->GetMusicMood();
            threat += creature->GetMusicThreat();
            ++onScreen;
            if (creature->GetChemical72() < lowest) {
                lowest = creature->GetChemical72();
            }
        }
    }
    if (onScreen == 0) {
        g_musicManager->m_field38 = 3;
        return;
    }
    // FIXED (was ORIGINAL QUIRK): divide by onScreen (the born norns summed) instead of total g_creatureList size.
    mood /= onScreen;
    threat /= onScreen;
    if (lowest < 10 && doc->m_value1ec == 5 && g_musicEventDelay == 0) {
        doc->m_value1ec = 3;
    }
    CString track;
    int event = doc->m_value1ec;
    if (event == 5 && g_musicEventDelay == 0) {
        CRoom* room = NULL;
        Object* target = (Object*)g_macroTarget;
        if (target != NULL) {
            CPoint centre = target->GetCentre();
            if (PtInWorldRect(&g_mainView->m_camera->m_view, &centre)) {
                if (target->m_value1ec == NULL && target->m_value14 != 3) {
                    target->UpdateLimits();
                }
                room = target->m_value1ec;
            }
        }
        if (room == NULL) {
            RECT& view = g_mainView->m_camera->m_view;
            room = g_map->RoomAt((view.right + view.left) / 2, (view.bottom + view.top) / 2);
        }
        if (room != NULL) {
            track = *room->GetName();
        }
    } else if (event == 0 || event == 1) {
        track = "Birth";
        g_musicEventDelay = MUSIC_EVENT_DELAY;
        doc->m_value1ec = 5;
    } else if (event == 2) {
        track = "Breath";
        g_musicEventDelay = MUSIC_EVENT_DELAY;
        doc->m_value1ec = 5;
    } else if (event == 3) {
        track = "NearDeath";
        g_musicEventDelay = MUSIC_EVENT_DELAY;
        doc->m_value1ec = 5;
    } else if (event == 4) {
        track = "Death";
        g_musicEventDelay = MUSIC_EVENT_DELAY;
        doc->m_value1ec = 5;
    }
    if (_mbscmp((const unsigned char*)(LPCSTR)track, (const unsigned char*)(LPCSTR)CString(g_musicManager->GetTrackName())) != 0 &&
        track.GetLength() != 0) {
        g_musicManager->m_field38 = 1;
        g_musicManager->m_name = track;
    }
    g_musicManager->UpdateMood(mood, threat);
}

// Sub-phase: once more than 70% of the rooms (but not all) have the room +0x54c flag set, sets it in every room.
// The flag appears to mark a room as visited (OnVisitAllRooms sets it everywhere).
// 0x0044e7e0
void __cdecl SubPhase44e7e0()
{
    int rooms = 0;
    int set = 0;
    for (int k = 0; k < CountOf(g_map->m_slots); ++k) {
        if (g_map->m_slots[k] != NULL) {
            ++rooms;
            if (((CRoom*)g_map->m_slots[k])->IsValue54cSet()) {
                ++set;
            }
        }
    }
    if (set > rooms * 70 / 100 && set != rooms) {
        for (int k = 0; k < CountOf(g_map->m_slots); ++k) {
            if (g_map->m_slots[k] != NULL) {
                ((CRoom*)g_map->m_slots[k])->SetValue54cTo1();
            }
        }
    }
}

// The 8 sub-phases TickPhase44e860 cycles through (one every 16 ticks).
// 0x00473958
void (__cdecl* g_subPhases[8])() = {SubPhase44e400, UpdateCreaturePane, SubPhase44e430, TickPhaseNothing, UpdateCreaturePane,
                                    TickPhaseNothing, SubPhase44e7e0, TickPhaseNothing};

// Tick phase: runs the next of the 8 sub-phases.
// 0x0044e860
void __cdecl TickPhase44e860()
{
    if (++g_subPhase >= CountOf(g_subPhases)) {
        g_subPhase = 0;
    }
    g_subPhases[g_subPhase]();
}

// Moves every object on the update list: adds Slotbc to its vertical speed (appears to be gravity), then the room's
// rebound (room type 2) or friction.
// 0x0044ed00
void SFCDoc::UpdateMovement()
{
    for (int k = 0; k < g_updateList.GetSize(); ++k) {
        Object* object = (Object*)g_updateList[k];
        object->AddVelocityB8(0, object->Slotbc(), FALSE);
        if (object->m_value1ec == NULL && object->m_value14 != 3) {
            object->UpdateLimits();
        }
        if (object->m_value1ec != NULL) {
            CPoint change = *object->m_value1ec->GetType() == 2 ? object->GetRebound() : object->GetFriction();
            object->AddVelocity(change.x, change.y, FALSE);
        }
    }
}

// Moves the object being dragged by the hand to the mouse; drops it once the view's button flag bit 1 is set.
// 0x0044edb0
void __cdecl MoveCarriedObject()
{
    int x, y;
    g_mainView->GetPointerPosition(&x, &y);
    g_object4805b0->Slot78(x, y);
    if (g_mainView->m_valuef0 & 2) {
        g_mainView->m_valuef0 = 0;
        g_object4805b0->Drop();
    }
}

// Status bar: the season's name and picture, the year (three digits) and the time-of-day picture.
// 0x0044e880
void SFCDoc::UpdateSeasonPanes()
{
    if (g_list481e2c == NULL || g_map == NULL) {
        return;
    }
    CPane* pane = ((CEventStatusBar*)g_list481e2c)->GetPane(0);
    if (pane == NULL) {
        return;
    }
    // FIXED (was ORIGINAL BUG): initialize season and clamp seasonIndex to 0..3 so out-of-range days never read
    // uninitialized stack memory.
    UINT season = IDS_SPRING;
    int seasonIndex = g_map->m_day / 4;
    if (seasonIndex < 0 || seasonIndex > 3) {
        seasonIndex = 0;
    }
    switch (seasonIndex) {
    case 0:
        season = IDS_SPRING;
        break;
    case 1:
        season = IDS_SUMMER;
        break;
    case 2:
        season = IDS_AUTUMN;
        break;
    case 3:
        season = IDS_WINTER;
        break;
    }
    pane->SetItemText(0, season);
    pane->SetItemFrame(1, seasonIndex);
    CString year;
    year.Format("%d%d%d", g_map->m_year / 100, g_map->m_year % 100 / 10, g_map->m_year % 10);
    pane->SetItemText(3, year);
    CPane* weatherPane = ((CEventStatusBar*)g_list481e2c)->GetPane(1);
    if (weatherPane != NULL) {
        weatherPane->SetItemFrame(0, g_map->m_timeOfDay);
    }
}

// Status bar: the temperature of the room under the selected creature (or the screen centre). The room's level
// 0 .. 255 maps to -15 .. 65 C, shown in Fahrenheit unless the metric setting is on.
// 0x0044e9d0
void SFCDoc::UpdateTemperaturePane()
{
    if (g_list481e2c == NULL || g_map == NULL) {
        return;
    }
    CPane* pane = ((CEventStatusBar*)g_list481e2c)->GetPane(1);
    if (pane == NULL) {
        return;
    }
    int x, y;
    if (g_macroTarget != NULL) {
        x = ((Object*)g_macroTarget)->Slota0();
        y = ((Object*)g_macroTarget)->Slota4();
    } else if (g_mainView != NULL && g_mainView->m_camera != NULL) {
        RECT& view = g_mainView->m_camera->m_view;
        x = (view.right - view.left) / 2 + view.left;
        y = (view.bottom - view.top) / 2 + view.top;
    } else {
        return;
    }
    CRoom* room = g_map->RoomAt(x, y);
    CString text("");
    UINT level = 0x7f;
    if (room != NULL) {
        level = *room->GetValue74();
    }
    int celsius = (int)(level * 80) / 255 - 15;
    if (((SFCApp*)g_app)->m_metric) {
        text.Format("%d\xb0" "C", celsius);
    } else {
        text.Format("%d\xb0" "F", celsius * 9 / 5 + 32);
    }
    pane->SetItemText(1, (LPCSTR)text);
    pane->SetItemFrame(1, (int)(level * 4) / 255);
}

// Status bar creature pane: the chemical 72 gauge (flashing below 25), an animation at the creature's clock rate,
// and the icon of its strongest drive above 31.
// 0x0044eb40
void __cdecl UpdateCreaturePane()
{
    CEventStatusBar* bar = (CEventStatusBar*)g_list481e2c;
    if (bar == NULL) {
        return;
    }
    CPane* pane = bar->GetPane(7);
    if (pane == NULL) {
        return;
    }
    if (g_macroTarget == NULL) {
        pane->SetItemFrame(1, 0);
        pane->StopItem(2);
        pane->SetItemFrame(2, 0);
        pane->SetItemFrame(3, 0);
        bar->StopPane(7);
        bar->SetPaneColour(7, 0);
        return;
    }
    Creature* creature = (Creature*)g_macroTarget;
    UINT level = 0;
    int frame = 1;
    if (creature->m_value44e4 == 0) {
        level = creature->GetChemical72();
        frame = ((int)(level * 4) >> 8) + 2;
    }
    pane->SetItemFrame(1, frame);
    if (level < 25 && creature->m_value44e4 == 0) {
        bar->StartPane(7);
    } else {
        bar->StopPane(7);
        bar->SetPaneColour(7, 0);
    }
    UINT rate = (creature->m_biochemistry != NULL) ? (creature->m_biochemistry->m_type9ClockRate / 25) : 1;
    if (rate == 0) {
        rate = 1;
    }
    if (creature->m_value44e4 == 0) {
        pane->SetItemRate(2, rate);
        pane->SetItemRange(2, 2, 5);
        pane->SetItemFrame(2, 2);
        pane->StartItem(2);
    } else {
        pane->StopItem(2);
        pane->SetItemFrame(2, 1);
    }
    int strongest = -1;
    int drive = 0;
    if (creature->m_value44e4 == 0) {
        for (int k = 0; k < CountOf(creature->m_drives); k++) {
            if (strongest < (int)creature->m_drives[k]) {
                strongest = creature->m_drives[k];
                drive = k;
            }
        }
        if (strongest > 31) {
            pane->SetItemFrame(3, drive + 1);
            return;
        }
    }
    pane->SetItemFrame(3, 0);
}

// Pauses the world: kits told, background ticks stopped, music faded, every object silenced. Pressed again while
// paused, a privileged session advances a single tick.
// 0x0044ee10
void SFCDoc::OnPause()
{
    if (g_value481e34 != 0) {
        if (((SFCApp*)g_app)->m_privilege != 0) {
            Tick();
        }
        return;
    }
    g_value481e34 = 1;
    NotifyClients(2, 10, 1, 0);
    DisableBackgroundUpdates();
    if (m_value1e8 != 0 && g_musicManager != NULL) {
        g_musicManager->m_field34 = 2;
    }
    // every live object's sounds are cancelled; a NULL entry ends the scan
    POSITION position = g_objects.GetStartPosition();
    while (position != NULL) {
        DWORD handle;
        Object* object;
        g_objects.GetNextAssoc(position, handle, object);
        if (object == NULL) {
            break;
        }
        if (!object->m_killed) {
            object->CancelSound();
        }
    }
    if (g_objectSounds != NULL) {
        g_objectSounds->StopAll();
    }
}

// Resumes a paused world.
// 0x0044ef10
void SFCDoc::OnPlay()
{
    if (g_value481e34 != 0) {
        g_value481e34 = 0;
        NotifyClients(2, 10, 0, 0);
        EnableBackgroundUpdates();
        if (m_value1e8 != 0 && g_musicManager != NULL) {
            g_musicManager->m_field34 = 1;
        }
    }
}

// Debug: resets the mutation counter.
// 0x0044ef60
void SFCDoc::OnResetMutations()
{
    g_mutationCount = 0;
}

// CAOS "pict": saves the screen around an object (width x height pixels) as a one-image .s16 sprite file. FALSE when
// the area is off screen or the file cannot be written.
// 0x0044ef70
BOOL __stdcall SaveScreenSprite(int width, int height, Object* target, const char* path)
{
    if (path == NULL || g_mainView == NULL || g_mainView->m_camera == NULL) {
        return FALSE;
    }
    if (target == NULL) {
        target = (Object*)g_macroTarget;
        if (target == NULL)
            return FALSE;
    }
    RECT bound;
    target->GetBound(&bound);
    int grow = (bound.left - bound.right + 1 + width) / 2;
    bound.left -= grow;
    bound.right += grow;
    if (bound.left < 0) {
        bound.left += g_defaultEntityField10;
        bound.right += g_defaultEntityField10;
    }
    grow = (bound.top - bound.bottom + 1 + height) / 2;
    bound.top -= grow;
    bound.bottom += grow;
    RECT view = g_mainView->m_camera->m_view;
    if (!IntersectWorldRect(&bound, &view))
        return FALSE;
    RECT screen = g_mainView->m_camera->WorldToScreen(&bound);
    BOOL saved;
    try {
        CFile file(path, CFile::modeCreate | CFile::modeWrite);
        // the .s16 header: pixel format (1: 565, 0: 555), image count, then per image offset, width and height
        DWORD rgb565 = g_pixelFormat != 1;
        WORD count = 1;
        DWORD offset = 14;
        WORD spriteWidth = (WORD)(screen.right - screen.left);
        WORD spriteHeight = (WORD)(screen.bottom - screen.top);
        file.Write(&rgb565, 4);
        file.Write(&count, 2);
        file.Write(&offset, 4);
        file.Write(&spriteWidth, 2);
        file.Write(&spriteHeight, 2);
        saved = g_mainView->m_camera->WriteRect(&file, &screen) & 1;
        file.Close();
    // FIXED (was ORIGINAL BUG): call e->Delete() to free the CFileException object on failed save.
    } catch (CFileException* e) {
        e->Delete();
        saved = FALSE;
    }
    return saved;
}

// Creature menu entry: selects the creature at that place in g_creatureList.
// 0x0044f290
void SFCDoc::OnSelectCreature(UINT nID)
{
    int index = (int)(nID - 0x80a6);
    if (index < 0 || index >= g_creatureList.GetSize()) {
        return;
    }
    SelectCreature(reinterpret_cast<Creature*>(g_creatureList.m_pData[index]), TRUE);
}

// Makes creature (or nobody) the selected creature, g_macroTarget: kits told (event 6 selected, 8 none), title, eye
// view and panes updated, and the camera centred on it when redraw is set.
// 0x0044f180
void SFCDoc::SelectCreature(Creature* creature, BOOL redraw)
{
    if (g_mainFrame != NULL) {
        if (creature == reinterpret_cast<Creature*>(g_macroTarget)) {
            g_mainView->Redraw();
            return;
        }
        g_macroTarget = reinterpret_cast<MacroTarget*>(creature);
        UINT message;
        if (creature == NULL) {
            message = 8;
        } else {
            message = 6;
        }
        NotifyClients(2, message, 0, 0);
        reinterpret_cast<CMainFrame*>(g_mainFrame)->UpdateTitle();
        if (g_eyeView != NULL) {
            if (reinterpret_cast<Creature*>(g_macroTarget) == NULL ||
                reinterpret_cast<Creature*>(g_macroTarget)->m_value44e4 != 0) {
                g_eyeView->SavePosition();
                delete g_eyeView;
                g_eyeView = NULL;
            } else {
                reinterpret_cast<CEyeView*>(g_eyeView)->Retarget();
            }
        }
        if (reinterpret_cast<Creature*>(g_macroTarget) == NULL) {
            m_valuee8 = 0;
        } else {
            if (reinterpret_cast<Creature*>(g_macroTarget)->m_value44e4 != 0) {
                NotifyClients(2, 8, 0, 0);
            }
            if (redraw != 0 && reinterpret_cast<Creature*>(g_macroTarget)->m_value14 != 1) {
                g_mainView->Redraw();
            }
        }
        reinterpret_cast<CEventStatusBar*>(g_list481e2c)->UpdatePanes();
        UpdateTemperaturePane();
        UpdateCreaturePane();
    }
}

// Creature menu entries: enabled for born norns while running; the selected one is checked. An ID past the end of
// the list is left as it is.
// 0x0044f2b0
void SFCDoc::OnUpdateSelectCreature(CCmdUI* pCmdUI)
{
    int index = (int)(pCmdUI->m_nID - 0x80a6);
    if (index < 0 || g_creatureList.GetSize() <= index)
        return;

    Creature* creature = (Creature*)g_creatureList.GetAt(index);

    BOOL enable;
    if (g_value481e34 == 0 && creature->IsNorn() != 0 && creature->IsUnborn() == 0)
        enable = TRUE;
    else
        enable = FALSE;

    pCmdUI->Enable(enable);
    pCmdUI->SetCheck(creature == reinterpret_cast<Creature*>(g_macroTarget));
}

// the favourites combo box of the speech toolbar (its second combo box)
static HWND FavouritesCombo()
{
    if (g_speechBar == NULL) {
        return NULL;
    }
    CWnd* combo = (CWnd*)((CBetterToolBar*)g_speechBar)->m_combos[1];
    return combo != NULL ? combo->m_hWnd : NULL;
}

// Debug: creates a test creature (moniker "test", variant 1), selects it and puts it in the hand.
// 0x0044f320
void SFCDoc::OnCommand8024()
{
    DWORD moniker = NewMoniker(TEST_MONIKER, 0, 0, 0, 0, 0);
    Creature* creature = new Creature(moniker, 1);
    SelectCreature(creature, FALSE);
    if (g_macroTarget != NULL) {
        g_object4805b0 = (Object*)g_macroTarget;
        ((Creature*)g_macroTarget)->m_value44d4 = 1;
    }
}


// Debug: the same with variant 2.
// 0x0044f3c0
void SFCDoc::OnCommand8025()
{
    DWORD moniker = NewMoniker(TEST_MONIKER, 0, 0, 0, 0, 0);
    Creature* creature = new Creature(moniker, 2);
    SelectCreature(creature, FALSE);
    if (g_macroTarget != NULL) {
        g_object4805b0 = (Object*)g_macroTarget;
        ((Creature*)g_macroTarget)->m_value44d4 = 1;
    }
}

// Debug: infects the selected creature with a random one of the 100 bacteria of the room under its head.
// 0x0044f460
void SFCDoc::OnInfect()
{
    Creature* creature = reinterpret_cast<Creature*>(g_macroTarget);
    if (creature == NULL || g_map == NULL) {
        return;
    }
    Limb* head = creature->m_limbs[0];
    if (head == NULL || head->m_owner == NULL || head->m_owner->m_size <= 0) {
        return;
    }
    CGallery* gallery = head->m_owner;
    int xFrame = head->m_flag8;
    int yFrame;
    if (xFrame < gallery->m_size) {
        yFrame = xFrame;
    } else {
        yFrame = gallery->m_size - 1;
    }
    if (gallery->m_size <= xFrame) {
        xFrame = gallery->m_size - 1;
    }
    int x = (gallery->m_images[xFrame].m_dim10 >> 1) + head->m_field10;
    int y = (gallery->m_images[yFrame].m_dim12 >> 1) + head->m_field14;
    CRoom* room = g_map->RoomAt(x, y);
    // FIXED (was ORIGINAL BUG): return safely if RoomAt returns NULL when the head is outside all rooms.
    if (room == NULL) {
        return;
    }
    int index = RandomRange(100);
    CBacterium* bacteria = room->GetBacteria();
    bacteria[index].Infect(creature);
}

// Debug: kills the selected norn after a confirmation.
// 0x0044f520
void SFCDoc::OnKill()
{
    if (g_macroTarget == NULL) {
        return;
    }
    // FIXED (was ORIGINAL QUIRK): use MB_YESNO instead of MB_YESNOCANCEL since Cancel had no distinct action.
    if (AfxMessageBox("Kill current Norn?", MB_YESNO | MB_ICONQUESTION, 0) == IDYES) {
        reinterpret_cast<Creature*>(g_macroTarget)->Die();
    }
}

// File > Save, with the background ticks stopped meanwhile.
// 0x0044f540
void SFCDoc::OnFileSave()
{
    // FIXED (was ORIGINAL BUG): remember and restore prior background-update state so saving a paused world keeps it paused.
    bool wasRunning = IsBackgroundPaused();
    DisableBackgroundUpdates();
    CDocument::OnFileSave();
    if (wasRunning) {
        EnableBackgroundUpdates();
    }
}

// File > Save As, the same way.
// 0x0044f560
void SFCDoc::OnFileSaveAs()
{
    // FIXED (was ORIGINAL BUG): remember and restore prior background-update state so saving a paused world keeps it paused.
    bool wasRunning = IsBackgroundPaused();
    DisableBackgroundUpdates();
    CDocument::OnFileSaveAs();
    if (wasRunning) {
        EnableBackgroundUpdates();
    }
}

// Pause button: checked while paused.
// 0x0044f580
void SFCDoc::OnUpdatePause(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(g_value481e34);
}

// Play button: checked while running.
// 0x0044f5a0
void SFCDoc::OnUpdatePlay(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(g_value481e34 == 0);
}

// Kill and Infect: need a selected creature while running.
// 0x0044f5c0
void SFCDoc::OnUpdateLiveTarget(CCmdUI* pCmdUI)
{
    if (g_value481e34 == 0 && g_macroTarget != NULL) {
        pCmdUI->Enable(TRUE);
        return;
    }
    pCmdUI->Enable(FALSE);
}

// Toggles the camera's map display.
// 0x0044f600
void SFCDoc::OnShowMap()
{
    if (g_mainView != NULL && g_mainView->m_camera != NULL) {
        g_mainView->m_camera->m_showMap = (g_mainView->m_camera->m_showMap == 0);
    }
}

// Checked while the map is shown.
// 0x0044f620
void SFCDoc::OnUpdateShowMap(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(g_mainView != NULL && g_mainView->m_camera != NULL && g_mainView->m_camera->m_showMap != 0);
}

// Shared update handler: these commands are disabled while paused.
// 0x0044f640
void SFCDoc::OnUpdateTargetCommand(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(g_value481e34 == 0);
}

// Favourite places: asks for a name and stores the current camera position under it.
// 0x0044f660
void SFCDoc::OnStoreCamera()
{
    if (g_mainView == NULL || g_mainView->m_camera == NULL) {
        return;
    }
    CPlaceDlg dlg(NULL);
    if (dlg.DoModal() == IDOK) {
        AddFavourite((LPCSTR)dlg.m_name,
                     (short)g_mainView->m_camera->m_view.left,
                     (short)g_mainView->m_camera->m_view.top);
    }
}

// Adds a favourite place (at most 6) and selects it in the speech toolbar's favourites box. FALSE when full.
// 0x0044f730
BOOL SFCDoc::AddFavourite(LPCSTR name, WORD x, WORD y)
{
    int index = m_placeCount;
    if (index < 0 || index >= 6) {
        return FALSE;
    }
    m_places[index].m_name = name;
    m_places[index].m_x = x;
    m_places[index].m_y = y;
    HWND combo = FavouritesCombo();
    if (combo != NULL) {
        ::SendMessage(combo, CB_INSERTSTRING, index, (LPARAM)name);
        ::SendMessage(combo, CB_SETCURSEL, index, 0);
    }
    m_placeCount++;
    return TRUE;
}

// Removes favourite place index, closing the gap, and deletes it from the favourites box.
// 0x0044f7c0
void SFCDoc::RemoveFavourite(int index)
{
    if (index >= 0 && index < m_placeCount) {
        m_placeCount--;
        if (index < m_placeCount) {
            int k = index;
            do {
                m_places[k].m_name = m_places[k + 1].m_name;
                k++;
                m_places[k - 1].m_x = m_places[k].m_x;
                m_places[k - 1].m_y = m_places[k].m_y;
            } while (k < m_placeCount);
        }
        for (int k = m_placeCount; k < 6; k++) {
            m_places[k].m_name = "";
            m_places[k].m_y = 0;
            m_places[k].m_x = 0;
        }
        HWND combo = FavouritesCombo();
        if (combo != NULL) {
            ::SendMessage(combo, CB_DELETESTRING, index, 0);
        }
    }
}

// Empties the favourite places and their box.
// 0x0044f880
void SFCDoc::ClearFavourites()
{
    HWND combo = FavouritesCombo();
    if (combo != NULL) {
        ::SendMessage(combo, CB_RESETCONTENT, 0, 0);
    }
    for (int k = 0; k < CountOf(m_places); k++) {
        m_places[k].m_name = "";
        m_places[k].m_y = 0;
        m_places[k].m_x = 0;
    }
    m_placeCount = 0;
}

// Selects the first favourite place ("Home") in the favourites box.
// 0x0044f8f0
void SFCDoc::ResetSpeechBar()
{
    HWND combo = FavouritesCombo();
    if (combo != NULL) {
        ::SendMessage(combo, CB_SETCURSEL, 0, 0);
    }
}

// Scrolls the camera to the favourite place selected in the box.
// 0x0044f920
void SFCDoc::OnGoToFavourite()
{
    HWND combo = FavouritesCombo();
    if (combo == NULL || g_mainView == NULL || g_mainView->m_camera == NULL) {
        return;
    }
    int index = (int)::SendMessage(combo, CB_GETCURSEL, 0, 0);
    if (index < 0 || index >= m_placeCount) {
        return;
    }
    g_mainView->SetRedrawMode(TRUE);
    g_mainView->m_camera->ScrollTo(m_places[index].m_x, m_places[index].m_y, 0);
}

// Go to favourite: needs a selection in the box, while running.
// 0x0044f990
void SFCDoc::OnUpdateGoToFavourite(CCmdUI* pCmdUI)
{
    HWND combo = FavouritesCombo();
    if (g_value481e34 == 0 && combo != NULL) {
        if (::SendMessage(combo, CB_GETCURSEL, 0, 0) != CB_ERR) {
            pCmdUI->Enable(TRUE);
            return;
        }
    }
    pCmdUI->Enable(FALSE);
}

// Store camera: allowed while fewer than 6 places are stored.
// 0x0044f9e0
void SFCDoc::OnUpdateStoreCamera(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(m_placeCount < 6);
}

// Import: allowed while running and the world holds at most two thirds of MaxNorns creatures.
// 0x0044fa00
void SFCDoc::OnUpdateLoadCreature(CCmdUI* pCmdUI)
{
    if (g_value481e34 == 0 && g_creatureList.GetSize() <= (((SFCApp*)g_app)->m_maxNorns * 2) / 3) {
        pCmdUI->Enable(TRUE);
        return;
    }
    pCmdUI->Enable(FALSE);
}

// Debug: ages the selected creature to its next life stage.
// 0x0044fa50
void SFCDoc::OnNextLifeStage()
{
    if (g_macroTarget == 0) {
        return;
    }
    reinterpret_cast<Creature*>(g_macroTarget)->AgeUp();
}

// Next life stage: needs a selected creature while running.
// 0x0044fa60 (CMainFrame::OnUpdateTeachWords is folded with it)
void SFCDoc::OnUpdateNextLifeStage(CCmdUI* pCmdUI)
{
    if (g_macroTarget == NULL || g_value481e34 != 0) {
        pCmdUI->Enable(FALSE);
        return;
    }
    pCmdUI->Enable(TRUE);
}

// Deletes every file in dir (ending in a backslash) that matches pattern.
// 0x0044faa0
void SFCDoc::DeleteFiles(LPCSTR dir, LPCSTR pattern)
{
    CString search(dir);
    search += pattern;
    WIN32_FIND_DATAA data;
    HANDLE find = FindFirstFileA(search, &data);
    if (find == INVALID_HANDLE_VALUE) {
        return;
    }
    do {
        CString path(dir);
        path += data.cFileName;
        try {
            CFile::Remove(path);
        // FIXED (was ORIGINAL BUG): call e->Delete() to free the CFileException object.
        } catch (CFileException* e) {
            e->ReportError(MB_OK, 0);
            e->Delete();
        }
    } while (FindNextFileA(find, &data));
    FindClose(find);
}

// Copies every file matching pattern from one folder to another, overwriting; failures are shown in a message box.
// 0x0044fb90
void SFCDoc::CopyFiles(LPCSTR from, LPCSTR to, LPCSTR pattern)
{
    CString search(from);
    search += pattern;
    WIN32_FIND_DATAA data;
    HANDLE find = FindFirstFileA(search, &data);
    if (find == INVALID_HANDLE_VALUE) {
        return;
    }
    do {
        CString source(from);
        source += data.cFileName;
        CString target(to);
        target += data.cFileName;
        // FIXED (was ORIGINAL QUIRK): removed unreachable CATCH(CFileException) around non-throwing CopyFileA.
        if (!CopyFileA(source, target, FALSE)) {
            char message[260] = "";
            FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM, NULL, GetLastError(), 0, message, 200, NULL);
            AfxMessageBox(message, MB_OK, 0);
        }
    } while (FindNextFileA(find, &data));
    FindClose(find);
}

// Refreshes the crash-recovery copy in TempBu\ (a subfolder per world other than World.sfc): the world file, game
// log, photos, CR_ files and the image files of the living creatures.
// 0x0044fd70
void SFCDoc::BackupToTemp()
{
    CString main(((SFCApp*)g_app)->m_dirs[0]);
    CString images(((SFCApp*)g_app)->m_dirs[2]);
    CString history(((SFCApp*)g_app)->m_dirs[8]);
    CString temp = main + "TempBu\\";
    CString world = ((SFCApp*)g_app)->GetWorldName();
    if (_mbsicmp((const unsigned char*)(LPCSTR)world, (const unsigned char*)"World.sfc") != 0 && world.GetLength() >= 4) {
        world.GetBufferSetLength(world.GetLength() - 4);
        temp += world + "\\";
    }
    DeleteFiles(temp, ((SFCApp*)g_app)->GetWorldName());
    DeleteFiles(temp, "GameLog");
    DeleteFiles(temp, "Photo_*.*");
    DeleteFiles(temp, "CR_*.*");
    DeleteFiles(temp, "*.S16");
    CopyFiles(main, temp, ((SFCApp*)g_app)->GetWorldName());
    CopyFiles(history, temp, "GameLog");
    CopyFiles(history, temp, "Photo_*.*");
    CopyFiles(history, temp, "CR_*.*");
    for (int k = 0; k < g_creatures.GetSize(); ++k) {
        CString name(MakeFilePath(((Creature*)g_creatures[k])->m_value218, "S16", -1));
        CopyFiles(images, temp, name);
    }
}

// Promotes the TempBu copy to Backup\, deleting the old backup first. Used when saving after a clean shutdown.
// 0x00450020
void SFCDoc::TempToBackup()
{
    CString main;
    CString temp;
    CString backup;
    main = ((SFCApp*)g_app)->m_dirs[0];
    temp = main + "TempBu\\";
    backup = main + "Backup\\";
    CString world = ((SFCApp*)g_app)->GetWorldName();
    if (_mbsicmp((const unsigned char*)(LPCSTR)world, (const unsigned char*)"World.sfc") != 0 && world.GetLength() >= 4) {
        world.GetBufferSetLength(world.GetLength() - 4);
        temp += world + "\\";
        backup += world + "\\";
    }
    DeleteFiles(backup, ((SFCApp*)g_app)->GetWorldName());
    DeleteFiles(backup, "GameLog");
    DeleteFiles(backup, "Photo_*.*");
    DeleteFiles(backup, "CR_*.*");
    DeleteFiles(backup, "*.S16");
    CopyFiles(temp, backup, ((SFCApp*)g_app)->GetWorldName());
    CopyFiles(temp, backup, "GameLog");
    CopyFiles(temp, backup, "Photo_*.*");
    CopyFiles(temp, backup, "CR_*.*");
    CopyFiles(temp, backup, "*.S16");
}

// Autosave (every 3600 ticks, normal sessions only): kits told the world is paused, title shows "autosaving", the world
// saved and the TempBu copy refreshed.
// 0x004502d0
void SFCDoc::AutoSave()
{
    if (((SFCApp*)g_app)->m_privilege != 0 || g_autoSave == 0) {
        return;
    }
    NotifyClients(2, 10, 1, 0);
    CString title;
    ((CMainFrame*)g_mainFrame)->GetWindowText(title);
    CString saving;
    saving.LoadString(IDS_AUTOSAVING);
    ((CMainFrame*)g_mainFrame)->SetWindowText(saving);
    ((SFCApp*)g_app)->DoWaitCursor(1);
    BOOL saved = OnSaveDocument(((SFCApp*)g_app)->GetWorldName());
    if (saved) {
        BackupToTemp();
    }
    ((SFCApp*)g_app)->DoWaitCursor(-1);
    ((CMainFrame*)g_mainFrame)->SetWindowText(title);
    NotifyClients(2, 10, 0, 0);
}

// Asks whether to remove the selected favourite place, then removes it.
// 0x00450420
void SFCDoc::OnRemoveFavourite()
{
    HWND combo = FavouritesCombo();
    if (combo == NULL) {
        return;
    }
    int index = (int)::SendMessage(combo, CB_GETCURSEL, 0, 0);
    // FIXED (was ORIGINAL BUG): reject CB_ERR, index 0 ("Home"), and out-of-range indices before indexing m_places.
    if (index <= 0 || index >= m_placeCount) {
        return;
    }
    CString text;
    text.LoadString(IDS_REMOVE_PLACE);
    text = text + " " + m_places[index].m_name + "?";
    if (AfxMessageBox(text, MB_YESNO, 0) == IDYES) {
        RemoveFavourite(index);
        ::SendMessage(combo, CB_SETCURSEL, index - 1, 0);
    }
}

// Remove favourite: enabled unless the first entry ("Home") is selected or there is no valid selection.
// 0x00450550
void SFCDoc::OnUpdateRemoveFavourite(CCmdUI* pCmdUI)
{
    HWND combo = FavouritesCombo();
    int sel = combo != NULL ? (int)::SendMessage(combo, CB_GETCURSEL, 0, 0) : CB_ERR;
    pCmdUI->Enable(sel > 0 && sel < m_placeCount);
}

// Queues an event for kit 3 (up to 16; further ones are dropped) and sends the queue if that kit is connected.
// 0x00450590
void SFCDoc::QueueKitEvent(DWORD id)
{
    if (m_kitEventCount < 16) {
        m_kitEvents[m_kitEventCount] = id;
        m_kitEventCount++;
        SendKitEvents();
    }
}

// Sends every queued event to kit 3 when it is connected, then empties the queue.
// 0x004505c0
void SFCDoc::SendKitEvents()
{
    if (((CMainFrame*)g_mainFrame)->m_kits[3].m_driver.m_lpDispatch != NULL) {
        for (int k = 0; k < m_kitEventCount; k++) {
            NotifyKit(3, 1, 4, 0, 0, m_kitEvents[k]);
        }
        m_kitEventCount = 0;
    }
}

// Pauses or resumes the world (for the kits).
// 0x00450620
void SFCDoc::SetPaused(BOOL paused)
{
    if (paused == 0) {
        OnPlay();
        return;
    }
    OnPause();
}

// Hides or shows the hand (pointer flag 0x10). Once hidden, every creature forgets about the hand.
// 0x00450640
void SFCDoc::OnHideHand()
{
    if (g_pointer == NULL) {
        return;
    }
    m_valuee4 = m_valuee4 == 0;
    if (m_valuee4) {
        g_pointer->m_flags |= 0x10;
    } else {
        g_pointer->m_flags &= ~0x10;
    }
    int count = g_creatures.GetSize();
    if (m_valuee4) {
        for (int k = 0; k < count; k++) {
            ((Creature*)g_creatures[k])->ForgetObject(g_pointer);
        }
    }
}

// Hide hand: checked while hidden; disabled while paused.
// 0x004506a0
void SFCDoc::OnUpdateHideHand(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(m_valuee4 != 0);
    pCmdUI->Enable(g_value481e34 == 0);
}

// Hand tool: teaching (pointer mode 0).
// 0x004506e0
void SFCDoc::OnTeachingHand()
{
    if (g_pointer != NULL) {
        static_cast<PointerTool*>(g_pointer)->m_value24c = 0;
    }
}

// Teaching hand: the radio mark while in mode 0.
// 0x004506f0
void SFCDoc::OnUpdateTeachingHand(CCmdUI* pCmdUI)
{
    BOOL radio = FALSE;
    if (g_pointer != NULL) {
        radio = static_cast<PointerTool*>(g_pointer)->m_value24c == 0;
    }
    pCmdUI->SetRadio(radio);
    pCmdUI->Enable(g_value481e34 == 0);
}

// Hand tool: pushing (pointer mode 1).
// 0x00450730
void SFCDoc::OnPushHand()
{
    if (g_pointer != NULL) {
        static_cast<PointerTool*>(g_pointer)->m_value24c = 1;
    }
}

// Pushing hand: the radio mark while in mode 1.
// 0x00450740
void SFCDoc::OnUpdatePushHand(CCmdUI* pCmdUI)
{
    int pushing = 0;
    if (g_pointer != NULL) {
        pushing = static_cast<PointerTool*>(g_pointer)->m_value24c;
    }
    pCmdUI->SetRadio(pushing);
    pCmdUI->Enable(g_value481e34 == 0);
}

// Selects the next born norn after the selected creature in g_creatureList, wrapping round.
// 0x00450780
void SFCDoc::OnNextNorn()
{
    int size = g_creatureList.GetSize();
    if (size < 1) {
        return;
    }
    int start = -1;
    if (g_macroTarget != NULL) {
        for (int i = 0; i < size; i++) {
            if ((void*)g_macroTarget == (void*)g_creatureList.GetAt(i)) {
                start = i;
                break;
            }
        }
    }
    // FIXED (was ORIGINAL QUIRK): when nobody is selected, scan all entries instead of only entry 0.
    // FIXED (was ORIGINAL BUG): wrap cleanly across 0..size-1 so index never reaches size and reads past the list.
    for (int step = 1; step <= size; step++) {
        int index = (start + step) % size;
        Creature* creature = reinterpret_cast<Creature*>(g_creatureList.GetAt(index));
        if (creature->IsNorn() && !creature->IsUnborn()) {
            SelectCreature(creature, TRUE);
            return;
        }
    }
}

// Next norn: enabled while running when any born norn exists.
// 0x00450830
void SFCDoc::OnUpdateNextNorn(CCmdUI* pCmdUI)
{
    // the list size is read once, before the loop (the original keeps it in a register)
    int count = g_creatureList.GetSize();
    for (int i = 0; i < count; i++) {
        if (reinterpret_cast<Creature*>(g_creatureList.GetAt(i))->IsNorn() != 0
            && reinterpret_cast<Creature*>(g_creatureList.GetAt(i))->IsUnborn() == 0) {
            pCmdUI->Enable(g_value481e34 == 0);
            return;
        }
    }
    pCmdUI->Enable(FALSE);
}

// TRUE while loading or saving a version 2 world file (the extra settings at the end of Serialize).
// 0x004508a0
BOOL __cdecl IsVersion2File()
{
    return g_fileVersion == 2;
}

// Reads "Loading Flags" from the registry; bit 0 asks for the old-style .s16 and .att files to be renamed once.
// 0x004508b0
void __cdecl CheckLoadingFlags()
{
    DWORD flags = 2;
    g_registry.QueryDword(TRUE, "Loading Flags", &flags);
    if (flags & 1) {
        AfxMessageBox(IDS_OLD_FILES_RENAMED, MB_OK, (UINT)-1);
        RenameFiles("S16", 2);
        RenameFiles("ATT", 4);
        flags &= ~1;
    }
    flags &= ~2;
    g_value482c98 = 1;
    g_registry.SetDword(TRUE, "Loading Flags", flags);
}

// Renames the files of every possible moniker ending in a digit 0 .. 9 to end in a .. j instead (an older naming
// scheme). Every name is tried, so this makes 11200 file searches.
// 0x00450930
void __cdecl RenameFiles(const char* ext, int dir)
{
    for (int i = 0; i < 14; ++i) {
        for (int j = 0; j < 4; ++j) {
            for (int k = 0; k < 2; ++k) {
                for (int l = 0; l < 7; ++l) {
                    for (int m = 0; m < 10; ++m) {
                        UINT name = ('A' + i) | (('0' + j + k * 4) << 8) | (('0' + l) << 16);
                        char from[260];
                        char to[260];
                        lstrcpynA(from, MakeFilePath(name | (('0' + m) << 24), ext, dir), sizeof(from));
                        lstrcpynA(to, MakeFilePath(name | (('a' + m) << 24), ext, dir), sizeof(to));
                        try {
                            CFileFind finder;
                            if (finder.FindFile(from, 0)) {
                                CFile::Rename(from, to);
                            }
                        // FIXED (was ORIGINAL BUG): call e->Delete() to free the CFileException object.
                        } catch (CFileException* e) {
                            e->ReportError(MB_OK, 0);
                            e->Delete();
                        }
                    }
                }
            }
        }
    }
}

// Debug: cycles the forced facial expression: -1 (none), 0 .. 5.
// 0x00450d10
void SFCDoc::OnNextExpression()
{
    if (g_forcedExpression < 5) {
        g_forcedExpression = g_forcedExpression + 1;
        return;
    }
    g_forcedExpression = -1;
}

// Next expression: checked while forced.
// 0x00450d30
void SFCDoc::OnUpdateNextExpression(CCmdUI* pCmdUI)
{
    // FIXED (was ORIGINAL QUIRK): enable in developer mode when a creature is selected instead of hardcoding Enable(FALSE).
    pCmdUI->Enable(((SFCApp*)g_app)->m_privilege != 0 && g_macroTarget != NULL);
    pCmdUI->SetCheck(-1 < g_forcedExpression);
}

// Debug: cycles the forced walking gait: -1 (none), 0 .. 15.
// 0x00450d60
void SFCDoc::OnNextGait()
{
    g_forcedGait = g_forcedGait + 1;
    if (g_forcedGait == 0x10) {
        g_forcedGait = -1;
    }
}

// Next gait: checked while forced.
// 0x00450d80
void SFCDoc::OnUpdateNextGait(CCmdUI* pCmdUI)
{
    // FIXED (was ORIGINAL QUIRK): enable in developer mode when a creature is selected instead of hardcoding Enable(FALSE).
    pCmdUI->Enable(((SFCApp*)g_app)->m_privilege != 0 && g_macroTarget != NULL);
    pCmdUI->SetCheck(g_forcedGait > -1);
}

// Debug: SetInstantGoal on the selected creature.
// 0x00450db0
void SFCDoc::OnInstantGoal()
{
    if (g_macroTarget != NULL) {
        ((Creature*)g_macroTarget)->SetInstantGoal();
    }
}

// Instant goal: needs a selected creature.
// 0x00450dc0
void SFCDoc::OnUpdateInstantGoal(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(g_macroTarget != NULL);
}

// Debug (privileged): kills the object held in the hand.
// 0x00450de0
void SFCDoc::OnCommand80eb()
{
    if (g_object4805b0 != NULL) {
        g_object4805b0->Kill();
    }
}

// Kill held object: privileged sessions only, with an object in the hand.
// 0x00450df0
void SFCDoc::OnUpdateCommand80eb(CCmdUI* pCmdUI)
{
    if (((SFCApp*)g_app)->m_privilege == 0 || g_object4805b0 == NULL) {
        pCmdUI->Enable(FALSE);
        return;
    }
    pCmdUI->Enable(TRUE);
}

// Toggles the background music.
// 0x00450e30
void SFCDoc::OnMusic()
{
    if (g_musicManager == NULL) {
        return;
    }
    m_value1e8 = m_value1e8 == 0;
    // LOGIC NOTE: the music manager's own state, not the new m_value1e8, decides between stop (2) and start (1).
    if (g_musicManager->m_active == 1) {
        g_musicManager->m_field34 = 2;
        return;
    }
    g_musicManager->m_field34 = 1;
}

// Music: needs a music manager and creatures, while running; checked while on.
// 0x00450e60
void SFCDoc::OnUpdateMusic(CCmdUI* pCmdUI)
{
    if (g_musicManager == NULL) {
        pCmdUI->Enable(FALSE);
        pCmdUI->SetCheck(0);
        return;
    }
    pCmdUI->Enable(g_creatureList.GetSize() != 0 && g_value481e34 == 0);
    pCmdUI->SetCheck(m_value1e8 != 0);
}

// Debug: marks all 300 rooms as visited (room flag +0x54c).
// 0x00450ed0
void SFCDoc::OnVisitAllRooms()
{
    if (g_map == NULL) {
        return;
    }
    for (int k = 0; k < 300; k++) {
        CRoom* room = (CRoom*)g_map->m_slots[k];
        if (room != NULL) {
            room->SetValue54cTo1();
        }
    }
}

// Installs the scripts the engine relies on: creature reactions (tickle, spank, ...), the halo debug toggle and the
// animations of system objects (death, sleep "zzzz", bubbles, ...).
// 0x00450ad0
void SFCDoc::InstallBuiltinScripts()
{
    InstallScript(CClassifier(4, 0, 0, 50), "inst,base 0,anim [232323230],snde Tckl,over,slow,endm");
    InstallScript(CClassifier(4, 0, 0, 52), "inst,base 0,anim [4540],snde Spnk,over,slow,endm");
    InstallScript(CClassifier(4, 0, 0, 55), "inst,base 0,anim [89980],over,slow,endm");
    InstallScript(CClassifier(4, 0, 0, 56), "inst,base 10,anim [01221],over,base 0,pose 0,slow,endm");
    InstallScript(CClassifier(2, 1, 1, 50), "inst,base 0,anim [1110],over,slow,endm");
    InstallScript(CClassifier(2, 1, 1, 51), "inst,base 0,anim [1110],over,slow,endm");
    InstallScript(CClassifier(2, 1, 1, 52), "inst,base 0,anim [1110],over,slow,endm");
    InstallScript(CClassifier(2, 1, 1, 53), "inst,base 0,anim [776],over,slow,endm");
    InstallScript(CClassifier(2, 1, 1, 54), "inst,base 0,anim [777720],over,slow,endm");
    InstallScript(CClassifier(0, 1, 0, 0), "inst,dbgm [F_SPECIAL_OVERRIDE, G_SYSMACRO, S_SYSMACRO, ID_SYSMACRO1: Halo toggled],doif norn eq 0,stop,endi,setv var0 0,enum 2 1 3,kill targ,addv var0 1,next,doif var0 eq 0,new: simp halo 8 0 9990 0,dbgm [F_SPECIAL_OVERRIDE, G_SYSMACRO, S_SYSMACRO, ID_SYSMACRO1: Halo created],setv cls2 2 1 3,setv attr 16,bhvr 0 0,tick 1,endi,endm");
    InstallScript(CClassifier(2, 1, 3, 9), "inst,doif norn eq 0,kill ownr,endi,doif ov00 eq 8,setv ov00 0,endi,targ ownr,pose ov00,addv ov00 1,targ norn,setv var0 wdth,divv var0 2,addv var0 posl,targ ownr,setv var1 wdth,divv var1 2,subv var0 var1,targ norn,setv var2 post,targ ownr,subv var2 hght,mvto var0 var2,endm");
    InstallScript(CClassifier(2, 1, 4, 1), "snde dead,anim [0123456789R],endm");
    InstallScript(CClassifier(2, 1, 5, 0), "fade,endm");
    InstallScript(CClassifier(2, 1, 5, 1), "setv ov00 0,loop,pose ov00,dbgv ov00,addv ov00 1,doif ov00 eq 17,setv ov00 0,wait 13,snde zzzz,endi,ever,endm");
    InstallScript(CClassifier(2, 1, 5, 2), "setv ov00 0,loop,pose ov00,addv ov00 1,doif ov00 eq 17,setv ov00 0,wait 13,snde gsnr,endi,ever,endm");
    InstallScript(CClassifier(2, 1, 6, 1), "snde bubb,anim [0123456789R],endm");
}

// Sends the selected creature by e-mail (MAPI): it is exported to a temporary .exp file, attached, and the mail
// dialog opened. The creature is imported back when the mail fails.
// 0x00450f00
void SFCDoc::OnSendMail()
{
    if (g_macroTarget == NULL) {
        return;
    }
    if (AfxMessageBox(IDS_SEND_MAIL, MB_YESNO, (UINT)-1) == IDNO) {
        return;
    }
    if (g_mapiLibrary == NULL) {
        AfxMessageBox(AFX_IDP_FAILED_MAPI_LOAD, MB_OK, (UINT)-1);
        return;
    }
    char tempPath[MAX_PATH];
    char fileName[MAX_PATH];
    char attachName[MAX_PATH];
    if (GetTempPathA(MAX_PATH, tempPath) == 0 || GetTempFileNameA(tempPath, "afx", 0, fileName) == 0) {
        AfxMessageBox(AFX_IDP_FAILED_MAPI_SEND, MB_OK, (UINT)-1);
        return;
    }
    lstrcpynA(attachName, ((Creature*)g_macroTarget)->m_register.m_name, sizeof(attachName) - 4);
    size_t attachLen = strlen(attachName);
    memcpy(attachName + attachLen, ".exp", 5);
    ExportCreature(fileName, (Creature*)g_macroTarget);
    SfcMapiFileDesc file;
    memset(&file, 0, sizeof file);
    file.nPosition = (ULONG)-1;
    file.lpszPathName = fileName;
    file.lpszFileName = attachName;
    SfcMapiMessage message;
    memset(&message, 0, sizeof message);
    message.nFileCount = 1;
    message.lpFiles = &file;
    bool wasRunning = IsBackgroundPaused();
    DisableBackgroundUpdates();
    AfxGetApp()->EnableModeless(FALSE);
    HWND hWndTop = NULL;
    CWnd* parent = CWnd::GetSafeOwner(NULL, &hWndTop);
    HWND parentHwnd = parent != NULL ? parent->m_hWnd : NULL;
    // FIXED (was ORIGINAL QUIRK): guard parent != NULL consistently before dereferencing it.
    if (parent != NULL) {
        CWnd::FromHandle(::SetCapture(parent->m_hWnd));
        ::SetFocus(NULL);
        parent->m_nFlags |= WF_STAYDISABLED;
    }
    ULONG session = 0;
    ULONG error = g_mapiLogon((ULONG)(size_t)parentHwnd, NULL, NULL, MAPI_LOGON_UI | MAPI_NEW_SESSION, 0, &session);
    if (error == 0) {
        // FIXED (was ORIGINAL BUG): keep MAPISendMail's return code instead of overwriting it with MAPILogoff's result.
        error = g_mapiSendMail(session, (ULONG)(size_t)parentHwnd, &message, MAPI_LOGON_UI | MAPI_DIALOG, 0);
        g_mapiLogoff(session, (ULONG)(size_t)parentHwnd, 0, 0);
    }
    ::ReleaseCapture();
    if (parent != NULL) {
        parent->m_nFlags &= ~WF_STAYDISABLED;
        parent->EnableWindow(TRUE);
        ::SetActiveWindow(NULL);
        CWnd::FromHandle(::SetActiveWindow(parent->m_hWnd));
        parent->SetFocus();
    }
    if (hWndTop != NULL) {
        ::EnableWindow(hWndTop, TRUE);
    }
    // FIXED (was ORIGINAL BUG): restore prior background-update state instead of unconditionally enabling updates.
    AfxGetApp()->EnableModeless(TRUE);
    if (wasRunning) {
        EnableBackgroundUpdates();
    }
    if (error != 0 && error != MAPI_E_USER_ABORT && error != MAPI_E_LOGIN_FAILURE) {
        AfxMessageBox(AFX_IDP_FAILED_MAPI_SEND, MB_OK, (UINT)-1);
    }
    // the creature is taken back unless the mail went (or failed after the attachment was handed over)
    if (error == MAPI_E_INVALID_RECIPS || error == MAPI_E_ATTACHMENT_OPEN_FAILURE || error == MAPI_E_BAD_RECIPTYPE ||
        error == MAPI_E_FAILURE || error == MAPI_E_INSUFFICIENT_MEMORY || error == MAPI_E_LOGIN_FAILURE ||
        error == MAPI_E_TEXT_TOO_LARGE || error == MAPI_E_TOO_MANY_FILES || error == MAPI_E_TOO_MANY_RECIPIENTS ||
        error == MAPI_E_UNKNOWN_RECIPIENT || error == MAPI_E_USER_ABORT) {
        ImportCreature(fileName);
    }
    if (error == 0) {
        CFile::Remove(fileName);
    }
}

// Send Mail: enabled with MAPI and a selected creature. Without mail support the item (and a doubled separator) is
// removed from the menu, as in MFC's CDocument::OnUpdateFileSendMail.
// 0x004511a0
void SFCDoc::OnUpdateSendMail(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(g_mapiLibrary != NULL && g_macroTarget != NULL);
    CMenu* menu = pCmdUI->m_pMenu;
    if (g_mailAvailable == 0 && menu != NULL) {
        UINT before = ::GetMenuState(menu->m_hMenu, pCmdUI->m_nIndex - 1, MF_BYPOSITION);
        UINT after = ::GetMenuState(menu->m_hMenu, pCmdUI->m_nIndex + 1, MF_BYPOSITION);
        ::RemoveMenu(menu->m_hMenu, pCmdUI->m_nIndex, MF_BYPOSITION);
        if ((after & before & MF_SEPARATOR) != 0) {
            if (before != (UINT)-1) {
                ::RemoveMenu(menu->m_hMenu, pCmdUI->m_nIndex - 1, MF_BYPOSITION);
                return;
            }
            if (after != (UINT)-1) {
                ::RemoveMenu(menu->m_hMenu, pCmdUI->m_nIndex, MF_BYPOSITION);
            }
        }
    }
}

// Deletes the image files of the creatures that died (m_deadHandles) and empties the list.
// 0x00451270
void SFCDoc::DeleteDeadFiles()
{
    CloseGalleryFiles();
    int i = 0;
    if (0 < m_deadHandles.m_nSize) {
        do {
            LPCSTR path = (LPCSTR)MakeFilePath(m_deadHandles.m_pData[i], "S16", 2);
            DeleteFileA(path);
            i = i + 1;
        } while (i < m_deadHandles.m_nSize);
    }
    if (m_deadHandles.m_pData != NULL) {
        delete[] (BYTE*)m_deadHandles.m_pData;
        m_deadHandles.m_pData = NULL;
    }
    m_deadHandles.m_nMaxSize = 0;
    m_deadHandles.m_nSize = 0;
}

// Returns the modified flag.
// 0x00451360
BOOL SFCDoc::IsModified()
{
    return m_bModified;
}

// Sets the modified flag.
// 0x00451370
void SFCDoc::SetModifiedFlag(BOOL bModified)
{
    m_bModified = bModified;
}
