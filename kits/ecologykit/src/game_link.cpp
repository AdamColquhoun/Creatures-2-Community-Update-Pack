// EcologyKit.exe: connection to the running Creatures 2 game (shared library code, the same as in OwnerKit.exe
// and the other kits). Class declaration: src/game_link.h.
#include <windows.h>
#include <stdlib.h>
#include "game_link.h"
#include "kit.h"

// RE_CLASS(GameLink)
// RE_HOOK(Macro, 0x00408300)
// RE_HOOK(Connect, 0x00408330)
// RE_HOOK(Disconnect, 0x00408360)
// RE_HOOK(SendMacro, 0x00408380)
// RE_HOOK(SendMacroOnce, 0x00408420)

static const DISPID DISPID_MACRO = 10;  // the game's Macro method
static char g_macroReply[8192];  // 0x0041198c: text of the last macro reply

// Calls the game's automation method "Macro" (DISPID 10) with a CAOS macro; the game fills in the reply.
// 0x00408300
BOOL GameLink::Macro(short type, LPCSTR macro, BSTR* reply)
{
    BOOL result;
    static BYTE parms[] = VTS_I2 VTS_BSTR VTS_PBSTR;
    InvokeHelper(DISPID_MACRO, DISPATCH_METHOD, VT_BOOL, &result, parms, type, macro, reply);
    return result;
}

// Allocates the reply buffer and connects to the game's "SFC2.OLE" automation server. FALSE if the game is not running.
// 0x00408330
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

// Drops the connection to the game and frees the reply buffer.
// 0x00408360
void GameLink::Disconnect()
{
    ReleaseDispatch();
    SysFreeString(buffer);
    buffer = NULL;
}

// Sends a macro, retrying up to 10 times 100 ms apart if the game is busy; rethrows the last failure.
// 0x00408380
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

// Sends a macro once and returns its reply as ANSI text (in a static buffer overwritten by the next call).
// Throws CKitException (string 0x18cd) on failure.
// 0x00408420
LPCSTR GameLink::SendMacroOnce(LPCSTR macro)
{
    if (macro == NULL) {
        macro = "";
    }
    BSTR reply = SysAllocString(L"");
    g_macroReply[0] = '\0';
    try {
        if (Macro(1, macro, &reply)) {
            // FIXED (was ORIGINAL BUG): convert at most sizeof(g_macroReply) - 1 bytes and always NUL-terminate
            if (reply != NULL) {
                size_t len = wcstombs(g_macroReply, reply, sizeof(g_macroReply) - 1);
                g_macroReply[len == (size_t)-1 ? 0 : len] = '\0';
            }
            SysFreeString(reply);
            return g_macroReply;
        }
        SysFreeString(reply);
        reply = NULL;
        char text[512];
        // LOGIC NOTE: the formatted text is copied into the exception by casting the char buffer to CKitException.
        throw CKitException(*(CKitException*)FormatResourceString(text, 0x18cd, macro));
    }
    catch (CException* e) {
        e->Delete();
        if (reply != NULL) {
            SysFreeString(reply);
            reply = NULL;
        }
        char text2[512];
        throw CKitException(*(CKitException*)FormatResourceString(text2, 0x18cd, macro));
    }
    catch (...) {
        // Any failure, including the throw above, is reported again with the same message.
        // FIXED (was ORIGINAL BUG): free reply BSTR on failure path to prevent leaking it
        if (reply != NULL) {
            SysFreeString(reply);
            reply = NULL;
        }
        char text2[512];
        throw CKitException(*(CKitException*)FormatResourceString(text2, 0x18cd, macro));
    }
}

