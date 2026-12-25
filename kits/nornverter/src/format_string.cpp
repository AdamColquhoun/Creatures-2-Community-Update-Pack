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
    if (buffer == NULL)
        return NULL;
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

// 0x0041b4a4: 256-byte buffer that receives the format string from LoadStringA.
// Referenced only by FormatResourceString.
char g_formatBuffer[0x100];  // 0x0041b4a4, the original buffer: the link binds it

// Formats a string resource into the caller's buffer.
// 0x00407fe0: loads string resource `id` (max 255 chars) into g_formatBuffer, formats it with the variadic arguments
// into `buffer` (no bounds check, as in the original), returns `buffer`.
char* __cdecl FormatResourceString(char* buffer, UINT id, ...)
{
    if (buffer == NULL)
        return NULL;
    va_list ap;
    if (LoadStringA((HINSTANCE)0, id, g_formatBuffer, 0x100) == 0)
        g_formatBuffer[0] = '\0';
    va_start(ap, id);
    _vsnprintf(buffer, 511, g_formatBuffer, ap);
    buffer[511] = '\0';
    va_end(ap);
    return buffer;
}
