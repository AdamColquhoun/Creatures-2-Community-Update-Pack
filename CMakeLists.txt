# Creatures 2 (1998) reconstructed source: build definition.
#
# Builds one static library per program from every translation unit in <program>/src (game/ and kits/<kit>/). With the reference (clang)
# toolchain it also links each library into its executable; see docs/BUILDING.md.
#
#   cmake -S . -B build-clang -DCMAKE_TOOLCHAIN_FILE=toolchain/clang-msvc-i686.cmake   (reference build)
#   cmake -S . -B build-mingw -DCMAKE_TOOLCHAIN_FILE=toolchain/mingw-i686.cmake        (GCC build)
#   cmake --build build-clang -j
#
# Linking: set C2_ORIGINAL_DIR to the folder of your own copy of the game (the one holding Creatures2.exe and the
# kits); their resources (dialogs, bitmaps, strings) are copied from there into the new executables.
cmake_minimum_required(VERSION 3.16)
# The XP checks used -O1 without _DEBUG. Set the default here, before project(): for a Microsoft-ABI toolchain CMake
# would otherwise pick Debug (-O0 -D_DEBUG). The Microsoft runtime-library flags (-D_DLL -D_MT, a default C runtime
# library) are left out too; the link names its libraries itself.
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type (RelWithDebInfo: -O1 -g, as checked)")
endif()
set(CMAKE_MSVC_RUNTIME_LIBRARY "")
project(Creatures2Reconstruction LANGUAGES CXX)

if(NOT CMAKE_SYSTEM_NAME STREQUAL "Windows" OR NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "This code targets 32-bit Windows. Configure with one of the toolchain files in toolchain/.")
endif()

# C++17 with GNU extensions. Not C++20: the brain code has a variable named `concept`, a keyword since C++20.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)
# -O1, as checked: optimisation does not change behaviour, but -O1 keeps code shapes comparable.
set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "-O1 -g")

# Warnings that the reconstruction triggers on purpose, everywhere. Each is explained in docs/BUILDING.md.
set(C2_QUIET_WARNINGS
    -Wno-invalid-offsetof          # layout_check.h checks MFC-style class layouts with offsetof
    -Wno-macro-redefined           # mfc_app.h repeats a few Win32 flags with the same values
)

if(C2_TOOLCHAIN STREQUAL "clang-msvc")
    set(C2_SHIM ${CMAKE_SOURCE_DIR}/toolchain/msvc-shim)
    set(C2_FLAGS
        -fms-extensions -fno-ms-compatibility
        -fno-delete-null-pointer-checks   # MSVC 5 keeps MFC's `this == NULL` checks; clang would delete them
        -fno-threadsafe-statics           # MSVC 5 has no thread-safe local statics
        -D_X86_=1 -D__USE_MINGW_ANSI_STDIO=0
        "SHELL:-include no_builtin_labels.h" "SHELL:-include msvc_prelude.h" "SHELL:-include windows.h"
        ${C2_QUIET_WARNINGS}
        -Wno-tautological-undefined-compare   # the same `this == NULL` checks
    )
    # C runtime functions the original calls out of line; clang must not expand or fold them.
    foreach(fn atoi strchr strncpy sprintf vsprintf floor pow memmove tolower iswspace free fgets fopen fclose fseek
               ftell rand srand time ctime strtoul strdup _strdup _stricmp _itoa exit)
        list(APPEND C2_FLAGS -fno-builtin-${fn})
    endforeach()
    set(C2_INCLUDES ${C2_SHIM})
    set(C2_SYSTEM_INCLUDES ${C2_MINGW_INCLUDE})
else()
    set(C2_FLAGS -Wall ${C2_QUIET_WARNINGS} -Wno-c++20-compat -Wno-nonnull-compare -Wno-write-strings)
    set(C2_INCLUDES)
    set(C2_SYSTEM_INCLUDES)
endif()

# c2_add_program(<target> <folder> <original executable name> [extra compile options...])
function(c2_add_program folder path exe)
    file(GLOB sources CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/${path}/src/*.cpp)
    add_library(${folder} STATIC ${sources})
    target_include_directories(${folder} PRIVATE ${path}/src ${C2_INCLUDES})
    target_include_directories(${folder} SYSTEM PRIVATE ${C2_SYSTEM_INCLUDES})
    target_compile_options(${folder} PRIVATE ${C2_FLAGS} ${ARGN})
    set_target_properties(${folder} PROPERTIES OUTPUT_NAME ${exe} PREFIX "" SUFFIX ".lib")
endfunction()

# ---------------------------------------------------------------------------------------------------- linking
# Only the reference build links: MFC42.DLL is a Microsoft C++ ABI library, which GCC's code cannot call.
# Per program: the MFC ordinal table from its own MFC headers, the MFC42 / MSVCRT / MSVCIRT import libraries, the
# start-up code (toolchain/crt0/c2_crt0.cpp, which is new code, not reconstructed), the original's resources, then
# lld-link. tools/link/ has the scripts.
if(C2_TOOLCHAIN STREQUAL "clang-msvc")
    set(C2_ORIGINAL_DIR "" CACHE PATH "Folder of the original Creatures 2 executables, for their resources")
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    find_program(C2_LLD_LINK lld-link REQUIRED)
    find_program(C2_DLLTOOL llvm-dlltool REQUIRED)
    if(NOT C2_ORIGINAL_DIR)
        message(WARNING "C2_ORIGINAL_DIR is not set: the executables are linked without their resources (dialogs, "
                        "bitmaps, strings) and will not run. Set it to the folder of your copy of the game.")
    endif()
    # the flags the MFC ordinal probe compiles the program's MFC headers with
    set(C2_PROBE_FLAGS -fms-extensions -fno-ms-compatibility -D_X86_=1 -D__USE_MINGW_ANSI_STDIO=0 -I${C2_SHIM}
        -isystem ${C2_MINGW_INCLUDE} -include no_builtin_labels.h -include msvc_prelude.h -include windows.h)
    set(C2_WINDOWS_LIBS kernel32 user32 gdi32 advapi32 shell32 comctl32 ole32 oleaut32 winmm ddraw dsound)
endif()

# c2_link_program(<target> <folder> <executable name> <MFC version>)
function(c2_link_program folder path exe mfc_version)
    set(dir ${CMAKE_BINARY_DIR}/link/${folder})
    set(src ${CMAKE_SOURCE_DIR}/${path}/src)
    file(GLOB mfc_headers ${src}/mfc_*.h)
    add_custom_command(OUTPUT ${dir}/mfc_ordinals.tsv
        COMMAND ${CMAKE_COMMAND} -E make_directory ${dir}
        COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/tools/link/mfc_ordinals.py ${CMAKE_SOURCE_DIR}/${path}
                ${dir}/mfc_ordinals.tsv ${C2_PROBE_FLAGS}
        DEPENDS ${mfc_headers} ${CMAKE_SOURCE_DIR}/tools/link/mfc_ordinals.py VERBATIM)
    set(implibs ${dir}/mfc42.lib ${dir}/msvcrt.lib ${dir}/msvcirt.lib)
    add_custom_command(OUTPUT ${implibs}
        COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/tools/link/make_implibs.py ${dir}/mfc_ordinals.tsv ${dir}
        DEPENDS ${dir}/mfc_ordinals.tsv ${CMAKE_SOURCE_DIR}/tools/link/make_implibs.py
                ${CMAKE_SOURCE_DIR}/tools/link/extra_imports.tsv ${CMAKE_SOURCE_DIR}/tools/link/msvcrt_exports.txt
                ${CMAKE_SOURCE_DIR}/tools/link/msvcirt_exports.txt VERBATIM)
    add_library(${folder}_crt0 OBJECT ${CMAKE_SOURCE_DIR}/toolchain/crt0/c2_crt0.cpp)
    target_compile_options(${folder}_crt0 PRIVATE -fms-extensions -fno-ms-compatibility -D_X86_=1
        -D__USE_MINGW_ANSI_STDIO=0 -DC2_MFC_VERSION=${mfc_version})
    target_include_directories(${folder}_crt0 SYSTEM PRIVATE ${C2_MINGW_INCLUDE})
    set(res)
    if(C2_ORIGINAL_DIR)
        set(res ${dir}/${exe}.res)
        add_custom_command(OUTPUT ${res}
            COMMAND ${CMAKE_COMMAND} -E make_directory ${dir}
            COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/tools/link/extract_res.py ${C2_ORIGINAL_DIR}/${exe}.exe ${res}
            DEPENDS ${C2_ORIGINAL_DIR}/${exe}.exe ${CMAKE_SOURCE_DIR}/tools/link/extract_res.py VERBATIM)
    endif()
    set(winlibs)
    foreach(lib ${C2_WINDOWS_LIBS})
        list(APPEND winlibs ${C2_MINGW_LIB}/lib${lib}.a)
    endforeach()
    # <folder>/link/link_aliases.txt: /alternatename options for the names in docs/link-gaps.md; '#' lines are comments,
    # which lld-link's response files do not allow, so the options are copied to one in the build directory
    set(link_options)
    set(link_rsp)
    set(aliases ${CMAKE_SOURCE_DIR}/${path}/link/link_aliases.txt)
    if(EXISTS ${aliases})
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${aliases})
        file(STRINGS ${aliases} alias_lines REGEX "^/")
        list(JOIN alias_lines "\n" alias_text)
        set(link_rsp ${dir}/aliases.rsp)
        file(WRITE ${link_rsp} "${alias_text}\n")
        set(link_options @${link_rsp})
    endif()
    # /lldmingw: lld's automatic imported-variable fix-ups (see c2_crt0.cpp); /nodefaultlib: only these inputs.
    # The image header as the originals': Windows 4.0 subsystem, loaded at 0x400000, no DEP or terminal-server flags.
    add_custom_command(OUTPUT ${CMAKE_BINARY_DIR}/${exe}.exe
        COMMAND ${C2_LLD_LINK} /nologo /lldmingw /nodefaultlib /machine:x86 /subsystem:windows,4.0
                /dynamicbase:no /nxcompat:no /tsaware:no /entry:WinMainCRTStartup /out:${CMAKE_BINARY_DIR}/${exe}.exe /map:${dir}/${exe}.map
                $<TARGET_OBJECTS:${folder}_crt0> /wholearchive:$<TARGET_FILE:${folder}> ${implibs} ${winlibs} ${res}
                ${link_options}
        DEPENDS ${folder} ${folder}_crt0 $<TARGET_OBJECTS:${folder}_crt0> ${implibs} ${res} ${link_rsp}
        COMMAND_EXPAND_LISTS VERBATIM)
    add_custom_target(${folder}_exe ALL DEPENDS ${CMAKE_BINARY_DIR}/${exe}.exe)
endfunction()

# c2_program(<target> <folder> <executable name> [MFC version])
function(c2_program folder path exe)
    set(mfc_version 0x600)
    if(ARGN)
        set(mfc_version ${ARGN})
    endif()
    if(C2_TOOLCHAIN STREQUAL "clang-msvc" AND folder STREQUAL "emergency")
        # Emergency.exe has no stack-probe helper (_chkstk); keep clang from emitting calls to one for large frames.
        c2_add_program(${folder} ${path} ${exe} -mstack-probe-size=65536)
    else()
        c2_add_program(${folder} ${path} ${exe})
    endif()
    if(C2_TOOLCHAIN STREQUAL "clang-msvc")
        c2_link_program(${folder} ${path} ${exe} ${mfc_version})
    endif()
endfunction()

c2_program(creatures2      game                 Creatures2)
c2_program(launcher        kits/launcher        Launcher)
c2_program(emergency       kits/emergency       Emergency 0x421)   # built with Visual C++ 5.0's MFC (see c2_crt0.cpp)
c2_program(hatchery        kits/hatchery        Hatchery)
c2_program(nornverter      kits/nornverter      NornVerter)
c2_program(breederskit     kits/breederskit     BreedersKit)
c2_program(chronicles      kits/chronicles      ChroniclesKit)
c2_program(ecologykit      kits/ecologykit      EcologyKit)
c2_program(graveyardkit    kits/graveyardkit    GraveyardKit)
c2_program(healthkit       kits/healthkit       HealthKit)
c2_program(injectorkit     kits/injectorkit     InjectorKit)
c2_program(neurosciencekit kits/neurosciencekit NeuroscienceKit)
c2_program(observation     kits/observation     ObservationKit)
c2_program(ownerkit        kits/ownerkit        OwnerKit)
c2_program(sciencekit      kits/sciencekit      ScienceKit)

# Optional targets to install bundled official data/add-ons (and rebuilt executables) into C2_ORIGINAL_DIR.
if(C2_ORIGINAL_DIR)
    add_custom_target(install_addons
        COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/tools/install_addons.py ${C2_ORIGINAL_DIR}
        COMMENT "Installing official updates, Life Kit #1 & #2, and Bony Grendels into ${C2_ORIGINAL_DIR}"
        VERBATIM)
    if(C2_TOOLCHAIN STREQUAL "clang-msvc")
        add_custom_target(install_update_pack
            COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/tools/install_addons.py ${C2_ORIGINAL_DIR} --exe-dir ${CMAKE_BINARY_DIR}
            DEPENDS creatures2_exe launcher_exe emergency_exe hatchery_exe nornverter_exe
                    breederskit_exe chronicles_exe ecologykit_exe graveyardkit_exe healthkit_exe
                    injectorkit_exe neurosciencekit_exe observation_exe ownerkit_exe sciencekit_exe
            COMMENT "Installing full Creatures 2 Update Pack (15 executables + official updates + add-ons) into ${C2_ORIGINAL_DIR}"
            VERBATIM)
    endif()
endif()

# Self-contained Windows 95 / Windows 98 / Windows 2000 GUI Setup EXE
if(C2_TOOLCHAIN STREQUAL "clang-msvc")
    add_custom_target(build_installer
        COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/tools/build_installer.py
                --exe-dir ${CMAKE_BINARY_DIR}
                --out ${CMAKE_SOURCE_DIR}/dist/Creatures2_Community_Update_Pack_Setup.exe
        DEPENDS creatures2_exe launcher_exe emergency_exe hatchery_exe nornverter_exe
                breederskit_exe chronicles_exe ecologykit_exe graveyardkit_exe healthkit_exe
                injectorkit_exe neurosciencekit_exe observation_exe ownerkit_exe sciencekit_exe
        COMMENT "Building Windows 95/98/2000 installer -> dist/Creatures2_Community_Update_Pack_Setup.exe"
        VERBATIM)
endif()
