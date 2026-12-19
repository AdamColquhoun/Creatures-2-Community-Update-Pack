// SFCDoc (Creatures2.exe declaration): the CDocument that is the game world (g_doc, Creatures2.exe 0x00481e04). It
// holds the queued kit events, the favourite places, the tool permissions, the game log, the score and the world's
// settings. Members are in src/sfc_doc.cpp of Creatures 2 (those not reconstructed there are marked "declared only").
// NornVerter.exe links none of this code: the declaration is kept from the Creatures 2 source because the ported
// files include it (via src/creature.h), and the addresses are Creatures2.exe's.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "favourite_place.h"
#include "tool_state.h"
#include "game_log.h"
#include "score.h"

class Creature;
class Object;

// Globals the document reads or updates.
extern int g_buildNumber;          // Creatures2.exe 0x00480520 atoi("37")
extern DWORD g_nextSpeakTick;      // Creatures2.exe 0x004805bc the speech toolbar's text is said again from this tick on
extern int g_mutationCount;        // Creatures2.exe 0x00479c28 (0x80bc "Reset mutation counter")
extern int g_forcedExpression;     // Creatures2.exe 0x00470b58 -1 (none) when a document is constructed; 0x80e6 cycles it 0 .. 5, -1
extern HINSTANCE g_mapiLibrary;    // Creatures2.exe 0x00480508 MAPI32.DLL when loaded (NULL: the mail commands are unavailable)
// mapi.h's MapiFileDesc / MapiMessage (only what OnSendMail fills) and the MAPI32 entry points the mail code loads
struct SfcMapiFileDesc {
    ULONG ulReserved;     // +0x00
    ULONG flFlags;        // +0x04
    ULONG nPosition;      // +0x08 -1: the attachment is not placed in the text
    LPSTR lpszPathName;   // +0x0c
    LPSTR lpszFileName;   // +0x10
    void* lpFileType;     // +0x14
};
struct SfcMapiMessage {
    ULONG ulReserved;            // +0x00
    LPSTR lpszSubject;           // +0x04
    LPSTR lpszNoteText;          // +0x08
    LPSTR lpszMessageType;       // +0x0c
    LPSTR lpszDateReceived;      // +0x10
    LPSTR lpszConversationID;    // +0x14
    ULONG flFlags;               // +0x18
    void* lpOriginator;          // +0x1c
    ULONG nRecipCount;           // +0x20
    void* lpRecips;              // +0x24
    ULONG nFileCount;            // +0x28
    SfcMapiFileDesc* lpFiles;    // +0x2c
};
extern ULONG (__stdcall* g_mapiLogon)(ULONG ui, LPSTR name, LPSTR password, ULONG flags, ULONG reserved, ULONG* session);  // Creatures2.exe 0x00480500
extern ULONG (__stdcall* g_mapiSendMail)(ULONG session, ULONG ui, SfcMapiMessage* message, ULONG flags, ULONG reserved);  // Creatures2.exe 0x004804fc
extern ULONG (__stdcall* g_mapiLogoff)(ULONG session, ULONG ui, ULONG flags, ULONG reserved);  // Creatures2.exe 0x00480504
extern int g_mailAvailable;        // Creatures2.exe 0x004738ec 0: the Send menu item is removed
extern int g_autoSave;             // Creatures2.exe 0x004738f0 non-zero: AutoSave saves the world (and backs it up)
extern int g_value480518;          // Creatures2.exe 0x00480518 0x96 after ResetWorld
extern int g_value48051c;          // Creatures2.exe 0x0048051c 0x90 after ResetWorld
extern int g_value482ce4;          // Creatures2.exe 0x00482ce4 cleared with g_weatherEffects by DeleteContents
extern int g_inTick;               // Creatures2.exe 0x004805c4 set while Tick runs (re-entry guard)
extern int g_value480454;          // Creatures2.exe 0x00480454 Tick does nothing while it is 0
extern int g_tickPhase;            // Creatures2.exe 0x004805c0 0 .. 15: the entry of g_tickPhases this tick runs
extern void (__cdecl* g_tickPhases[16])();  // Creatures2.exe 0x00473918 the staggered per-tick work
void __cdecl MoveCarriedObject();  // Creatures2.exe 0x0044edb0 g_object4805b0 follows the pointer; dropped when the button flag is set
// Creatures2.exe 0x0044ef70 (the macro's "pict" command) the screen around target (g_macroTarget when NULL; none: FALSE) saved as a one-image
// .s16 sprite file: its bound grown to width x height (moved round the world when it starts left of 0), cut to the camera's
// view (nothing in view: FALSE), the header (the 565 flag, one image at offset 14, its size) and the pixels; a
// CFileException gives FALSE
BOOL __stdcall SaveScreenSprite(int width, int height, Object* target, const char* path);
void __cdecl UpdateObjects();      // Creatures2.exe 0x0044e150 every object of g_objects updated
void __cdecl UpdateCreatures1();   // Creatures2.exe 0x0044e380 every second creature from Creatures2.exe 0x004805c8 (flag 0x1f5 bit 0)
void __cdecl UpdateCreatures2();   // Creatures2.exe 0x0044e3d0 every creature with flag 0x1f5 bit 0
void __cdecl TickPhase44e290();    // Creatures2.exe 0x0044e290 (g_tickPhases 0, 4, 8, 12)
void __cdecl TickPhase44e310();    // Creatures2.exe 0x0044e310 (g_tickPhases 1, 5, 9, 13)
void __cdecl TickPhase44e340();    // Creatures2.exe 0x0044e340 (g_tickPhases 2, 10)
void __cdecl TickPhase44e1f0();    // Creatures2.exe 0x0044e1f0 (g_tickPhases 6, 15)
void __cdecl TickPhase44e860();    // Creatures2.exe 0x0044e860 (g_tickPhases 14)
// Creatures2.exe 0x0044e440 every 20 ticks (with m_value1e8 and a music manager): the mood and threat averaged over g_creatureList (the
// sums over the norns, not unborn, on screen), the lowest chemical 72 of them; a pending music event (m_value1ec 0 / 1 birth,
// 2 breath, 3 near death, 4 death) names the track (and g_musicEventDelay 15), else the target's room's name (the room
// under the view centre when the target is off screen or roomless); a new non-empty name is set as the manager's
// m_name (m_field38 1); then UpdateMood(mood, threat). No norn on screen: m_field38 3
void __cdecl UpdateMusicMood();
extern int g_musicEventDelay;      // Creatures2.exe 0x004804f0 ticks (of 20) before the room music may follow again
extern int g_creatureParity;        // Creatures2.exe 0x004805c8 0 / 1: the half of the creatures UpdateCreatures1 runs this tick
extern int g_subPhase;              // Creatures2.exe 0x004805cc 0 .. 7: the entry of g_subPhases TickPhase44e860 runs
extern void (__cdecl* g_subPhases[8])();  // Creatures2.exe 0x00473958
void __cdecl SubPhase44e400();     // Creatures2.exe 0x0044e400 (g_subPhases 0)
void __cdecl SubPhase44e430();     // Creatures2.exe 0x0044e430 (g_subPhases 2)
void __cdecl SubPhase44e7e0();     // Creatures2.exe 0x0044e7e0 (g_subPhases 6)
extern int g_fileVersion;          // Creatures2.exe 0x004738e8 the version of the file being loaded
extern int g_forcedGait;           // Creatures2.exe 0x00470b5c 0x80e8 cycles it 0 .. 15, -1
bool __cdecl NotifyKit(int kit, UINT kind, UINT event, BYTE value, BYTE extra, DWORD data);  // Creatures2.exe 0x0045c120 (src/kits.cpp)
// Creatures2.exe 0x0044eb40 the status bar's creature pane (7) for the macro target: item 1 the chemical 72 level, item 2 the clock rate
// animation, item 3 the strongest drive above 31
void __cdecl UpdateCreaturePane();
// The open / save file dialog used by the creature import and export commands.
// Creatures2.exe 0x00420500 a file dialog (open or save) for path (in / out); option: the dialog's extra check box (src/file_path.cpp)
BOOL __cdecl AskFileName(BOOL open, char* path, LPCSTR filter, LPCSTR ext, LPCSTR title, int* option);
extern int g_value482c98;          // Creatures2.exe 0x00482c98 1 once CheckLoadingFlags has run
// Creatures2.exe 0x004508b0 the registry's "Loading Flags" (2 when missing): bit 0 set asks message 0xca and renames the S16 and ATT files
// (RenameFiles); bits 0 and 1 are cleared and written back
void __cdecl CheckLoadingFlags();
// Creatures2.exe 0x00450930 the files of every moniker 'A'..'N', '0'..'7', '0'..'6' with a digit '0'..'9' last renamed to the same moniker with
// 'a'..'j' last (MakeFilePath(name, ext, dir); only the ones CFileFind finds; CFileException reported)
void __cdecl RenameFiles(const char* ext, int dir);
DWORD __cdecl NewMoniker(DWORD species, DWORD a, DWORD b, DWORD c, DWORD d, DWORD e);  // Creatures2.exe 0x00420ff0 a fresh moniker (6 arguments; declared only)

// The world document. One instance (g_doc); MFC replaces it when another world is opened.
class SFCDoc : public CDocument {  // vtable Creatures2.exe 0x0046646c, CRuntimeClass Creatures2.exe 0x004738f8, 0x244 bytes
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();          // Creatures2.exe 0x0044be70
    static const CRuntimeClass classSFCDoc;            // Creatures2.exe 0x004738f8 (its _GetBaseClass, Creatures2.exe 0x0044bed0, returns RUNTIME_CLASS(CDocument))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, Creatures2.exe 0x0044bee0

    DWORD m_kitEvents[16];          // +0x54 the queued kit events (QueueKitEvent)
    int m_kitEventCount;            // +0x94
    CFavouritePlace m_places[6];    // +0x98
    int m_placeCount;               // +0xe0 the favourite places in use (at most 6)
    int m_valuee4;                  // +0xe4 a pointer drop keeps flag 0x10 when set
    int m_valuee8;                  // +0xe8
    int m_valueec;                  // +0xec loading the creatures' vocabularies through the word lists 0x71 -> 0x74
    ToolState m_tools[20];          // +0xf0 m_value04: the kit may open (CMainFrame::CanOpenKit requirement 0x80)
    BOOL m_allNorns;                // +0x1e0 every creature counts as a norn (Creature::IsNorn)
    BOOL m_wrapWorld;               // +0x1e4 the world wraps round (0x8006)
    int m_value1e8;                 // +0x1e8 1 at first
    int m_value1ec;                 // +0x1ec 5 at first
    CGameLog m_log;                 // +0x1f0
    CScore m_score;                 // +0x210
    CArray<int, int> m_deadHandles; // +0x22c (vtable Creatures2.exe 0x00466530) the handles of deleted skeletons
    CString m_objectNames;          // +0x240 the '|' separated object names (SFCView::GetToolTip)

    // Construction, file loading and saving (MFC CDocument overrides).
    SFCDoc();                                          // Creatures2.exe 0x0044bf50 g_doc = this
    virtual ~SFCDoc();                                 // Creatures2.exe 0x0044c0d0 (scalar deleting destructor Creatures2.exe 0x0044c0b0)
    // vtable +0x08, Creatures2.exe 0x0044cc90 the world: g_map, the live objects of g_objects (count, objects), g_handleObjects, the scripts,
    // the view's top left, the target, the 6 favourite places, the speech toolbar, the macros, the dead objects (0 when
    // stored; loaded ones are deleted), the event bar, the score, g_tick, the kit events, then (version 2 files only when
    // loading) g_mutationCount, m_valuee8, g_value48051c, g_value480518, the map size, the 20 tools, m_allNorns,
    // m_wrapWorld, m_value1e8, m_value1ec. Loading also scrolls the view, refills the favourites combo (old files), Bumps
    // the live objects and posts message 4 to the pointer when no object is carried (m_value14 1); storing resets combo 0
    // (privileged) and rebuilds the creature menu
    virtual void Serialize(CArchive& ar);
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, Creatures2.exe 0x0044bf20
    virtual const AFX_DISPMAP* GetDispatchMap() const; // vtable +0x38, Creatures2.exe 0x0044bf30 (empty)
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;  // vtable +0x40, Creatures2.exe 0x0044bf40
    virtual BOOL IsModified();                         // vtable +0x60, Creatures2.exe 0x00451360
    virtual void SetModifiedFlag(BOOL bModified = TRUE);  // vtable +0x64, Creatures2.exe 0x00451370
    // vtable +0x74, Creatures2.exe 0x0044c860 DeleteKilled; the eye view closed; ReleaseMacrosAndScripts; every object of g_objects and of
    // g_handleObjects killed; the update list emptied; g_map deleted; DeleteKilled; the galleries / entities / handle objects /
    // creatures / creature list emptied (grow by 50, 50, 10); g_weatherEffects / g_value482ce4 0; CDocument::DeleteContents;
    // g_object4805b0 / g_macroTarget NULL; FreeImageCache
    virtual void DeleteContents();
    // vtable +0x78, Creatures2.exe 0x0044c430 background updates off; the camera not ready; events cleared; CDocument::OnNewDocument (FALSE:
    // return FALSE at once); ResetWorld, ResetImageCache, a new MapData with room 0 (0x10b2, 0x278, 0x13e6, 0x3a4, type 0), the
    // favourite "The Incubator", a new PointerTool on the 'syst' backing (plane 0x80000000), CheckLoadingFlags, the built-in
    // scripts, BackupToTemp, no target, the panes, the title, the camera ready; a CException is reported, anything else
    // shows a message: FALSE; background updates on
    virtual BOOL OnNewDocument();
    // vtable +0x7c, Creatures2.exe 0x0044c650 IsBackgroundPaused remembered, background updates off; camera not ready; CheckLoadingFlags,
    // ClearEvents, ResetWorld; CDocument::OnOpenDocument false: g_autoSave 0, return FALSE; ResetImageCache; privilege:
    // built-in scripts and the favourite "The Incubator"; one favourite place: it is replaced by "The Incubator" too; entity
    // defaults = map height * g_value48051c / map width * g_value480518; pointer plane 0x80000000, m_valuee4 = its flag 0x10;
    // BackupToTemp; the panes, the title, camera ready. Any exception (a CException reported): g_autoSave 0, FALSE.
    // Background updates on again when IsBackgroundPaused was true
    virtual BOOL OnOpenDocument(LPCSTR lpszPathName);
    // vtable +0x80, Creatures2.exe 0x0044cb20 FALSE unless g_autoSave; DeleteKilled(TRUE); then (any exception: FALSE) CloseGalleryFiles; with
    // a privilege: g_tick 0, ClearFavourites, favourite string 0xef31 at (0x1130, 0x286), score reset, m_valuee8 0, every
    // tool's m_value04 / m_value08 0, m_value1e8 1, m_allNorns / m_wrapWorld 0, every room's m_value54c 0; TempToBackup when
    // g_cleanShutdown; CDocument::OnSaveDocument; when saved, DisarmCrashDetector and DeleteDeadFiles
    virtual BOOL OnSaveDocument(LPCSTR lpszPathName);
    // vtable +0x84, Creatures2.exe 0x0044c9f0 background updates off; privilege 0 and no crash detector: the world saved under its name
    // (OnSaveDocument), message 0xef24 when that failed while g_autoSave is set; ClearFavourites; the toolbars, the speech
    // bar, the event bar, the main view and the main frame forgotten; the eye view closed; CDocument::OnCloseDocument
    virtual void OnCloseDocument();

    // Favourite places (the camera bookmarks in the favourites combo box) and saving.
    BOOL AddFavourite(LPCSTR name, WORD x, WORD y);    // Creatures2.exe 0x0044f730 a favourite place (and the favourites combo box item)
    void RemoveFavourite(int index);                   // Creatures2.exe 0x0044f7c0
    void ClearFavourites();                            // Creatures2.exe 0x0044f880
    void SetPaused(BOOL paused);                       // Creatures2.exe 0x00450620 OnPause / OnPlay
    void OnFileSave();                                 // Creatures2.exe 0x0044f540 background updates off around CDocument's
    void OnFileSaveAs();                               // Creatures2.exe 0x0044f560

    // the command handlers (message map Creatures2.exe 0x00465df0)
    void OnCreatureView();                     // Creatures2.exe 0x0044dcd0 0x8003 the eye view opened / closed
    void OnUpdateCreatureView(CCmdUI* pCmdUI); // Creatures2.exe 0x0044ddb0
    void OnSpeak();                            // Creatures2.exe 0x0044de00 0xe802 the speech toolbar's text said by the pointer
    void OnIndicator(UINT nID);                // Creatures2.exe 0x0044dec0 0xd1 .. 0xd4 the norn indicator toggled, a script fired
    void OnUpdateIndicator(CCmdUI* pCmdUI);    // Creatures2.exe 0x0044df10
    void OnPause();                            // Creatures2.exe 0x0044ee10 0x8046
    void OnPlay();                             // Creatures2.exe 0x0044ef10 0x8045
    void OnResetMutations();                   // Creatures2.exe 0x0044ef60 0x80bc
    void OnSelectCreature(UINT nID);           // Creatures2.exe 0x0044f290 0x80a6 .. 0x80bb
    void OnUpdateSelectCreature(CCmdUI* pCmdUI);  // Creatures2.exe 0x0044f2b0
    void OnCommand8024();                      // Creatures2.exe 0x0044f320 a new test male ("test" moniker) selected
    void OnCommand8025();                      // Creatures2.exe 0x0044f3c0 a new test female selected
    void OnInfect();                           // Creatures2.exe 0x0044f460 0x8027 a random bacterium of the room under the target's head infects it
    void OnKill();                             // Creatures2.exe 0x0044f520 0x8048
    void OnUpdatePause(CCmdUI* pCmdUI);        // Creatures2.exe 0x0044f580
    void OnUpdatePlay(CCmdUI* pCmdUI);         // Creatures2.exe 0x0044f5a0
    void OnUpdateLiveTarget(CCmdUI* pCmdUI);   // Creatures2.exe 0x0044f5c0 0x8027 / 0x8048
    void OnShowMap();                          // Creatures2.exe 0x0044f600 0x80e3
    void OnUpdateShowMap(CCmdUI* pCmdUI);      // Creatures2.exe 0x0044f620
    void OnUpdateTargetCommand(CCmdUI* pCmdUI);  // Creatures2.exe 0x0044f640 0x800c / 0x8024 / 0x8025 / 0xe145 / 0xe802 / 0xe803 / 0x76
    void OnStoreCamera();                      // Creatures2.exe 0x0044f660 0x8047
    void OnGoToFavourite();                    // Creatures2.exe 0x0044f920 0x809f
    void OnUpdateGoToFavourite(CCmdUI* pCmdUI);  // Creatures2.exe 0x0044f990
    void OnUpdateStoreCamera(CCmdUI* pCmdUI);  // Creatures2.exe 0x0044f9e0
    void OnUpdateLoadCreature(CCmdUI* pCmdUI); // Creatures2.exe 0x0044fa00
    void OnNextLifeStage();                    // Creatures2.exe 0x0044fa50 0x8061
    void OnUpdateNextLifeStage(CCmdUI* pCmdUI);  // Creatures2.exe 0x0044fa60 (folded with CMainFrame::OnUpdateTeachWords)
    void OnSaveCreature();                     // Creatures2.exe 0x0044d9d0 0x805f
    void OnUpdateSaveCreature(CCmdUI* pCmdUI); // Creatures2.exe 0x0044dba0
    void OnLoadCreature();                     // Creatures2.exe 0x0044dbe0 0x8060
    void OnRemoveFavourite();                  // Creatures2.exe 0x00450420 0x8063
    void OnUpdateRemoveFavourite(CCmdUI* pCmdUI);  // Creatures2.exe 0x00450550
    void OnHideHand();                         // Creatures2.exe 0x00450640 0x80d9
    void OnUpdateHideHand(CCmdUI* pCmdUI);     // Creatures2.exe 0x004506a0
    void OnTeachingHand();                     // Creatures2.exe 0x004506e0 0x80da
    void OnUpdateTeachingHand(CCmdUI* pCmdUI); // Creatures2.exe 0x004506f0
    void OnPushHand();                         // Creatures2.exe 0x00450730 0x8095
    void OnUpdatePushHand(CCmdUI* pCmdUI);     // Creatures2.exe 0x00450740
    void OnNextNorn();                         // Creatures2.exe 0x00450780 0x80dd
    void OnUpdateNextNorn(CCmdUI* pCmdUI);     // Creatures2.exe 0x00450830
    void OnNextExpression();                   // Creatures2.exe 0x00450d10 0x80e6
    void OnUpdateNextExpression(CCmdUI* pCmdUI);  // Creatures2.exe 0x00450d30
    void OnNextGait();                         // Creatures2.exe 0x00450d60 0x80e8
    void OnUpdateNextGait(CCmdUI* pCmdUI);     // Creatures2.exe 0x00450d80
    void OnInstantGoal();                      // Creatures2.exe 0x00450db0 0x80ea
    void OnUpdateInstantGoal(CCmdUI* pCmdUI);  // Creatures2.exe 0x00450dc0
    void OnCommand80eb();                      // Creatures2.exe 0x00450de0
    void OnUpdateCommand80eb(CCmdUI* pCmdUI);  // Creatures2.exe 0x00450df0
    void OnMusic();                            // Creatures2.exe 0x00450e30 0x80ec
    void OnUpdateMusic(CCmdUI* pCmdUI);        // Creatures2.exe 0x00450e60
    void OnVisitAllRooms();                    // Creatures2.exe 0x00450ed0 0x80ee
    // Creatures2.exe 0x00450f00 0xe10c: string 0xf1 asked (MB_YESNO); no MAPI: message 0xf190; the target exported to a temporary file
    // ("afx" in the temp folder) attached as "<name>.exp"; MAPILogon (3), MAPISendMail (9), the error is MAPILogoff's,
    // in MFC's modal frame (EnableModeless, GetSafeOwner, capture, WF_STAYDISABLED); an error other than 0 / 1 / 3: message
    // 0xf192; errors 1, 2, 3, 5, 9, 10, 12, 14, 15, 18, 21: the creature imported back; 0: the file removed
    void OnSendMail();
    void OnUpdateSendMail(CCmdUI* pCmdUI);     // Creatures2.exe 0x004511a0
    // Creature export / import and the world backups.
    void ExportCreature(LPCSTR path, Creature* creature);  // Creatures2.exe 0x0044d780 the creature written to a .exp file (CArchive store), its genomes after, then killed
    void ImportCreature(LPCSTR path);  // Creatures2.exe 0x0044d850 a creature read from a .exp file (CArchive load), its handle out of m_deadHandles, the file removed
    void DeleteFiles(LPCSTR dir, LPCSTR pattern);  // Creatures2.exe 0x0044faa0 every file of dir matching pattern removed (CFileException reported)
    // Creatures2.exe 0x0044fb90 every file of from matching pattern copied to to (CopyFileA; a failure shows the system message; a
    // CFileException shows "Copying <source> to <target>")
    void CopyFiles(LPCSTR from, LPCSTR to, LPCSTR pattern);
    // Creatures2.exe 0x0044fd70 Main\TempBu\ (plus "<world name without .sfc>\" unless the world is World.sfc) emptied of the world file,
    // GameLog, Photo_*.*, CR_*.* and *.S16, then the world file copied from Main, GameLog / Photo_*.* / CR_*.* from History and
    // every creature's S16 file (MakeFilePath(handle, "S16", -1)) from Images
    void BackupToTemp();
    // Creatures2.exe 0x00450020 the same folder under Main\Backup (not TempBu) emptied of those files, then they are copied there from the
    // TempBu folder
    void TempToBackup();
    // Creatures2.exe 0x004502d0 (privilege 0 and g_autoSave only) the world saved under its name (OnSaveDocument) with "Saving..." (string
    // 0xef23) as the frame title and the wait cursor, then BackupToTemp when it saved; NotifyClients(2, 10, 1 / 0) around it
    void AutoSave();
    // Creatures2.exe 0x00451270 CloseGalleryFiles, then the S16 file of every handle in m_deadHandles deleted (MakeFilePath(h, "S16", 2)) and
    // the list emptied (its data freed)
    void DeleteDeadFiles();
    // Creatures2.exe 0x00450ad0 the built-in scripts: norn tickle / slap / ... reactions (4 0 0 50 .. 56), the pointer's (2 1 1 50 .. 54), the
    // halo toggle system macro (0 1 0 0), the egg, the dead norn, the fade and sleep / snore scripts (2 1 3 .. 6)
    void InstallBuiltinScripts();
    // Creatures2.exe 0x0044c1f0 a new world's state: kit events, the world geometry globals (0x90, 0x96, map 0x10 x 0x3a, entity defaults
    // 0x20a0 / 0x960), score, flags, tools, the log directory (History), favourite count, m_value1e8 1, m_value1ec 5, g_macros
    // cleared, then LoadVocabulary
    void ResetWorld();
    // Creatures2.exe 0x0044c2c0 m_objectNames = the first non-empty line of the "vocab" file not starting with '#' (default: string 0xd5);
    // without one the file is (re)written with a comment header and the default; a CFileException is reported, deleted and
    // the default reloaded
    void LoadVocabulary();
    // Creatures2.exe 0x0044e880 status bar pane 0: item 0 the season string (by m_day / 4: 0x79, 0x8005, 0x8007, 0x80c9), item 1 the
    // season frame, item 3 the year as "%d%d%d" of its hundreds / tens / units; pane 1 item 0 frame m_timeOfDay
    void UpdateSeasonPanes();
    // Status bar panes, the selected creature, kit events and the main game tick.
    void SelectCreature(Creature* creature, BOOL redraw);  // Creatures2.exe 0x0044f180 the macro target, the clients told, title, eye view, panes
    void UpdateTemperaturePane();  // Creatures2.exe 0x0044e9d0 the status bar's pane 1: the room temperature at the target (or the view centre)
    void QueueKitEvent(DWORD id);  // Creatures2.exe 0x00450590 queued (at most 16), then SendKitEvents
    void SendKitEvents();          // Creatures2.exe 0x004505c0 the queued events sent to kit 3 when it is open
    // Creatures2.exe 0x0044df60 one world tick (unless g_inTick or g_value480454 0): OnIdle(0) until TRUE, the view's Tick, the carried
    // object, sounds, objects, typed keys, the eye view's Track, macros, creatures, g_tickPhases[++g_tickPhase & 15],
    // DeleteKilled(FALSE), the cursor sprite, the cameras drawn (a CRenderException closes the main frame), the status bar,
    // UpdateMovement; every 10th tick the rooms and the temperature pane, every 20th UpdateMusicMood, every 3600th the time advanced,
    // the season panes and AutoSave; ++g_tick
    void Tick();
    // Creatures2.exe 0x0044ed00 every object of g_updateList: AddVelocityB8(0, Slotbc(), FALSE) (gravity); no room and m_value14 != 3:
    // UpdateLimits; in a room: AddVelocity(GetRebound() in a type 2 room, else GetFriction(), FALSE)
    void UpdateMovement();
    void ResetSpeechBar();         // Creatures2.exe 0x0044f8f0 the favourites combo box shows its first item

    static const AFX_MSGMAP messageMap;                // Creatures2.exe 0x00465de8
    static const AFX_DISPMAP dispatchMap;              // Creatures2.exe 0x004663a8
    static const AFX_INTERFACEMAP interfaceMap;        // Creatures2.exe 0x004663e8
};
VALIDATE_SIZE(SFCDoc, 0x244);
VALIDATE_OFFSET(SFCDoc, m_kitEvents, 0x54);
VALIDATE_OFFSET(SFCDoc, m_kitEventCount, 0x94);
VALIDATE_OFFSET(SFCDoc, m_places, 0x98);
VALIDATE_OFFSET(SFCDoc, m_placeCount, 0xe0);
VALIDATE_OFFSET(SFCDoc, m_tools, 0xf0);
VALIDATE_OFFSET(SFCDoc, m_allNorns, 0x1e0);
VALIDATE_OFFSET(SFCDoc, m_log, 0x1f0);
VALIDATE_OFFSET(SFCDoc, m_score, 0x210);
VALIDATE_OFFSET(SFCDoc, m_deadHandles, 0x22c);
VALIDATE_OFFSET(SFCDoc, m_objectNames, 0x240);
