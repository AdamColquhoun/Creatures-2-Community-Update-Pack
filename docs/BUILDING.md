# Building

Every source file of all 15 executables compiles without errors, with two different compilers. The reference build
also links the 15 executables, which run: see [Linking](#linking). The original executables were built with
Microsoft Visual C++ 5.0; neither build needs it, MFC headers or the Windows SDK.

## Requirements

| Build | Needs |
|---|---|
| Reference (clang, Microsoft ABI) | CMake 3.16+, clang, llvm-ar, lld-link and llvm-dlltool (LLVM 17 or later; checked with LLVM 23), Python 3, the MinGW-w64 **i686** headers and Win32 libraries |
| GCC (MinGW-w64) | CMake 3.16+, `i686-w64-mingw32-g++` (checked with GCC 16) |

On Fedora: `dnf install cmake clang llvm lld python3 mingw32-gcc-c++`. On Debian/Ubuntu:
`apt install cmake clang llvm lld python3 g++-mingw-w64-i686`. `mfc_min.h` and `mfc_app.h` in each folder declare the
parts of MFC 4.2 that the code uses.

To link executables that run you also need your own copy of the game: the build copies each executable's resources
(dialogs, menus, bitmaps, strings) from the original, so none of the game's data is in this repository.

## Commands

```sh
# Reference build: compiles and links; C2_ORIGINAL_DIR is the folder holding your Creatures2.exe and the kits
cmake -S . -B build-clang -DCMAKE_TOOLCHAIN_FILE=toolchain/clang-msvc-i686.cmake -DC2_ORIGINAL_DIR=/path/to/Creatures2
cmake --build build-clang -j

# GCC build (libraries only)
cmake -S . -B build-mingw -DCMAKE_TOOLCHAIN_FILE=toolchain/mingw-i686.cmake
cmake --build build-mingw -j

# One executable only
cmake --build build-clang --target creatures2_exe
```

The output is `<build>/<Program>.lib` for each executable, and with the reference build `<build>/<Program>.exe`.
Without `C2_ORIGINAL_DIR` the executables are linked without resources and do not run (CMake warns).
If the MinGW headers are not in `/usr/i686-w64-mingw32/sys-root/mingw/include` (the Fedora location), pass
`-DC2_MINGW_INCLUDE=<path>`; on Debian it is `/usr/i686-w64-mingw32/include`.

## The two builds

**Reference build (clang, Microsoft ABI).** The original executables were built with Microsoft Visual C++ 5.0 against
MFC 4.2 (`MFC42.DLL`). This build produces object files with the same C++ ABI: class layouts, vtables, name
mangling and calling conventions. It is the build that was linked into the real game process and compared against
the original code on Windows XP. The flags in `CMakeLists.txt` are the ones used for that check:

| Flag | Why |
|---|---|
| `-O1 -g`, no `_DEBUG` (build type `RelWithDebInfo`, the default) | As checked. CMake would otherwise pick Debug for this toolchain. |
| `--target=i686-pc-windows-msvc`, `-fms-extensions` | 32-bit Windows with the Microsoft C++ ABI. |
| `-fno-delete-null-pointer-checks` | MFC tests `this == NULL` (for example in `CGdiObject::GetSafeHandle`). MSVC 5 keeps the test; clang would delete it. |
| `-fno-threadsafe-statics` | MSVC 5 had no thread-safe static locals. |
| `-fno-builtin-<fn>` for 27 C runtime functions | The original calls these out of line. Clang must not expand or merge them. |
| `-include no_builtin_labels.h` | Stops clang from treating `atoi` as a pure function (see the header). |
| `-include msvc_prelude.h` | Makes MFC message-map member pointers 4 bytes, as in MFC 4.2. |
| `-include windows.h` | The sources assume the Win32 headers are already included. |
| `-mstack-probe-size=65536` (Emergency only) | `Emergency.exe` has no stack-probe helper (`_chkstk`). |

The helper headers are in `toolchain/msvc-shim/`. Only MinGW's Win32 headers are used; no MinGW library is.

**GCC build (MinGW-w64).** It uses a different C++ ABI, so its output cannot call `MFC42.DLL` and cannot be linked
into executables. It is there as a second compiler: it catches non-portable code, and its warnings (especially `-Wmaybe-uninitialized`)
helped find bugs of the original.

**Language standard.** C++17 with GNU extensions. C++20 does not work: the brain code has a variable named `concept`,
which became a keyword in C++20.

## Warnings

Some warnings come from code that copies the original on purpose. These are switched off for the whole build:

| Warning | Why it is off |
|---|---|
| `invalid-offsetof` | `layout_check.h` uses `offsetof` on MFC-style classes to prove that every field is at its original offset. |
| `tautological-undefined-compare`, `nonnull-compare` | MFC-style `this == NULL` tests, which the original makes. |
| `macro-redefined` | `mfc_app.h` repeats two common-dialog flags (`OFN_HIDEREADONLY`, `OFN_OVERWRITEPROMPT`) with the same values as the Win32 headers. |
| `write-strings` (GCC) | MFC 4.2-era code passes string literals as `char*`. |
| `c++20-compat` (GCC) | The variable named `concept`. |

The remaining warnings are left on: 37 in the reference build and 404 in the GCC build (62 distinct; GCC repeats a header's warning for every file that includes it). Each one was
reviewed. Most point at behaviour of the original that the code keeps on purpose: uninitialised variables, a
`char` compared with values above 127, a `printf` format given a `long`. These places are marked in the source with
`ORIGINAL BUG:`, `ORIGINAL QUIRK:` or `LOGIC NOTE:`. **Do not "fix" them:** a fix would change behaviour.

## Linking

The reference build links each executable from its library, with these parts (`CMakeLists.txt`, `tools/link/`):

1. **Import libraries.** MFC42.DLL exports by number only. `mfc_ordinals.py` reads the `// ordinal N` comments in the
   program's MFC headers and pairs each with the exact name clang gives the declaration; `make_implibs.py` writes
   `mfc42.lib`, and `msvcrt.lib` and `msvcirt.lib` from the export lists, with `llvm-dlltool`.
2. **Start-up code**, `toolchain/crt0/c2_crt0.cpp`. New code, not reconstructed: Visual C++'s start-up library was
   linked into every original, and it is Microsoft's. This replacement does the same steps in the same order, and
   supplies the few helpers the originals carried in their own image (see the file).
3. **Resources**, copied by `extract_res.py` from the original executable in `C2_ORIGINAL_DIR`.
4. **Names the code uses but does not define** ([link-gaps.md](link-gaps.md)): `<program>/link/link_aliases.txt` and
   `<program>/src/link_globals.cpp`, for Creatures2.exe and NornVerter.exe.
5. `lld-link`, with the originals' image header: Windows 4.0 subsystem, loaded at 0x400000.

**Running.** Copy an executable into the game's folder in place of the original (keep the original). It needs
`MFC42.DLL`, `MSVCRT.DLL` and `MSVCIRT.DLL`, which Windows or the game's installer provide. As in the original,
Creatures2.exe started on its own only registers itself and quits: the Launcher starts it through OLE automation
(`Creatures2.exe /Automation` does the same).

**How it was checked.** Each executable was run under Wine with the game installed, against the original.
The start-up screens of the 13 programs other than Creatures2.exe and NornVerter.exe are pixel for pixel the same,
and NornVerter.exe's window matches with the game running.
Creatures2.exe loads the world and shows the same screen, apart from the animation. Every compiled vtable was compared
slot by slot with the original's, as were the starting values of the global variables and the MFC class records.
One known difference remains: the kits' property sheets (`CBaseSheet` and the sheets derived from it) have, in the
original, a `PostNcDestroy` that only passes on to `CWnd::PostNcDestroy`; the reconstruction leaves it out. The
behaviour is the same.

## Changes made for linking

The XP check ran the reconstructed code inside the original game, which supplied its data, its MFC class records and
its vtables. A standalone link has to supply them itself, and that exposed things the check could not see. Every change
is listed here. None changes what a reconstructed function does; the corrections bring data and declarations into line
with the original executables.

**New files** (not reconstructed code): `toolchain/crt0/c2_crt0.cpp`, `tools/link/`, `game/src/link_globals.cpp`,
`kits/nornverter/src/link_globals.cpp` (each global with its original address and starting value), and
`game/link/link_aliases.txt`, `kits/nornverter/link/link_aliases.txt`.

**Definitions added to the source:**
- The application objects `theApp`: `kits/launcher/src/launcher_app.cpp` (0x0040c698) and `game/src/sfc_app.cpp`
  (0x00481290). The original builds them in compiler-generated initialisers.
- NornVerter.exe's cursor sprite globals. NornVerter.exe has its own copy of the 15 (`g_cursorSaved` ..
  `g_cursorSourceRect`, 0x0041f5d8 to 0x0041f62f, 0x60a00 below Creatures2.exe's), reset by its start-up routine
  0x0040dc60 and released by its shutdown routine 0x0040dcd0. `sfc_view.h` declared them but nothing defined them;
  `kits/nornverter/src/cursor_globals.cpp` now does, as Creatures 2 does in `cursor_sprite.cpp`.
- The cursor globals' starting values, in both programs: `g_cursorImage` and `g_cursorOverlay` -1, and
  `g_cursorSourceRect` 64 by 64, as the original start-up routines (Creatures2.exe 0x00445970) set them.
- NornVerter.exe: the `CRoom` class record (`room.cpp`) and `Voice::~Voice` (`voice.cpp`), which the original's
  compiler generated.
- MFC template code that the original instantiated: `CMap` and `CArray::Serialize` (and MFC's `CPlex` helper) in
  `mfc_min.h` of Creatures2.exe and NornVerter.exe, as MFC 4.2 has them, checked against Creatures2.exe 0x004421f0 to
  0x00442560.

**Corrections of data the XP check could not see:**
- Class record schemas. Seven classes in Creatures2.exe (`CDoor`, `CGenome`, `Macro`, `MapData`, `COrgan`,
  `CReceptor`, `ToolState`) and five in NornVerter.exe had schema 1; the originals' records have
  `VERSIONABLE_SCHEMA | 1` or `| 2`. With schema 1, MFC refuses a saved world ("Unexpected file format").
- `SFCDoc`'s record: schema `VERSIONABLE_SCHEMA | 2` (was 0xFFFF), registered with MFC as in the original. `CMacroHolder`
  is no longer registered: the original does not register it. NornVerter.exe's `CRoom` is registered, as in the original.
- NornVerter.exe's `g_scripts` has 600 entries (`macro.h`), as its initialiser builds it; Creatures2.exe's has 1000.

**MFC declarations** (`mfc_min.h`, `mfc_app.h`; these stand in for MFC's headers):
- `HtmlHelpA`, `DirectDrawCreate` and `DirectSoundCreate` carry `extern "C"`: their libraries export them with C
  linkage (in `mfc_app.h`, `sfc_app.h`, `render_target.h` and `sound_manager.h`). This changes only the name the
  linker looks for. It was checked with the XP replay: the functions that call them ended in exactly the same state
  as the original code, before and after.
- MFC's own overrides of inherited virtual functions, declared in each MFC class (blocks marked `(linking)`, Microsoft
  ABI only). Without them the vtables compiled here held the base class's version: a dialog's `GetRuntimeClass`
  answered `CObject`, so MFC's checks failed and dialogs never initialised. The same for `CGdiObject::GetRuntimeClass`.
- `CRuntimeClass::m_pNextClass` is `mutable`: MFC links the class records into a list when the program starts, and
  the compiler would otherwise put these constant records in read-only memory.
- `CCommandLineInfo` is 0x24 bytes (was 0x20): MFC42's constructor sets four strings, and wrote past the smaller object.
- The `// ordinal N` comments of the MFC variables that Creatures2.exe and NornVerter.exe import (`data ordinal N`).

**Build:** `tools/link/extra_imports.tsv` maps `hypot` to MSVCRT's `_hypot` (the MinGW headers' `hypotf` calls
`hypot`; XP's MSVCRT exports only `_hypot`).
