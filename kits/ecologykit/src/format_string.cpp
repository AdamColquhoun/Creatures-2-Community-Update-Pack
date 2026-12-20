// EcologyKit.exe: printf-style string formatting, from a literal or a string resource (shared library code,
// the same as in OwnerKit.exe and the other kits). Declarations: src/kit.h.
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

// RE_HOOK(FormatString, 0x00408520)
// RE_HOOK(FormatResourceString, 0x00408540)

// Formats text into the caller's buffer, printf-style.
// 0x00408520: vsprintf of a literal format into `buffer`; returns `buffer`.
char* __cdecl FormatString(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);
    return buffer;
}

// 0x00413990: 256-byte buffer that receives the format string from LoadStringA.
// Referenced only by FormatResourceString.
static char g_formatBuffer[256];  // 0x00413990, the original buffer: the link binds it

// Formats a string-table message into the caller's buffer.
// 0x00408540: loads string resource `id` (max 255 chars) into g_formatBuffer, formats it
// with the variadic arguments into `buffer` (no bounds check, as in the original), returns `buffer`.
// ORIGINAL BUG: vsprintf has no length limit, so a long message overruns the caller's buffer (usually 512 bytes).
char* __cdecl FormatResourceString(char* buffer, UINT id, ...)
{
    va_list ap;
    LoadStringA(NULL, id, g_formatBuffer, sizeof g_formatBuffer);
    va_start(ap, id);
    vsprintf(buffer, g_formatBuffer, ap);
    va_end(ap);
    return buffer;
}

