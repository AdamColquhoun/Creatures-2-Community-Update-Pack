// EcologyKit.exe: printf-style string formatting, from a literal or a string resource (shared library code,
// the same as in OwnerKit.exe and the other kits). Declarations: src/kit.h.
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

// RE_HOOK(FormatString, 0x00408520)
// RE_HOOK(FormatResourceString, 0x00408540)

// Formats text into the caller's buffer, printf-style (bounded to CKitException's 512-byte buffer).
// 0x00408520: bounded _vsnprintf of a literal format into `buffer`; returns `buffer`.
char* __cdecl FormatString(char* buffer, const char* format, ...)
{
    if (buffer == NULL) {
        return NULL;
    }
    if (format == NULL) {
        buffer[0] = '\0';
        return buffer;
    }
    va_list args;
    va_start(args, format);
    _vsnprintf(buffer, 511, format, args);
    buffer[511] = '\0';
    va_end(args);
    return buffer;
}

// 0x00413990: 256-byte buffer that receives the format string from LoadStringA.
// Referenced only by FormatResourceString.
static char g_formatBuffer[256];  // 0x00413990, the original buffer: the link binds it

// Formats a string-table message into the caller's buffer.
// 0x00408540: loads string resource `id` (max 255 chars) into g_formatBuffer, formats it
// with the variadic arguments into `buffer` (bounded to 511 chars + NUL), returns `buffer`.
// FIXED (was ORIGINAL BUG): use _vsnprintf capped to 511 chars + NUL instead of unbounded vsprintf.
char* __cdecl FormatResourceString(char* buffer, UINT id, ...)
{
    if (buffer == NULL) {
        return NULL;
    }
    va_list ap;
    g_formatBuffer[0] = '\0';
    LoadStringA(NULL, id, g_formatBuffer, sizeof g_formatBuffer);
    g_formatBuffer[sizeof(g_formatBuffer) - 1] = '\0';
    va_start(ap, id);
    _vsnprintf(buffer, 511, g_formatBuffer, ap);
    buffer[511] = '\0';
    va_end(ap);
    return buffer;
}

