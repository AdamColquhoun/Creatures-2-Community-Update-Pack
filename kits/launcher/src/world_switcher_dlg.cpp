// Launcher.exe World Switcher dialog: keeps a registry copy of the game's settings per world (under
// "SOFTWARE\CyberLife Technology\World Switcher"), with optional scrambled passwords, and swaps the chosen world's
// copy into the game's key. Class declaration: src/world_switcher_dlg.h. Expanded from BEGIN_MESSAGE_MAP(CWorldSwitcherDlg, CDialog) (MFC 4.2, _AFXDLL).
// Identical-code folding: _GetBaseMessageMap is CSplashDlg::_GetBaseMessageMap (0x00402ec0, &CDialog::messageMap); the
// map references that function, so this unit keeps a copy of it without a row (the row is CSplashDlg's).
// Compiler-generated, not reconstructed as source: 0x00403580 scalar deleting destructor; for g_registryFunctions
// (defined below) the static initialisers 0x004031a0 / 0x004031b0 and the exit destructor 0x00403240.
#include <windows.h>
#include <stdlib.h>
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
    // ORIGINAL BUG: the key CreateKey opens is never closed (one handle leaked per query)
    return RegQueryValueEx(CreateKey(path, root), name, NULL, type, data, size);
}

// Writes the string value name of the key path (created under root if missing).
// 0x004050d0
LONG CWorldSwitcherDlg::SetStringValue(LPCSTR path, LPCSTR name, LPCSTR value, HKEY root)
{
    HKEY key;
    DWORD disposition;
    // ORIGINAL BUG: the create's result is not checked: on failure the key written to (and closed) is whatever key holds
    RegCreateKeyEx(root, path, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &key, &disposition);
    LONG result = RegSetValueEx(key, name, 0, REG_SZ, (const BYTE*)value, strlen(value) + 1);
    RegCloseKey(key);
    return result;
}

// Makes sure the key path exists under HKEY_CURRENT_USER.
// 0x00405140
void CWorldSwitcherDlg::CreateUserKey(LPCSTR path)
{
    HKEY key;
    DWORD disposition;
    // ORIGINAL BUG: the create's result is not checked (on failure whatever key holds is closed)
    RegCreateKeyEx(HKEY_CURRENT_USER, path, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &key,
                   &disposition);
    RegCloseKey(key);
}

// Opens (creating it if missing) the key path under root; the caller closes it.
// 0x00405180
HKEY CWorldSwitcherDlg::CreateKey(LPCSTR path, HKEY root)
{
    HKEY key;
    DWORD disposition;
    // ORIGINAL BUG: the create's result is not checked: on failure the caller gets whatever key holds
    RegCreateKeyEx(root, path, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &key, &disposition);
    return key;
}

// Copies the values and, recursively, the subkeys of from into to.
// 0x00406220
void CWorldSwitcherDlg::CopyKey(HKEY from, HKEY to)
{
    char className[MAX_PATH];
    DWORD classLength = MAX_PATH;
    DWORD subKeyCount, maxSubKeyLength, valueCount, maxValueNameLength;
    DWORD maxValueLength = 0;
    // ORIGINAL BUG: the result is not checked: on failure the lengths used below are whatever the stack held
    RegQueryInfoKey(from, className, &classLength, NULL, &subKeyCount, &maxSubKeyLength, NULL, &valueCount,
                    &maxValueNameLength, &maxValueLength, NULL, NULL);
    CopyValues(from, to, maxValueNameLength, maxValueLength);

    char* name = new char[maxSubKeyLength + 1];
    char message[200];
    DWORD index = 0;
    LONG status;
    do {
        DWORD nameLength = maxSubKeyLength + 1;
        status = RegEnumKeyEx(from, index, name, &nameLength, NULL, NULL, NULL, NULL);
        // ORIGINAL QUIRK: the status is formatted into a message that is never shown (left over from debugging)
        FormatMessage(FORMAT_MESSAGE_FROM_SYSTEM, NULL, status, 0, message, sizeof message, NULL);
        if (status == ERROR_SUCCESS || status == ERROR_MORE_DATA) {
            HKEY source, target;
            DWORD disposition;
            // ORIGINAL BUG: source stays open when the create fails
            if (RegOpenKeyEx(from, name, 0, KEY_ALL_ACCESS, &source) == ERROR_SUCCESS &&
                RegCreateKeyEx(to, name, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &target,
                               &disposition) == ERROR_SUCCESS) {
                CopyKey(source, target);
                RegCloseKey(source);
                RegCloseKey(target);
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
    BYTE* data = new BYTE[maxDataLength + 1];
    char* name = new char[maxNameLength + 1];
    BYTE value[MAX_PATH];
    char message[200];
    DWORD index = 0;
    DWORD type;
    LONG status;
    do {
        DWORD nameLength = maxNameLength + 1;
        DWORD dataLength = maxDataLength + 1;
        DWORD valueSize = sizeof value;
        status = RegEnumValue(from, index, name, &nameLength, NULL, &type, data, &dataLength);
        // ORIGINAL QUIRK: the statuses are formatted into messages that are never shown (left over from debugging)
        FormatMessage(FORMAT_MESSAGE_FROM_SYSTEM, NULL, status, 0, message, sizeof message, NULL);
        if (status == ERROR_SUCCESS) {
            // ORIGINAL BUG: the value is read again into a MAX_PATH buffer, ignoring the data just enumerated: a value
            // longer than 260 bytes is not copied
            LONG queried = RegQueryValueEx(from, name, NULL, &type, value, &valueSize);
            FormatMessage(FORMAT_MESSAGE_FROM_SYSTEM, NULL, queried, 0, message, sizeof message, NULL);
            if (queried == ERROR_SUCCESS)
                RegSetValueEx(to, name, 0, type, value, valueSize);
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
    // ORIGINAL QUIRK: both keys are closed even when CreateKey returned NULL
    RegCloseKey(from);
    RegCloseKey(to);

    to = CreateKey(toKey, HKEY_LOCAL_MACHINE);
    from = CreateKey(fromKey, HKEY_LOCAL_MACHINE);
    if (from != NULL && to != NULL)
        CopyKey(from, to);
    RegCloseKey(from);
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
    HKEY key;
    if (RegOpenKeyEx(root, path.GetBuffer(20), 0, KEY_ALL_ACCESS, &key) == ERROR_SUCCESS) {
        // ORIGINAL QUIRK: the buffer is released only when the key exists
        path.ReleaseBuffer(-1);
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
    HKEY key;
    DWORD disposition;
    // ORIGINAL BUG: the create's result is not checked: on failure disposition is uninitialised (and key is closed)
    RegCreateKeyEx(HKEY_CURRENT_USER, worldKey, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &key,
                   &disposition);
    if (disposition != REG_CREATED_NEW_KEY && !fromDefaults) {
        registered = false;
    } else {
        CString file(worldFile);
        if (!fromDefaults) {
            char multipleWorlds[KEY_LENGTH], currentWorld[KEY_LENGTH];
            strcpy(multipleWorlds, m_gameKey);
            strcat(multipleWorlds, "\\");
            strcat(multipleWorlds, kMultipleWorlds);
            strcpy(currentWorld, m_gameKey);
            strcat(currentWorld, "\\");
            strcat(currentWorld, kCurrentWorld);
            CreateUserKey(multipleWorlds);
            CreateUserKey(currentWorld);

            char name[VALUE_NAME_LENGTH];
            char value[VALUE_LENGTH] = "";
            strcpy(name, "Value");
            SetStringValue(multipleWorlds, name, value, HKEY_CURRENT_USER);
            strcpy(name, "Name");
            strcpy(value, worldFile);
            SetStringValue(currentWorld, name, value, HKEY_CURRENT_USER);
            CopyWorldKeys(m_gameKey, worldKey, file);

            char defaultInfo[KEY_LENGTH];
            strcpy(defaultInfo, m_switcherKey);
            strcat(defaultInfo, "\\");
            strcat(defaultInfo, kDefaultInfo);
            // ORIGINAL BUG: the template's key is built but not used: the game's settings are copied a second time
            CopyWorldKeys(m_gameKey, worldKey, file);
            DeleteWorldSettings("");
        } else {
            char defaultInfo[KEY_LENGTH];
            strcpy(defaultInfo, m_switcherKey);
            strcat(defaultInfo, "\\");
            strcat(defaultInfo, kDefaultInfo);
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

    // ORIGINAL QUIRK: none of the four buffers taken below is released
    strcpy(name, "Name");
    strcpy(value, worldName);
    SetStringValue(currentWorldKey.GetBuffer(20), name, value, HKEY_CURRENT_USER);

    CString check;
    check.Format("%d", rand());
    EncodePassword(check);
    strcpy(name, "Value");
    strcpy(value, check);
    SetStringValue(multipleWorldsKey.GetBuffer(20), name, value, HKEY_CURRENT_USER);

    strcpy(value, encodedPassword);
    strcpy(name, "Number");
    SetStringValue(controlSwitchKey.GetBuffer(20), name, value, HKEY_CURRENT_USER);
    strcpy(name, "Limit");
    SetStringValue(versionKey.GetBuffer(20), name, value, HKEY_LOCAL_MACHINE);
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
    strcpy(name, "Limit");
    QueryValue((BYTE*)limit, &size, name, versionKey.GetBuffer(20), &type, HKEY_LOCAL_MACHINE);
    CString storedPassword(limit);
    if (storedPassword.IsEmpty()) {
        m_noPasswordSet = true;
        return false;
    }

    CString controlSwitchKey(worldKey);
    controlSwitchKey += "\\1.0\\Initialisation\\Control Switch";
    strcpy(name, "Number");
    // ORIGINAL BUG: size is not reset: it holds the length the first query returned, so a longer copy is not read
    QueryValue((BYTE*)number, &size, name, controlSwitchKey.GetBuffer(20), &type, HKEY_CURRENT_USER);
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
    strcpy(path, worldKey);
    strcat(path, "\\1.0");
    // ORIGINAL BUG: a file name shorter than its extension gives a negative length
    CString worldName(worldFile.GetBufferSetLength(worldFile.GetLength() - FILE_EXTENSION_LENGTH));
    char valueName[VALUE_NAME_LENGTH];
    strcpy(valueName, kHistoryDirectory);
    // ORIGINAL QUIRK: the query's result is not checked (on failure the empty directory is used)
    QueryValue((BYTE*)historyDirectory, &size, valueName, path, &type, HKEY_LOCAL_MACHINE);

    char parentDirectory[KEY_LENGTH];
    strcpy(parentDirectory, historyDirectory);
    strcat(historyDirectory, worldName);
    strcat(historyDirectory, "\\");
    SetStringValue(path, valueName, historyDirectory, HKEY_LOCAL_MACHINE);
    CreateDirectoryEx(parentDirectory, historyDirectory, NULL);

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
    strcpy(path, worldKey);
    strcat(path, "\\1.0");
    CString fileName(worldFile);
    // ORIGINAL BUG: a file name shorter than its extension gives a negative length
    CString worldName(worldFile.GetBufferSetLength(worldFile.GetLength() - FILE_EXTENSION_LENGTH));
    char valueName[VALUE_NAME_LENGTH];
    strcpy(valueName, kHistoryDirectory);
    QueryValue((BYTE*)historyDirectory, &size, valueName, path, &type, HKEY_LOCAL_MACHINE);

    DeleteFiles(historyDirectory, "GameLog");
    DeleteFiles(historyDirectory, "Photo_*.*");
    DeleteFiles(historyDirectory, "CR_*.*");
    if (!RemoveDirectory(historyDirectory))
        OnRemoveFailed();

    // ORIGINAL QUIRK: the two parent directories are built and never used
    CString tempDirectory(m_mainDirectory);
    tempDirectory += kTempBackupDirectory;
    CString backupDirectory(m_mainDirectory);
    backupDirectory += kBackupDirectory;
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
    strcpy(worldKey, m_switcherKey);
    strcat(worldKey, "\\");
    strcat(worldKey, kGameWorldFile);
    if (RegisterWorld(worldKey, kGameWorldFile, false) != TRUE)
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
        // ORIGINAL QUIRK: the buffer is not released
        CopyWorldKeys(m_gameKey, defaultInfo.GetBuffer(20), worldFile);
    }
}

// Builds the switcher's and the game's keys and reads the game's main directory.
// 0x00403cf0
void CWorldSwitcherDlg::InitRegistryKeys()
{
    strcpy(m_switcherKey, "SOFTWARE\\");
    strcat(m_switcherKey, kCompany);
    strcat(m_switcherKey, "\\");
    strcat(m_switcherKey, kSwitcherName);
    strcpy(m_gameKey, "SOFTWARE\\");
    strcat(m_gameKey, kCompany);
    strcat(m_gameKey, "\\");
    strcat(m_gameKey, kProduct);
    CRegistry registry(kCompany, kProduct, kVersion);
    registry.Query(TRUE, kMainDirectoryValue, (BYTE*)m_mainDirectory, MAX_PATH);
}

// Saves the game's settings into the key of the world the game last ran (its "Current World" name), or deletes that
// key when the world's file is gone; then clears the applets' per-world settings.
// 0x00404300
void CWorldSwitcherDlg::SaveCurrentWorld()
{
    char currentWorldKey[KEY_LENGTH];
    strcpy(currentWorldKey, m_gameKey);
    // ORIGINAL BUG: the game key's handle is never closed
    CreateKey(m_gameKey, HKEY_CURRENT_USER);
    strcat(currentWorldKey, "\\");
    strcat(currentWorldKey, kCurrentWorld);

    char worldKey[KEY_LENGTH];
    strcpy(worldKey, m_switcherKey);
    strcat(worldKey, "\\");
    char value[VALUE_LENGTH] = "";
    DWORD size = VALUE_LENGTH;
    DWORD type;
    char name[VALUE_NAME_LENGTH];
    strcpy(name, "Name");
    // ORIGINAL QUIRK: the query's result is not checked (on failure the world's name is empty)
    QueryValue((BYTE*)value, &size, name, currentWorldKey, &type, HKEY_CURRENT_USER);
    // ORIGINAL BUG: a name longer than the room left after the switcher key overflows worldKey
    strcat(worldKey, value);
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
    GetDlgItem(IDC_REMOVE)->EnableWindow(FALSE);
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
    char mainDirectory[MAX_PATH];
    // ORIGINAL BUG: the query's result is not checked: on failure mainDirectory is uninitialised
    registry.Query(TRUE, kMainDirectoryValue, (BYTE*)mainDirectory, MAX_PATH);
    directory = mainDirectory;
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
    if (GetLastError() != ERROR_NO_MORE_FILES) {
        char buffer[MESSAGE_LENGTH];
        // ORIGINAL BUG: the search handle is not closed, and the message's %1 (the path) gets no argument
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_NO_WORLD_FILES));
    }
    FindClose(find);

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
    char directory[MAX_PATH];
    // ORIGINAL BUG: the query's result is not checked: on failure directory is uninitialised
    registry.Query(TRUE, kAppletDataDirectoryValue, (BYTE*)directory, MAX_PATH);
    CString path(directory);
    path += kWallpaperFile;
    m_image.LoadBmp(path);
    m_image.Tint(0, 0, m_image.info->bmiHeader.biWidth, abs(m_image.info->bmiHeader.biHeight),
                 GetSysColor(COLOR_3DFACE));
    return 0;
}

// ---- the handlers: background, OK, the world list, the password check box and Remove

static const char kStartingWorldName[] = "Eden.sfc";  // the game's starting world, copied for a new world
static const char kGameCurrentWorldKey[] = "SOFTWARE\\CyberLife Technology\\Creatures 2\\Current World";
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
    if (m_image.hBitmap == NULL)
        return FALSE;
    memDC.CreateCompatibleDC(pDC);
    CBitmap* oldBitmap = memDC.SelectObject(CBitmap::FromHandle(m_image.hBitmap));
    CRect client;
    GetClientRect(&client);
    const int tileWidth = m_image.info->bmiHeader.biWidth;
    const int tileHeight = abs(m_image.info->bmiHeader.biHeight);  // negative for a top-down DIB
    // ORIGINAL BUG: a picture 0 pixels high (or wide) never advances y (x), so these loops never end
    for (int y = 0; y < client.Height(); y += tileHeight)
        for (int x = 0; x < client.Width(); x += tileWidth)
            pDC->BitBlt(x, y, tileWidth, tileHeight, &memDC, 0, 0, SRCCOPY);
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
    strcpy(worldKey, m_switcherKey);
    strcat(worldKey, "\\");
    // ORIGINAL BUG: a name longer than the room left overflows worldKey
    strcat(worldKey, m_worldText);
    bool isNew;
    {
        CString key(worldKey);
        isNew = !KeyExists(key, HKEY_CURRENT_USER);
    }
    if (isNew) {
        RegisterWorld(worldKey, m_worldText.GetBuffer(20), true);
        m_worldText.ReleaseBuffer();
        CString message;
        if (_stricmp(m_worldText, kGameWorldFile) != 0) {
            if (m_password.IsEmpty()) {
                AfxFormatString1(message, IDS_NO_PASSWORD_CREATED, m_worldText);
                AfxMessageBox(message);
                // ORIGINAL BUG: rand() % 10 can be 9, one past the nine names
                m_password = g_registryFunctions[rand() % 10];
            } else {
                AfxFormatString2(message, IDS_PASSWORD_ADOPTED, m_worldText, m_password);
                AfxMessageBox(message);
            }
        }
        EncodePassword(m_password);
        StoreWorldPassword(m_worldText, m_password, m_switcherKey);
        DecodePassword(m_password);
    } else {
        // ORIGINAL QUIRK: releases a buffer it never took
        m_worldText.ReleaseBuffer();
    }

    if (_stricmp(m_worldText, kGameWorldFile) == 0) {
        // ORIGINAL BUG: rand() % 10 can be 9, one past the nine names
        m_password = g_registryFunctions[rand() % 10];
    } else {
        char key[KEY_LENGTH];
        strcpy(key, worldKey);
        if (!CheckPassword(m_password, key)) {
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
    // ORIGINAL QUIRK: the extension test is case-sensitive, so "Name.SFC" becomes "Name.SFC.sfc"
    if (strcmp(m_worldName.Right(FILE_EXTENSION_LENGTH), kWorldFileExtension) != 0)
        m_worldName += kWorldFileExtension;
    char worldKey[KEY_LENGTH];
    strcpy(worldKey, m_switcherKey);
    strcat(worldKey, "\\");
    // ORIGINAL BUG: a name longer than the room left overflows worldKey
    strcat(worldKey, m_worldName);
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
        // ORIGINAL QUIRK: both refusals delete the world's key, which does not exist yet
        if (m_newPassword.IsEmpty() || m_password.IsEmpty()) {
            CString message;
            message.LoadString(IDS_ENTER_NAME_AND_PASSWORDS);
            AfxMessageBox(message);
            RegDeleteKey(HKEY_CURRENT_USER, worldKey);
            return false;
        }
        if (strcmp(m_newPassword, m_password) != 0) {
            CString message;
            message.LoadString(IDS_PASSWORDS_DIFFER);
            AfxMessageBox(message);
            RegDeleteKey(HKEY_CURRENT_USER, worldKey);
            return false;
        }
    }

    char defaultInfo[KEY_LENGTH];
    strcpy(defaultInfo, m_switcherKey);
    strcat(defaultInfo, "\\");
    strcat(defaultInfo, kDefaultInfo);
    CopyWorldKeys(defaultInfo, worldKey, m_worldName);
    DeleteWorldSettings("");
    DeleteWorldSettings(worldKey);

    CString startingWorld(m_mainDirectory);
    startingWorld += kStartingWorldName;
    CString worldFile(m_mainDirectory);
    worldFile += m_worldName;
    CopyFile(startingWorld, worldFile, FALSE);
    if (m_newPassword.IsEmpty()) {
        // ORIGINAL BUG: rand() % 10 can be 9, one past the nine names
        m_newPassword = g_registryFunctions[rand() % 10];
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
    CString world;
    m_worldCombo.GetLBText(m_worldCombo.GetCurSel(), world);
    m_selectedWorld = world;
    m_passwordEdit.ShowWindow(SW_SHOWNORMAL);
    m_passwordLabelCtrl.ShowWindow(SW_SHOWNORMAL);
    m_noPasswordNote.ShowWindow(SW_HIDE);
    GetDlgItem(IDC_REMOVE)->EnableWindow(TRUE);
    m_worldCombo.GetWindowText(m_worldText);
    char worldKey[KEY_LENGTH];
    strcpy(worldKey, m_switcherKey);
    strcat(worldKey, "\\");
    // ORIGINAL BUG: a name longer than the room left overflows worldKey
    strcat(worldKey, world);
    if (_stricmp(world, kGameWorldFile) == 0 || CheckPassword(m_password, worldKey) == true) {
        m_passwordEdit.ShowWindow(SW_HIDE);
        m_passwordLabelCtrl.ShowWindow(SW_HIDE);
        m_noPasswordNote.ShowWindow(SW_SHOWNORMAL);
        CString note;
        AfxFormatString1(note, IDS_NO_PASSWORD_NEEDED, world);
        m_noPasswordNote.SetWindowText(note);
    }
    // ORIGINAL QUIRK: for the game's own world m_noPasswordSet is the previous check's (CheckPassword is not called)
    if (m_noPasswordSet || _stricmp(world, kGameWorldFile) == 0)
        GetDlgItem(IDC_REMOVE)->EnableWindow(FALSE);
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
    // ORIGINAL BUG: a key longer than the buffer overflows it
    strcpy(key, worldKey);
    if (!CheckPassword(m_password, key)) {
        AfxMessageBox(IDS_WRONG_PASSWORD);
    } else {
        DeleteWorldFiles(worldKey, m_worldText);
        RegDeleteKey(HKEY_CURRENT_USER, key);
        RegDeleteKey(HKEY_LOCAL_MACHINE, key);
        // ORIGINAL QUIRK: the game's key is spelt out here instead of built in m_gameKey
        CString currentWorldKey(kGameCurrentWorldKey);
        char valueName[] = "Name";
        char noWorld[] = "";
        SetStringValue(currentWorldKey.GetBuffer(20), valueName, noWorld, HKEY_CURRENT_USER);
        currentWorldKey.ReleaseBuffer();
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
