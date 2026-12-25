// Creatures2.exe string formatting helpers.
// Two printf-style helpers: one formats a literal format string, the other first loads the format from the
// program's string table (so that the text can be translated). They are the same library code as ChroniclesKit.exe's.
// Declarations: src/kit.h.
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include "kit.h"

// RE_HOOK(FormatString, 0x00421a30)
// RE_HOOK(FormatResourceString, 0x00421a50)

// Formats `format` and its arguments into `buffer` with vsprintf; returns `buffer`.
// LOGIC NOTE: there is no size limit: the caller must supply a buffer large enough for the result.
// 0x00421a30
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
    vsprintf(buffer, format, args);
    va_end(args);
    return buffer;
}

// 0x00479c2c: 256-byte buffer that receives the format string from LoadStringA.
// Referenced only by FormatResourceString.
char g_formatBuffer[0x100];  // 0x00479c2c, the original buffer: the link binds it

// Loads string resource `id` (at most 255 characters) into g_formatBuffer, formats it with the remaining arguments
// into `buffer` and returns `buffer`. As in the original there is no bounds check on `buffer`.
// LOGIC NOTE: the instance handle passed to LoadStringA is NULL, which stands for the game's own .exe here.
// FIXED (was ORIGINAL BUG): guard buffer != NULL and clear g_formatBuffer on missing string resource so a stale
// format string from an earlier call is never reused.
// 0x00421a50
char* __cdecl FormatResourceString(char* buffer, UINT id, ...)
{
    if (buffer == NULL) {
        return NULL;
    }
    if (LoadStringA((HINSTANCE)0, id, g_formatBuffer, sizeof(g_formatBuffer)) == 0) {
        g_formatBuffer[0] = '\0';
        buffer[0] = '\0';
        return buffer;
    }
    g_formatBuffer[sizeof(g_formatBuffer) - 1] = '\0';
    va_list ap;
    va_start(ap, id);
    vsprintf(buffer, g_formatBuffer, ap);
    va_end(ap);
    return buffer;
}
