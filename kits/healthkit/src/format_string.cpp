// HealthKit.exe message formatting (shared kit code, as in Hatchery.exe): printf-style helpers that build the text of a
// CKitException in a caller's buffer. Declarations: src/kit.h.
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

// RE_HOOK(FormatString, 0x0040a180)
// RE_HOOK(FormatResourceString, 0x0040a1a0)

// Formats a message with a literal printf format.
// 0x0040a180: vsprintf of a literal format into `buffer`; returns `buffer`.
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

// The 256-byte buffer at 0x00417870 that receives the format string from LoadStringA.
// Referenced only by FormatResourceString.
static char g_formatBuffer[256];  // 0x00417870, the original buffer: the link binds it

// Formats a message whose format string comes from the program's string table.
// 0x0040a1a0: loads string resource `id` (max 255 chars) into g_formatBuffer, formats it
// with bounded _vsnprintf into `buffer` (512 bytes), returns `buffer`.
char* __cdecl FormatResourceString(char* buffer, UINT id, ...)
{
    if (buffer == NULL)
        return NULL;
    va_list ap;
    if (LoadStringA(NULL, id, g_formatBuffer, sizeof g_formatBuffer) == 0) {
        g_formatBuffer[0] = '\0';
    }
    va_start(ap, id);
    _vsnprintf(buffer, 511, g_formatBuffer, ap);
    buffer[511] = '\0';
    va_end(ap);
    return buffer;
}

