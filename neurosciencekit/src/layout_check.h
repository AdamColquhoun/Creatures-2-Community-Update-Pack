// Compile-time layout checks: VALIDATE_SIZE / VALIDATE_OFFSET assert that a reconstructed class has the size and member
// offsets the original NeuroscienceKit.exe relies on (shared by every program). The ghidra-bridge `export source-types`
// tool also reads them as type evidence. Guarded so the native behaviour tests, built with 64-bit pointers, can turn
// them off.
#pragma once
#include <stddef.h>

#ifndef VALIDATE_SIZE
#define VALIDATE_SIZE(T, n) static_assert(sizeof(T) == (n), #T " size")
#endif
#ifndef VALIDATE_OFFSET
#define VALIDATE_OFFSET(T, f, n) static_assert(offsetof(T, f) == (n), #T "::" #f " offset")
#endif
