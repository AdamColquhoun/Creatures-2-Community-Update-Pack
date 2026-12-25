// GraveyardKit.exe: printf-style helpers that build user-facing messages, mostly from string
// resources. Same library code as in the other kit programs. Declarations: src/kit.h.
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

// RE_HOOK(FormatString, 0x00407e90)
// RE_HOOK(FormatResourceString, 0x00407eb0)

static const size_t kFormatOutputSize = 512;  // matches CKitException::message[512] and callers' 512-byte buffers

// Formats a literal printf format into the caller's buffer; returns the buffer.
// 0x00407e90: bounded _vsnprintf into `buffer` (512 bytes); returns `buffer`.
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
    _vsnprintf(buffer, kFormatOutputSize - 1, format, args);
    buffer[kFormatOutputSize - 1] = '\0';
    va_end(args);
    return buffer;
}

// 0x004126a0: 256-byte buffer that receives the format string from LoadStringA.
// Referenced only by FormatResourceString.
static char g_formatBuffer[256];  // 0x004126a0, the original buffer: the link binds it

// Formats a string-table message (used for every kit error text) into the caller's buffer.
// 0x00407eb0: loads string resource `id` (max 255 chars) into g_formatBuffer, formats it
// with the variadic arguments into `buffer`, returns `buffer`.
// FIXED (was ORIGINAL BUG): bounded formatting with _vsnprintf to 512 bytes with explicit NUL termination, and clear g_formatBuffer if LoadStringA fails.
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
    _vsnprintf(buffer, kFormatOutputSize - 1, g_formatBuffer, ap);
    buffer[kFormatOutputSize - 1] = '\0';
    va_end(ap);
    return buffer;
}
