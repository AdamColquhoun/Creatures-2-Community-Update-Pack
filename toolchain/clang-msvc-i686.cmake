# 32-bit Windows, Microsoft C++ ABI, built with clang and the MinGW-w64 Win32 headers.
# This is the configuration used to check the reconstruction against the original programs on Windows XP: the
# object files are compatible with MSVC 5 / MFC42.DLL (class layouts, vtables, name mangling, calling conventions).
# Needs: clang, llvm-ar and the MinGW-w64 i686 headers. Linking the executables also needs lld-link, llvm-dlltool,
# Python 3 and the MinGW-w64 i686 import libraries for the Windows DLLs (kernel32, user32, ...).
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR i686)
set(CMAKE_C_COMPILER   clang)
set(CMAKE_CXX_COMPILER clang++)
set(CMAKE_C_COMPILER_TARGET   i686-pc-windows-msvc)
set(CMAKE_CXX_COMPILER_TARGET i686-pc-windows-msvc)
set(CMAKE_AR llvm-ar)
# No MSVC runtime libraries are available, so CMake must not try to link a test executable.
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(C2_MINGW_INCLUDE "/usr/i686-w64-mingw32/sys-root/mingw/include" CACHE PATH "MinGW-w64 i686 include directory (Win32 headers)")
set(C2_MINGW_LIB "/usr/i686-w64-mingw32/sys-root/mingw/lib" CACHE PATH "MinGW-w64 i686 library directory (Windows DLL import libraries)")
set(C2_TOOLCHAIN clang-msvc)
