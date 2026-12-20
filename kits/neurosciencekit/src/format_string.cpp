// NeuroscienceKit.exe message formatting (shared kit code, as in Hatchery.exe): printf-style helpers that build the text
// of a CKitException in a caller's buffer. Declarations are taken from Ghidra evidence; see src/kit.h.
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

// RE_HOOK(FormatString, 0x004084d0)
// RE_HOOK(FormatResourceString, 0x004084f0)

// Formats a message with a literal printf format.
// 0x004084d0: vsprintf of a literal format into `buffer`; returns `buffer`.
char* __cdecl FormatString(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);
    return buffer;
}

// 0x00412570: 256-byte buffer that receives the format string from LoadStringA.
// Referenced only by FormatResourceString.
static char g_formatBuffer[256];  // 0x00412570, the original buffer: the link binds it

// Formats a message whose format string comes from the program's string table.
// 0x004084f0: loads string resource `id` (max 255 chars) into g_formatBuffer, formats it
// with the variadic arguments into `buffer` (no bounds check, as in the original), returns `buffer`.
char* __cdecl FormatResourceString(char* buffer, UINT id, ...)
{
    va_list ap;
    LoadStringA(NULL, id, g_formatBuffer, sizeof g_formatBuffer);
    va_start(ap, id);
    vsprintf(buffer, g_formatBuffer, ap);
    va_end(ap);
    return buffer;
}
