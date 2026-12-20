// Force-included first into every translation unit by the clang (MSVC ABI) build; see docs/BUILDING.md.
//
// Clang treats atoi as a pure function because of its name, even under -fno-builtin-atoi: a call whose result is
// unused is deleted, and identical calls are merged. The original compiler (MSVC 5) did neither. For example,
// InjectorKit's CAnalysisPage::FindWarnings calls atoi three times and ignores one result; clang would call it twice.
// Declaring atoi with an asm label keeps the same linker symbol (_atoi) under a name LLVM does not recognise.
// None of the other C runtime functions the build marks -fno-builtin gets such treatment (checked with -emit-llvm).
#ifdef __cplusplus
extern "C" {
#endif
int __cdecl atoi(const char*) __asm__("_atoi");
#ifdef __cplusplus
}
#endif
