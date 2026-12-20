// GraveyardKit.exe: connection to the running Creatures 2 game; sends CAOS macros through the
// game's OLE automation server. Same library code as the other kits. Declaration: src/game_link.h.
#include <windows.h>
#include <stdlib.h>
#include "game_link.h"
#include "kit.h"

// RE_CLASS(GameLink)
// RE_HOOK(Macro, 0x00407c70)
// RE_HOOK(Connect, 0x00407ca0)
// RE_HOOK(Disconnect, 0x00407cd0)
// RE_HOOK(SendMacro, 0x00407cf0)
// RE_HOOK(SendMacroOnce, 0x00407d90)

static const DISPID DISPID_MACRO = 10;  // the game's Macro method
static char g_macroReply[8192];  // 0x0041069c: text of the last macro reply

// Calls the game's automation method Macro(type, text, &reply); TRUE if the game ran it.
// 0x00407c70
BOOL GameLink::Macro(short type, LPCSTR macro, BSTR* reply)
{
    BOOL result;
    static BYTE parms[] = VTS_I2 VTS_BSTR VTS_PBSTR;
    InvokeHelper(DISPID_MACRO, DISPATCH_METHOD, VT_BOOL, &result, parms, type, macro, reply);
    return result;
}

// Allocates the reply buffer and attaches to the running game ("SFC2.OLE"); FALSE on failure.
// 0x00407ca0
BOOL GameLink::Connect()
{
    buffer = SysAllocStringByteLen(NULL, sizeof(g_macroReply));
    if (buffer == NULL) {
        return FALSE;
    }
    return CreateDispatch("SFC2.OLE", NULL);
}

// Detaches from the game and frees the reply buffer.
// 0x00407cd0
void GameLink::Disconnect()
{
    ReleaseDispatch();
    SysFreeString(buffer);
    buffer = NULL;
}

// Sends a macro, retrying up to 10 times 100 ms apart (the game may be busy); rethrows the last error.
// 0x00407cf0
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

// Sends a macro once and returns its reply text (a static buffer, overwritten by the next call).
// 0x00407d90
LPCSTR GameLink::SendMacroOnce(LPCSTR macro)
{
    // ORIGINAL BUG: when Macro fails or throws, `reply` is never freed, leaking one BSTR per failure.
    BSTR reply = SysAllocString(L"");
    g_macroReply[0] = '\0';
    try {
        if (Macro(1, macro, &reply)) {
            wcstombs(g_macroReply, reply, sizeof(g_macroReply));
            SysFreeString(reply);
            return g_macroReply;
        }
        char text[512];
        throw CKitException(*(CKitException*)FormatResourceString(text, 0x18cd, macro));
    }
    catch (...) {
        // LOGIC NOTE: this catch-all also catches the throw above, so every failure, including
        // exceptions from InvokeHelper, is rethrown as the same message (string 0x18cd).
        char text2[512];
        throw CKitException(*(CKitException*)FormatResourceString(text2, 0x18cd, macro));
    }
}
