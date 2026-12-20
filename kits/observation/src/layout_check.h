// ObservationKit.exe layout checks (shared by all programs): compile-time asserts that each reconstructed class has the
// size and member offsets the original binary uses. The reverse-engineering tools also read them as type evidence.
// Guarded so the native behaviour tests, built with 64-bit pointers, can disable them.
#pragma once
#include <stddef.h>

#ifndef VALIDATE_SIZE
#define VALIDATE_SIZE(T, n) static_assert(sizeof(T) == (n), #T " size")
#endif
#ifndef VALIDATE_OFFSET
#define VALIDATE_OFFSET(T, f, n) static_assert(offsetof(T, f) == (n), #T "::" #f " offset")
#endif
