// ObservationKit.exe message formatting (shared kit code, byte-identical to Hatchery.exe's): printf-style helpers that
// build the text of a CKitException in a caller's buffer. Declarations: src/kit.h.
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

// RE_HOOK(FormatString, 0x00407360)
// RE_HOOK(FormatResourceString, 0x00407380)

// Formats a message with a literal printf format.
// 0x00407360: vsprintf of a literal format into `buffer`; returns `buffer`.
char* __cdecl FormatString(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);
    return buffer;
}

// 0x00411684: 256-byte buffer that receives the format string from LoadStringA.
// Referenced only by FormatResourceString.
static char g_formatBuffer[0x100];  // 0x00411684, the original buffer: the link binds it

// Formats a message whose format string comes from the program's string table.
// 0x00407380: loads string resource `id` (max 255 chars) into g_formatBuffer, formats it
// with the variadic arguments into `buffer` (no bounds check, as in the original), returns `buffer`.
char* __cdecl FormatResourceString(char* buffer, UINT id, ...)
{
    va_list ap;
    LoadStringA((HINSTANCE)0, id, g_formatBuffer, 0x100);
    va_start(ap, id);
    vsprintf(buffer, g_formatBuffer, ap);
    va_end(ap);
    return buffer;
}
