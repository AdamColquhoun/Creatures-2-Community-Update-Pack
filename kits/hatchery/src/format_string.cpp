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

// Scratch buffer for resource format strings.
// 0x0040c6fc: 256-byte buffer that receives the format string from LoadStringA.
// Referenced only by FormatResourceString.
static char g_formatBuffer[256];  // 0x0040c6fc, the original buffer: the link binds it

// Loads string resource `id` (max 255 chars) into g_formatBuffer, formats it with the variadic arguments into
// `buffer` (no bounds check, as in the original), returns `buffer`.
// 0x00404e80
char* __cdecl FormatResourceString(char* buffer, UINT id, ...)
{
    if (buffer == NULL)
        return NULL;
    va_list ap;
    if (LoadStringA(NULL, id, g_formatBuffer, sizeof g_formatBuffer) == 0)
        g_formatBuffer[0] = '\0';
    va_start(ap, id);
    _vsnprintf(buffer, 511, g_formatBuffer, ap);
    buffer[511] = '\0';
    va_end(ap);
    return buffer;
}
