// Kit module for Creatures2.exe (only the part reconstructed here). Kits are the separate applet programs on the
// kits toolbar (Owner's Kit, Health Kit, ...). Each one is an OLE automation server; the game starts it on request,
// holds its IDispatch in a KitSlot of the main frame (20 slots), and sends it game events (births, deaths, the selected
// creature changing, ...). The kit list lives in the registry as values Tool0 .. Tool19 of the form
// "name|text|description|image|requirements".
// Declarations: src/kits.h and src/main_frame.h. Related: src/kit_dispatch.cpp, src/kit_slot.cpp, the "tool" and
// "app:" macro commands in src/macro.cpp.
#include <windows.h>
#include <string.h>
#include <shellapi.h>
#include "kits.h"
#include "sfc_app.h"
#include "file_path.h"
#include "registry.h"

// RE_HOOK(AddKit, 0x0045b710)
// RE_HOOK(LoadKits, 0x0045b8c0)
// RE_HOOK(ParseKitEntry, 0x0045bc90)
// RE_HOOK(PackKitEvent, 0x0045bfd0)
// RE_HOOK(OpenKit, 0x0045bd50)
// RE_HOOK(NotifyClients, 0x0045c000)
// RE_HOOK(NotifyKit, 0x0045c120)
// RE_HOOK(CloseKit, 0x0045c230)

class MainFrame;
extern MainFrame* g_mainFrame;  // 0x00481e08 (src/creature.h)

static char s_toolKey[] = "Tool#";            // 0x00474fe8 AddKit's registry key, its digit set per call  // the '#' is overwritten with a digit
static char s_defaultRequirements[] = "127";  // 0x0047502c  // every requirement bit set (see CMainFrame::CanOpenKit)

#define IDS_TOOLS_MENU 0xef28       // "&Tools": the menu the kits are listed in
#define IDP_KIT_NOT_STARTED 0xf3     // the kit's automation server could not be started
#define IDP_KIT_NOT_RESPONDING 0xf4  // a kit stopped answering: it is closed

// The "tool" macro command: adds a new kit to the registry list and reloads the toolbar. Does nothing when there are
// already 20 kits or a kit of the same name is loaded.
// ORIGINAL BUG: the strcpy calls have no length checks. The "tool" command passes a description of up to 435
// characters into the 100-byte m_description, so a long one overruns the rest of the slot (and then the stack).
// ORIGINAL BUG: the new entry is written as a binary KitSlot (0xb8 bytes), but LoadKits reads Tool<n> into a 64-byte
// buffer and parses it as "name|text|..." text. The read fails (the value is too big), so a kit added this way never
// appears. Also, from the 11th kit on the key's digit is ':' ';' ... ('0' + count), names LoadKits never reads ("Tool%d").
// 0x0045b710
void __cdecl AddKit(const char* name, const char* text, const char* description, char image)
{
    KitSlot slot;
    int count;
    g_registry.GetDword(FALSE, "NumTools", (DWORD*)&count, 0);
    if (count >= 20)
        return;
    for (int kit = 0; kit < count; kit++) {
        if (strcmp(((CMainFrame*)g_mainFrame)->m_kits[kit].m_name, name) == 0)
            return;
    }
    s_toolKey[4] = (char)('0' + count);  // '0' + count: only right for counts 0 .. 9
    strcpy(slot.m_name, name);
    strcpy(slot.m_text20, text);
    strcpy(slot.m_description, description);
    slot.m_valuea4 = image;
    slot.m_flag = 0;
    g_registry.SetBinary(FALSE, s_toolKey, (const BYTE*)&slot, sizeof slot);
    g_registry.SetDword(FALSE, "NumTools", count + 1);
    LoadKits();
}

// Builds the kits toolbar and the Tools menu from the registry list Tool0 .. Tool19. Each entry found is parsed into
// its slot of the main frame; the toolbar gets a separator before its 5th and 10th buttons.
// 0x0045b8c0
void __cdecl LoadKits()
{
    KitSlot entry;
    CMenu* menu = CMenu::FromHandle(::GetMenu(((CMainFrame*)g_mainFrame)->m_hWnd));
    // ORIGINAL BUG: if the menu bar has no "&Tools" entry, tools stays NULL and the AppendMenuA calls below crash.
    CMenu* tools = NULL;
    CString title;
    title.LoadString(IDS_TOOLS_MENU);
    for (UINT item = 0; item < (UINT)::GetMenuItemCount(menu->m_hMenu); item++) {
        char text[0x40];
        ::GetMenuStringA(menu->m_hMenu, item, text, 0x3f, MF_BYPOSITION);
        if (strcmp(text, title) == 0) {
            tools = CMenu::FromHandle(::GetSubMenu(menu->m_hMenu, item));
            break;
        }
    }

    // the kit list: registry values Tool0 .. Tool19; the toolbar has a separator before its 5th and 10th button
    // ORIGINAL BUG: buttons has room for 20 ids, but 20 kits plus the two separators need 22. With 19 or 20 kits in the
    // registry the last ids are written past the end of the array.
    UINT buttons[20];
    int count = 0;
    for (int kit = 0; kit < 20; kit++) {
        char name[0x40];
        char value[0x40];
        wsprintfA(name, "Tool%d", kit);
        if (count == 4 || count == 9) {
            buttons[count++] = ID_SEPARATOR;
        }
        if (g_registry.Query(FALSE, name, (BYTE*)value, sizeof value)) {
            // ORIGINAL QUIRK: entry is constructed once and only strcpy'd into, so the bytes after each field's NUL
            // are whatever the stack held (or a longer earlier kit's text) and are copied into m_kits as they are
            ParseKitEntry(value, &entry);
            ((CMainFrame*)g_mainFrame)->m_kits[kit] = entry;
            buttons[count++] = ID_KIT_FIRST + kit;
        }
    }
    g_kitToolBar->SetButtons(buttons, count);

    // the buttons' images and texts, and the Tools menu entries. texts collects the button texts, each ended by '\n'
    // (CFlatToolBar::SetButtonTexts splits them).
    // ORIGINAL QUIRK: texts is never NUL ended, so SetButtonTexts copies stack bytes after the last '\n' up to the first
    // zero. Only one text per button is used, so the extra bytes are ignored.
    char texts[0x500];
    char* text = texts;
    UINT id = ID_KIT_FIRST;
    int button = 0;
    for (int kit = 0; kit < 20; kit++, id++) {
        if (button == 4 || button == 9) {
            g_kitToolBar->SetButtonInfo(button++, ID_SEPARATOR, TBBS_SEPARATOR, 8);
            ::AppendMenuA(tools->m_hMenu, MF_SEPARATOR, 0, NULL);
            kit--;  // this kit again, under the same id
            id--;
            continue;
        }
        KitSlot& slot = ((CMainFrame*)g_mainFrame)->m_kits[kit];
        if (strlen(slot.m_text20) != 0) {
            g_kitToolBar->SetButtonInfo(button++, id, TBBS_BUTTON, (char)slot.m_valuea4 - '0');  // the image field is one digit character
            strcpy(text, slot.m_text20);
            text += strlen(slot.m_text20);
            *text++ = '\n';
            ::AppendMenuA(tools->m_hMenu, MF_STRING, id, slot.m_text20);
        }
    }
    g_kitToolBar->SetButtonTexts(texts);
}

// Splits one registry entry "name|text|description|image|requirements" into a kit slot. The '|' characters are
// replaced by NULs in place; later fields may be left out. The image field is copied as a string into the one-byte
// m_valuea4, so its NUL lands in m_requirements[0].
// ORIGINAL BUG: when the image is given but the requirements are not, that NUL wipes the default "127" just set,
// so the requirements read as "" (0, no restrictions) instead of 127.
// ORIGINAL BUG: an entry with more than four '|' runs past the end of fields[5] and strcpy's into whatever pointer
// follows on the stack.
// 0x0045bc90
void __cdecl ParseKitEntry(char* text, KitSlot* slot)
{
    char* fields[5] = {slot->m_name, slot->m_text20, slot->m_description, (char*)&slot->m_valuea4,
                       slot->m_requirements};
    strcpy(slot->m_requirements, s_defaultRequirements);
    if (text == NULL) {
        return;
    }
    char** field = fields;
    for (;;) {
        char* bar = strchr(text, '|');
        if (bar != NULL) {
            *bar = '\0';
        }
        strcpy(*field++, text);
        if (bar == NULL) {
            return;
        }
        text = bar + 1;
    }
}

// Packs a kit event into one DWORD: kind in the low byte, then event, value, and extra in the high byte.
// 0x0045bfd0
DWORD __cdecl PackKitEvent(UINT kind, UINT event, BYTE value, BYTE extra)
{
    return (DWORD)(BYTE)kind | (DWORD)(BYTE)event << 8 | (DWORD)value << 16 | (DWORD)extra << 24;
}

// Opens a kit. With file NULL: starts the kit of slot `kit` as an automation server (when the game state allows it,
// CMainFrame::CanOpenKit) and sends it event (1, 3, kit). With a file name: runs that program from the main directory
// instead. Shows the wait cursor meanwhile; returns FALSE when the kit could not be started.
// 0x0045bd50
BOOL __cdecl OpenKit(LPCSTR file, int unused, int kit)  // the middle argument is never read
{
    ((SFCApp*)g_app)->DoWaitCursor(1);
    if (file == NULL) {
        if (!((CMainFrame*)g_mainFrame)->CanOpenKit(kit)) {
            return FALSE;
        }
        if (((CMainFrame*)g_mainFrame)->m_kits[kit].m_driver.m_lpDispatch == NULL) {
            COleException e;
            KitSlot& slot = ((CMainFrame*)g_mainFrame)->m_kits[kit];
            if (!slot.m_driver.CreateDispatch(slot.m_name, &e)) {
                ((CMainFrame*)g_mainFrame)->m_kits[kit].m_driver.ReleaseDispatch();
                ((CMainFrame*)g_mainFrame)->m_kits[kit].m_driver.m_lpDispatch = NULL;
                ((SFCApp*)g_app)->DoWaitCursor(-1);
                AfxMessageBox(IDP_KIT_NOT_STARTED, 0, (UINT)-1);
                return FALSE;
            }
            ((CMainFrame*)g_mainFrame)->m_openKits++;
            // LOGIC NOTE: NotifyKit always returns true, so this branch is never taken (see NotifyKit).
            if (!NotifyKit(kit, 1, 3, (BYTE)kit, 0, 0)) {
                CloseKit(kit);
                ((SFCApp*)g_app)->DoWaitCursor(-1);
                AfxMessageBox(IDP_KIT_NOT_RESPONDING, 0, (UINT)-1);
                return FALSE;
            }
        }
        ((SFCApp*)g_app)->DoWaitCursor(-1);
        return TRUE;
    }
    // an external kit: a program in the main directory
    char directory[128];
    char path[128];
    CFileStatus status;
    strcpy(directory, ((SFCApp*)g_app)->m_dirs[0]);
    strcpy(path, directory);
    strcat(path, file);
    if (!CFile::GetStatus(path, status)) {
        ((SFCApp*)g_app)->DoWaitCursor(-1);
        return FALSE;
    }
    ShellExecuteA(((CMainFrame*)g_mainFrame)->m_hWnd, NULL, path, "", directory, SW_SHOW);
    ((SFCApp*)g_app)->DoWaitCursor(-1);
    ((CMainFrame*)g_mainFrame)->m_openKits++;
    return TRUE;
}

// Broadcasts a game event to every open kit (data 0). Each kit gets up to three tries; automation errors are
// swallowed.
// 0x0045c000
void __cdecl NotifyClients(UINT kind, UINT event, BYTE value, BYTE extra)
{
    VARIANT what;
    what.vt = VT_I4;
    what.lVal = PackKitEvent(kind, event, value, extra);
    VARIANT data;
    data.vt = VT_I4;
    data.lVal = 0;
    for (int kit = 0; kit < 20; kit++) {
        if (((CMainFrame*)g_mainFrame)->m_kits[kit].m_driver.m_lpDispatch == NULL) {
            continue;
        }
        // up to three tries; a kit that never answers is closed
        BOOL sent = FALSE;
        int tries = 0;
        while (tries++ < 3 && !sent) {
            try {
                ((CMainFrame*)g_mainFrame)->m_kits[kit].m_driver.Event(&what, &data);
                sent = TRUE;
            } catch (COleException* e) {
            } catch (COleDispatchException* e) {
            }
        }
        // ORIGINAL BUG: tries ends at 2 when the first try works, 3 when the second works and 4 when all three fail.
        // So a kit that answers on its second try is told it is "not responding" and closed, while one that never answers
        // stays open.
        if (tries == 3) {
            AfxMessageBox(IDP_KIT_NOT_RESPONDING, 0, (UINT)-1);
            CloseKit(kit);
        }
    }
}

// Sends one event and its data to one open kit, with the same three-try loop as NotifyClients.
// 0x0045c120
bool __cdecl NotifyKit(int kit, UINT kind, UINT event, BYTE value, BYTE extra, DWORD data)
{
    int error = 0;
    VARIANT what;
    what.vt = VT_I4;
    what.lVal = PackKitEvent(kind, event, value, extra);
    VARIANT argument;
    argument.vt = VT_I4;
    argument.lVal = data;
    if (((CMainFrame*)g_mainFrame)->m_kits[kit].m_driver.m_lpDispatch != NULL) {
        BOOL sent = FALSE;
        int tries = 0;
        while (tries++ < 3 && !sent) {
            try {
                ((CMainFrame*)g_mainFrame)->m_kits[kit].m_driver.Event(&what, &argument);
                sent = TRUE;
            } catch (COleException* e) {
            } catch (COleDispatchException* e) {
            }
        }
        // ORIGINAL BUG: the same off-by-one test as in NotifyClients (closes a kit that answered on its second try).
        if (tries == 3) {
            AfxMessageBox(IDP_KIT_NOT_RESPONDING, 0, (UINT)-1);
            CloseKit(kit);
        }
    }
    // ORIGINAL QUIRK: nothing sets error, so this is always true (0x0045c213: `sete` on the zero kept at [ebp-0x14]);
    // OpenKit's CloseKit / "not responding" branch after NotifyKit is dead code (MSVC kept it, clang drops it)
    return error == 0;
}

// Closes a kit: releases its IDispatch (the applet program may then exit) and counts one fewer open kit. Always TRUE.
// 0x0045c230
BOOL __cdecl CloseKit(int kit)
{
    CMainFrame* frame = (CMainFrame*)g_mainFrame;
    if (frame->m_kits[kit].m_driver.m_lpDispatch != NULL) {
        frame->m_kits[kit].m_driver.ReleaseDispatch();
        frame->m_kits[kit].m_driver.m_lpDispatch = NULL;
        frame->m_openKits--;
    }
    return TRUE;
}
