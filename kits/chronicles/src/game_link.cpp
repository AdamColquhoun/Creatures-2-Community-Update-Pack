// ChroniclesKit.exe connection to the running Creatures 2 game: sends CAOS macros through OLE
// automation and returns the reply text. Byte-identical to Hatchery.exe. Class declaration: src/game_link.h.
#include <windows.h>
#include <stdlib.h>
#include "game_link.h"
#include "kit.h"

// RE_CLASS(GameLink)
// RE_HOOK(Macro, 0x00406640)
// RE_HOOK(Connect, 0x00406670)
// RE_HOOK(Disconnect, 0x004066a0)
// RE_HOOK(SendMacro, 0x004066c0)
// RE_HOOK(SendMacroOnce, 0x00406760)

static char g_macroReply[0x2000];  // 0x0040f6f8: text of the last macro reply

// Calls the game's "Macro" automation method (DISPID 10); TRUE if the game ran the macro.
// 0x00406640
BOOL GameLink::Macro(short type, LPCSTR macro, BSTR* reply)
{
    BOOL result;
    static BYTE parms[] = VTS_I2 VTS_BSTR VTS_PBSTR;
    InvokeHelper(0xa, DISPATCH_METHOD, VT_BOOL, &result, parms, type, macro, reply);
    return result;
}

// Allocates the reply buffer and connects to the game's "SFC2.OLE" server; FALSE if either fails.
// 0x00406670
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

// Releases the game connection and frees the reply buffer.
// 0x004066a0
void GameLink::Disconnect()
{
    ReleaseDispatch();
    SysFreeString(buffer);
    buffer = NULL;
}

// Sends a macro, retrying up to 10 times 100 ms apart (the game may be busy); rethrows the last error.
// 0x004066c0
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

// Sends a macro once and returns its reply text (in a shared static buffer, overwritten by the next call).
// Any failure, including a COM exception, becomes a CKitException with string 6349 (0x18cd).
// 0x00406760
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
        // FIXED (was ORIGINAL BUG): always free the BSTR reply on failure and on exception
        SysFreeString(reply);
        reply = NULL;
        char text[512];
        // RECONSTRUCTION NOTE: the formatted text buffer is thrown as if it were a CKitException (same 512-byte layout).
        throw *(CKitException*)FormatResourceString(text, 0x18cd, macro);
    }
    catch (CException* e) {
        e->Delete();
        if (reply != NULL) {
            SysFreeString(reply);
        }
        char text2[512];
        throw *(CKitException*)FormatResourceString(text2, 0x18cd, macro);
    }
    catch (...) {
        if (reply != NULL) {
            SysFreeString(reply);
        }
        char text2[512];
        throw *(CKitException*)FormatResourceString(text2, 0x18cd, macro);
    }
}
