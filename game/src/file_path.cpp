// Creatures2.exe file name helpers and utilities: data file names and lookup (with the CD as a fallback), the file
// dialog, the typed-key queue, the typed-text target and the category names. Declarations: src/file_path.h.
// Compiler-generated, not reconstructed as source: 0x004206d0 the CSFCFileDialog destructor (shared; ~CFileDialog
// inlined).
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <mbstring.h>
#include "file_path.h"
#include "registry.h"
#include "sfc_file_dialog.h"
#include "object.h"

// RE_HOOK(FindDataFile, 0x00420230)
// RE_HOOK(StripSpacesBeforeExtension, 0x004203f0)
// RE_HOOK(AskFileName, 0x00420500)
// RE_HOOK(ByteToFloat, 0x00420720)
// RE_HOOK(FloatToByte, 0x00420740)
// RE_HOOK(KeyAvailable, 0x00420750)
// RE_HOOK(GetKey, 0x00420770)
// RE_HOOK(QueueKey, 0x004207a0)
// RE_HOOK(SetHelpTarget, 0x004207d0)
// RE_HOOK(ClearHelpTarget, 0x00420800)
// RE_HOOK(HandleTypedKey, 0x00420840)
// RE_HOOK(GetCategoryName, 0x00420980)
// RE_HOOK(FindLanguageFile, 0x004209b0)

// The key queue is a ring of 16 characters: QueueKey writes at g_keyHead, GetKey reads at g_keyTail, and the queue is
// empty when they meet. One slot always stays unused, so it holds at most 15 keys.
char g_keyBuffer[16];                // 0x004799f8
char* g_keyHead = g_keyBuffer;       // 0x0047179c
char* g_keyTail = g_keyBuffer;       // 0x004717a0
Object* g_helpTarget;                // 0x00479a08
char g_helpText[0x50];               // 0x00479a0c
char g_dataFilePath[0x80];           // 0x00479a5c
int g_helpLength;                    // 0x00479be8
int g_helpMaxLength = 0x24;          // 0x00471794 36 characters by default
BYTE g_helpFlags = 0xef;             // 0x00471798 by default everything except the general punctuation (0x10)
// The names of the 40 object categories, as "name (number)". ORIGINAL QUIRK: categories 30 and 34 are both "comp".
const char* g_categoryNames[40] = {  // 0x004717a4
    "me (0)", "you (1)", "button (2)", "thing (3)", "plant (4)", "egg (5)", "food (6)", "drink (7)",
    "dispensor (8)", "instrument (9)", "simp (10)", "detritus (11)", "soother (12)", "toy (13)", "cloud (14)",
    "badplant (15)", "nest (16)", "badbug (17)", "bug (18)", "badcritter (19)", "critter (20)", "seed (21)",
    "leaf (22)", "root (23)", "flower (24)", "fruit (25)", "mover (26)", "lift (27)", "computer (28)",
    "mediabox (29)", "comp (30)", "leftright (31)", "incubator (32)", "teleporter (33)", "comp (34)",
    "machine (35)", "norn (36)", "gren (37)", "ettn (38)", "shee (39)"};
char g_categoryNameBuffer[16];       // 0x00479bf4

// g_helpFlags: the characters HandleTypedKey accepts
static const BYTE HELP_LETTERS = 0x01;
static const BYTE HELP_SPACE = 0x02;        // ' ' and '_'
static const BYTE HELP_QUESTION = 0x04;
static const BYTE HELP_EXCLAMATION = 0x08;
static const BYTE HELP_PUNCTUATION = 0x10;
static const BYTE HELP_DIGITS = 0x20;
static const BYTE HELP_DASH = 0x40;
static const BYTE HELP_ACCENTED = 0x80;

// AskFileName's dialog flags: OFN_NONETWORKBUTTON | OFN_NOCHANGEDIR | OFN_OVERWRITEPROMPT (+ OFN_HIDEREADONLY to save)
static const DWORD OPEN_FLAGS = 0x2000a;
static const DWORD SAVE_FLAGS = 0x2000e;
static const int PATH_LIMIT = 0x100;        // longer chosen paths are refused
static const UINT IDS_INSERT_CD = 0xef14;      // string resource: insert the Creatures 2 CD
static const UINT IDS_PATH_TOO_LONG = 0xef18;  // string resource: the path is too long

// Builds the full name of a data file from its four-character name, its extension and its folder (see file_path.h).
// The result lives in a shared static buffer, so it is only valid until the next call.
// 0x00420160
char* __cdecl MakeFilePath(unsigned int name, const char* ext, int dir)
{
    const int kDirTableOffset = 0x120;
    const int kDirEntrySize = 0x104;
    const int kDirCount = 10;
    const size_t kFilePathSize = MAX_PATH;

    *(unsigned int*)g_fileName = name;  // the four name characters over "####"
    for (int i = 0; i < 3; ++i)
        g_fileName[5 + i] = (ext != NULL && ext[i] != '\0') ? ext[i] : '\0';  // after the '.' at index 4
    g_fileName[8] = '\0';
    if (dir < 0 || dir >= kDirCount || g_app == NULL) {
        g_filePath[0] = '\0';
    } else {
        lstrcpynA(g_filePath, (const char*)(g_app + kDirTableOffset + dir * kDirEntrySize), (int)kFilePathSize);
    }
    size_t len = strlen(g_filePath);
    if (len < kFilePathSize) {
        lstrcpynA(g_filePath + len, g_fileName, (int)(kFilePathSize - len));
    }
    lstrcpynA(g_lastFilePath, g_filePath, (int)kFilePathSize);
    return g_filePath;
}

// Finds a data file: first at `path` itself, then (unless `quiet`) on the game CD, asking the player to insert it.
// Returns the path found (in the static g_dataFilePath) or NULL.
// 0x00420230
char* __cdecl FindDataFile(const char* path, int quiet)
{
    if (path == NULL) {
        return NULL;
    }
    char drive[64];
    CFileStatus status;
    lstrcpynA(g_dataFilePath, path, sizeof(g_dataFilePath));
    if (!CFile::GetStatus(g_dataFilePath, status)) {
        if (quiet)
            return NULL;
        g_registry.GetString(TRUE, "CD Drive", drive, 0x20, "D:");  // (a 0x20 byte limit for the 64 byte buffer)
        drive[sizeof(drive) - 1] = '\0';
        size_t driveLen = strlen(drive);
        if (driveLen + 2 <= sizeof(drive)) {
            drive[driveLen] = '\\';
            drive[driveLen + 1] = '\0';
        }
        _snprintf(g_dataFilePath, sizeof(g_dataFilePath), "%sGenetics", drive);
        g_dataFilePath[sizeof(g_dataFilePath) - 1] = '\0';
        // the CD is recognised by its Genetics folder; keep asking until it is there or the player cancels
        while (!CFile::GetStatus(g_dataFilePath, status)) {
            if (AfxMessageBox(IDS_INSERT_CD, MB_RETRYCANCEL | MB_ICONEXCLAMATION, (UINT)-1) == IDCANCEL)
                return NULL;
        }
        const char* relPath = (path[0] != '\0' && path[1] == ':' && path[2] != '\0') ? path + 3 : path;
        _snprintf(g_dataFilePath, sizeof(g_dataFilePath), "%s%s", drive, relPath);  // the same path on the CD, without "X:\" first
        g_dataFilePath[sizeof(g_dataFilePath) - 1] = '\0';
        if (!CFile::GetStatus(g_dataFilePath, status))
            return NULL;
    }
    return g_dataFilePath;
}

// Removes the spaces just before a file name's extension ("a  .txt" becomes "a.txt"), as typed into the file dialog.
// LOGIC NOTE: with no dot at all, Find returns -1, so nothing is copied first and it is the spaces at the very end
// of the name that are removed.
// 0x004203f0
CString __cdecl StripSpacesBeforeExtension(CString name)
{
    // Worked on the reversed name: the extension and its dot are copied, then the spaces right before the dot are dropped.
    BOOL skipping = TRUE;
    CString result;
    name.MakeReverse();
    result.Empty();
    const int end = name.Find('.') + 1;
    for (int i = 0; i < end; i++) {
        result += name[i];
    }
    for (int pos = end; pos < name.GetLength(); pos++) {
        char c = name[pos];
        if (!skipping || c != ' ') {
            result += c;
            skipping = FALSE;
        }
    }
    result.MakeReverse();
    // RECONSTRUCTION NOTE: MSVC 5 has no NRVO: it copy-constructs the return value from result (CString #535) and destroys result (#800).
    // A plain `return result;` is elided by clang; returning a copy keeps the original's calls (seen on XP).
    return CString(result);
}

// Shows the open or save file dialog and copies the chosen name into `path`; FALSE when the player cancels.
// Names of 256 characters or more are refused with a message and the dialog is shown again. The caller's `path`
// must hold 256 characters.
// 0x00420500
BOOL __cdecl AskFileName(BOOL open, char* path, LPCSTR filter, LPCSTR ext, LPCSTR title, int* option)
{
    if (path == NULL) {
        return FALSE;
    }
    CSFCFileDialog dialog(open, ext, path, open ? OPEN_FLAGS : SAVE_FLAGS, filter, NULL);
    dialog.m_ofnTitle = title;
    while (dialog.DoModal() == IDOK) {
        CString name = dialog.GetPathName();
        if (name.GetLength() < PATH_LIMIT) {
            name = StripSpacesBeforeExtension(name);
            lstrcpynA(path, (LPCSTR)name, PATH_LIMIT);
            if (option != NULL)
                *option = dialog.m_ofnFlags & OFN_READONLY;  // the "open as read-only" check box
            return TRUE;
        }
        AfxMessageBox(IDS_PATH_TOO_LONG, MB_OK, (UINT)-1);
    }
    return FALSE;
}

// Converts a byte 0-255 to a fraction 0.0-1.0.
// 0x00420720
float __cdecl ByteToFloat(BYTE value)
{
    return (float)(value * (1.0 / 255.0));
}

// Converts a fraction 0.0-1.0 to a byte 0-255, rounding down.
// LOGIC NOTE: values outside 0.0-1.0 are not clamped first.
// 0x00420740
BYTE __cdecl FloatToByte(float value)
{
    return (BYTE)(value * 255.0f);
}

// Reports whether a typed key is waiting.
// 0x00420750
bool __cdecl KeyAvailable()
{
    return g_keyHead != g_keyTail;
}

// Takes the next typed key from the queue (0 when empty). Characters above 127 come out negative (sign-extended).
// 0x00420770
int __cdecl GetKey()
{
    if (g_keyHead == g_keyTail)
        return 0;
    char key = *g_keyTail++;
    if (g_keyTail >= g_keyBuffer + sizeof g_keyBuffer)
        g_keyTail = g_keyBuffer;
    return key;
}

// Adds a typed key to the queue (called from the world view's WM_CHAR handler); the key is dropped if the queue
// is full.
// 0x004207a0
void __cdecl QueueKey(char key)
{
    char* next = g_keyHead + 1;
    if (next >= g_keyBuffer + sizeof g_keyBuffer)
        next = g_keyBuffer;
    if (next != g_keyTail) {
        *g_keyHead = key;
        g_keyHead = next;
    }
}

// Sends typed text to `object` from now on, at most `maxLength` characters of the kinds `flags` allows; clears the
// text typed so far. The hand uses 36 characters and 0xef; the blackboard 24 and 0xc1.
// LOGIC NOTE: maxLength must stay below 80, the size of g_helpText; the callers' values do.
// 0x004207d0
void __cdecl SetHelpTarget(Object* object, int maxLength, BYTE flags)
{
    g_helpTarget = object;
    if (maxLength < 0) {
        maxLength = 0;
    } else if (maxLength >= (int)sizeof(g_helpText)) {
        maxLength = (int)sizeof(g_helpText) - 1;
    }
    g_helpMaxLength = maxLength;
    g_helpLength = 0;
    g_helpText[0] = 0;
    g_helpFlags = flags;
}

// When `object` (for example a blackboard that stops editing) is the current target, typed text goes back to the hand
// (g_pointer) with the default limits.
// 0x00420800
void __cdecl ClearHelpTarget(Object* object)
{
    if (g_helpTarget == object) {
        g_helpTarget = g_pointer;
        g_helpLength = 0;
        g_helpText[0] = 0;
        g_helpMaxLength = 0x24;
        g_helpFlags = 0xef;
    }
}

// HandleTypedKey's test of g_helpFlags (inlined there)
static bool IsAllowedKey(char key)
{
    // FIXED (was ORIGINAL BUG): cast key to BYTE before comparing against 0xa1 / 0xbf and passing to _mbschr,
    // because signed char values can never equal positive 0xa1 / 0xbf.
    BYTE ukey = (BYTE)key;
    return ((g_helpFlags & HELP_LETTERS) && _mbschr((const unsigned char*)"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ", ukey)) ||
           ((g_helpFlags & HELP_SPACE) && (key == ' ' || key == '_')) ||
           ((g_helpFlags & HELP_QUESTION) && key == '?') ||
           ((g_helpFlags & HELP_EXCLAMATION) && key == '!') ||
           ((g_helpFlags & HELP_PUNCTUATION) && _mbschr((const unsigned char*)"?!.,:/\\\x9c$%&*", ukey)) ||
           ((g_helpFlags & HELP_DIGITS) && _mbschr((const unsigned char*)"0123456789", ukey)) ||
           ((g_helpFlags & HELP_DASH) && key == '-') ||
           ((g_helpFlags & HELP_ACCENTED) && (ukey == 0xa1 || ukey == 0xbf || ukey >= 0xc0));
}

// Handles one typed key, if any: Enter makes the target say the text (SayTyped) and clears it; Backspace deletes
// the last character; an allowed character is added while there is room. The target is then shown the text so far
// (TypeText).
// 0x00420840
void __cdecl HandleTypedKey()
{
    if (!KeyAvailable())
        return;
    char key = (char)GetKey();
    if (g_helpTarget == NULL)
        return;
    if (key == '\r') {
        g_helpTarget->SayTyped(g_helpText);
        g_helpLength = 0;
        g_helpText[0] = '\0';
        return;
    }
    if (key == '\b' && g_helpLength != 0) {
        g_helpLength--;
        g_helpText[g_helpLength] = '\0';
    } else if (g_helpLength < g_helpMaxLength && IsAllowedKey(key)) {
        g_helpText[g_helpLength++] = key;
        g_helpText[g_helpLength] = '\0';
    }
    g_helpTarget->TypeText(g_helpText);
}

// Returns a category's printable name, or "<n>" (in a static buffer) for a number outside 0-39.
// 0x00420980
const char* __cdecl GetCategoryName(int category)
{
    if (category < 0 || category >= (int)(sizeof g_categoryNames / sizeof g_categoryNames[0])) {
        _snprintf(g_categoryNameBuffer, sizeof(g_categoryNameBuffer), "<%d>", category);
        g_categoryNameBuffer[sizeof(g_categoryNameBuffer) - 1] = '\0';
        return g_categoryNameBuffer;
    }
    return g_categoryNames[category];
}

// Finds the translated version of a file for the player's language, trying in turn: the name with the three-letter
// language abbreviation (for example "ENG" or "DEU"), with its first two letters, with those two letters and any
// third one, and finally the name with no language part. `path` receives the name found; FALSE when none exists.
// LOGIC NOTE: when Windows reports no language abbreviation it returns FALSE at once, without trying the plain name.
// 0x004209b0
BOOL __cdecl FindLanguageFile(LPCSTR dir, LPCSTR name, LPCSTR ext, CString* path)
{
    if (dir == NULL || name == NULL || ext == NULL || path == NULL)
        return FALSE;

    CHAR lang[4] = {0};
    WIN32_FIND_DATAA findData;
    HANDLE hFind;

    if (GetLocaleInfoA(LOCALE_USER_DEFAULT, LOCALE_SABBREVLANGNAME, lang, 4) == 0)  // e.g. "ENU" for US English
        return FALSE;

    path->Format("%s%s%c%c%c%s", dir, name, lang[0], lang[1], lang[2], ext);
    hFind = FindFirstFileA((LPCSTR)*path, &findData);
    if (hFind != INVALID_HANDLE_VALUE) {
        FindClose(hFind);
        return TRUE;
    }

    path->Format("%s%s%c%c%s", dir, name, lang[0], lang[1], ext);
    hFind = FindFirstFileA((LPCSTR)*path, &findData);
    if (hFind != INVALID_HANDLE_VALUE) {
        FindClose(hFind);
        return TRUE;
    }

    path->Format("%s%s%c%c?%s", dir, name, lang[0], lang[1], ext);
    hFind = FindFirstFileA((LPCSTR)*path, &findData);
    if (hFind != INVALID_HANDLE_VALUE) {
        FindClose(hFind);
        path->Format("%s%s", dir, findData.cFileName);  // the wildcard matched: use the real file name
        return TRUE;
    }

    path->Format("%s%s%s", dir, name, ext);
    hFind = FindFirstFileA((LPCSTR)*path, &findData);
    if (hFind != INVALID_HANDLE_VALUE) {
        FindClose(hFind);
        return TRUE;
    }

    return FALSE;
}
