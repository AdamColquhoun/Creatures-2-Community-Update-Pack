// Hatchery.exe connection to the running Creatures 2 game: sends CAOS macros through the game's automation server
// "SFC2.OLE" and returns the text replies. Declaration: game_link.h.
#include <windows.h>
#include <stdlib.h>
#include "game_link.h"
#include "kit.h"

// RE_CLASS(GameLink)
// RE_HOOK(Macro, 0x00404c40)
// RE_HOOK(Connect, 0x00404c70)
// RE_HOOK(Disconnect, 0x00404ca0)
// RE_HOOK(SendMacro, 0x00404cc0)
// RE_HOOK(SendMacroOnce, 0x00404d60)

static const DISPID DISPID_MACRO = 10;  // the game's Macro method
static char g_macroReply[8192];  // 0x0040a6f8: text of the last macro reply

// Calls the game's automation method Macro (DISPID 10): runs a CAOS macro and fills reply.
// 0x00404c40
BOOL GameLink::Macro(short type, LPCSTR macro, BSTR* reply)
{
    BOOL result;
    static BYTE parms[] = VTS_I2 VTS_BSTR VTS_PBSTR;
    InvokeHelper(DISPID_MACRO, DISPATCH_METHOD, VT_BOOL, &result, parms, type, macro, reply);
    return result;
}

// Connects to the running game's automation server.
// FIXED (was ORIGINAL QUIRK): free `buffer` if CreateDispatch fails (or if already allocated) so it cannot leak.
// 0x00404c70
BOOL GameLink::Connect()
{
    if (buffer != NULL) {
        SysFreeString(buffer);
        buffer = NULL;
    }
    buffer = SysAllocStringByteLen(NULL, sizeof(g_macroReply));
    if (buffer == NULL) {
        return FALSE;
    }
    if (!CreateDispatch("SFC2.OLE", NULL)) {
        SysFreeString(buffer);
        buffer = NULL;
        return FALSE;
    }
    return TRUE;
}

// Releases the game's automation object.
// 0x00404ca0
void GameLink::Disconnect()
{
    ReleaseDispatch();
    SysFreeString(buffer);
    buffer = NULL;
}

// Sends a macro, retrying up to 10 times 100 ms apart; returns the reply text (a static buffer) or throws.
// 0x00404cc0
LPCSTR GameLink::SendMacro(LPCSTR macro)
{
    int attempts = 0;
    for (;;) {
        try {
            return SendMacroOnce(macro);
        } catch (CKitException e) {
            if (++attempts >= 10) {
                throw e;
            }
        }
        Sleep(100);
    }
}

// One attempt: runs the macro and converts the reply to ANSI in g_macroReply.
// 0x00404d60
LPCSTR GameLink::SendMacroOnce(LPCSTR macro)
{
    BSTR reply = SysAllocString(L"");
    g_macroReply[0] = '\0';
    try {
        if (Macro(1, macro, &reply)) {
            // FIXED (was ORIGINAL BUG): pass sizeof(g_macroReply) - 1 and NUL-terminate so long replies cannot leave
            // g_macroReply unterminated.
            size_t converted = (reply != NULL) ? wcstombs(g_macroReply, reply, sizeof(g_macroReply) - 1) : 0;
            if (converted == (size_t)-1) {
                g_macroReply[0] = '\0';
            } else {
                g_macroReply[converted] = '\0';
            }
            SysFreeString(reply);
            return g_macroReply;
        }
        // FIXED (was ORIGINAL BUG): free the reply BSTR on failure and on exception so it does not leak.
        SysFreeString(reply);
        reply = NULL;
    }
    catch (CException* e) {
        e->Delete();
        if (reply != NULL) {
            SysFreeString(reply);
            reply = NULL;
        }
    }
    catch (...) {
        if (reply != NULL) {
            SysFreeString(reply);
            reply = NULL;
        }
    }
    char text[512];
    throw CKitException(*(CKitException*)FormatResourceString(text, 0x18cd, macro));
}
