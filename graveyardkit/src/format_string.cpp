// GraveyardKit.exe: printf-style helpers that build user-facing messages, mostly from string
// resources. Same library code as in the other kit programs. Declarations: src/kit.h.
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

// RE_HOOK(FormatString, 0x00407e90)
// RE_HOOK(FormatResourceString, 0x00407eb0)

// Formats a literal printf format into the caller's buffer; returns the buffer.
// 0x00407e90: vsprintf of a literal format into `buffer`; returns `buffer`.
char* __cdecl FormatString(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);
    return buffer;
}

// 0x004126a0: 256-byte buffer that receives the format string from LoadStringA.
// Referenced only by FormatResourceString.
static char g_formatBuffer[256];  // 0x004126a0, the original buffer: the link binds it

// Formats a string-table message (used for every kit error text) into the caller's buffer.
// 0x00407eb0: loads string resource `id` (max 255 chars) into g_formatBuffer, formats it
// with the variadic arguments into `buffer`, returns `buffer`.
// ORIGINAL BUG: no bounds check on `buffer`; callers pass 512-byte arrays, so a long argument
// (e.g. a long registry path or macro) would overrun the caller's stack.
char* __cdecl FormatResourceString(char* buffer, UINT id, ...)
{
    va_list ap;
    LoadStringA(NULL, id, g_formatBuffer, sizeof g_formatBuffer);
    va_start(ap, id);
    vsprintf(buffer, g_formatBuffer, ap);
    va_end(ap);
    return buffer;
}
