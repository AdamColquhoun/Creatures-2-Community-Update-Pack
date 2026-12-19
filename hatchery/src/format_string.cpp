// Hatchery.exe string-format helpers: sprintf into a caller's buffer, from a literal format or a string resource.
// Same library as in the other kits.
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

// RE_HOOK(FormatString, 0x00404e60)
// RE_HOOK(FormatResourceString, 0x00404e80)

// vsprintf of a literal format into `buffer`; returns `buffer`.
// 0x00404e60
char* __cdecl FormatString(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);
    return buffer;
}

// Scratch buffer for resource format strings.
// 0x0040c6fc: 256-byte buffer that receives the format string from LoadStringA.
// Referenced only by FormatResourceString.
static char g_formatBuffer[256];  // 0x0040c6fc, the original buffer: the link binds it

// Loads string resource `id` (max 255 chars) into g_formatBuffer, formats it with the variadic arguments into
// `buffer` (no bounds check, as in the original), returns `buffer`.
// 0x00404e80
char* __cdecl FormatResourceString(char* buffer, UINT id, ...)
{
    va_list ap;
    LoadStringA(NULL, id, g_formatBuffer, sizeof g_formatBuffer);
    va_start(ap, id);
    vsprintf(buffer, g_formatBuffer, ap);
    va_end(ap);
    return buffer;
}
