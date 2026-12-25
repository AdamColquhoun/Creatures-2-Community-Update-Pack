// OwnerKit.exe connection to the running Creatures 2 game (shared kit code, as in Hatchery.exe): sends CAOS macros
// through the game's OLE automation server and returns their text replies. Class declaration: src/game_link.h.

#include <windows.h>
#include <stdlib.h>
#include "game_link.h"
#include "kit.h"

// RE_CLASS(GameLink)
// RE_HOOK(Macro, 0x00406eb0)
// RE_HOOK(Connect, 0x00406ee0)
// RE_HOOK(Disconnect, 0x00406f10)
// RE_HOOK(SendMacro, 0x00406f30)
// RE_HOOK(SendMacroOnce, 0x00406fd0)

static const DISPID DISPID_MACRO = 10;  // the game's Macro method
static char g_macroReply[8192];  // 0x0041479c: text of the last macro reply

// Calls the game's automation method "Macro" (DISPID 10) with one CAOS macro.
// 0x00406eb0
BOOL GameLink::Macro(short type, LPCSTR macro, BSTR* reply)
{
    BOOL result;
    static BYTE parms[] = VTS_I2 VTS_BSTR VTS_PBSTR;
    InvokeHelper(DISPID_MACRO, DISPATCH_METHOD, VT_BOOL, &result, parms, type, macro, reply);
    return result;
}

// Allocates the reply buffer and attaches to the game's "SFC2.OLE" server; FALSE when the game is not running.
// 0x00406ee0
BOOL GameLink::Connect()
{
    // FIXED (was ORIGINAL QUIRK): free `buffer` if CreateDispatch fails so it does not leak.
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

// Detaches from the game and frees the reply buffer.
// 0x00406f10
void GameLink::Disconnect()
{
    ReleaseDispatch();
    SysFreeString(buffer);
    buffer = NULL;
}

// Sends a macro, retrying up to 10 times 100 ms apart while the game reports a failure.
// 0x00406f30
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
// 0x00406fd0
LPCSTR GameLink::SendMacroOnce(LPCSTR macro)
{
    BSTR reply = SysAllocString(L"");
    g_macroReply[0] = '\0';
    try {
        if (Macro(1, macro, &reply)) {
            if (reply != NULL) {
                wcstombs(g_macroReply, reply, sizeof(g_macroReply) - 1);
                g_macroReply[sizeof(g_macroReply) - 1] = '\0';
                SysFreeString(reply);
                reply = NULL;
            }
            return g_macroReply;
        }
        // FIXED (was ORIGINAL BUG): always free `reply` on failure/exception paths (and NUL-terminate g_macroReply).
        if (reply != NULL) {
            SysFreeString(reply);
            reply = NULL;
        }
        char text[512];
        throw CKitException(*(CKitException*)FormatResourceString(text, 0x18cd, macro != NULL ? macro : ""));
    }
    catch (CException* e) {
        if (e != NULL) {
            e->Delete();
        }
        if (reply != NULL) {
            SysFreeString(reply);
            reply = NULL;
        }
        char text2[512];
        throw CKitException(*(CKitException*)FormatResourceString(text2, 0x18cd, macro != NULL ? macro : ""));
    }
    catch (...) {
        if (reply != NULL) {
            SysFreeString(reply);
            reply = NULL;
        }
        // any failure, including the throw above, is reported again with the same message
        char text2[512];
        throw CKitException(*(CKitException*)FormatResourceString(text2, 0x18cd, macro != NULL ? macro : ""));
    }
}

