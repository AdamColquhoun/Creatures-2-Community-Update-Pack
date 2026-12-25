// BreedersKit.exe string formatting helpers (the same library as in the other kits): sprintf into a caller's buffer,
// from a literal format or from a string resource. Used mainly to build CKitException messages.
// Declarations: src/kit.h.
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

// RE_HOOK(FormatString, 0x004095f0)
// RE_HOOK(FormatResourceString, 0x00409610)

// Formats a message with a literal printf format.
// 0x004095f0: vsprintf of a literal format into `buffer`; returns `buffer`.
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

// The 256-byte buffer at 0x00416800 that receives the format string from LoadStringA.
// Referenced only by FormatResourceString.
static char g_formatBuffer[256];  // 0x00416800, the original buffer: the link binds it

// Formats a message whose format string comes from the program's string table.
// 0x00409610: loads string resource `id` (max 255 chars) into g_formatBuffer, formats it
// with the variadic arguments into `buffer` (no bounds check, as in the original), returns `buffer`.
char* __cdecl FormatResourceString(char* buffer, UINT id, ...)
{
    if (buffer == NULL) {
        return NULL;
    }
    va_list ap;
    if (LoadStringA(NULL, id, g_formatBuffer, sizeof g_formatBuffer) == 0) {
        g_formatBuffer[0] = '\0';
    }
    va_start(ap, id);
    _vsnprintf(buffer, 512, g_formatBuffer, ap);
    buffer[511] = '\0';
    va_end(ap);
    return buffer;
}

