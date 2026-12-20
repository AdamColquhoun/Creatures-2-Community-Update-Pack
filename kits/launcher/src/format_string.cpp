// Launcher.exe sprintf-style helpers used to build error messages. Shared library code: both bodies are
// byte-identical to NeuroscienceKit.exe's. Declared in src/kit.h.
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

// RE_HOOK(FormatString, 0x00401d10)
// RE_HOOK(FormatResourceString, 0x00401d30)

static char g_formatBuffer[256];  // 0x0040c480, the original buffer: the link binds it

// sprintf into buffer; returns buffer.
// 0x00401d10
char* __cdecl FormatString(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);
    return buffer;
}

// sprintf with a string-table entry (id) as the format; returns buffer.
// 0x00401d30
char* __cdecl FormatResourceString(char* buffer, UINT id, ...)
{
    va_list ap;
    LoadStringA(NULL, id, g_formatBuffer, sizeof g_formatBuffer);
    va_start(ap, id);
    vsprintf(buffer, g_formatBuffer, ap);
    va_end(ap);
    return buffer;
}
