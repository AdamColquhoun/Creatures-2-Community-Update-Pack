// Creatures2.exe processor check.
// A single free function that asks the processor to identify itself with the CPUID instruction. It is called once at
// start-up from SFCApp::InitInstance (src/sfc_app.cpp) and declared in src/sfc_app.h. Older processors without CPUID
// raise an illegal-instruction fault, which the structured exception handler turns into a 0 result.
#include <windows.h>
#include <intrin.h>
#include "sfc_app.h"

// RECONSTRUCTION NOTE: GCC and Clang (used for the MinGW syntax check) have no SEH keywords, so __try / __except are
// read there as an ordinary C++ try / catch. The original, built with MSVC, uses real structured exception handling.
#if !defined(_MSC_VER) && !defined(__try)  // GCC / Clang (the MinGW syntax check) have no SEH keywords: read as try / catch
#define __try try
#define __except(filter) catch (...)
#endif

// RE_HOOK(InitialiseTables, 0x0040e770)

// Returns the processor signature: CPUID function 1's EAX masked to its low 14 bits (stepping, model, family and
// processor type), or 0 when CPUID faults (caught by __try / __except(EXCEPTION_EXECUTE_HANDLER)).
// RECONSTRUCTION NOTE: the name InitialiseTables is a guess and does not describe what the function does; it is kept
// because the validation tools know the function by it.
// ORIGINAL QUIRK: SFCApp::InitInstance ignores the returned value, so the check has no effect on the game.
// 0x0040e770
int __cdecl InitialiseTables()
{
    int signature;
    __try {
        int info[4];
        __cpuid(info, 1);
        signature = info[0] & 0x3fff;  // bits 0-3 stepping, 4-7 model, 8-11 family, 12-13 processor type
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
    return signature;
}
