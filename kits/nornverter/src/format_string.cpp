// NornVerter.exe string formatters: sprintf-style helpers for literal and string-resource formats, used for messages
// and file names (the same library code as in the other executables). Declarations: src/kit.h.
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include "kit.h"

// RE_HOOK(FormatString, 0x00407fc0)
// RE_HOOK(FormatResourceString, 0x00407fe0)

// Formats into the caller's buffer (no bounds check).
// 0x00407fc0: vsprintf of a literal format into `buffer`; returns `buffer`.
char* __cdecl FormatString(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);
    return buffer;
}

// 0x0041b4a4: 256-byte buffer that receives the format string from LoadStringA.
// Referenced only by FormatResourceString.
char g_formatBuffer[0x100];  // 0x0041b4a4, the original buffer: the link binds it

// Formats a string resource into the caller's buffer.
// 0x00407fe0: loads string resource `id` (max 255 chars) into g_formatBuffer, formats it with the variadic arguments
// into `buffer` (no bounds check, as in the original), returns `buffer`.
char* __cdecl FormatResourceString(char* buffer, UINT id, ...)
{
    va_list ap;
    LoadStringA((HINSTANCE)0, id, g_formatBuffer, 0x100);
    va_start(ap, id);
    vsprintf(buffer, g_formatBuffer, ap);
    va_end(ap);
    return buffer;
}
