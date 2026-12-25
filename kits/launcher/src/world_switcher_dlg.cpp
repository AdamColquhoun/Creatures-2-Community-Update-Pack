// Launcher.exe World Switcher dialog: keeps a registry copy of the game's settings per world (under
// "SOFTWARE\CyberLife Technology\World Switcher"), with optional scrambled passwords, and swaps the chosen world's
// copy into the game's key. Class declaration: src/world_switcher_dlg.h. Expanded from BEGIN_MESSAGE_MAP(CWorldSwitcherDlg, CDialog) (MFC 4.2, _AFXDLL).
// Identical-code folding: _GetBaseMessageMap is CSplashDlg::_GetBaseMessageMap (0x00402ec0, &CDialog::messageMap); the
// map references that function, so this unit keeps a copy of it without a row (the row is CSplashDlg's).
// Compiler-generated, not reconstructed as source: 0x00403580 scalar deleting destructor; for g_registryFunctions
// (defined below) the static initialisers 0x004031a0 / 0x004031b0 and the exit destructor 0x00403240.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "world_switcher_dlg.h"
#include "mfc_gdi.h"
#include "registry.h"
#include "kit.h"

void __cdecl EncodePassword(CString& password);              // 0x004019b0 (src/password_codec.cpp)
void __cdecl DecodePassword(CString& password);              // 0x00401ac0 (src/password_codec.cpp)
void __cdecl DeleteFiles(LPCSTR directory, LPCSTR pattern);  // 0x00401c20 (src/delete_files.cpp)

// RE_CLASS(CWorldSwitcherDlg)
// RE_HOOK(CWorldSwitcherDlg, 0x00403270)
// RE_HOOK(~CWorldSwitcherDlg, 0x004035a0)
// RE_HOOK(DoDataExchange, 0x004037c0)
// RE_HOOK(GetMessageMap, 0x00403940)
// RE_HOOK(OnSelchangeTab, 0x004047f0)
// RE_HOOK(OnKeyDown, 0x00405090)
// RE_HOOK(OnCancel, 0x00406730)
// RE_HOOK(DeleteKey, 0x00406ba0)
// RE_HOOK(QueryValue, 0x004050a0)
// RE_HOOK(SetStringValue, 0x004050d0)
// RE_HOOK(CreateUserKey, 0x00405140)
// RE_HOOK(CreateKey, 0x00405180)
// RE_HOOK(CopyKey, 0x00406220)
// RE_HOOK(CopyValues, 0x00406390)
// RE_HOOK(CopyWorldKeys, 0x00404700)
// RE_HOOK(DeleteWorldSettings, 0x004045b0)
// RE_HOOK(IsRegistryFunctionName, 0x004061b0)
// RE_HOOK(KeyExists, 0x00406bd0)
// RE_HOOK(RegisterWorld, 0x00403eb0)
// RE_HOOK(StoreWorldPassword, 0x00405a20)
// RE_HOOK(CheckPassword, 0x00405e40)
// RE_HOOK(InitWorldHistory, 0x004067c0)
// RE_HOOK(DeleteWorldFiles, 0x00406c20)
// RE_HOOK(OnInitDialog, 0x00403950)
// RE_HOOK(CreateDefaultInfo, 0x00403c20)
// RE_HOOK(InitRegistryKeys, 0x00403cf0)
// RE_HOOK(SaveCurrentWorld, 0x00404300)
// RE_HOOK(ShowPage, 0x00404810)
// RE_HOOK(FillWorldList, 0x004049a0)
// RE_HOOK(OnCreateGame, 0x00404d30)
// RE_HOOK(OnCreate, 0x00404e00)
// RE_HOOK(OnEraseBkgnd, 0x00404f10)
// RE_HOOK(SwitchToChosenWorld, 0x004051c0)
// RE_HOOK(OnOK, 0x004054c0)
// RE_HOOK(CreateNewWorld, 0x00405500)
// RE_HOOK(OnSelchangeWorld, 0x004064e0)
// RE_HOOK(OnPasswordCheck, 0x00406740)
// RE_HOOK(OnRemove, 0x00407050)

enum {
    IDC_TAB = 0x3ea,               // SysTabControl32 "Tab1"
    IDC_CREATE_GAME = 0x3ec,       // button "Create Game >>"
    IDC_WORLD = 0x3ef,             // combo box (drop-down list)
    IDC_WORLD_NAME = 0x3f0,        // edit: the new world's name
    IDC_NEW_PASSWORD = 0x3f1,      // edit (ES_PASSWORD): the new world's password
    IDC_PASSWORD = 0x3f2,          // edit (ES_PASSWORD): the chosen world's password
    IDC_WORLD_NAME_LABEL = 0x3f5,  // static
    IDC_NEW_PASSWORD_LABEL = 0x3f6,  // static
    IDC_PASSWORD_LABEL = 0x3f7,    // static
    IDC_PASSWORD_CHECK = 0x3f8,    // check box "Check1"
    IDC_NO_PASSWORD_NOTE = 0x3f9,  // static: "no password needed for <world>"
    IDC_REMOVE = 0x3fa,            // button "Remove"
};

// The names compared by IsRegistryFunctionName; data at 0x0040ceb4 (static initialiser 0x004031b0, exit
// destructor 0x00403240).
CString g_registryFunctions[REGISTRY_FUNCTION_COUNT] = {
    "RegCreateKeyEx", "RegDeleteKey", "RegSaveKey", "RegOpenKey", "RegEnumKeyEx",
    "RegDeleteValue", "RegSetValueEx", "RegQueryInfoKey", "RegCloseKey",
};

static const AFX_MSGMAP* __stdcall CWorldSwitcherDlg_GetBaseMessageMap()  // folded into CSplashDlg::_GetBaseMessageMap
{
    return &CDialog::messageMap;
}

const AFX_MSGMAP_ENTRY CWorldSwitcherDlg::_messageEntries[] = {
    {WM_NOTIFY, (WORD)TCN_SELCHANGE, IDC_TAB, IDC_TAB, 38 /* AfxSig_vNMHDRpl */,
     (AFX_PMSG)(void (CCmdTarget::*)(NMHDR*, LRESULT*))&CWorldSwitcherDlg::OnSelchangeTab},
    {WM_COMMAND, (WORD)BN_CLICKED, IDC_CREATE_GAME, IDC_CREATE_GAME, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CWorldSwitcherDlg::OnCreateGame},
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CWorldSwitcherDlg::OnCreate},
    {WM_ERASEBKGND, 0, 0, 0, 1 /* AfxSig_bD */, (AFX_PMSG)(BOOL (CCmdTarget::*)(CDC*))&CWorldSwitcherDlg::OnEraseBkgnd},
    {WM_KEYDOWN, 0, 0, 0, 16 /* AfxSig_vwww */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, UINT, UINT))&CWorldSwitcherDlg::OnKeyDown},
    {WM_COMMAND, (WORD)CBN_SELCHANGE, IDC_WORLD, IDC_WORLD, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CWorldSwitcherDlg::OnSelchangeWorld},
    {WM_COMMAND, (WORD)BN_CLICKED, IDC_PASSWORD_CHECK, IDC_PASSWORD_CHECK, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CWorldSwitcherDlg::OnPasswordCheck},
    {WM_COMMAND, (WORD)BN_CLICKED, IDC_REMOVE, IDC_REMOVE, 12 /* AfxSig_vv */, (AFX_PMSG)&CWorldSwitcherDlg::OnRemove},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CWorldSwitcherDlg::messageMap = {&CWorldSwitcherDlg_GetBaseMessageMap,
                                                  &CWorldSwitcherDlg::_messageEntries[0]};

// This class's message map.
// 0x00403940
const AFX_MSGMAP* CWorldSwitcherDlg::GetMessageMap() const
{
    return &CWorldSwitcherDlg::messageMap;
}

// 0x00405090: the default handling only (afxwin2.inl's inline CWnd::OnKeyDown: Default()). Reached only through the
// map's WM_KEYDOWN entry 0x00409958; earlier recorded as "CBrainLayoutWnd::OnLButtonUp" (a NeuroscienceKit.exe body
// with the same bytes), which Launcher.exe does not have.
void CWorldSwitcherDlg::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
    CDialog::OnKeyDown(nChar, nRepCnt, nFlags);
}

// Constructor: empties the dialog's data fields.
// 0x00403270
CWorldSwitcherDlg::CWorldSwitcherDlg(CWnd* pParent /*=NULL*/)
    : CDialog(CWorldSwitcherDlg::IDD, pParent)
{
    //{{AFX_DATA_INIT(CWorldSwitcherDlg)
    m_worldName = "";
    m_newPassword = "";
    m_worldNameLabel = "";
    m_newPasswordLabel = "";
    m_password = "";
    m_passwordLabel = "";
    m_usePassword = FALSE;
    //}}AFX_DATA_INIT
    m_passwordRejected = false;
    m_noPasswordSet = false;
    m_passwordUnverifiable = false;
    memset(&m_tabItem, 0, sizeof(m_tabItem));
    m_page = PAGE_CHOOSE_WORLD;
    m_nextPage = PAGE_NEW_GAME;
    m_switcherKey[0] = '\0';
    m_gameKey[0] = '\0';
    m_mainDirectory[0] = '\0';
}

// Destroys the members and the CDialog base only. The original's destructor is implicit: inlined into
// ~CLauncherApp 0x00402400 (m_switcher) and kept out of line for the scalar deleting destructor 0x00403580 (no vptr
// store: nothing virtual runs in it).
// 0x004035a0
CWorldSwitcherDlg::~CWorldSwitcherDlg()
{
}

// No CDialog::DoDataExchange call (CWnd's does nothing).
// 0x004037c0
void CWorldSwitcherDlg::DoDataExchange(CDataExchange* pDX)
{
    //{{AFX_DATA_MAP(CWorldSwitcherDlg)
    DDX_Control(pDX, IDCANCEL, m_cancelButton);
    DDX_Control(pDX, IDC_REMOVE, m_removeButton);
    DDX_Control(pDX, IDOK, m_okButton);
    DDX_Control(pDX, IDC_NO_PASSWORD_NOTE, m_noPasswordNote);
    DDX_Control(pDX, IDC_PASSWORD_CHECK, m_usePasswordCheck);
    DDX_Control(pDX, IDC_PASSWORD_LABEL, m_passwordLabelCtrl);
    DDX_Control(pDX, IDC_PASSWORD, m_passwordEdit);
    DDX_Control(pDX, IDC_TAB, m_tab);
    DDX_Control(pDX, IDC_CREATE_GAME, m_createGameButton);
    DDX_Control(pDX, IDC_NEW_PASSWORD_LABEL, m_newPasswordLabelCtrl);
    DDX_Control(pDX, IDC_WORLD_NAME_LABEL, m_worldNameLabelCtrl);
    DDX_Control(pDX, IDC_NEW_PASSWORD, m_newPasswordEdit);
    DDX_Control(pDX, IDC_WORLD_NAME, m_worldNameEdit);
    DDX_Control(pDX, IDC_WORLD, m_worldCombo);
    DDX_Text(pDX, IDC_WORLD_NAME, m_worldName);
    DDX_Text(pDX, IDC_NEW_PASSWORD, m_newPassword);
    DDX_Text(pDX, IDC_WORLD_NAME_LABEL, m_worldNameLabel);
    DDX_Text(pDX, IDC_NEW_PASSWORD_LABEL, m_newPasswordLabel);
    DDX_Text(pDX, IDC_PASSWORD, m_password);
    DDX_Text(pDX, IDC_PASSWORD_LABEL, m_passwordLabel);
    DDX_Check(pDX, IDC_PASSWORD_CHECK, m_usePassword);
    //}}AFX_DATA_MAP
}

// Switching tabs shows the other page's controls.
// 0x004047f0
void CWorldSwitcherDlg::OnSelchangeTab(NMHDR* pNMHDR, LRESULT* pResult)
{
    ShowPage();
    if (pResult != NULL)
        *pResult = 0;
}

// Cancel: closes the dialog without switching worlds.
// 0x00406730
void CWorldSwitcherDlg::OnCancel()
{
    CDialog::OnCancel();
}

// Deletes the key under HKEY_LOCAL_MACHINE and HKEY_CURRENT_USER (results ignored; RegDeleteKey fails on a key that has
// subkeys under Windows NT).
// 0x00406ba0
void CWorldSwitcherDlg::DeleteKey(const CString& path)
{
    RegDeleteKey(HKEY_LOCAL_MACHINE, path);
    RegDeleteKey(HKEY_CURRENT_USER, path);
}

// ---- registry helpers. None of them uses `this`.

// The game key DeleteWorldSettings falls back on.
static const char kDefaultGameKey[] = "SOFTWARE\\CyberLife Technology\\Creatures 2";

// Reads a value of the key path (created under root if missing).
// 0x004050a0
LONG CWorldSwitcherDlg::QueryValue(BYTE* data, DWORD* size, LPCSTR name, LPCSTR path, DWORD* type, HKEY root)
{
    // FIXED (was ORIGINAL BUG): check CreateKey for NULL and close the opened handle
    HKEY key = CreateKey(path, root);
    if (key == NULL)
        return ERROR_INVALID_HANDLE;
    LONG result = RegQueryValueEx(key, name, NULL, type, data, size);
    RegCloseKey(key);
    return result;
}

// Writes the string value name of the key path (created under root if missing).
// 0x004050d0
LONG CWorldSwitcherDlg::SetStringValue(LPCSTR path, LPCSTR name, LPCSTR value, HKEY root)
{
    HKEY key = NULL;
    DWORD disposition;
    if (value == NULL)
        value = "";
    // FIXED (was ORIGINAL BUG): check RegCreateKeyEx's result before writing to or closing key
    LONG status = RegCreateKeyEx(root, path, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &key,
                                 &disposition);
    if (status != ERROR_SUCCESS)
        return status;
    LONG result = RegSetValueEx(key, name, 0, REG_SZ, (const BYTE*)value, strlen(value) + 1);
    RegCloseKey(key);
    return result;
}

// Makes sure the key path exists under HKEY_CURRENT_USER.
// 0x00405140
void CWorldSwitcherDlg::CreateUserKey(LPCSTR path)
{
    HKEY key = NULL;
    DWORD disposition;
    // FIXED (was ORIGINAL BUG): only close key when RegCreateKeyEx succeeds
    if (RegCreateKeyEx(HKEY_CURRENT_USER, path, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &key,
                       &disposition) == ERROR_SUCCESS) {
        RegCloseKey(key);
    }
}

// Opens (creating it if missing) the key path under root; the caller closes it.
// 0x00405180
HKEY CWorldSwitcherDlg::CreateKey(LPCSTR path, HKEY root)
{
    HKEY key = NULL;
    DWORD disposition;
    // FIXED (was ORIGINAL BUG): return NULL on failure instead of an uninitialised handle
    if (RegCreateKeyEx(root, path, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &key, &disposition) !=
        ERROR_SUCCESS) {
        return NULL;
    }
    return key;
}

// Copies the values and, recursively, the subkeys of from into to.
// 0x00406220
void CWorldSwitcherDlg::CopyKey(HKEY from, HKEY to)
{
    char className[MAX_PATH];
    DWORD classLength = MAX_PATH;
    DWORD subKeyCount = 0, maxSubKeyLength = 0, valueCount = 0, maxValueNameLength = 0;
    DWORD maxValueLength = 0;
    // FIXED (was ORIGINAL BUG): check RegQueryInfoKey's result before using the returned lengths
    if (RegQueryInfoKey(from, className, &classLength, NULL, &subKeyCount, &maxSubKeyLength, NULL, &valueCount,
                        &maxValueNameLength, &maxValueLength, NULL, NULL) != ERROR_SUCCESS) {
        return;
    }
    CopyValues(from, to, maxValueNameLength, maxValueLength);

    if (subKeyCount == 0 || maxSubKeyLength == 0xffffffffUL)
        return;

    char* name = new char[maxSubKeyLength + 1];
    DWORD index = 0;
    LONG status;
    do {
        DWORD nameLength = maxSubKeyLength + 1;
        status = RegEnumKeyEx(from, index, name, &nameLength, NULL, NULL, NULL, NULL);
        // FIXED (was ORIGINAL QUIRK): removed unused FormatMessage debug call
        if (status == ERROR_SUCCESS || status == ERROR_MORE_DATA) {
            HKEY source = NULL, target = NULL;
            DWORD disposition;
            // FIXED (was ORIGINAL BUG): always close source even if creating target fails, and fall back to KEY_READ
            LONG openStatus = RegOpenKeyEx(from, name, 0, KEY_ALL_ACCESS, &source);
            if (openStatus == ERROR_ACCESS_DENIED)
                openStatus = RegOpenKeyEx(from, name, 0, KEY_READ, &source);
            if (openStatus == ERROR_SUCCESS) {
                if (RegCreateKeyEx(to, name, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &target,
                                   &disposition) == ERROR_SUCCESS) {
                    CopyKey(source, target);
                    RegCloseKey(target);
                }
                RegCloseKey(source);
            }
        }
        index++;
    } while (status == ERROR_SUCCESS || status == ERROR_MORE_DATA);
    delete[] name;
}

// Copies the values of from into to (maxNameLength / maxDataLength: from RegQueryInfoKey).
// 0x00406390
void CWorldSwitcherDlg::CopyValues(HKEY from, HKEY to, DWORD maxNameLength, DWORD maxDataLength)
{
    if (maxNameLength == 0xffffffffUL || maxDataLength == 0xffffffffUL)
        return;
    BYTE* data = new BYTE[maxDataLength + 1];
    char* name = new char[maxNameLength + 1];
    DWORD index = 0;
    DWORD type;
    LONG status;
    do {
        DWORD nameLength = maxNameLength + 1;
        DWORD dataLength = maxDataLength + 1;
        status = RegEnumValue(from, index, name, &nameLength, NULL, &type, data, &dataLength);
        // FIXED (was ORIGINAL QUIRK): removed unused FormatMessage debug calls
        if (status == ERROR_SUCCESS) {
            // FIXED (was ORIGINAL BUG): write the enumerated data directly instead of re-querying into a MAX_PATH buffer
            RegSetValueEx(to, name, 0, type, data, dataLength);
        }
        index++;
    } while (status == ERROR_SUCCESS || status == ERROR_MORE_DATA);
    delete[] data;
    delete[] name;
}

// Copies the world key fromKey to toKey under HKEY_CURRENT_USER and HKEY_LOCAL_MACHINE, then records the new world.
// 0x00404700
void CWorldSwitcherDlg::CopyWorldKeys(LPCSTR fromKey, LPCSTR toKey, const CString& worldFile)
{
    HKEY to = CreateKey(toKey, HKEY_CURRENT_USER);
    HKEY from = CreateKey(fromKey, HKEY_CURRENT_USER);
    if (from != NULL && to != NULL)
        CopyKey(from, to);
    // FIXED (was ORIGINAL QUIRK): only close handles that were actually opened
    if (from != NULL)
        RegCloseKey(from);
    if (to != NULL)
        RegCloseKey(to);

    to = CreateKey(toKey, HKEY_LOCAL_MACHINE);
    from = CreateKey(fromKey, HKEY_LOCAL_MACHINE);
    if (from != NULL && to != NULL)
        CopyKey(from, to);
    if (from != NULL)
        RegCloseKey(from);
    if (to != NULL)
        RegCloseKey(to);

    CString key(toKey);
    InitWorldHistory(key, worldFile);
}

// Deletes the per-world settings the applets keep under gameKey (the default game key when empty).
// 0x004045b0
void CWorldSwitcherDlg::DeleteWorldSettings(CString gameKey)
{
    if (gameKey.IsEmpty())
        gameKey = kDefaultGameKey;

    // RegDeleteKey fails on a key with subkeys under Windows NT: these are all leaves
    CString key = gameKey + "\\Hatchery\\1.0\\Eggstra";
    RegDeleteKey(HKEY_CURRENT_USER, key);
    key = gameKey + "\\1.0\\Initialisation";
    RegDeleteKey(HKEY_CURRENT_USER, key);
    key = gameKey + "\\ScienceKit\\1.0\\Themes";
    RegDeleteKey(HKEY_CURRENT_USER, key);
    key = gameKey + "\\ObservationKit\\1.0\\Alarms";
    RegDeleteKey(HKEY_CURRENT_USER, key);
}

// true when text names one of the registry functions (g_registryFunctions).
// 0x004061b0
bool CWorldSwitcherDlg::IsRegistryFunctionName(const CString& text)
{
    for (int i = 0; i < REGISTRY_FUNCTION_COUNT; i++)
        if (strcmp(text, g_registryFunctions[i]) == 0)
            return true;
    return false;
}

// ---- the worlds' keys, passwords and files

// A world is a key under the switcher key named after its file ("<switcher key>\Alpha.sfc"); the game's own world.
static const char kGameWorldFile[] = "World.sfc";
static const char kDefaultInfo[] = "Default Info";              // the switcher's template world
static const char kMultipleWorlds[] = "Multiple Worlds";
static const char kCurrentWorld[] = "Current World";
static const char kHistoryDirectory[] = "History Directory";    // the world's history directory (a value of "\1.0")
static const char kTempBackupDirectory[] = "TempBu\\";          // under the game's main directory
static const char kBackupDirectory[] = "Backup\\";
enum { KEY_LENGTH = 200, VALUE_NAME_LENGTH = 32, VALUE_LENGTH = 200, FILE_EXTENSION_LENGTH = 4 /* ".sfc" */ };

// true when the key path exists under root.
// 0x00406bd0
bool CWorldSwitcherDlg::KeyExists(CString& path, HKEY root)
{
    HKEY key = NULL;
    // FIXED (was ORIGINAL QUIRK): pass (LPCSTR)path directly instead of GetBuffer without ReleaseBuffer on failure
    if (RegOpenKeyEx(root, (LPCSTR)path, 0, KEY_READ, &key) == ERROR_SUCCESS) {
        RegCloseKey(key);
        return true;
    }
    return false;
}

// Creates the world key worldKey under HKEY_CURRENT_USER and fills it: from the game's own settings when the key is new
// (the game is then switched to the world), from the switcher's template (Default Info) when fromDefaults. false only
// when the key already existed and fromDefaults is false.
// 0x00403eb0
bool CWorldSwitcherDlg::RegisterWorld(LPCSTR worldKey, LPCSTR worldFile, bool fromDefaults)
{
    bool registered = true;
    HKEY key = NULL;
    DWORD disposition = 0;
    // FIXED (was ORIGINAL BUG): check RegCreateKeyEx's result before reading disposition or closing key
    if (RegCreateKeyEx(HKEY_CURRENT_USER, worldKey, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &key,
                       &disposition) != ERROR_SUCCESS) {
        return false;
    }
    if (disposition != REG_CREATED_NEW_KEY && !fromDefaults) {
        registered = false;
    } else {
        CString file(worldFile);
        if (!fromDefaults) {
            char multipleWorlds[KEY_LENGTH], currentWorld[KEY_LENGTH];
            _snprintf(multipleWorlds, sizeof(multipleWorlds), "%s\\%s", m_gameKey, kMultipleWorlds);
            multipleWorlds[sizeof(multipleWorlds) - 1] = '\0';
            _snprintf(currentWorld, sizeof(currentWorld), "%s\\%s", m_gameKey, kCurrentWorld);
            currentWorld[sizeof(currentWorld) - 1] = '\0';
            CreateUserKey(multipleWorlds);
            CreateUserKey(currentWorld);

            char name[VALUE_NAME_LENGTH];
            char value[VALUE_LENGTH] = "";
            lstrcpynA(name, "Value", sizeof(name));
            SetStringValue(multipleWorlds, name, value, HKEY_CURRENT_USER);
            lstrcpynA(name, "Name", sizeof(name));
            lstrcpynA(value, worldFile, sizeof(value));
            SetStringValue(currentWorld, name, value, HKEY_CURRENT_USER);
            CopyWorldKeys(m_gameKey, worldKey, file);

            char defaultInfo[KEY_LENGTH];
            _snprintf(defaultInfo, sizeof(defaultInfo), "%s\\%s", m_switcherKey, kDefaultInfo);
            defaultInfo[sizeof(defaultInfo) - 1] = '\0';
            // FIXED (was ORIGINAL BUG): copy the game's settings to the template key (defaultInfo) instead of worldKey a second time
            CopyWorldKeys(m_gameKey, defaultInfo, file);
            DeleteWorldSettings("");
        } else {
            char defaultInfo[KEY_LENGTH];
            _snprintf(defaultInfo, sizeof(defaultInfo), "%s\\%s", m_switcherKey, kDefaultInfo);
            defaultInfo[sizeof(defaultInfo) - 1] = '\0';
            CopyWorldKeys(defaultInfo, worldKey, file);
            DeleteWorldSettings("");
            DeleteWorldSettings(worldKey);
        }
    }
    RegCloseKey(key);
    return registered;
}

// Records the world's password: the world's name as the game's current world, a random check value, and the encoded
// password twice (the Control Switch "Number" under HKEY_CURRENT_USER, the "Limit" under HKEY_LOCAL_MACHINE).
// 0x00405a20
void CWorldSwitcherDlg::StoreWorldPassword(const CString& worldName, const CString& encodedPassword,
                                           CString switcherKey)
{
    CString currentWorldKey = switcherKey + "\\" + worldName + "\\Current World";
    CString multipleWorldsKey = switcherKey + "\\" + worldName + "\\Multiple Worlds";
    CString versionKey = switcherKey + "\\" + worldName + "\\1.0";
    CString controlSwitchKey = switcherKey + "\\" + worldName + "\\1.0\\Initialisation\\Control Switch";
    char name[VALUE_NAME_LENGTH];
    char value[VALUE_LENGTH];

    // FIXED (was ORIGINAL QUIRK): pass (LPCSTR) directly instead of leaking GetBuffer(20) without ReleaseBuffer
    lstrcpynA(name, "Name", sizeof(name));
    lstrcpynA(value, (LPCSTR)worldName, sizeof(value));
    SetStringValue((LPCSTR)currentWorldKey, name, value, HKEY_CURRENT_USER);

    CString check;
    check.Format("%d", rand());
    EncodePassword(check);
    lstrcpynA(name, "Value", sizeof(name));
    lstrcpynA(value, (LPCSTR)check, sizeof(value));
    SetStringValue((LPCSTR)multipleWorldsKey, name, value, HKEY_CURRENT_USER);

    lstrcpynA(value, (LPCSTR)encodedPassword, sizeof(value));
    lstrcpynA(name, "Number", sizeof(name));
    SetStringValue((LPCSTR)controlSwitchKey, name, value, HKEY_CURRENT_USER);
    lstrcpynA(name, "Limit", sizeof(name));
    SetStringValue((LPCSTR)versionKey, name, value, HKEY_LOCAL_MACHINE);
}

// true when password opens the world worldKey: the stored password (encoded, under HKEY_LOCAL_MACHINE, and its copy
// under HKEY_CURRENT_USER) decodes to it, or the stored one is a registry function name. On false one of
// m_noPasswordSet / m_passwordUnverifiable / m_passwordRejected says why.
// LOGIC NOTE: a world created without a password is given a random registry function name as its stored password
// (see CreateNewWorld), and such a world accepts whatever is typed.
// 0x00405e40
bool CWorldSwitcherDlg::CheckPassword(CString password, LPCSTR worldKey)
{
    char limit[VALUE_LENGTH] = "";
    char number[VALUE_LENGTH] = "";
    DWORD size = VALUE_LENGTH;
    DWORD type;
    m_passwordRejected = false;
    m_passwordUnverifiable = false;
    m_noPasswordSet = false;

    bool exists;
    {
        CString key(worldKey);
        exists = KeyExists(key, HKEY_CURRENT_USER);
    }
    if (!exists) {
        m_noPasswordSet = true;
        return false;
    }

    CString versionKey(worldKey);
    versionKey += "\\1.0";
    char name[VALUE_NAME_LENGTH];
    lstrcpynA(name, "Limit", sizeof(name));
    if (QueryValue((BYTE*)limit, &size, name, (LPCSTR)versionKey, &type, HKEY_LOCAL_MACHINE) != ERROR_SUCCESS)
        limit[0] = '\0';
    else
        limit[VALUE_LENGTH - 1] = '\0';
    CString storedPassword(limit);
    if (storedPassword.IsEmpty()) {
        m_noPasswordSet = true;
        return false;
    }

    CString controlSwitchKey(worldKey);
    controlSwitchKey += "\\1.0\\Initialisation\\Control Switch";
    lstrcpynA(name, "Number", sizeof(name));
    // FIXED (was ORIGINAL BUG): reset size to VALUE_LENGTH before the second QueryValue
    size = VALUE_LENGTH;
    if (QueryValue((BYTE*)number, &size, name, (LPCSTR)controlSwitchKey, &type, HKEY_CURRENT_USER) != ERROR_SUCCESS)
        number[0] = '\0';
    else
        number[VALUE_LENGTH - 1] = '\0';
    CString storedCopy(number);
    if (strcmp(storedPassword, storedCopy) != 0) {
        m_passwordUnverifiable = true;
        return false;
    }

    DecodePassword(storedPassword);
    if (strcmp(storedPassword, password) == 0 || IsRegistryFunctionName(storedPassword))
        return true;
    m_passwordRejected = true;
    return false;
}

// Sets up the world's directories: its history directory (registered as the "History Directory" value of the world's
// "\1.0" key: the game's history directory plus the world's name) and its TempBu / Backup directories under the game's
// main directory. Nothing for the game's own world.
// 0x004067c0
void CWorldSwitcherDlg::InitWorldHistory(const CString& worldKey, CString worldFile)
{
    if (_stricmp(worldFile, kGameWorldFile) == 0)
        return;

    char historyDirectory[KEY_LENGTH] = "";
    DWORD size = KEY_LENGTH;
    DWORD type;
    char path[KEY_LENGTH];
    _snprintf(path, sizeof(path), "%s\\1.0", (LPCSTR)worldKey);
    path[sizeof(path) - 1] = '\0';
    // FIXED (was ORIGINAL BUG): guard against worldFile shorter than FILE_EXTENSION_LENGTH
    int baseLen = worldFile.GetLength() - FILE_EXTENSION_LENGTH;
    CString worldName = (baseLen > 0) ? worldFile.Left(baseLen) : CString("");
    char valueName[VALUE_NAME_LENGTH];
    lstrcpynA(valueName, kHistoryDirectory, sizeof(valueName));
    // FIXED (was ORIGINAL QUIRK): check QueryValue's result before modifying and creating the history directory
    if (QueryValue((BYTE*)historyDirectory, &size, valueName, path, &type, HKEY_LOCAL_MACHINE) == ERROR_SUCCESS &&
        historyDirectory[0] != '\0') {
        historyDirectory[sizeof(historyDirectory) - 1] = '\0';
        char parentDirectory[KEY_LENGTH];
        lstrcpynA(parentDirectory, historyDirectory, sizeof(parentDirectory));
        _snprintf(historyDirectory, sizeof(historyDirectory), "%s%s\\", parentDirectory, (LPCSTR)worldName);
        historyDirectory[sizeof(historyDirectory) - 1] = '\0';
        SetStringValue(path, valueName, historyDirectory, HKEY_LOCAL_MACHINE);
        CreateDirectoryEx(parentDirectory, historyDirectory, NULL);
    }

    CString tempDirectory(m_mainDirectory);
    tempDirectory += kTempBackupDirectory;
    CString backupDirectory(m_mainDirectory);
    backupDirectory += kBackupDirectory;
    CString tempWorldDirectory(m_mainDirectory);
    tempWorldDirectory += kTempBackupDirectory + worldName + "\\";
    CString backupWorldDirectory(m_mainDirectory);
    backupWorldDirectory += kBackupDirectory + worldName + "\\";
    CreateDirectoryEx(tempDirectory, tempWorldDirectory, NULL);
    CreateDirectoryEx(backupDirectory, backupWorldDirectory, NULL);
}

// Deletes a removed world's files: its history directory (the game log, photos and creatures) and its TempBu /
// Backup directories (the world file, the same files and the sounds).
// 0x00406c20
void CWorldSwitcherDlg::DeleteWorldFiles(const CString& worldKey, CString worldFile)
{
    char historyDirectory[KEY_LENGTH] = "";
    DWORD size = KEY_LENGTH;
    DWORD type;
    char path[KEY_LENGTH];
    _snprintf(path, sizeof(path), "%s\\1.0", (LPCSTR)worldKey);
    path[sizeof(path) - 1] = '\0';
    CString fileName(worldFile);
    // FIXED (was ORIGINAL BUG): guard against worldFile shorter than FILE_EXTENSION_LENGTH
    int baseLen = worldFile.GetLength() - FILE_EXTENSION_LENGTH;
    CString worldName = (baseLen > 0) ? worldFile.Left(baseLen) : CString("");
    char valueName[VALUE_NAME_LENGTH];
    lstrcpynA(valueName, kHistoryDirectory, sizeof(valueName));
    if (QueryValue((BYTE*)historyDirectory, &size, valueName, path, &type, HKEY_LOCAL_MACHINE) == ERROR_SUCCESS &&
        historyDirectory[0] != '\0') {
        historyDirectory[sizeof(historyDirectory) - 1] = '\0';
        DeleteFiles(historyDirectory, "GameLog");
        DeleteFiles(historyDirectory, "Photo_*.*");
        DeleteFiles(historyDirectory, "CR_*.*");
        if (!RemoveDirectory(historyDirectory))
            OnRemoveFailed();
    }

    // FIXED (was ORIGINAL QUIRK): removed unused tempDirectory and backupDirectory locals
    CString tempWorldDirectory(m_mainDirectory);
    tempWorldDirectory += kTempBackupDirectory + worldName + "\\";
    CString backupWorldDirectory(m_mainDirectory);
    backupWorldDirectory += kBackupDirectory + worldName + "\\";

    DeleteFile(tempWorldDirectory + fileName);
    DeleteFiles(tempWorldDirectory, "GameLog");
    DeleteFiles(tempWorldDirectory, "Photo_*.*");
    DeleteFiles(tempWorldDirectory, "CR_*.*");
    DeleteFiles(tempWorldDirectory, "*.S16");
    if (!RemoveDirectory(tempWorldDirectory))
        OnRemoveFailed();

    DeleteFile(backupWorldDirectory + fileName);
    DeleteFiles(backupWorldDirectory, "GameLog");
    DeleteFiles(backupWorldDirectory, "Photo_*.*");
    DeleteFiles(backupWorldDirectory, "CR_*.*");
    DeleteFiles(backupWorldDirectory, "*.S16");
    if (!RemoveDirectory(backupWorldDirectory))
        OnRemoveFailed();
}

// ---- the dialog's set-up and pages

static const char kCompany[] = "CyberLife Technology";   // CRegistry's key: "SOFTWARE\CyberLife Technology\Creatures 2\1.0"
static const char kProduct[] = "Creatures 2";
static const char kVersion[] = "1.0";
static const char kSwitcherName[] = "World Switcher";
static const char kMainDirectoryValue[] = "Main Directory";
static const char kAppletDataDirectoryValue[] = "Applet Data Directory";
static const char kWallpaperFile[] = "wallpaper.bmp";   // the dialog's background, in the applets' data directory
static const char kStartingWorldFile[] = "eden.sfc";    // the game's starting world: never listed
static const char kWorldFileExtension[] = ".sfc";
enum {
    IDS_CHOOSE_WORLD_TITLE = 0xe004,    // "Select a world to run"
    IDS_NEW_GAME_TITLE = 0xe005,        // "Create a new game"
    IDS_WORLD_NAME_LABEL = 0xe006,      // "Name the world:"
    IDS_NEW_PASSWORD_LABEL = 0xe007,    // "Choose a password:"
    IDS_CREATE_GAME = 0xe008,           // "Create Game >>"
    IDS_CHOOSE_GAME = 0xe009,           // "<< Choose Game"
    IDS_NO_WORLD_FILES = 0xe00a,        // "No world files (*.sfc) were found in the path "%1". ..."
    IDS_CONFIRM_PASSWORD_LABEL = 0xe00b,  // "Confirm your password:"
    IDS_ENTER_PASSWORD_LABEL = 0xe00c,  // "Enter your password:"
    IDS_NO_PASSWORD_NEEDED = 0xe013,    // "No password is needed for "%1"."
    IDS_PROTECT_WORLD = 0xe014,         // "Password protect this world?"
    IDS_OK = 0xe01a,
    IDS_CANCEL = 0xe01b,
    IDS_REMOVE = 0xe01c,
    IDS_WORLD_SWITCHER = 0xe01d,        // "World Switcher" (the caption)
};
enum { TAB_TITLE_LENGTH = 20, MESSAGE_LENGTH = 512 };

// Sets up the dialog: registers or refreshes the game's own world, the template world, the captions and the first
// page.
// 0x00403950
BOOL CWorldSwitcherDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    CString caption((LPCSTR)IDS_WORLD_SWITCHER);
    SetWindowText(caption);
    InitRegistryKeys();

    // the game's own world: registered from the game's settings when new, else brought up to date
    char worldKey[KEY_LENGTH];
    _snprintf(worldKey, sizeof(worldKey), "%s\\%s", m_switcherKey, kGameWorldFile);
    worldKey[sizeof(worldKey) - 1] = '\0';
    if (!RegisterWorld(worldKey, kGameWorldFile, false))
        SaveCurrentWorld();
    CreateDefaultInfo();

    m_tabItem.mask = TCIF_TEXT;
    m_worldNameLabel.LoadString(IDS_WORLD_NAME_LABEL);
    m_newPasswordLabel.LoadString(IDS_NEW_PASSWORD_LABEL);
    m_passwordLabel.LoadString(IDS_CONFIRM_PASSWORD_LABEL);
    m_chooseWorldTitle.LoadString(IDS_CHOOSE_WORLD_TITLE);
    m_newGameTitle.LoadString(IDS_NEW_GAME_TITLE);
    m_tabItem.pszText = m_chooseWorldTitle.GetBuffer(TAB_TITLE_LENGTH);
    m_tab.InsertItem(0, &m_tabItem);
    m_chooseWorldTitle.ReleaseBuffer();
    m_tabItem.pszText = NULL;
    m_page = PAGE_CHOOSE_WORLD;
    m_nextPage = PAGE_NEW_GAME;
    m_tabTitles[PAGE_CHOOSE_WORLD] = m_chooseWorldTitle;
    m_tabTitles[PAGE_NEW_GAME] = m_newGameTitle;

    m_captionText.LoadString(IDS_CREATE_GAME);
    m_createGameButton.SetWindowText(m_captionText);
    m_captionText.LoadString(IDS_REMOVE);
    m_removeButton.SetWindowText(m_captionText);
    m_captionText.LoadString(IDS_CANCEL);
    m_cancelButton.SetWindowText(m_captionText);
    m_captionText.LoadString(IDS_OK);
    m_okButton.SetWindowText(m_captionText);
    m_tab.SetCurSel(0);

    m_noPasswordText.LoadString(IDS_NO_PASSWORD_NEEDED);
    CString protectText;
    protectText.LoadString(IDS_PROTECT_WORLD);
    m_usePasswordCheck.SetWindowText(protectText);
    m_usePassword = TRUE;
    ShowPage();
    return TRUE;
}

// Creates the switcher's template world (Default Info) from the game's settings when it does not exist yet.
// 0x00403c20
void CWorldSwitcherDlg::CreateDefaultInfo()
{
    CString defaultInfo(m_switcherKey);
    defaultInfo += "\\";
    defaultInfo += kDefaultInfo;
    if (!KeyExists(defaultInfo, HKEY_LOCAL_MACHINE)) {
        CString worldFile(kGameWorldFile);
        // FIXED (was ORIGINAL QUIRK): pass (LPCSTR) directly instead of GetBuffer(20) without ReleaseBuffer
        CopyWorldKeys(m_gameKey, (LPCSTR)defaultInfo, worldFile);
    }
}

// Builds the switcher's and the game's keys and reads the game's main directory.
// 0x00403cf0
void CWorldSwitcherDlg::InitRegistryKeys()
{
    _snprintf(m_switcherKey, sizeof(m_switcherKey), "SOFTWARE\\%s\\%s", kCompany, kSwitcherName);
    m_switcherKey[sizeof(m_switcherKey) - 1] = '\0';
    _snprintf(m_gameKey, sizeof(m_gameKey), "SOFTWARE\\%s\\%s", kCompany, kProduct);
    m_gameKey[sizeof(m_gameKey) - 1] = '\0';
    CRegistry registry(kCompany, kProduct, kVersion);
    if (!registry.Query(TRUE, kMainDirectoryValue, (BYTE*)m_mainDirectory, MAX_PATH))
        m_mainDirectory[0] = '\0';
    else
        m_mainDirectory[MAX_PATH - 1] = '\0';
}

// Saves the game's settings into the key of the world the game last ran (its "Current World" name), or deletes that
// key when the world's file is gone; then clears the applets' per-world settings.
// 0x00404300
void CWorldSwitcherDlg::SaveCurrentWorld()
{
    char currentWorldKey[KEY_LENGTH];
    _snprintf(currentWorldKey, sizeof(currentWorldKey), "%s\\%s", m_gameKey, kCurrentWorld);
    currentWorldKey[sizeof(currentWorldKey) - 1] = '\0';
    // FIXED (was ORIGINAL BUG): close the key handle returned by CreateKey
    HKEY gameKey = CreateKey(m_gameKey, HKEY_CURRENT_USER);
    if (gameKey != NULL)
        RegCloseKey(gameKey);

    char worldKey[KEY_LENGTH];
    char value[VALUE_LENGTH] = "";
    DWORD size = VALUE_LENGTH;
    DWORD type;
    char name[VALUE_NAME_LENGTH];
    lstrcpynA(name, "Name", sizeof(name));
    // FIXED (was ORIGINAL QUIRK): check QueryValue's result before using value
    if (QueryValue((BYTE*)value, &size, name, currentWorldKey, &type, HKEY_CURRENT_USER) != ERROR_SUCCESS)
        value[0] = '\0';
    else
        value[sizeof(value) - 1] = '\0';
    // FIXED (was ORIGINAL BUG): use bounded _snprintf instead of unbounded strcat into worldKey
    _snprintf(worldKey, sizeof(worldKey), "%s\\%s", m_switcherKey, value);
    worldKey[sizeof(worldKey) - 1] = '\0';
    m_selectedWorld = value;
    if (!m_selectedWorld.IsEmpty()) {
        CString path = m_mainDirectory + m_selectedWorld;
        CFileStatus status;
        if (CFile::GetStatus(path, status))
            CopyWorldKeys(m_gameKey, worldKey, CString(kGameWorldFile));
        else
            DeleteKey(CString(worldKey));
    }
    DeleteWorldSettings("");
}

// Shows the controls of m_page: the world list and its password (PAGE_CHOOSE_WORLD), or the new world's name and
// password (PAGE_NEW_GAME).
// 0x00404810
void CWorldSwitcherDlg::ShowPage()
{
    m_newPasswordLabelCtrl.ShowWindow(SW_HIDE);
    m_worldNameLabelCtrl.ShowWindow(SW_HIDE);
    m_newPasswordEdit.ShowWindow(SW_HIDE);
    m_worldNameEdit.ShowWindow(SW_HIDE);
    m_usePasswordCheck.ShowWindow(SW_HIDE);
    m_worldCombo.ShowWindow(SW_HIDE);
    m_passwordEdit.ShowWindow(SW_HIDE);
    m_passwordLabelCtrl.ShowWindow(SW_HIDE);
    m_noPasswordNote.ShowWindow(SW_HIDE);
    if (CWnd* removeBtn = GetDlgItem(IDC_REMOVE))
        removeBtn->EnableWindow(FALSE);
    m_password.Empty();

    switch (m_page) {
    case PAGE_CHOOSE_WORLD:
        m_worldCombo.ShowWindow(SW_SHOWNORMAL);
        m_passwordLabel.LoadString(IDS_ENTER_PASSWORD_LABEL);
        m_captionText.LoadString(IDS_CREATE_GAME);
        UpdateData(FALSE);
        FillWorldList();
        break;
    case PAGE_NEW_GAME:
        m_worldNameLabelCtrl.ShowWindow(SW_SHOWNORMAL);
        m_newPasswordLabelCtrl.ShowWindow(SW_SHOWNORMAL);
        m_usePasswordCheck.ShowWindow(SW_SHOWNORMAL);
        m_newPasswordEdit.ShowWindow(SW_SHOWNORMAL);
        m_worldNameEdit.ShowWindow(SW_SHOWNORMAL);
        m_passwordEdit.ShowWindow(SW_SHOWNORMAL);
        m_passwordLabelCtrl.ShowWindow(SW_SHOWNORMAL);
        m_passwordLabel.LoadString(IDS_CONFIRM_PASSWORD_LABEL);
        m_captionText.LoadString(IDS_CHOOSE_GAME);
        break;
    }
    m_createGameButton.SetWindowText(m_captionText);
    UpdateData(FALSE);
}

// Lists the world files (*.sfc but the starting world) of the game's main directory and selects m_selectedWorld (the
// game's own world when it is not listed: its key is then deleted).
// 0x004049a0
void CWorldSwitcherDlg::FillWorldList()
{
    m_worldCombo.ResetContent();
    CString fileName;
    CString directory;
    CRegistry registry(kCompany, kProduct, kVersion);
    char mainDirectory[MAX_PATH] = "";
    // FIXED (was ORIGINAL BUG): check Query's result so mainDirectory is not used uninitialised
    if (!registry.Query(TRUE, kMainDirectoryValue, (BYTE*)mainDirectory, MAX_PATH))
        return;
    mainDirectory[MAX_PATH - 1] = '\0';
    directory = mainDirectory;
    if (directory.IsEmpty())
        return;
    if (strcmp(directory.Right(1), "\\") != 0 && strcmp(directory.Right(1), "/") != 0)
        directory += '\\';

    WIN32_FIND_DATA findData;
    HANDLE find = FindFirstFile(directory + '*', &findData);
    if (find == INVALID_HANDLE_VALUE)
        return;
    do {
        if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            fileName = findData.cFileName;
            if (_stricmp(fileName.Right(FILE_EXTENSION_LENGTH), kWorldFileExtension) == 0) {
                if (_stricmp(fileName, kStartingWorldFile) != 0)
                    m_worldCombo.AddString(fileName);
            }
        }
    } while (FindNextFile(find, &findData));
    DWORD lastErr = GetLastError();
    FindClose(find);
    if (lastErr != ERROR_NO_MORE_FILES) {
        char buffer[MESSAGE_LENGTH] = "";
        // FIXED (was ORIGINAL BUG): close the search handle before throwing and supply directory as the format argument
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_NO_WORLD_FILES, (LPCSTR)directory));
    }

    if (m_selectedWorld.IsEmpty())
        m_selectedWorld = kGameWorldFile;
    if (m_worldCombo.SelectString(-1, m_selectedWorld) == CB_ERR) {
        CString worldKey(m_switcherKey);
        worldKey += "\\" + m_selectedWorld;
        DeleteKey(worldKey);
        m_worldCombo.SelectString(-1, kGameWorldFile);
    }
    OnSelchangeWorld();
}

// "Create Game >>" / "<< Choose Game": switches to the other page (the tab shows its title).
// 0x00404d30
void CWorldSwitcherDlg::OnCreateGame()
{
    if (m_page == PAGE_CHOOSE_WORLD)
        m_nextPage = PAGE_NEW_GAME;
    else
        m_nextPage = PAGE_CHOOSE_WORLD;
    m_tabItem.pszText = m_tabTitles[m_nextPage].GetBuffer(TAB_TITLE_LENGTH);
    m_tab.DeleteAllItems();
    m_tab.ShowWindow(SW_HIDE);
    m_tab.InsertItem(0, &m_tabItem);
    m_tab.ShowWindow(SW_SHOW);
    m_tabTitles[m_nextPage].ReleaseBuffer();
    m_tabItem.pszText = NULL;
    m_page = m_nextPage;
    m_tab.SetCurSel(0);
    ShowPage();
}

// Loads the background (the applets' wallpaper), tinted with the dialog colour.
// 0x00404e00
int CWorldSwitcherDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CDialog::OnCreate(lpCreateStruct) == -1)
        return -1;
    CRegistry registry(kCompany, kProduct, kVersion);
    char directory[MAX_PATH] = "";
    // FIXED (was ORIGINAL BUG): check Query's result so directory is not used uninitialised, and catch LoadBmp errors
    if (registry.Query(TRUE, kAppletDataDirectoryValue, (BYTE*)directory, MAX_PATH)) {
        directory[MAX_PATH - 1] = '\0';
        CString path(directory);
        path += kWallpaperFile;
        try {
            m_image.LoadBmp(path);
            if (m_image.info != NULL) {
                m_image.Tint(0, 0, m_image.info->bmiHeader.biWidth, abs(m_image.info->bmiHeader.biHeight),
                             GetSysColor(COLOR_3DFACE));
            }
        } catch (const CKitException&) {
        }
    }
    return 0;
}

// ---- the handlers: background, OK, the world list, the password check box and Remove

static const char kStartingWorldName[] = "Eden.sfc";  // the game's starting world, copied for a new world
enum {
    IDS_ENTER_NAME_AND_PASSWORDS = 0xe00f,  // "Please enter a world name, a password, and a confirmation ..."
    IDS_PASSWORDS_DIFFER = 0xe010,          // "You have not verfied your chosen password correctly. ..."
    IDS_WORLD_NAME_IN_USE = 0xe011,         // "The world name: "%1" is already in use, ..."
    IDS_WRONG_PASSWORD = 0xe012,            // "The password you entered is incorrect. "
    IDS_ENTER_WORLD_NAME = 0xe015,          // "Please enter a name for the new world."
    IDS_NO_PASSWORD_CREATED = 0xe016,       // ""%1" was not created using the World Switcher applet. No password ..."
    IDS_PASSWORD_ADOPTED = 0xe017,          // ""%1" was not created ... will use the password you supplied: "%2". ..."
};

// Tiles the background picture over the client area from its top left corner (CTiledTabCtrl::OnEraseBkgnd's code).
// Without a picture it returns FALSE, so the default erase is used.
// 0x00404f10
BOOL CWorldSwitcherDlg::OnEraseBkgnd(CDC* pDC)
{
    CDC memDC;
    if (pDC == NULL || m_image.hBitmap == NULL || m_image.info == NULL)
        return FALSE;
    const int tileWidth = m_image.info->bmiHeader.biWidth;
    const int tileHeight = abs(m_image.info->bmiHeader.biHeight);  // negative for a top-down DIB
    // FIXED (was ORIGINAL BUG): guard against zero or negative tile dimensions to prevent infinite loops
    if (tileWidth <= 0 || tileHeight <= 0)
        return FALSE;
    if (!memDC.CreateCompatibleDC(pDC))
        return FALSE;
    CBitmap* oldBitmap = memDC.SelectObject(CBitmap::FromHandle(m_image.hBitmap));
    CRect client;
    GetClientRect(&client);
    for (int y = 0; y < client.Height(); y += tileHeight)
        for (int x = 0; x < client.Width(); x += tileWidth)
            pDC->BitBlt(x, y, tileWidth, tileHeight, &memDC, 0, 0, SRCCOPY);
    if (oldBitmap != NULL)
        memDC.SelectObject(oldBitmap);
    return TRUE;
}

// OK on the "choose a world" page: a world file the switcher does not know yet is registered (from the template) and
// given the password typed (none typed: a master password); then the password is checked and the world's settings
// are copied into the game's key. false keeps the dialog open.
// 0x004051c0
bool CWorldSwitcherDlg::SwitchToChosenWorld()
{
    m_worldCombo.GetWindowText(m_worldText);
    char worldKey[KEY_LENGTH];
    // FIXED (was ORIGINAL BUG): use bounded _snprintf instead of unbounded strcat into worldKey
    _snprintf(worldKey, sizeof(worldKey), "%s\\%s", m_switcherKey, (LPCSTR)m_worldText);
    worldKey[sizeof(worldKey) - 1] = '\0';
    bool isNew;
    {
        CString key(worldKey);
        isNew = !KeyExists(key, HKEY_CURRENT_USER);
    }
    if (isNew) {
        RegisterWorld(worldKey, (LPCSTR)m_worldText, true);
        CString message;
        if (_stricmp(m_worldText, kGameWorldFile) != 0) {
            if (m_password.IsEmpty()) {
                AfxFormatString1(message, IDS_NO_PASSWORD_CREATED, m_worldText);
                AfxMessageBox(message);
                // FIXED (was ORIGINAL BUG): bound index to REGISTRY_FUNCTION_COUNT (9), not 10
                m_password = g_registryFunctions[rand() % REGISTRY_FUNCTION_COUNT];
            } else {
                AfxFormatString2(message, IDS_PASSWORD_ADOPTED, m_worldText, m_password);
                AfxMessageBox(message);
            }
        }
        EncodePassword(m_password);
        StoreWorldPassword(m_worldText, m_password, m_switcherKey);
        DecodePassword(m_password);
    }
    // FIXED (was ORIGINAL QUIRK): removed bogus else { m_worldText.ReleaseBuffer(); } (buffer was never acquired)

    if (_stricmp(m_worldText, kGameWorldFile) == 0) {
        // FIXED (was ORIGINAL BUG): bound index to REGISTRY_FUNCTION_COUNT (9), not 10
        m_password = g_registryFunctions[rand() % REGISTRY_FUNCTION_COUNT];
    } else {
        if (!CheckPassword(m_password, worldKey)) {
            AfxMessageBox(IDS_WRONG_PASSWORD);
            return false;
        }
    }
    CopyWorldKeys(worldKey, m_gameKey, CString(kGameWorldFile));
    return true;
}

// OK: switches to the chosen world or creates the new one; the dialog closes only when that succeeds.
// 0x004054c0
void CWorldSwitcherDlg::OnOK()
{
    UpdateData(TRUE);
    if (m_page == PAGE_CHOOSE_WORLD) {
        if (SwitchToChosenWorld())
            CDialog::OnOK();
    } else if (CreateNewWorld()) {
        CDialog::OnOK();
    }
}

// OK on the "new game" page: checks the name (".sfc" added) and the two passwords, builds the world's key from the
// template, copies the starting world's file under the new name, stores the password (none: a master password) and
// copies the world's settings into the game's key. false keeps the dialog open.
// 0x00405500
bool CWorldSwitcherDlg::CreateNewWorld()
{
    if (m_worldName.IsEmpty()) {
        CString message;
        message.LoadString(IDS_ENTER_WORLD_NAME);
        AfxMessageBox(message);
        return false;
    }
    // FIXED (was ORIGINAL QUIRK): compare the extension case-insensitively so "Name.SFC" does not become "Name.SFC.sfc"
    if (_stricmp(m_worldName.Right(FILE_EXTENSION_LENGTH), kWorldFileExtension) != 0)
        m_worldName += kWorldFileExtension;
    char worldKey[KEY_LENGTH];
    // FIXED (was ORIGINAL BUG): use bounded _snprintf instead of unbounded strcat into worldKey
    _snprintf(worldKey, sizeof(worldKey), "%s\\%s", m_switcherKey, (LPCSTR)m_worldName);
    worldKey[sizeof(worldKey) - 1] = '\0';
    bool nameTaken;
    {
        CString key(worldKey);
        nameTaken = KeyExists(key, HKEY_CURRENT_USER) || _stricmp(m_worldName, kStartingWorldName) == 0;
    }
    if (nameTaken) {
        CString message;
        AfxFormatString1(message, IDS_WORLD_NAME_IN_USE, m_worldName);
        AfxMessageBox(message);
        return false;
    }
    if (m_usePassword) {
        // FIXED (was ORIGINAL QUIRK): removed redundant RegDeleteKey calls on a key confirmed not to exist
        if (m_newPassword.IsEmpty() || m_password.IsEmpty()) {
            CString message;
            message.LoadString(IDS_ENTER_NAME_AND_PASSWORDS);
            AfxMessageBox(message);
            return false;
        }
        if (strcmp(m_newPassword, m_password) != 0) {
            CString message;
            message.LoadString(IDS_PASSWORDS_DIFFER);
            AfxMessageBox(message);
            return false;
        }
    }

    char defaultInfo[KEY_LENGTH];
    _snprintf(defaultInfo, sizeof(defaultInfo), "%s\\%s", m_switcherKey, kDefaultInfo);
    defaultInfo[sizeof(defaultInfo) - 1] = '\0';
    CopyWorldKeys(defaultInfo, worldKey, m_worldName);
    DeleteWorldSettings("");
    DeleteWorldSettings(worldKey);

    CString startingWorld(m_mainDirectory);
    startingWorld += kStartingWorldName;
    CString worldFile(m_mainDirectory);
    worldFile += m_worldName;
    CopyFile(startingWorld, worldFile, FALSE);
    if (m_newPassword.IsEmpty()) {
        // FIXED (was ORIGINAL BUG): bound index to REGISTRY_FUNCTION_COUNT (9), not 10
        m_newPassword = g_registryFunctions[rand() % REGISTRY_FUNCTION_COUNT];
    }
    EncodePassword(m_newPassword);
    StoreWorldPassword(m_worldName, m_newPassword, m_switcherKey);
    CopyWorldKeys(worldKey, m_gameKey, CString(kGameWorldFile));
    return true;
}

// The world list's selection: asks for the world's password unless none is needed (the game's own world, or the
// password typed already opens it: the note says so instead), and allows Remove unless the world is the game's own
// or has no password.
// 0x004064e0
void CWorldSwitcherDlg::OnSelchangeWorld()
{
    UpdateData(TRUE);
    int curSel = m_worldCombo.GetCurSel();
    if (curSel == CB_ERR) {
        m_selectedWorld.Empty();
        if (CWnd* removeBtn = GetDlgItem(IDC_REMOVE))
            removeBtn->EnableWindow(FALSE);
        return;
    }
    CString world;
    m_worldCombo.GetLBText(curSel, world);
    m_selectedWorld = world;
    m_passwordEdit.ShowWindow(SW_SHOWNORMAL);
    m_passwordLabelCtrl.ShowWindow(SW_SHOWNORMAL);
    m_noPasswordNote.ShowWindow(SW_HIDE);
    if (CWnd* removeBtn = GetDlgItem(IDC_REMOVE))
        removeBtn->EnableWindow(TRUE);
    m_worldCombo.GetWindowText(m_worldText);
    char worldKey[KEY_LENGTH];
    // FIXED (was ORIGINAL BUG): use bounded _snprintf instead of unbounded strcat into worldKey
    _snprintf(worldKey, sizeof(worldKey), "%s\\%s", m_switcherKey, (LPCSTR)world);
    worldKey[sizeof(worldKey) - 1] = '\0';
    // FIXED (was ORIGINAL QUIRK): reset m_noPasswordSet so selecting the game's own world does not retain a stale flag
    m_noPasswordSet = false;
    if (_stricmp(world, kGameWorldFile) == 0 || CheckPassword(m_password, worldKey)) {
        m_passwordEdit.ShowWindow(SW_HIDE);
        m_passwordLabelCtrl.ShowWindow(SW_HIDE);
        m_noPasswordNote.ShowWindow(SW_SHOWNORMAL);
        CString note;
        AfxFormatString1(note, IDS_NO_PASSWORD_NEEDED, world);
        m_noPasswordNote.SetWindowText(note);
    }
    if (m_noPasswordSet || _stricmp(world, kGameWorldFile) == 0) {
        if (CWnd* removeBtn = GetDlgItem(IDC_REMOVE))
            removeBtn->EnableWindow(FALSE);
    }
}

// The "protect this world with a password?" check box: enables or disables the two password boxes and their labels.
// 0x00406740
void CWorldSwitcherDlg::OnPasswordCheck()
{
    UpdateData(TRUE);
    if (m_usePassword) {
        m_newPasswordLabelCtrl.EnableWindow(TRUE);
        m_newPasswordEdit.EnableWindow(TRUE);
        m_passwordEdit.EnableWindow(TRUE);
        m_passwordLabelCtrl.EnableWindow(TRUE);
    } else {
        m_newPasswordLabelCtrl.EnableWindow(FALSE);
        m_newPasswordEdit.EnableWindow(FALSE);
        m_passwordEdit.EnableWindow(FALSE);
        m_passwordLabelCtrl.EnableWindow(FALSE);
    }
}

// "Remove": with the right password, deletes the world's files, its keys (under both roots) and its world file,
// clears the game's current world and lists the worlds again.
// 0x00407050
void CWorldSwitcherDlg::OnRemove()
{
    UpdateData(TRUE);
    m_worldCombo.GetWindowText(m_worldText);
    CString worldKey(m_switcherKey);
    worldKey += "\\" + m_worldText;
    char key[KEY_LENGTH];
    // FIXED (was ORIGINAL BUG): use bounded lstrcpynA instead of unbounded strcpy into key
    lstrcpynA(key, (LPCSTR)worldKey, sizeof(key));
    if (!CheckPassword(m_password, key)) {
        AfxMessageBox(IDS_WRONG_PASSWORD);
    } else {
        DeleteWorldFiles(worldKey, m_worldText);
        RegDeleteKey(HKEY_CURRENT_USER, key);
        RegDeleteKey(HKEY_LOCAL_MACHINE, key);
        // FIXED (was ORIGINAL QUIRK): build from m_gameKey instead of spelling out the game key again
        CString currentWorldKey(m_gameKey);
        currentWorldKey += "\\";
        currentWorldKey += kCurrentWorld;
        char valueName[] = "Name";
        char noWorld[] = "";
        SetStringValue((LPCSTR)currentWorldKey, valueName, noWorld, HKEY_CURRENT_USER);
        CString worldFile(m_mainDirectory);
        worldFile += m_worldText;
        DeleteFile(worldFile);
        UpdateData(FALSE);
        FillWorldList();
    }
}

// Called when a world directory cannot be removed; does nothing (an empty body the linker folded with
// CSplashDlg::OnOK's at 0x00403170, so no row of its own).
void CWorldSwitcherDlg::OnRemoveFailed()
{
}
