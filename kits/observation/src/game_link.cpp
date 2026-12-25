// ObservationKit.exe connection to the running Creatures 2 game (shared kit code, byte-identical to Hatchery.exe's):
// sends CAOS macros through the game's OLE automation server and returns their text replies. Class declaration:
// src/game_link.h.
#include <windows.h>
#include <stdlib.h>
#include "game_link.h"
#include "kit.h"

// RE_CLASS(GameLink)
// RE_HOOK(Macro, 0x00407140)
// RE_HOOK(Connect, 0x00407170)
// RE_HOOK(Disconnect, 0x004071a0)
// RE_HOOK(SendMacro, 0x004071c0)
// RE_HOOK(SendMacroOnce, 0x00407260)

static char g_macroReply[0x2000];  // 0x0040f680: text of the last macro reply

// Calls the game's automation method "Macro" (DISPID 10) with one CAOS macro.
// 0x00407140
BOOL GameLink::Macro(short type, LPCSTR macro, BSTR* reply)
{
    BOOL result;
    static BYTE parms[] = VTS_I2 VTS_BSTR VTS_PBSTR;
    InvokeHelper(0xa, DISPATCH_METHOD, VT_BOOL, &result, parms, type, macro, reply);
    return result;
}

// Allocates the reply buffer and attaches to the game's "SFC2.OLE" server; FALSE when the game is not running.
// 0x00407170
BOOL GameLink::Connect()
{
    if (buffer != NULL) {
        SysFreeString(buffer);
        buffer = NULL;
    }
    buffer = SysAllocStringByteLen(NULL, 0x2000);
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

// Detaches from the game and frees the reply buffer.
// 0x004071a0
void GameLink::Disconnect()
{
    ReleaseDispatch();
    SysFreeString(buffer);
    buffer = NULL;
}

// Sends a macro, retrying up to 10 times 100 ms apart while the game reports a failure.
// 0x004071c0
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

// Sends a macro once and returns the reply text; throws CKitException (string 0x18cd) on any failure.
// 0x00407260
LPCSTR GameLink::SendMacroOnce(LPCSTR macro)
{
    if (macro == NULL) {
        macro = "";
    }
    BSTR reply = SysAllocString(L"");
    g_macroReply[0] = '\0';
    try {
        if (Macro(1, macro, &reply)) {
            if (reply != NULL) {
                size_t len = wcstombs(g_macroReply, reply, sizeof(g_macroReply) - 1);
                g_macroReply[len == (size_t)-1 ? 0 : len] = '\0';
            }
            SysFreeString(reply);
            return g_macroReply;
        }
        // FIXED (was ORIGINAL BUG): free `reply` on failure path (both here and in catch) to prevent leaking a BSTR
        SysFreeString(reply);
        reply = NULL;
        char text[512];
        throw *(CKitException*)FormatResourceString(text, 0x18cd, macro);
    }
    catch (CException* e) {
        e->Delete();
        if (reply != NULL) {
            SysFreeString(reply);
            reply = NULL;
        }
        char text2[512];
        throw *(CKitException*)FormatResourceString(text2, 0x18cd, macro);
    }
    catch (...) {
        // any failure, including the throw above, is reported again with the same message
        if (reply != NULL) {
            SysFreeString(reply);
            reply = NULL;
        }
        char text2[512];
        throw *(CKitException*)FormatResourceString(text2, 0x18cd, macro);
    }
}
