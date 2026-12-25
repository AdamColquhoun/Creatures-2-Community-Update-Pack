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
    if (buffer == NULL) {
        return NULL;
    }
    if (format == NULL) {
        buffer[0] = '\0';
        return buffer;
    }
    va_list args;
    va_start(args, format);
    _vsnprintf(buffer, 512, format, args);
    buffer[511] = '\0';
    va_end(args);
    return buffer;
}

// 0x004116fc: 256-byte buffer that receives the format string from LoadStringA.
// Referenced only by FormatResourceString.
static char g_formatBuffer[0x100];  // 0x004116fc, the original buffer: the link binds it

// Formats a string from the program's string table (e.g. an error message) into the caller's buffer.
// FIXED (was ORIGINAL BUG): use _vsnprintf capped at 512 bytes with explicit NUL termination so long arguments cannot overrun the caller buffer
// 0x00406880: loads string resource `id` (max 255 chars) into g_formatBuffer, formats it into `buffer`, returns `buffer`.
char* __cdecl FormatResourceString(char* buffer, UINT id, ...)
{
    if (buffer == NULL) {
        return NULL;
    }
    va_list ap;
    if (LoadStringA((HINSTANCE)0, id, g_formatBuffer, 0x100) == 0) {
        g_formatBuffer[0] = '\0';
    }
    va_start(ap, id);
    _vsnprintf(buffer, 512, g_formatBuffer, ap);
    buffer[511] = '\0';
    va_end(ap);
    return buffer;
}
