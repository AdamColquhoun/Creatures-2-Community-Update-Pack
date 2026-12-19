// Compile-time checks that each reconstructed class has the same size and field offsets as in the
// original ChroniclesKit.exe (shared by all programs). The ghidra-bridge `export source-types` tool
// also reads these as type evidence. Guarded so the native behaviour tests, built with 64-bit
// pointers, can disable them.
#pragma once
#include <stddef.h>

#ifndef VALIDATE_SIZE
#define VALIDATE_SIZE(T, n) static_assert(sizeof(T) == (n), #T " size")
#endif
#ifndef VALIDATE_OFFSET
#define VALIDATE_OFFSET(T, f, n) static_assert(offsetof(T, f) == (n), #T "::" #f " offset")
#endif
