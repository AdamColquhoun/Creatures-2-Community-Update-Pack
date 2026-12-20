// Compile-time layout checks.
// The reconstructed classes must have exactly the sizes and field offsets of the original program, because other
// code (and the original's own machine code) reaches fields by offset. VALIDATE_SIZE and VALIDATE_OFFSET turn a
// wrong size or offset into a compile error. The reverse-engineering tools (ghidra-bridge `export source-types`)
// also read these lines as evidence of the types.
// Each macro is guarded so that the native behaviour tests, built with 64-bit pointers, can define them away.
#pragma once
#include <stddef.h>

#ifndef VALIDATE_SIZE
#define VALIDATE_SIZE(T, n) static_assert(sizeof(T) == (n), #T " size")
#endif
#ifndef VALIDATE_OFFSET
#define VALIDATE_OFFSET(T, f, n) static_assert(offsetof(T, f) == (n), #T "::" #f " offset")
#endif
