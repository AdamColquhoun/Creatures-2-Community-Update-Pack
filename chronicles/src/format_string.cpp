// ChroniclesKit.exe string formatters: sprintf into a caller's buffer, from a literal format or from a
// string resource (used for error messages). Byte-identical to Hatchery.exe.
// Declarations (src/kit.h) are taken from Ghidra evidence.
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

// RE_HOOK(FormatString, 0x00406860)
// RE_HOOK(FormatResourceString, 0x00406880)

// Formats text into the caller's buffer.
// 0x00406860: vsprintf of a literal format into `buffer`; returns `buffer`.
char* __cdecl FormatString(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);
    return buffer;
}

// 0x004116fc: 256-byte buffer that receives the format string from LoadStringA.
// Referenced only by FormatResourceString.
static char g_formatBuffer[0x100];  // 0x004116fc, the original buffer: the link binds it

// Formats a string from the program's string table (e.g. an error message) into the caller's buffer.
// ORIGINAL BUG: vsprintf has no length limit, so a long argument (such as a macro text) overruns a 512-byte caller buffer.
// 0x00406880: loads string resource `id` (max 255 chars) into g_formatBuffer, formats it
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
