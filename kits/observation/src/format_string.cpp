// ObservationKit.exe message formatting (shared kit code, byte-identical to Hatchery.exe's): printf-style helpers that
// build the text of a CKitException in a caller's buffer. Declarations: src/kit.h.
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

// RE_HOOK(FormatString, 0x00407360)
// RE_HOOK(FormatResourceString, 0x00407380)

// Formats a message with a literal printf format (bounded to CKitException's 512-byte buffer).
// 0x00407360: bounded _vsnprintf of a literal format into `buffer`; returns `buffer`.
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

// 0x00411684: 256-byte buffer that receives the format string from LoadStringA.
// Referenced only by FormatResourceString.
static char g_formatBuffer[0x100];  // 0x00411684, the original buffer: the link binds it

// Formats a message whose format string comes from the program's string table.
// 0x00407380: loads string resource `id` (max 255 chars) into g_formatBuffer, formats it
// with the variadic arguments into `buffer` (bounded to 511 chars + NUL), returns `buffer`.
char* __cdecl FormatResourceString(char* buffer, UINT id, ...)
{
    if (buffer == NULL) {
        return NULL;
    }
    va_list ap;
    g_formatBuffer[0] = '\0';
    LoadStringA((HINSTANCE)0, id, g_formatBuffer, 0x100);
    g_formatBuffer[sizeof(g_formatBuffer) - 1] = '\0';
    va_start(ap, id);
    _vsnprintf(buffer, 511, g_formatBuffer, ap);
    buffer[511] = '\0';
    va_end(ap);
    return buffer;
}
