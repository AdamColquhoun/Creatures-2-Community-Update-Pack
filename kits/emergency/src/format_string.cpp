// Emergency.exe string-format helpers: sprintf into a caller's buffer, from a literal format or from a string
// resource. Same library as in Launcher.exe and the other kits; both bodies are byte-identical to Launcher.exe's
// FormatString 0x00401d10 / FormatResourceString 0x00401d30, only the addresses differ.
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

// RE_HOOK(FormatString, 0x00402bb0)
// RE_HOOK(FormatResourceString, 0x00402bd0)

// Scratch buffer for resource format strings.
// 0x00405468: the format text FormatResourceString loads (256 bytes); it keeps its contents between calls.
static char g_formatBuffer[256];  // 0x00405468, the original buffer: the link binds it

// Formats into buffer and returns it. No length limit: callers pass 512-byte buffers (CKitException's size).
// 0x00402bb0
char* __cdecl FormatString(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);
    return buffer;
}

// As FormatString, but the format text is string resource id.
// 0x00402bd0
char* __cdecl FormatResourceString(char* buffer, UINT id, ...)
{
    va_list ap;
    LoadStringA(NULL, id, g_formatBuffer, sizeof g_formatBuffer);
    va_start(ap, id);
    vsprintf(buffer, g_formatBuffer, ap);
    va_end(ap);
    return buffer;
}
