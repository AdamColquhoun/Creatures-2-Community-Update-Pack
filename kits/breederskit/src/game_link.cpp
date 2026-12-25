// BreedersKit.exe connection to the running Creatures 2 game (the same library as in the other kits, ported from
// Hatchery.exe): sends CAOS macros through the game's OLE automation server and returns the text reply.
// Class declaration: src/game_link.h.
#include <windows.h>
#include <stdlib.h>
#include "game_link.h"
#include "kit.h"

// RE_CLASS(GameLink)
// RE_HOOK(Macro, 0x004093d0)
// RE_HOOK(Connect, 0x00409400)
// RE_HOOK(Disconnect, 0x00409430)
// RE_HOOK(SendMacro, 0x00409450)
// RE_HOOK(SendMacroOnce, 0x004094f0)

static const DISPID DISPID_MACRO = 10;  // the game's Macro method
static char g_macroReply[8192];  // 0x004147fc: text of the last macro reply

// Calls the game's automation method "Macro" (DISPID 10) with one CAOS macro.
// 0x004093d0
BOOL GameLink::Macro(short type, LPCSTR macro, BSTR* reply)
{
    BOOL result;
    static BYTE parms[] = VTS_I2 VTS_BSTR VTS_PBSTR;
    InvokeHelper(DISPID_MACRO, DISPATCH_METHOD, VT_BOOL, &result, parms, type, macro, reply);
    return result;
}

// Allocates the reply buffer and attaches to the game's "SFC2.OLE" server; FALSE when the game is not running.
// 0x00409400
BOOL GameLink::Connect()
{
    // FIXED (was ORIGINAL QUIRK): free any existing buffer and free the new buffer if CreateDispatch fails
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

// Detaches from the game and frees the reply buffer.
// 0x00409430
void GameLink::Disconnect()
{
    ReleaseDispatch();
    SysFreeString(buffer);
    buffer = NULL;
}

// Sends a macro, retrying up to 10 times 100 ms apart while the game reports a failure.
// 0x00409450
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
// 0x004094f0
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
        // FIXED (was ORIGINAL BUG): always free `reply` on failure and on exception
        SysFreeString(reply);
        reply = NULL;
        char text[512];
        throw CKitException(*(CKitException*)FormatResourceString(text, 0x18cd, macro));
    }
    catch (CException* e) {
        e->Delete();
        if (reply != NULL) {
            SysFreeString(reply);
        }
        char text2[512];
        throw CKitException(*(CKitException*)FormatResourceString(text2, 0x18cd, macro));
    }
    catch (...) {
        if (reply != NULL) {
            SysFreeString(reply);
        }
        // any failure, including the throw above, is reported again with the same message
        char text2[512];
        throw CKitException(*(CKitException*)FormatResourceString(text2, 0x18cd, macro));
    }
}

