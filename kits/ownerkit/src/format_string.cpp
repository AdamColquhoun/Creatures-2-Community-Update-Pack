// OwnerKit.exe message formatting (shared kit code, the same as in the other kits): printf-style helpers that build
// the text of a CKitException in a caller's buffer. Declarations: src/kit.h.
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

// RE_HOOK(FormatString, 0x004070d0)
// RE_HOOK(FormatResourceString, 0x004070f0)

static const size_t kFormatOutputSize = 512;  // matches CKitException::message[512] and callers' 512-byte buffers

// Formats a message with a literal printf format.
// 0x004070d0: bounded _vsnprintf into `buffer` (512 bytes); returns `buffer`.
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
    _vsnprintf(buffer, kFormatOutputSize - 1, format, args);
    buffer[kFormatOutputSize - 1] = '\0';
    va_end(args);
    return buffer;
}

// 0x004167a0: 256-byte buffer that receives the format string from LoadStringA.
// Referenced only by FormatResourceString.
static char g_formatBuffer[256];  // 0x004167a0, the original buffer: the link binds it

// Formats a message whose format string comes from the program's string table.
// 0x004070f0: loads string resource `id` (max 255 chars) into g_formatBuffer, formats it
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
    _vsnprintf(buffer, kFormatOutputSize - 1, g_formatBuffer, ap);
    buffer[kFormatOutputSize - 1] = '\0';
    va_end(ap);
    return buffer;
}

