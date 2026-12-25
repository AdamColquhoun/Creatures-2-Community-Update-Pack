// Launcher.exe world password scrambling. The World Switcher (CWorldSwitcherDlg, src/world_switcher_dlg.cpp)
// keeps a world's password in the registry in scrambled form: it encodes the password before it writes it
// (0x004051c0, 0x00405500, 0x00405a20) and decodes what it reads back before comparing it with the typed password
// (0x004051c0, 0x00405e40). Every character becomes two: SplitByte (src/byte_split.cpp) leaves its odd bits plus random
// even bits in the first and its even bits plus random odd bits in the second; JoinByte puts the halves back together.
// Both work in place on the CString through GetBuffer and build the result with operator+(const CString&, char).
#include <windows.h>
#include "mfc_app.h"

// RE_HOOK(EncodePassword, 0x004019b0)
// RE_HOOK(DecodePassword, 0x00401ac0)

void __cdecl SplitByte(BYTE* value, BYTE* evenHalf);  // 0x00401bb0
void __cdecl JoinByte(BYTE* value, BYTE evenHalf);    // 0x00401c00

// Scrambles password in place: every character, and the terminator, becomes two.
// 0x004019b0
void __cdecl EncodePassword(CString& password)
{
    CString encoded;
    int length = password.GetLength();
    LPSTR text = password.GetBuffer(0);
    if (text == NULL)
        return;
    // ORIGINAL QUIRK: `<=` also encodes the terminating NUL, so the result ends in the scrambled pair of a zero byte
    for (int i = 0; i <= length; i++) {
        BYTE evenHalf = 0;
        BYTE oddHalf = (BYTE)text[i];
        SplitByte(&oddHalf, &evenHalf);
        encoded = encoded + (char)oddHalf;
        encoded = encoded + (char)evenHalf;
    }
    password.ReleaseBuffer();
    password = encoded;
}

// Unscrambles password in place, turning each pair back into one character.
// 0x00401ac0
void __cdecl DecodePassword(CString& password)
{
    CString decoded;
    int length = password.GetLength();
    LPSTR text = password.GetBuffer(0);
    if (text == NULL)
        return;
    // FIXED (was ORIGINAL BUG): stop before reading past length (require a full pair i + 1 < length) and stop at
    // the decoded NUL terminator
    for (int i = 0; i + 1 < length; i += 2) {
        BYTE value = (BYTE)text[i];
        JoinByte(&value, (BYTE)text[i + 1]);
        if (value == '\0')
            break;
        decoded = decoded + (char)value;
    }
    password.ReleaseBuffer();
    password = decoded;
}
