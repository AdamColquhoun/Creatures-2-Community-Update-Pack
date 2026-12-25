// Start-up code for linking the reconstructed programs into executables.
//
// NOT RECONSTRUCTED CODE. The original executables were linked with Visual C++'s static start-up library (the
// part of MSVCRT.LIB and MFCS42.LIB that is copied into every program). That code is Microsoft's and is not part of
// this repository, so this file provides a small replacement. It does what the original's start-up does, in the
// same order (checked against Launcher.exe's entry point 0x004078fa):
//   __set_app_type(GUI), the file mode globals, __setusermatherr, _controlfp(_PC_53), C initialisers,
//   __getmainargs, C++ static constructors, WinMain(GetModuleHandle(NULL), NULL, command line, show), exit.
// WinMain only calls AfxWinMain (MFC42.DLL ordinal 1576), as the original's does.
//
// It also supplies what clang emits but Visual C++ 5.0 did not, or what the original carried in its own image:
// - ___CxxFrameHandler3: clang's C++ exception tables are version 3 (magic 0x19930522); XP's MSVCRT.DLL only knows
//   version 0 (0x19930520). Version 3 tables start with the same fields, so the handler sets the version to 0
//   and passes on to MSVCRT's __CxxFrameHandler. With version 0, catch (...) also catches system exceptions, as
//   it did in the originals.
// - __chkstk: the stack probe for functions with large locals (the original has its own copy, VC5's _chkstk).
// - the type_info vtable that run-time type information points at (the original has its own copy).
// - ___std_terminate, _fltused, and HtmlHelpA (htmlhelp.lib's loader for hhctrl.ocx, also carried by the originals).
// - The import fix-ups. The code takes the address of variables MFC42.DLL exports (message maps, CWnd::wndTop, ...)
//   directly, where the original read it through the import table. The linker (lld-link /lldmingw) records each
//   such use in a list, and the start-up code writes the DLL's real address into each before anything runs.
#pragma clang diagnostic ignored "-Wdll-attribute-on-redeclaration"  // MinGW's headers declare some of these without it
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern "C" {
// MSVCRT.DLL
__declspec(dllimport) void __cdecl __set_app_type(int);
__declspec(dllimport) int* __cdecl __p__fmode(void);
__declspec(dllimport) int* __cdecl __p__commode(void);
__declspec(dllimport) void __cdecl __setusermatherr(int(__cdecl*)(struct _exception*));
__declspec(dllimport) unsigned int __cdecl _controlfp(unsigned int, unsigned int);
__declspec(dllimport) void __cdecl _initterm(void(__cdecl**)(void), void(__cdecl**)(void));
__declspec(dllimport) int __cdecl __getmainargs(int*, char***, char***, int, int*);
__declspec(dllimport) void __cdecl exit(int);
__declspec(dllimport) char* _acmdln;

// lld-link /lldmingw: the import fix-up list, and the image base
extern char __RUNTIME_PSEUDO_RELOC_LIST__[];
extern char __RUNTIME_PSEUDO_RELOC_LIST_END__[];
extern IMAGE_DOS_HEADER __ImageBase;

int _fltused = 0x9875;
}

// AfxWinMain, MFC42.DLL ordinal 1576 (tools/link/extra_imports.tsv)
int __stdcall AfxWinMain(HINSTANCE, HINSTANCE, LPSTR, int);
// MSVCRT.DLL's terminate
void __cdecl terminate();

// The C (.CRT$XI*) and C++ (.CRT$XC*) initialiser tables: the linker sorts each group's sections by name, so these
// mark the start and end of what the compiler puts between them.
typedef void(__cdecl* Initializer)(void);
#pragma section(".CRT$XIA", read)
#pragma section(".CRT$XIZ", read)
#pragma section(".CRT$XCA", read)
#pragma section(".CRT$XCZ", read)
extern "C" {
__declspec(allocate(".CRT$XIA")) Initializer __xi_a[] = {0};
__declspec(allocate(".CRT$XIZ")) Initializer __xi_z[] = {0};
__declspec(allocate(".CRT$XCA")) Initializer __xc_a[] = {0};
__declspec(allocate(".CRT$XCZ")) Initializer __xc_z[] = {0};
}

// The MFC version each original was built against: 0x600 (Visual C++ 6.0's MFC 4.2) for all but Emergency.exe,
// which passes 0x421 (Visual C++ 5.0). CMake sets it per program.
#ifndef C2_MFC_VERSION
#define C2_MFC_VERSION 0x600
#endif

// MFC's AfxInitialize(FALSE, C2_MFC_VERSION), which every original runs as its first C++ initialiser (MFCS42.LIB's
// appmodul.obj, in the "lib" initialiser group .CRT$XCL, before the program's own in .CRT$XCU; Launcher.exe
// 0x00407ab0): the module state is marked as an application's (m_bDLL = FALSE at +0x14), MFC's version stored
// (+0x1040), and the ANSI code page selected for multi-byte strings.
class AFX_MODULE_STATE;
AFX_MODULE_STATE* __stdcall AfxGetModuleState();  // MFC42.DLL ordinal 1168
extern "C" __declspec(dllimport) int __cdecl _setmbcp(int);
static void __cdecl AfxInitializeApp(void)
{
    char* state = (char*)AfxGetModuleState();
    if (state == NULL) return;
    state[0x14] = 0;
    *(DWORD*)(state + 0x1040) = C2_MFC_VERSION;
    _setmbcp(-3);  // _MB_CP_ANSI
}
#pragma section(".CRT$XCL", read)
__declspec(allocate(".CRT$XCL")) __attribute__((used)) static Initializer s_afxInitialize = AfxInitializeApp;

static int s_fmode = 0, s_commode = 0;  // the original's _fmode / _commode globals: both 0 (text mode, no commit)

static int __cdecl UserMathErr(struct _exception*) { return 0; }  // the default _matherr: no handling

// Writes the DLL's address into every use of an imported variable (the lld /lldmingw "pseudo relocation" list,
// version 2: a 12-byte header 0, 0, 1, then one entry per use: the import slot, the place, and its size in bits).
// (lld requires the routine under MinGW's name for it, _pei386_runtime_relocator)
extern "C" void _pei386_runtime_relocator(void)
{
    char* p = __RUNTIME_PSEUDO_RELOC_LIST__;
    char* end = __RUNTIME_PSEUDO_RELOC_LIST_END__;
    if (end - p < 12) return;
    DWORD* header = (DWORD*)p;
    if (header[0] != 0 || header[1] != 0 || header[2] != 1) ExitProcess(255);  // only version 2 is produced
    char* base = (char*)&__ImageBase;
    for (p += 12; p + 12 <= end; p += 12) {
        DWORD* entry = (DWORD*)p;
        char* slot = base + entry[0];
        char* place = base + entry[1];
        if ((entry[2] & 0xff) != 32) ExitProcess(255);  // only 32-bit uses occur on x86
        DWORD old = 0;
        if (!VirtualProtect(place, 4, PAGE_EXECUTE_READWRITE, &old)) ExitProcess(255);
        *(INT_PTR*)place = *(INT_PTR*)place - (INT_PTR)slot + *(INT_PTR*)slot;
        VirtualProtect(place, 4, old, &old);
    }
}

extern "C" int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR commandLine, int show)
{
    return AfxWinMain(instance, previous, commandLine, show);
}

extern "C" void WinMainCRTStartup(void)
{
    _pei386_runtime_relocator();
    __set_app_type(2);  // _GUI_APP
    *__p__fmode() = s_fmode;
    *__p__commode() = s_commode;
    __setusermatherr(UserMathErr);
    _controlfp(0x10000, 0x30000);  // _PC_53: 53-bit floating-point precision, as Visual C++ programs start
    _initterm(__xi_a, __xi_z);
    int argc;
    char** argv;
    char** envp;
    int startInfo = 0;
    __getmainargs(&argc, &argv, &envp, 0, &startInfo);
    _initterm(__xc_a, __xc_z);
    // The command line after the program name (which may be in quotes) and the spaces that follow it.
    static unsigned char emptyCmd[] = "";
    unsigned char* cmd = (unsigned char*)_acmdln;
    if (cmd == NULL) {
        cmd = emptyCmd;
    } else if (*cmd == '"') {
        while (*++cmd != '"' && *cmd != 0) {
        }
        if (*cmd == '"') cmd++;
    } else {
        while (*cmd > ' ') cmd++;
    }
    while (*cmd != 0 && *cmd <= ' ') cmd++;
    STARTUPINFOA si = {0};
    si.cb = sizeof(si);
    GetStartupInfoA(&si);
    int result = WinMain(GetModuleHandleA(NULL), NULL, (LPSTR)cmd,
                         (si.dwFlags & STARTF_USESHOWWINDOW) ? si.wShowWindow : SW_SHOWDEFAULT);
    exit(result);
}

extern "C" void __std_terminate(void) { terminate(); }

// htmlhelp.lib's HtmlHelpA, which the originals carry in their own image (HealthKit.exe 0x0040d9d0): on first use
// hhctrl.ocx is loaded, from the path registered for the HTML Help control if there is one, else by name, and
// its export 14 (HtmlHelpA) is looked up. Once either step fails, every call returns NULL.
static HMODULE s_hhctrl;
static FARPROC s_htmlHelp;
static BOOL s_htmlHelpFailed;
extern "C" HWND WINAPI HtmlHelpA(HWND caller, LPCSTR file, UINT command, DWORD_PTR data)
{
    if (s_hhctrl == NULL && !s_htmlHelpFailed) {
        char path[MAX_PATH];
        HKEY key;
        if (RegOpenKeyExA(HKEY_CLASSES_ROOT, "CLSID\\{ADB880A6-D8FF-11CF-9377-00AA003B7A11}\\InprocServer32", 0,
                          KEY_READ, &key) == ERROR_SUCCESS) {
            DWORD type = 0;
            DWORD size = sizeof(path) - 1;
            if (RegQueryValueExA(key, NULL, NULL, &type, (BYTE*)path, &size) == ERROR_SUCCESS &&
                (type == REG_SZ || type == REG_EXPAND_SZ)) {
                path[size] = '\0';
                if (type == REG_EXPAND_SZ) {
                    char expanded[MAX_PATH];
                    DWORD n = ExpandEnvironmentStringsA(path, expanded, sizeof(expanded));
                    if (n > 0 && n <= sizeof(expanded)) s_hhctrl = LoadLibraryA(expanded);
                } else {
                    s_hhctrl = LoadLibraryA(path);
                }
            }
            RegCloseKey(key);
        }
        if (s_hhctrl == NULL) s_hhctrl = LoadLibraryA("hhctrl.ocx");
    }
    if (s_hhctrl != NULL && s_htmlHelp == NULL) s_htmlHelp = GetProcAddress(s_hhctrl, (LPCSTR)14);
    if (s_htmlHelp == NULL) {
        s_htmlHelpFailed = TRUE;
        return NULL;
    }
    return ((HWND(WINAPI*)(HWND, LPCSTR, UINT, DWORD_PTR))s_htmlHelp)(caller, file, command, data);
}

// Sets a version 3 exception table's version to 0 (see the top of the file). The table is in read-only data.
extern "C" void __cdecl c2_DowngradeFuncInfo(DWORD* funcInfo)
{
    if (funcInfo != NULL && funcInfo[0] != 0x19930520) {
        DWORD old = 0;
        if (VirtualProtect(funcInfo, 4, PAGE_READWRITE, &old)) {
            funcInfo[0] = 0x19930520;
            VirtualProtect(funcInfo, 4, old, &old);
        }
    }
}

// ___CxxFrameHandler3 (FuncInfo in eax), __chkstk (VC5's _chkstk: eax = bytes to allocate, each page touched in
// turn so the stack's guard page grows it) and the type_info vtable.
__asm__(
    ".text\n"
    ".globl ___CxxFrameHandler3\n"
    "___CxxFrameHandler3:\n"
    "    cmpl $0x19930520, (%eax)\n"
    "    je 1f\n"
    "    pushl %eax\n"
    "    call _c2_DowngradeFuncInfo\n"
    "    popl %eax\n"
    "1:  jmp *__imp____CxxFrameHandler\n"
    "\n"
    ".globl __chkstk\n"
    "__chkstk:\n"
    "    pushl %ecx\n"
    "    cmpl $0x1000, %eax\n"
    "    leal 8(%esp), %ecx\n"
    "    jb 3f\n"
    "2:  subl $0x1000, %ecx\n"
    "    subl $0x1000, %eax\n"
    "    testl %eax, (%ecx)\n"
    "    cmpl $0x1000, %eax\n"
    "    jae 2b\n"
    "3:  subl %eax, %ecx\n"
    "    movl %esp, %eax\n"
    "    testl %eax, (%ecx)\n"
    "    movl %ecx, %esp\n"
    "    movl (%eax), %ecx\n"
    "    movl 4(%eax), %eax\n"
    "    pushl %eax\n"
    "    ret\n"
    "\n"
    // type_info's scalar deleting destructor: only static type descriptors use this vtable, and they are never
    // destroyed, so it only returns `this`.
    "c2_type_info_dtor:\n"
    "    movl %ecx, %eax\n"
    "    ret $4\n"
    ".section .rdata,\"dr\"\n"
    ".globl \"??_7type_info@@6B@\"\n"
    "\"??_7type_info@@6B@\":\n"
    "    .long c2_type_info_dtor\n"
    ".text\n");
