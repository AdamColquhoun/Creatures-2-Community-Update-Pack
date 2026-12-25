// Launcher.exe sprintf-style helpers used to build error messages. Shared library code: both bodies are
// byte-identical to NeuroscienceKit.exe's. Declared in src/kit.h.
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

// RE_HOOK(FormatString, 0x00401d10)
// RE_HOOK(FormatResourceString, 0x00401d30)

static char g_formatBuffer[256];  // 0x0040c480, the original buffer: the link binds it

// sprintf into buffer (callers pass 512-byte CKitException buffers); returns buffer.
// 0x00401d10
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
    _vsnprintf(buffer, 512, format, args);
    buffer[511] = '\0';
    va_end(args);
    return buffer;
}

// sprintf with a string-table entry (id) as the format; returns buffer.
// 0x00401d30
char* __cdecl FormatResourceString(char* buffer, UINT id, ...)
{
    if (buffer == NULL)
        return NULL;
    va_list ap;
    if (LoadStringA(NULL, id, g_formatBuffer, sizeof g_formatBuffer) == 0)
        g_formatBuffer[0] = '\0';
    va_start(ap, id);
    _vsnprintf(buffer, 512, g_formatBuffer, ap);
    buffer[511] = '\0';
    va_end(ap);
    return buffer;
}
