// Kit module for Creatures2.exe (only the part reconstructed here). Kits are the separate applet programs on the
// kits toolbar (Owner's Kit, Health Kit, ...). Each one is an OLE automation server; the game starts it on request,
// holds its IDispatch in a KitSlot of the main frame (20 slots), and sends it game events (births, deaths, the selected
// creature changing, ...). The kit list lives in the registry as values Tool0 .. Tool19 of the form
// "name|text|description|image|requirements".
// Declarations: src/kits.h and src/main_frame.h. Related: src/kit_dispatch.cpp, src/kit_slot.cpp, the "tool" and
// "app:" macro commands in src/macro.cpp.
#include <windows.h>
#include <stdio.h>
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

static char s_defaultRequirements[] = "127";  // 0x0047502c  // every requirement bit set (see CMainFrame::CanOpenKit)

#define IDS_TOOLS_MENU 0xef28       // "&Tools": the menu the kits are listed in
#define IDP_KIT_NOT_STARTED 0xf3     // the kit's automation server could not be started
#define IDP_KIT_NOT_RESPONDING 0xf4  // a kit stopped answering: it is closed

// The "tool" macro command: adds a new kit to the registry list and reloads the toolbar. Does nothing when there are
// already 20 kits or a kit of the same name is loaded.
// FIXED (was ORIGINAL BUG): copy name/text/description with length limits (lstrcpynA) so long arguments cannot overrun
// KitSlot fields or the stack.
// FIXED (was ORIGINAL BUG): format the registry key with "Tool%d" (so 10..19 work) and store the pipe-delimited text
// format that LoadKits reads instead of a binary KitSlot dump.
// 0x0045b710
void __cdecl AddKit(const char* name, const char* text, const char* description, char image)
{
    if (name == NULL || text == NULL || description == NULL || g_mainFrame == NULL)
        return;
    KitSlot slot;
    DWORD count = 0;
    g_registry.GetDword(FALSE, "NumTools", &count, 0);
    if (count >= 20)
        return;
    for (int kit = 0; kit < (int)count; kit++) {
        if (strcmp(((CMainFrame*)g_mainFrame)->m_kits[kit].m_name, name) == 0)
            return;
    }
    char toolKey[16];
    _snprintf(toolKey, sizeof(toolKey), "Tool%u", (unsigned)count);
    toolKey[sizeof(toolKey) - 1] = '\0';
    lstrcpynA(slot.m_name, name, sizeof(slot.m_name));
    lstrcpynA(slot.m_text20, text, sizeof(slot.m_text20));
    lstrcpynA(slot.m_description, description, sizeof(slot.m_description));
    slot.m_valuea4 = (BYTE)image;
    slot.m_flag = 0;
    char entryText[256];
    _snprintf(entryText, sizeof(entryText), "%s|%s|%s|%c|%s",
              slot.m_name, slot.m_text20, slot.m_description, image ? image : '0', s_defaultRequirements);
    entryText[sizeof(entryText) - 1] = '\0';
    g_registry.SetString(FALSE, toolKey, entryText);
    g_registry.SetDword(FALSE, "NumTools", count + 1);
    LoadKits();
}

// Builds the kits toolbar and the Tools menu from the registry list Tool0 .. Tool19. Each entry found is parsed into
// its slot of the main frame; the toolbar gets a separator before its 5th and 10th buttons.
// 0x0045b8c0
void __cdecl LoadKits()
{
    if (g_mainFrame == NULL || g_kitToolBar == NULL) {
        return;
    }
    CMenu* menu = CMenu::FromHandle(::GetMenu(((CMainFrame*)g_mainFrame)->m_hWnd));
    // FIXED (was ORIGINAL BUG): check menu and tools for NULL before searching or calling AppendMenuA,
    // and check GetMenuItemCount() as a signed int so an error (-1) does not wrap to UINT_MAX.
    CMenu* tools = NULL;
    CString title;
    title.LoadString(IDS_TOOLS_MENU);
    if (menu != NULL) {
        int itemCount = ::GetMenuItemCount(menu->m_hMenu);
        for (int item = 0; item < itemCount; item++) {
            char text[0x40];
            text[0] = '\0';
            ::GetMenuStringA(menu->m_hMenu, (UINT)item, text, sizeof(text), MF_BYPOSITION);
            if (strcmp(text, title) == 0) {
                tools = CMenu::FromHandle(::GetSubMenu(menu->m_hMenu, item));
                break;
            }
        }
    }

    // the kit list: registry values Tool0 .. Tool19; the toolbar has a separator before its 5th and 10th button
    // FIXED (was ORIGINAL BUG): size buttons to 22 (20 kits + 2 separators) so 19-20 kits do not overrun the stack array.
    UINT buttons[22];
    int count = 0;
    for (int kit = 0; kit < 20; kit++) {
        char name[0x40];
        char value[256];
        _snprintf(name, sizeof(name), "Tool%d", kit);
        name[sizeof(name) - 1] = '\0';
        if (count == 4 || count == 9) {
            buttons[count++] = ID_SEPARATOR;
        }
        if (g_registry.Query(FALSE, name, (BYTE*)value, sizeof value)) {
            value[sizeof(value) - 1] = '\0';
            // FIXED (was ORIGINAL QUIRK): use a fresh KitSlot and zero its string buffers in ParseKitEntry so no
            // leftover stack or previous-kit bytes remain after NUL terminators.
            KitSlot entry;
            ParseKitEntry(value, &entry);
            ((CMainFrame*)g_mainFrame)->m_kits[kit] = entry;
            buttons[count++] = ID_KIT_FIRST + kit;
        }
    }
    g_kitToolBar->SetButtons(buttons, count);

    // the buttons' images and texts, and the Tools menu entries. texts collects the button texts, each ended by '\n'
    // (CFlatToolBar::SetButtonTexts splits them).
    // FIXED (was ORIGINAL QUIRK): always NUL-terminate `texts` and keep writes within its buffer size.
    char texts[0x500];
    char* text = texts;
    char* textsEnd = texts + sizeof(texts) - 1;
    UINT id = ID_KIT_FIRST;
    int button = 0;
    for (int kit = 0; kit < 20; kit++, id++) {
        if (button == 4 || button == 9) {
            g_kitToolBar->SetButtonInfo(button++, ID_SEPARATOR, TBBS_SEPARATOR, 8);
            if (tools != NULL) {
                ::AppendMenuA(tools->m_hMenu, MF_SEPARATOR, 0, NULL);
            }
            kit--;  // this kit again, under the same id
            id--;
            continue;
        }
        KitSlot& slot = ((CMainFrame*)g_mainFrame)->m_kits[kit];
        size_t len = strlen(slot.m_text20);
        if (len != 0) {
            g_kitToolBar->SetButtonInfo(button++, id, TBBS_BUTTON, (char)slot.m_valuea4 - '0');  // the image field is one digit character
            if (text + len + 1 <= textsEnd) {
                memcpy(text, slot.m_text20, len);
                text += len;
                *text++ = '\n';
            }
            if (tools != NULL) {
                ::AppendMenuA(tools->m_hMenu, MF_STRING, id, slot.m_text20);
            }
        }
    }
    *text = '\0';
    g_kitToolBar->SetButtonTexts(texts);
}

// Splits one registry entry "name|text|description|image|requirements" into a kit slot. The '|' characters are
// replaced by NULs in place; later fields may be left out.
// FIXED (was ORIGINAL BUG): store only the single image byte in m_valuea4 without clobbering m_requirements[0] with
// a NUL, bound every field copy to its destination size, and stop after 5 fields so extra '|' separators cannot
// overrun the fields array.
// 0x0045bc90
void __cdecl ParseKitEntry(char* text, KitSlot* slot)
{
    memset(slot->m_name, 0, sizeof(slot->m_name));
    memset(slot->m_text20, 0, sizeof(slot->m_text20));
    memset(slot->m_description, 0, sizeof(slot->m_description));
    slot->m_valuea4 = 0;
    memset(slot->m_requirements, 0, sizeof(slot->m_requirements));
    lstrcpynA(slot->m_requirements, s_defaultRequirements, sizeof(slot->m_requirements));
    if (text == NULL) {
        return;
    }
    for (int fieldIndex = 0; fieldIndex < 5; fieldIndex++) {
        char* bar = strchr(text, '|');
        if (bar != NULL) {
            *bar = '\0';
        }
        switch (fieldIndex) {
        case 0:
            lstrcpynA(slot->m_name, text, sizeof(slot->m_name));
            break;
        case 1:
            lstrcpynA(slot->m_text20, text, sizeof(slot->m_text20));
            break;
        case 2:
            lstrcpynA(slot->m_description, text, sizeof(slot->m_description));
            break;
        case 3:
            slot->m_valuea4 = (BYTE)text[0];
            break;
        case 4:
            lstrcpynA(slot->m_requirements, text, sizeof(slot->m_requirements));
            break;
        }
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
    if (g_app == NULL || g_mainFrame == NULL) {
        return FALSE;
    }
    ((SFCApp*)g_app)->DoWaitCursor(1);
    if (file == NULL) {
        if (kit < 0 || kit >= 20 || !((CMainFrame*)g_mainFrame)->CanOpenKit(kit)) {
            ((SFCApp*)g_app)->DoWaitCursor(-1);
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
            if (!NotifyKit(kit, 1, 3, (BYTE)kit, 0, 0)) {
                CloseKit(kit);
                ((SFCApp*)g_app)->DoWaitCursor(-1);
                return FALSE;
            }
        }
        ((SFCApp*)g_app)->DoWaitCursor(-1);
        return TRUE;
    }
    // an external kit: a program in the main directory
    char directory[260];
    char path[260];
    CFileStatus status;
    lstrcpynA(directory, ((SFCApp*)g_app)->m_dirs[0], sizeof(directory));
    _snprintf(path, sizeof(path), "%s%s", directory, file);
    path[sizeof(path) - 1] = '\0';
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
    if (g_mainFrame == NULL) {
        return;
    }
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
                e->Delete();
            } catch (COleDispatchException* e) {
                e->Delete();
            }
        }
        // FIXED (was ORIGINAL BUG): test `!sent` instead of `tries == 3` so kits are closed only when all 3 tries fail.
        if (!sent) {
            AfxMessageBox(IDP_KIT_NOT_RESPONDING, 0, (UINT)-1);
            CloseKit(kit);
        }
    }
}

// Sends one event and its data to one open kit, with the same three-try loop as NotifyClients.
// 0x0045c120
bool __cdecl NotifyKit(int kit, UINT kind, UINT event, BYTE value, BYTE extra, DWORD data)
{
    if (g_mainFrame == NULL || kit < 0 || kit >= 20) {
        return false;
    }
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
                e->Delete();
            } catch (COleDispatchException* e) {
                e->Delete();
            }
        }
        // FIXED (was ORIGINAL BUG): test `!sent` instead of `tries == 3` so kits are closed only when all 3 tries fail.
        // FIXED (was ORIGINAL QUIRK): set `error = 1` on failure so NotifyKit returns false when the kit did not respond.
        if (!sent) {
            AfxMessageBox(IDP_KIT_NOT_RESPONDING, 0, (UINT)-1);
            CloseKit(kit);
            error = 1;
        }
    }
    return error == 0;
}

// Closes a kit: releases its IDispatch (the applet program may then exit) and counts one fewer open kit. Always TRUE.
// 0x0045c230
BOOL __cdecl CloseKit(int kit)
{
    CMainFrame* frame = (CMainFrame*)g_mainFrame;
    if (frame == NULL || kit < 0 || kit >= 20) {
        return TRUE;
    }
    if (frame->m_kits[kit].m_driver.m_lpDispatch != NULL) {
        frame->m_kits[kit].m_driver.ReleaseDispatch();
        frame->m_kits[kit].m_driver.m_lpDispatch = NULL;
        if (frame->m_openKits > 0) {
            frame->m_openKits--;
        }
    }
    return TRUE;
}
