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
    buffer = SysAllocStringByteLen(NULL, 0x2000);
    if (buffer == NULL) {
        return FALSE;
    }
    return CreateDispatch("SFC2.OLE", NULL);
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
    BSTR reply = SysAllocString(L"");
    g_macroReply[0] = '\0';
    try {
        if (Macro(1, macro, &reply)) {
            // ORIGINAL BUG: the BSTR reply is freed only on success, so every failed attempt leaks it (up to 10 per failed macro).
            wcstombs(g_macroReply, reply, 0x2000);
            SysFreeString(reply);
            return g_macroReply;
        }
        char text[512];
        // RECONSTRUCTION NOTE: the formatted text buffer is thrown as if it were a CKitException (same 512-byte layout).
        throw *(CKitException*)FormatResourceString(text, 0x18cd, macro);
    }
    catch (...) {
        char text2[512];
        throw *(CKitException*)FormatResourceString(text2, 0x18cd, macro);
    }
}
