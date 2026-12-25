/* Creatures 2 Community Update Pack — Native Win95 / Win98 / Win2000 Self-Extracting Installer
 *
 * Strictly zero-CRT (-nostdlib): imports ONLY Windows 95 RTM system DLL functions
 * (KERNEL32, USER32, GDI32, ADVAPI32, SHELL32, COMCTL32) — no MSVCRT.DLL, no Win98/NT-only APIs.
 *
 * Supports:
 *   - Interactive Win95/98/2000 GUI with registry auto-detection, Browse dialog, component
 *     checkboxes, live progress bar, automatic backups, and CRC32 verification.
 *   - Unattended silent CLI mode:
 *       Creatures2_Community_Update_Pack_Setup.exe /S /D=C:\Program Files\Creatures 2
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>
#include <shlobj.h>
#include <shellapi.h>
#include <stdint.h>

#include "pack_format.h"
#include "inflate.h"

/* Minimal freestanding memory intrinsics so GCC/Clang never need MSVCRT */
void* memcpy(void* dst, const void* src, size_t n) {
    uint8_t* d = (uint8_t*)dst;
    const uint8_t* s = (const uint8_t*)src;
    while (n--) *d++ = *s++;
    return dst;
}
void* memset(void* dst, int v, size_t n) {
    uint8_t* d = (uint8_t*)dst;
    while (n--) *d++ = (uint8_t)v;
    return dst;
}
int memcmp(const void* a, const void* b, size_t n) {
    const uint8_t* x = (const uint8_t*)a;
    const uint8_t* y = (const uint8_t*)b;
    while (n--) {
        if (*x != *y) return (int)*x - (int)*y;
        x++; y++;
    }
    return 0;
}

/* Control IDs */
#define IDC_PATH_EDIT     101
#define IDC_BROWSE_BTN    102
#define IDC_DETECT_LBL    103
#define IDC_COMP_BASE     110  /* 110..114 */
#define IDC_CHANGELOG_CHK 120
#define IDC_PROGRESS      121
#define IDC_STATUS_LBL    122
#define IDC_INSTALL_BTN   130
#define IDC_CLOSE_BTN     131
#define IDI_SETUP_ICON    1

/* Superseded files moved to Backup\ before installing Official Updates / Life Kit #1 */
static const char* kSupersededEggs[] = {
    "hm52.egg", "hf52.egg", "im52.egg", "if52.egg", "jm52.egg", "jf52.egg",
    "hm54.egg", "hf54.egg", "im54.egg", "if54.egg", "jm54.egg", "jf54.egg",
    NULL
};

static const char* kCompLabels[C2COMP_COUNT] = {
    "Rebuilt & Fixed Executables (15 programs: v1.0.38, 462 fixes, No-CD, Dev Mode)",
    "Official 1.0.38 World, Fixed Base Genomes & Puffer Fish COB",
    "Life Kit #1 (Golden Desert Norns, Female Sprites, 8 Fixed COBs, Help)",
    "Life Kit #2 (Creation & Diversity Packs, Frog Norns, 9 Fixed COBs, Help)",
    "Bony Grendels (Fixed Breed Genome, Eggs, .exp Creatures, Sprites, COB)"
};

/* Global installer state (kept off the stack to avoid _chkstk) */
static HINSTANCE g_hInst = NULL;
static HWND      g_hMain = NULL;
static HWND      g_hPathEdit = NULL;
static HWND      g_hBrowseBtn = NULL;
static HWND      g_hDetectLbl = NULL;
static HWND      g_hCompChk[C2COMP_COUNT];
static HWND      g_hChangelogChk = NULL;
static HWND      g_hProgress = NULL;
static HWND      g_hStatusLbl = NULL;
static HWND      g_hInstallBtn = NULL;
static HWND      g_hCloseBtn = NULL;
static HFONT     g_hFontUI = NULL;
static HFONT     g_hFontBold = NULL;
static HFONT     g_hFontTitle = NULL;
static HBRUSH    g_hBannerBrush = NULL;

static char      g_exePath[MAX_PATH];
static HANDLE    g_hSelfFile = INVALID_HANDLE_VALUE;
static C2PackFooter g_footer;
static uint8_t*  g_tocBuf = NULL;
static uint32_t  g_compCounts[C2COMP_COUNT];
static uint32_t  g_compBytes[C2COMP_COUNT];

static int       g_installing = 0;
static int       g_cancelReq = 0;
static int       g_installDone = 0;

/* Safe string helpers */
static void str_cat(char* dst, size_t dst_cap, const char* src) {
    size_t len = (size_t)lstrlenA(dst);
    if (len + 1 >= dst_cap) return;
    lstrcpynA(dst + len, src, (int)(dst_cap - len));
}

static void trim_trailing_slashes(char* p) {
    int n = lstrlenA(p);
    while (n > 3 && (p[n - 1] == '\\' || p[n - 1] == '/')) {
        p[--n] = '\0';
    }
}

static void join_path(char* out, size_t cap, const char* dir, const char* rel) {
    int n;
    lstrcpynA(out, dir, (int)cap);
    n = lstrlenA(out);
    if (n > 0 && out[n - 1] != '\\' && out[n - 1] != '/') {
        str_cat(out, cap, "\\");
    }
    str_cat(out, cap, rel);
}

static int file_exists(const char* path) {
    DWORD a = GetFileAttributesA(path);
    return (a != 0xFFFFFFFFu) && ((a & FILE_ATTRIBUTE_DIRECTORY) == 0);
}

static int ensure_dir_recursive(const char* dir_path) {
    char tmp[MAX_PATH];
    int i, len;
    DWORD attr;

    lstrcpynA(tmp, dir_path, MAX_PATH);
    len = lstrlenA(tmp);
    if (len == 0) return 0;

    attr = GetFileAttributesA(tmp);
    if (attr != 0xFFFFFFFFu && (attr & FILE_ATTRIBUTE_DIRECTORY)) return 1;

    for (i = 0; i < len; i++) {
        if ((tmp[i] == '\\' || tmp[i] == '/') && i > 0) {
            if (i == 2 && tmp[1] == ':') continue;
            if (i == 1 && tmp[0] == '\\') continue;
            char saved = tmp[i];
            tmp[i] = '\0';
            attr = GetFileAttributesA(tmp);
            if (attr == 0xFFFFFFFFu) {
                CreateDirectoryA(tmp, NULL);
            }
            tmp[i] = saved;
        }
    }
    if (!CreateDirectoryA(tmp, NULL)) {
        attr = GetFileAttributesA(tmp);
        if (attr == 0xFFFFFFFFu || !(attr & FILE_ATTRIBUTE_DIRECTORY)) return 0;
    }
    return 1;
}

static int ensure_parent_dir(const char* file_path) {
    char parent[MAX_PATH];
    int i, last_sep = -1;
    lstrcpynA(parent, file_path, MAX_PATH);
    for (i = 0; parent[i]; i++) {
        if (parent[i] == '\\' || parent[i] == '/') last_sep = i;
    }
    if (last_sep <= 2) return 1;
    parent[last_sep] = '\0';
    return ensure_dir_recursive(parent);
}

/* Win95-safe move (no MoveFileExA): overwrites dst if it already exists */
static void move_file_win95(const char* src, const char* dst) {
    if (!file_exists(src)) return;
    ensure_parent_dir(dst);
    SetFileAttributesA(src, FILE_ATTRIBUTE_NORMAL);
    if (file_exists(dst)) {
        SetFileAttributesA(dst, FILE_ATTRIBUTE_NORMAL);
        DeleteFileA(dst);
    }
    if (!MoveFileA(src, dst)) {
        if (CopyFileA(src, dst, FALSE)) {
            DeleteFileA(src);
        }
    }
}

/* Read exact byte count from handle */
static int read_exact(HANDLE h, void* buf, uint32_t len) {
    uint8_t* p = (uint8_t*)buf;
    while (len > 0) {
        DWORD got = 0;
        if (!ReadFile(h, p, len, &got, NULL) || got == 0) return 0;
        p += got;
        len -= got;
    }
    return 1;
}

static int write_exact(HANDLE h, const void* buf, uint32_t len) {
    const uint8_t* p = (const uint8_t*)buf;
    while (len > 0) {
        DWORD put = 0;
        if (!WriteFile(h, p, len, &put, NULL) || put == 0) return 0;
        p += put;
        len -= put;
    }
    return 1;
}

/* Open appended C2UPACK1 archive from our own EXE */
static int load_archive_toc(void) {
    DWORD fsize, pos;
    uint32_t i;

    if (GetModuleFileNameA(NULL, g_exePath, MAX_PATH) == 0) return 0;
    g_hSelfFile = CreateFileA(g_exePath, GENERIC_READ, FILE_SHARE_READ, NULL,
                              OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (g_hSelfFile == INVALID_HANDLE_VALUE) return 0;

    fsize = GetFileSize(g_hSelfFile, NULL);
    if (fsize == 0xFFFFFFFFu || fsize < sizeof(C2PackFooter)) return 0;

    if (SetFilePointer(g_hSelfFile, (LONG)(fsize - sizeof(C2PackFooter)), NULL, FILE_BEGIN) == 0xFFFFFFFFu) {
        return 0;
    }
    if (!read_exact(g_hSelfFile, &g_footer, sizeof(C2PackFooter))) return 0;
    if (memcmp(g_footer.magic, C2PACK_MAGIC, C2PACK_MAGIC_LEN) != 0) return 0;
    if (g_footer.toc_offset >= fsize || g_footer.toc_size == 0 ||
        g_footer.toc_offset + g_footer.toc_size > fsize - sizeof(C2PackFooter)) {
        return 0;
    }

    g_tocBuf = (uint8_t*)HeapAlloc(GetProcessHeap(), 0, g_footer.toc_size);
    if (!g_tocBuf) return 0;

    if (SetFilePointer(g_hSelfFile, (LONG)g_footer.toc_offset, NULL, FILE_BEGIN) == 0xFFFFFFFFu) {
        return 0;
    }
    if (!read_exact(g_hSelfFile, g_tocBuf, g_footer.toc_size)) return 0;
    if (c2_crc32(g_tocBuf, g_footer.toc_size) != g_footer.toc_crc32) return 0;

    /* Validate TOC entries and collect per-component statistics */
    memset(g_compCounts, 0, sizeof(g_compCounts));
    memset(g_compBytes, 0, sizeof(g_compBytes));
    pos = 0;
    for (i = 0; i < g_footer.file_count; i++) {
        C2PackEntry ent;
        if (pos + sizeof(C2PackEntry) > g_footer.toc_size) return 0;
        memcpy(&ent, g_tocBuf + pos, sizeof(C2PackEntry));
        pos += sizeof(C2PackEntry);
        if (pos + ent.path_len > g_footer.toc_size || ent.path_len == 0 || ent.path_len >= MAX_PATH) {
            return 0;
        }
        pos += ent.path_len;
        if (ent.comp_id < C2COMP_COUNT) {
            g_compCounts[ent.comp_id]++;
            g_compBytes[ent.comp_id] += ent.orig_size;
        }
    }
    return 1;
}

/* Auto-detect Creatures 2 installation directory from Win95/98/2000 registry */
static void detect_creatures2_dir(char* out_dir, size_t cap) {
    static const char* kRegPaths[] = {
        "SOFTWARE\\CyberLife Technology\\Creatures 2\\1.0",
        "SOFTWARE\\CyberLife Technology\\Creatures 2",
        NULL
    };
    static const HKEY kRoots[] = { HKEY_LOCAL_MACHINE, HKEY_CURRENT_USER };
    int r, k;

    out_dir[0] = '\0';
    for (r = 0; r < 2; r++) {
        for (k = 0; kRegPaths[k] != NULL; k++) {
            HKEY hKey = NULL;
            if (RegOpenKeyExA(kRoots[r], kRegPaths[k], 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
                DWORD type = 0, sz = (DWORD)cap;
                if (RegQueryValueExA(hKey, "Main Directory", NULL, &type, (LPBYTE)out_dir, &sz) == ERROR_SUCCESS &&
                    (type == REG_SZ || type == REG_EXPAND_SZ) && out_dir[0] != '\0') {
                    RegCloseKey(hKey);
                    trim_trailing_slashes(out_dir);
                    return;
                }
                RegCloseKey(hKey);
            }
        }
    }

    /* Fallback common defaults */
    {
        static const char* kDefaults[] = {
            "C:\\Program Files\\Creatures 2",
            "C:\\Creatures 2",
            "C:\\Games\\Creatures 2",
            NULL
        };
        char probe[MAX_PATH];
        for (k = 0; kDefaults[k] != NULL; k++) {
            join_path(probe, MAX_PATH, kDefaults[k], "Creatures2.exe");
            if (file_exists(probe)) {
                lstrcpynA(out_dir, kDefaults[k], (int)cap);
                return;
            }
        }
        lstrcpynA(out_dir, "C:\\Program Files\\Creatures 2", (int)cap);
    }
}

static void update_detect_label(void) {
    char dir[MAX_PATH], probe[MAX_PATH];
    if (!g_hPathEdit || !g_hDetectLbl) return;
    GetWindowTextA(g_hPathEdit, dir, MAX_PATH);
    trim_trailing_slashes(dir);
    join_path(probe, MAX_PATH, dir, "Creatures2.exe");
    if (file_exists(probe)) {
        SetWindowTextA(g_hDetectLbl, "Status: Creatures 2 installation detected (originals will be backed up to Backup\\).");
    } else {
        SetWindowTextA(g_hDetectLbl, "Note: Creatures2.exe not found in this folder yet (you can still install here).");
    }
}

static void pump_messages(void) {
    MSG msg;
    while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) {
            g_cancelReq = 1;
            PostQuitMessage((int)msg.wParam);
            break;
        }
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
}

static void set_status(const char* text, int silent) {
    if (!silent && g_hStatusLbl) {
        SetWindowTextA(g_hStatusLbl, text);
    }
}

/* Perform installation for selected component mask; returns 0 on success, non-zero on error/cancel */
static int run_installation(const char* target_dir, uint32_t comp_mask, int silent, char* err_out, size_t err_cap) {
    uint32_t total_files = 0, done_files = 0, i, pos;
    uint8_t* comp_buf = NULL;
    uint32_t comp_cap = 0;
    uint8_t* orig_buf = NULL;
    uint32_t orig_cap = 0;
    InfState* inf = NULL;
    char dir[MAX_PATH];
    int rc = 0;

    err_out[0] = '\0';
    lstrcpynA(dir, target_dir, MAX_PATH);
    trim_trailing_slashes(dir);
    if (dir[0] == '\0') {
        lstrcpynA(err_out, "Please choose a valid destination folder.", (int)err_cap);
        return 1;
    }
    if (!ensure_dir_recursive(dir)) {
        lstrcpynA(err_out, "Could not create the destination folder. Check path and permissions.", (int)err_cap);
        return 2;
    }

    /* Count selected files */
    pos = 0;
    for (i = 0; i < g_footer.file_count; i++) {
        C2PackEntry ent;
        memcpy(&ent, g_tocBuf + pos, sizeof(C2PackEntry));
        pos += sizeof(C2PackEntry) + ent.path_len;
        if (ent.comp_id < C2COMP_COUNT && (comp_mask & (1u << ent.comp_id))) {
            total_files++;
        }
    }
    if (total_files == 0) {
        lstrcpynA(err_out, "No components are selected to install.", (int)err_cap);
        return 3;
    }

    inf = (InfState*)HeapAlloc(GetProcessHeap(), 0, sizeof(InfState));
    if (!inf) {
        lstrcpynA(err_out, "Out of memory allocating decompressor state.", (int)err_cap);
        return 4;
    }

    if (!silent && g_hProgress) {
        SendMessageA(g_hProgress, PBM_SETRANGE, 0, MAKELPARAM(0, (WORD)(total_files > 32000 ? 32000 : total_files)));
        SendMessageA(g_hProgress, PBM_SETPOS, 0, 0);
    }

    /* Move superseded 52/54-series eggs and obsolete Cage Swing.cob to Backup\ */
    if (comp_mask & ((1u << C2COMP_OFFICIAL) | (1u << C2COMP_LK1))) {
        char src[MAX_PATH], dst[MAX_PATH], rel[MAX_PATH];
        int k;
        set_status("Backing up superseded starter eggs & obsolete COBs...", silent);
        if (comp_mask & (1u << C2COMP_OFFICIAL)) {
            for (k = 0; kSupersededEggs[k] != NULL; k++) {
                wsprintfA(rel, "Eggs\\%s", kSupersededEggs[k]);
                join_path(src, MAX_PATH, dir, rel);
                wsprintfA(rel, "Backup\\%s", kSupersededEggs[k]);
                join_path(dst, MAX_PATH, dir, rel);
                move_file_win95(src, dst);
            }
        }
        {
            join_path(src, MAX_PATH, dir, "Objects\\Cage Swing.cob");
            join_path(dst, MAX_PATH, dir, "Backup\\Cage Swing.cob");
            move_file_win95(src, dst);
        }
    }

    /* Extract all selected files */
    pos = 0;
    for (i = 0; i < g_footer.file_count; i++) {
        C2PackEntry ent;
        char rel[MAX_PATH];
        char dst_path[MAX_PATH];
        char status[MAX_PATH + 48];
        HANDLE hOut;

        if (!silent) {
            pump_messages();
            if (g_cancelReq) {
                lstrcpynA(err_out, "Installation was cancelled by the user.", (int)err_cap);
                rc = 99;
                break;
            }
        }

        memcpy(&ent, g_tocBuf + pos, sizeof(C2PackEntry));
        pos += sizeof(C2PackEntry);
        memcpy(rel, g_tocBuf + pos, ent.path_len);
        rel[ent.path_len] = '\0';
        pos += ent.path_len;

        if (ent.comp_id >= C2COMP_COUNT || !(comp_mask & (1u << ent.comp_id))) {
            continue;
        }

        wsprintfA(status, "Installing (%u/%u): %s", done_files + 1, total_files, rel);
        set_status(status, silent);

        join_path(dst_path, MAX_PATH, dir, rel);
        if (!ensure_parent_dir(dst_path)) {
            wsprintfA(err_out, "Could not create directory for:\r\n%s", dst_path);
            rc = 5;
            break;
        }

        /* Back up original executable on first install */
        if ((ent.flags & C2FLAG_BACKUP_EXE) && file_exists(dst_path)) {
            char bak_path[MAX_PATH];
            char bak_rel[MAX_PATH];
            wsprintfA(bak_rel, "Backup\\original_exes\\%s", rel);
            join_path(bak_path, MAX_PATH, dir, bak_rel);
            if (!file_exists(bak_path)) {
                ensure_parent_dir(bak_path);
                CopyFileA(dst_path, bak_path, TRUE);
            }
        }

        /* Grow buffers as needed */
        if (ent.comp_size > comp_cap) {
            if (comp_buf) HeapFree(GetProcessHeap(), 0, comp_buf);
            comp_cap = ent.comp_size + 4096u;
            comp_buf = (uint8_t*)HeapAlloc(GetProcessHeap(), 0, comp_cap);
            if (!comp_buf) {
                lstrcpynA(err_out, "Out of memory reading compressed file data.", (int)err_cap);
                rc = 6;
                break;
            }
        }
        if (ent.orig_size > orig_cap) {
            if (orig_buf) HeapFree(GetProcessHeap(), 0, orig_buf);
            orig_cap = ent.orig_size + 4096u;
            orig_buf = (uint8_t*)HeapAlloc(GetProcessHeap(), 0, orig_cap);
            if (!orig_buf) {
                lstrcpynA(err_out, "Out of memory allocating decompression buffer.", (int)err_cap);
                rc = 7;
                break;
            }
        }

        if (SetFilePointer(g_hSelfFile, (LONG)ent.data_offset, NULL, FILE_BEGIN) == 0xFFFFFFFFu ||
            !read_exact(g_hSelfFile, comp_buf, ent.comp_size)) {
            wsprintfA(err_out, "Failed reading archive data for:\r\n%s", rel);
            rc = 8;
            break;
        }

        const uint8_t* write_ptr = comp_buf;
        if (ent.flags & C2FLAG_DEFLATED) {
            uint32_t out_len = 0;
            if (!c2_inflate_raw(inf, comp_buf, ent.comp_size, orig_buf, ent.orig_size, &out_len) ||
                out_len != ent.orig_size) {
                wsprintfA(err_out, "Decompression error on:\r\n%s", rel);
                rc = 9;
                break;
            }
            write_ptr = orig_buf;
        } else {
            if (ent.comp_size != ent.orig_size) {
                wsprintfA(err_out, "Corrupt stored entry size:\r\n%s", rel);
                rc = 10;
                break;
            }
        }

        if (c2_crc32(write_ptr, ent.orig_size) != ent.orig_crc32) {
            wsprintfA(err_out, "CRC32 integrity check failed on:\r\n%s", rel);
            rc = 11;
            break;
        }

        /* Clear read-only attribute before overwriting */
        if (file_exists(dst_path)) {
            SetFileAttributesA(dst_path, FILE_ATTRIBUTE_NORMAL);
        }

        hOut = CreateFileA(dst_path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hOut == INVALID_HANDLE_VALUE) {
            wsprintfA(err_out,
                      "Could not write file (is Creatures 2 currently running?):\r\n%s",
                      dst_path);
            rc = 12;
            break;
        }
        if (!write_exact(hOut, write_ptr, ent.orig_size)) {
            CloseHandle(hOut);
            wsprintfA(err_out, "Disk write failed (check free disk space):\r\n%s", dst_path);
            rc = 13;
            break;
        }
        CloseHandle(hOut);

        done_files++;
        if (!silent && g_hProgress) {
            uint32_t pval = total_files > 32000 ? (done_files * 32000u) / total_files : done_files;
            SendMessageA(g_hProgress, PBM_SETPOS, (WPARAM)pval, 0);
        }
    }

    if (comp_buf) HeapFree(GetProcessHeap(), 0, comp_buf);
    if (orig_buf) HeapFree(GetProcessHeap(), 0, orig_buf);
    if (inf) HeapFree(GetProcessHeap(), 0, inf);
    return rc;
}

/* Browse for folder using Win95 RTM SHBrowseForFolderA + SHGetMalloc */
static void browse_for_folder(HWND hwnd) {
    BROWSEINFOA bi;
    LPITEMIDLIST pidl;
    char chosen[MAX_PATH];

    memset(&bi, 0, sizeof(bi));
    bi.hwndOwner = hwnd;
    bi.lpszTitle = "Select your Creatures 2 installation folder:";
    bi.ulFlags = BIF_RETURNONLYFSDIRS;

    pidl = SHBrowseForFolderA(&bi);
    if (pidl != NULL) {
        if (SHGetPathFromIDListA(pidl, chosen)) {
            trim_trailing_slashes(chosen);
            SetWindowTextA(g_hPathEdit, chosen);
            update_detect_label();
        }
        {
            LPMALLOC pMalloc = NULL;
            if (SHGetMalloc(&pMalloc) == NOERROR && pMalloc != NULL) {
                pMalloc->lpVtbl->Free(pMalloc, pidl);
                pMalloc->lpVtbl->Release(pMalloc);
            }
        }
    }
}

static void set_controls_enabled(BOOL en) {
    uint32_t i;
    EnableWindow(g_hPathEdit, en);
    EnableWindow(g_hBrowseBtn, en);
    for (i = 0; i < C2COMP_COUNT; i++) EnableWindow(g_hCompChk[i], en);
    EnableWindow(g_hChangelogChk, en);
    EnableWindow(g_hInstallBtn, en);
}

static void on_click_install(HWND hwnd) {
    char dir[MAX_PATH], probe[MAX_PATH], err[512];
    uint32_t mask = 0, i;
    int rc;

    if (g_installing) return;
    GetWindowTextA(g_hPathEdit, dir, MAX_PATH);
    trim_trailing_slashes(dir);

    for (i = 0; i < C2COMP_COUNT; i++) {
        if (SendMessageA(g_hCompChk[i], BM_GETCHECK, 0, 0) == BST_CHECKED) {
            mask |= (1u << i);
        }
    }
    if (mask == 0) {
        MessageBoxA(hwnd, "Please select at least one component to install.",
                    "Creatures 2 Update Pack", MB_OK | MB_ICONEXCLAMATION);
        return;
    }

    join_path(probe, MAX_PATH, dir, "Creatures2.exe");
    if (!file_exists(probe)) {
        char msg[512];
        wsprintfA(msg,
                  "Creatures2.exe was not found in:\r\n%s\r\n\r\n"
                  "Do you want to install the Update Pack files into this folder anyway?",
                  dir);
        if (MessageBoxA(hwnd, msg, "Confirm Destination Folder",
                        MB_YESNO | MB_ICONQUESTION) != IDYES) {
            return;
        }
    }

    g_installing = 1;
    g_cancelReq = 0;
    set_controls_enabled(FALSE);
    SetWindowTextA(g_hCloseBtn, "Cancel");

    rc = run_installation(dir, mask, 0, err, sizeof(err));

    g_installing = 0;
    if (rc == 0) {
        g_installDone = 1;
        set_status("Installation complete! All files verified (CRC32 OK).", 0);
        SetWindowTextA(g_hCloseBtn, "Finish");
        EnableWindow(g_hCloseBtn, TRUE);

        if (SendMessageA(g_hChangelogChk, BM_GETCHECK, 0, 0) == BST_CHECKED) {
            char log_path[MAX_PATH];
            join_path(log_path, MAX_PATH, dir, "UpdatePack_Changelog.txt");
            if (file_exists(log_path)) {
                ShellExecuteA(hwnd, "open", log_path, NULL, dir, SW_SHOWNORMAL);
            }
        }
        MessageBoxA(hwnd,
                    "Creatures 2 Community Update Pack was installed successfully!\r\n\r\n"
                    "Original executables and superseded eggs/COBs were backed up to the Backup\\ folder.",
                    "Installation Complete", MB_OK | MB_ICONINFORMATION);
    } else {
        set_controls_enabled(TRUE);
        SetWindowTextA(g_hCloseBtn, "Close");
        set_status(rc == 99 ? "Installation cancelled." : "Installation failed.", 0);
        MessageBoxA(hwnd, err, "Creatures 2 Update Pack",
                    MB_OK | (rc == 99 ? MB_ICONEXCLAMATION : MB_ICONERROR));
    }
}

static LRESULT CALLBACK main_wnd_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        char defDir[MAX_PATH];
        char label[160];
        uint32_t i;
        int y;

        g_hFontUI = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
        g_hFontBold = CreateFontA(-11, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET,
                                  OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
                                  DEFAULT_PITCH | FF_SWISS, "MS Sans Serif");
        g_hFontTitle = CreateFontA(-16, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET,
                                   OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
                                   DEFAULT_PITCH | FF_SWISS, "MS Sans Serif");
        g_hBannerBrush = CreateSolidBrush(RGB(22, 56, 98));

        detect_creatures2_dir(defDir, MAX_PATH);

        /* Destination section */
        y = 66;
        {
            HWND h = CreateWindowExA(0, "STATIC", "Creatures 2 Destination Folder:",
                                     WS_CHILD | WS_VISIBLE, 14, y, 470, 16, hwnd, NULL, g_hInst, NULL);
            SendMessageA(h, WM_SETFONT, (WPARAM)(g_hFontBold ? g_hFontBold : g_hFontUI), FALSE);
        }
        y += 20;
        g_hPathEdit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", defDir,
                                      WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
                                      14, y, 392, 22, hwnd, (HMENU)IDC_PATH_EDIT, g_hInst, NULL);
        SendMessageA(g_hPathEdit, WM_SETFONT, (WPARAM)g_hFontUI, FALSE);

        g_hBrowseBtn = CreateWindowExA(0, "BUTTON", "Browse...",
                                       WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                                       412, y - 1, 78, 24, hwnd, (HMENU)IDC_BROWSE_BTN, g_hInst, NULL);
        SendMessageA(g_hBrowseBtn, WM_SETFONT, (WPARAM)g_hFontUI, FALSE);

        y += 26;
        g_hDetectLbl = CreateWindowExA(0, "STATIC", "",
                                       WS_CHILD | WS_VISIBLE, 14, y, 476, 16,
                                       hwnd, (HMENU)IDC_DETECT_LBL, g_hInst, NULL);
        SendMessageA(g_hDetectLbl, WM_SETFONT, (WPARAM)g_hFontUI, FALSE);
        update_detect_label();

        /* Components checklist */
        y += 24;
        {
            HWND h = CreateWindowExA(0, "STATIC", "Components to Install:",
                                     WS_CHILD | WS_VISIBLE, 14, y, 470, 16, hwnd, NULL, g_hInst, NULL);
            SendMessageA(h, WM_SETFONT, (WPARAM)(g_hFontBold ? g_hFontBold : g_hFontUI), FALSE);
        }
        y += 20;
        for (i = 0; i < C2COMP_COUNT; i++) {
            uint32_t kb = (g_compBytes[i] + 1023u) / 1024u;
            if (kb >= 1024u) {
                wsprintfA(label, "%s (%u.%u MB)", kCompLabels[i], kb / 1024u, ((kb % 1024u) * 10u) / 1024u);
            } else {
                wsprintfA(label, "%s (%u KB)", kCompLabels[i], kb);
            }
            g_hCompChk[i] = CreateWindowExA(0, "BUTTON", label,
                                            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX,
                                            20, y, 470, 18, hwnd, (HMENU)(UINT_PTR)(IDC_COMP_BASE + i),
                                            g_hInst, NULL);
            SendMessageA(g_hCompChk[i], WM_SETFONT, (WPARAM)g_hFontUI, FALSE);
            SendMessageA(g_hCompChk[i], BM_SETCHECK, BST_CHECKED, 0);
            y += 22;
        }

        /* Progress section */
        y += 10;
        g_hStatusLbl = CreateWindowExA(0, "STATIC", "Ready to install. Original files will be safely backed up.",
                                       WS_CHILD | WS_VISIBLE | SS_LEFTNOWORDWRAP,
                                       14, y, 476, 16, hwnd, (HMENU)IDC_STATUS_LBL, g_hInst, NULL);
        SendMessageA(g_hStatusLbl, WM_SETFONT, (WPARAM)g_hFontUI, FALSE);

        y += 20;
        g_hProgress = CreateWindowExA(0, PROGRESS_CLASSA, "",
                                      WS_CHILD | WS_VISIBLE,
                                      14, y, 476, 20, hwnd, (HMENU)IDC_PROGRESS, g_hInst, NULL);

        y += 28;
        g_hChangelogChk = CreateWindowExA(0, "BUTTON", "Open Developer Changelog (UpdatePack_Changelog.txt) when finished",
                                          WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX,
                                          14, y, 476, 18, hwnd, (HMENU)IDC_CHANGELOG_CHK, g_hInst, NULL);
        SendMessageA(g_hChangelogChk, WM_SETFONT, (WPARAM)g_hFontUI, FALSE);
        SendMessageA(g_hChangelogChk, BM_SETCHECK, BST_CHECKED, 0);

        /* Bottom buttons */
        y += 30;
        g_hInstallBtn = CreateWindowExA(0, "BUTTON", "Install",
                                        WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
                                        314, y, 84, 26, hwnd, (HMENU)IDC_INSTALL_BTN, g_hInst, NULL);
        SendMessageA(g_hInstallBtn, WM_SETFONT, (WPARAM)(g_hFontBold ? g_hFontBold : g_hFontUI), FALSE);

        g_hCloseBtn = CreateWindowExA(0, "BUTTON", "Exit",
                                      WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                                      406, y, 84, 26, hwnd, (HMENU)IDC_CLOSE_BTN, g_hInst, NULL);
        SendMessageA(g_hCloseBtn, WM_SETFONT, (WPARAM)g_hFontUI, FALSE);
        return 0;
    }

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT rc, br;
        GetClientRect(hwnd, &rc);
        br.left = 0; br.top = 0; br.right = rc.right; br.bottom = 54;
        FillRect(hdc, &br, g_hBannerBrush);
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, RGB(255, 255, 255));
        SelectObject(hdc, g_hFontTitle ? g_hFontTitle : g_hFontUI);
        {
            RECT tr = { 14, 8, rc.right - 14, 30 };
            DrawTextA(hdc, "Creatures 2 — Community Update Pack", -1, &tr, DT_LEFT | DT_SINGLELINE);
        }
        SetTextColor(hdc, RGB(205, 224, 245));
        SelectObject(hdc, g_hFontUI);
        {
            RECT sr = { 14, 31, rc.right - 14, 48 };
            DrawTextA(hdc, "Windows 95 / Windows 98 / Windows 2000  |  v1.0.38 + 462 Fixes + All Official Add-Ons",
                      -1, &sr, DT_LEFT | DT_SINGLELINE);
        }
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_COMMAND: {
        WORD id = LOWORD(wp);
        WORD code = HIWORD(wp);
        if (id == IDC_BROWSE_BTN && code == BN_CLICKED) {
            browse_for_folder(hwnd);
        } else if (id == IDC_PATH_EDIT && code == EN_CHANGE) {
            update_detect_label();
        } else if (id == IDC_INSTALL_BTN && code == BN_CLICKED) {
            on_click_install(hwnd);
        } else if (id == IDC_CLOSE_BTN && code == BN_CLICKED) {
            if (g_installing) {
                g_cancelReq = 1;
            } else {
                DestroyWindow(hwnd);
            }
        }
        return 0;
    }

    case WM_CLOSE:
        if (g_installing) {
            g_cancelReq = 1;
            return 0;
        }
        DestroyWindow(hwnd);
        return 0;

    case WM_DESTROY:
        if (g_hFontBold) DeleteObject(g_hFontBold);
        if (g_hFontTitle) DeleteObject(g_hFontTitle);
        if (g_hBannerBrush) DeleteObject(g_hBannerBrush);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

/* Parse optional silent CLI flags: /S and /D=<destination path> */
static void parse_cmdline(const char* cmd, int* out_silent, char* out_dir, size_t dir_cap) {
    const char* p = cmd;
    *out_silent = 0;
    out_dir[0] = '\0';

    /* Skip executable name (possibly quoted) */
    if (*p == '"') {
        p++;
        while (*p && *p != '"') p++;
        if (*p == '"') p++;
    } else {
        while (*p && *p != ' ' && *p != '\t') p++;
    }

    while (*p) {
        while (*p == ' ' || *p == '\t') p++;
        if (!*p) break;
        if ((p[0] == '/' || p[0] == '-') && (p[1] == 'S' || p[1] == 's') &&
            (p[2] == '\0' || p[2] == ' ' || p[2] == '\t')) {
            *out_silent = 1;
            p += 2;
        } else if ((p[0] == '/' || p[0] == '-') && (p[1] == 'D' || p[1] == 'd') && p[2] == '=') {
            /* /D= takes the rest of the command line (standard NSIS convention, handles spaces!) */
            const char* val = p + 3;
            size_t len = 0;
            if (*val == '"') {
                val++;
                while (val[len] && val[len] != '"' && len + 1 < dir_cap) {
                    out_dir[len] = val[len];
                    len++;
                }
            } else {
                while (val[len] && len + 1 < dir_cap) {
                    out_dir[len] = val[len];
                    len++;
                }
                while (len > 0 && (out_dir[len - 1] == ' ' || out_dir[len - 1] == '\t')) len--;
            }
            out_dir[len] = '\0';
            break;
        } else {
            while (*p && *p != ' ' && *p != '\t') p++;
        }
    }
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR lpCmd, int nShow) {
    int silent = 0;
    char cliDir[MAX_PATH];
    WNDCLASSA wc;
    MSG msg;
    int winW = 512, winH = 412;
    int sx, sy;

    (void)hPrev;
    (void)lpCmd;
    g_hInst = hInst;
    c2_crc32_init();

    parse_cmdline(GetCommandLineA(), &silent, cliDir, MAX_PATH);

    if (!load_archive_toc()) {
        if (!silent) {
            MessageBoxA(NULL,
                        "Installer payload is missing or corrupted (C2UPACK1 CRC failed).\r\n"
                        "Please re-download or rebuild Creatures2_Community_Update_Pack_Setup.exe.",
                        "Creatures 2 Update Pack", MB_OK | MB_ICONERROR);
        }
        return 1;
    }

    if (silent) {
        char err[512];
        if (cliDir[0] == '\0') {
            detect_creatures2_dir(cliDir, MAX_PATH);
        }
        int rc = run_installation(cliDir, (1u << C2COMP_COUNT) - 1u, 1, err, sizeof(err));
        if (g_tocBuf) HeapFree(GetProcessHeap(), 0, g_tocBuf);
        if (g_hSelfFile != INVALID_HANDLE_VALUE) CloseHandle(g_hSelfFile);
        return rc;
    }

    /* Win95 RTM compatible common controls init */
    InitCommonControls();

    memset(&wc, 0, sizeof(wc));
    wc.lpfnWndProc = main_wnd_proc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc.hIcon = LoadIconA(hInst, MAKEINTRESOURCEA(IDI_SETUP_ICON));
    if (!wc.hIcon) wc.hIcon = LoadIconA(NULL, IDI_APPLICATION);
    wc.hbrBackground = (HBRUSH)(COLOR_3DFACE + 1);
    wc.lpszClassName = "C2UpdatePackSetupWnd";
    if (!RegisterClassA(&wc)) return 2;

    sx = (GetSystemMetrics(SM_CXSCREEN) - winW) / 2;
    sy = (GetSystemMetrics(SM_CYSCREEN) - winH) / 2;
    if (sx < 0) sx = 0;
    if (sy < 0) sy = 0;

    g_hMain = CreateWindowExA(0, "C2UpdatePackSetupWnd",
                              "Creatures 2 Community Update Pack Setup",
                              WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
                              sx, sy, winW, winH, NULL, NULL, hInst, NULL);
    if (!g_hMain) return 3;

    ShowWindow(g_hMain, nShow ? nShow : SW_SHOWNORMAL);
    UpdateWindow(g_hMain);

    while (GetMessageA(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    if (g_tocBuf) HeapFree(GetProcessHeap(), 0, g_tocBuf);
    if (g_hSelfFile != INVALID_HANDLE_VALUE) CloseHandle(g_hSelfFile);
    return 0;
}

/* Minimal zero-CRT entry point */
void WINAPI WinMainCRTStartup(void) {
    HINSTANCE hInst = GetModuleHandleA(NULL);
    int code = WinMain(hInst, NULL, (LPSTR)"", SW_SHOWNORMAL);
    ExitProcess((UINT)code);
}
