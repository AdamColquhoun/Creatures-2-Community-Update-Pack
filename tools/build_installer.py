#!/usr/bin/env python3
"""Build the self-contained Windows 95 / Windows 98 / Windows 2000 GUI installer:
   dist/Creatures2_Community_Update_Pack_Setup.exe

Compiles the zero-CRT Win32 stub (installer/setup.c), verifies strict Windows 95 RTM
imports and Subsystem 4.0 via llvm-objdump, and appends all 15 rebuilt executables,
all audited add-ons/updates/genomes/COBs, and UpdatePack_Changelog.txt compressed with
raw RFC 1951 DEFLATE + IEEE CRC32.
"""
import argparse
import glob
import os
import shutil
import struct
import subprocess
import sys
import tempfile
import zlib

C2PACK_MAGIC = b"C2UPACK1"
C2COMP_EXES = 0
C2COMP_OFFICIAL = 1
C2COMP_LK1 = 2
C2COMP_LK2 = 3
C2COMP_BONY = 4

C2FLAG_DEFLATED = 0x0001
C2FLAG_BACKUP_EXE = 0x0002

ALLOWED_WIN95_DLLS = {
    "KERNEL32.DLL",
    "USER32.DLL",
    "GDI32.DLL",
    "ADVAPI32.DLL",
    "SHELL32.DLL",
    "COMCTL32.DLL",
}

FORBIDDEN_POST_WIN95_APIS = {
    "MoveFileExA", "MoveFileExW", "GetLongPathNameA", "GetFileAttributesExA",
    "TryEnterCriticalSection", "InitCommonControlsEx", "SHGetSpecialFolderPathA",
    "SHGetFolderPathA", "CoInitializeEx", "IsDebuggerPresent", "TrackMouseEvent",
    "SetDefaultDllDirectories", "GetFileSizeEx", "SetFilePointerEx",
}


def extract_first_ico_from_pe(pe_path: str, out_ico: str) -> bool:
    """Extract the first RT_GROUP_ICON + referenced RT_ICON images from a PE32 executable into a .ico file."""
    try:
        data = open(pe_path, "rb").read()
        if data[:2] != b"MZ":
            return False
        pe_off = struct.unpack_from("<I", data, 0x3C)[0]
        if data[pe_off:pe_off + 4] != b"PE\x00\x00":
            return False
        num_sec = struct.unpack_from("<H", data, pe_off + 6)[0]
        opt_sz = struct.unpack_from("<H", data, pe_off + 20)[0]
        sec_off = pe_off + 24 + opt_sz

        sections = []
        rsrc_rva = rsrc_raw = rsrc_sz = 0
        for i in range(num_sec):
            so = sec_off + i * 40
            name = data[so:so + 8].rstrip(b"\x00")
            vsize, vrva, rsize, rraw = struct.unpack_from("<IIII", data, so + 8)
            sections.append((vrva, max(vsize, rsize), rraw))
            if name == b".rsrc":
                rsrc_rva, rsrc_raw, rsrc_sz = vrva, rraw, rsize
        if not rsrc_raw:
            return False

        def rva_to_raw(rva):
            for vrva, sz, rraw in sections:
                if vrva <= rva < vrva + sz:
                    return rraw + (rva - vrva)
            return None

        def parse_dir(dir_off):
            n_named, n_id = struct.unpack_from("<HH", data, rsrc_raw + dir_off + 12)
            out = []
            p = rsrc_raw + dir_off + 16
            for _ in range(n_named + n_id):
                ident, off = struct.unpack_from("<II", data, p)
                p += 8
                is_dir = bool(off & 0x80000000)
                out.append((ident, off & 0x7FFFFFFF, is_dir))
            return out

        def get_leaf(off):
            rva, sz = struct.unpack_from("<II", data, rsrc_raw + off)
            raw = rva_to_raw(rva)
            return data[raw:raw + sz] if raw is not None else None

        icons_by_id = {}
        group_data = None
        for rtype, off1, is_d1 in parse_dir(0):
            if not is_d1:
                continue
            if rtype == 3:  # RT_ICON
                for rid, off2, is_d2 in parse_dir(off1):
                    if is_d2:
                        for _, off3, is_d3 in parse_dir(off2):
                            if not is_d3:
                                blob = get_leaf(off3)
                                if blob:
                                    icons_by_id[rid] = blob
                                break
            elif rtype == 14 and group_data is None:  # RT_GROUP_ICON
                for _, off2, is_d2 in parse_dir(off1):
                    if is_d2:
                        for _, off3, is_d3 in parse_dir(off2):
                            if not is_d3:
                                group_data = get_leaf(off3)
                                break
                        if group_data:
                            break

        if not group_data or len(group_data) < 6:
            return False
        reserved, itype, count = struct.unpack_from("<HHH", group_data, 0)
        if itype != 1 or count == 0:
            return False

        entries = []
        for i in range(count):
            eo = 6 + i * 14
            if eo + 14 > len(group_data):
                break
            w, h, cc, res, planes, bpp, bsz, nid = struct.unpack_from("<BBBBHHIH", group_data, eo)
            if nid in icons_by_id:
                entries.append((w, h, cc, res, planes, bpp, icons_by_id[nid]))
        if not entries:
            return False

        header = struct.pack("<HHH", 0, 1, len(entries))
        dir_bytes = bytearray()
        img_bytes = bytearray()
        img_off = 6 + 16 * len(entries)
        for w, h, cc, res, planes, bpp, blob in entries:
            dir_bytes += struct.pack("<BBBBHHII", w, h, cc, res, planes, bpp, len(blob), img_off)
            img_bytes += blob
            img_off += len(blob)

        with open(out_ico, "wb") as f:
            f.write(header + dir_bytes + img_bytes)
        return True
    except Exception:
        return False


def verify_win95_pe(exe_path: str) -> None:
    out = subprocess.check_output(["llvm-objdump", "-p", exe_path], text=True, errors="replace")
    maj_sub = min_sub = None
    dlls = {}
    cur_dll = None
    for line in out.splitlines():
        s = line.strip()
        if s.startswith("MajorSubsystemVersion"):
            maj_sub = int(s.split()[-1])
        elif s.startswith("MinorSubsystemVersion"):
            min_sub = int(s.split()[-1])
        elif s.startswith("DLL Name:"):
            cur_dll = s.split(":", 1)[1].strip().upper()
            dlls.setdefault(cur_dll, [])
        elif cur_dll and s and not s.startswith(("vma:", "The Import", "Import", "Characteristics", "Time/Date", "Forwarder", "First")):
            parts = s.split()
            if len(parts) >= 2 and parts[0].isdigit():
                dlls[cur_dll].append(parts[1])

    assert maj_sub == 4 and min_sub == 0, f"Expected Subsystem 4.0, got {maj_sub}.{min_sub}"
    bad_dlls = set(dlls.keys()) - ALLOWED_WIN95_DLLS
    assert not bad_dlls, f"Non-Win95-RTM DLL imported by setup stub: {bad_dlls}"
    all_funcs = {fn for fns in dlls.values() for fn in fns}
    bad_funcs = all_funcs & FORBIDDEN_POST_WIN95_APIS
    assert not bad_funcs, f"Post-Win95 API imported by setup stub: {bad_funcs}"

    print(f"  [PASS] Stub PE verified: Subsystem {maj_sub}.{min_sub}, {len(dlls)} Win95 RTM DLLs ({len(all_funcs)} funcs):")
    for d in sorted(dlls):
        print(f"         {d}: {len(dlls[d])} imports")


def compile_stub(repo_root: str, exe_dir: str, out_stub: str) -> None:
    inst_dir = os.path.join(repo_root, "installer")
    with tempfile.TemporaryDirectory() as tmp:
        rc_obj = os.path.join(tmp, "setup_res.o")
        c2_exe = os.path.join(exe_dir, "Creatures2.exe")
        windres_args = ["i686-w64-mingw32-windres", "-I", inst_dir, "-I", tmp]
        if os.path.isfile(c2_exe) and extract_first_ico_from_pe(c2_exe, os.path.join(tmp, "setup.ico")):
            windres_args.append("-DHAVE_SETUP_ICON")
            print("  Extracted authentic Creatures 2 icon for setup executable")
        windres_args += [os.path.join(inst_dir, "setup.rc"), "-O", "coff", "-o", rc_obj]
        subprocess.check_call(windres_args)

        gcc_args = [
            "i686-w64-mingw32-gcc",
            "-Os", "-Wall", "-Wextra",
            "-fno-builtin", "-fno-stack-protector", "-mno-stack-arg-probe",
            "-nostdlib",
            "-I", inst_dir,
            os.path.join(inst_dir, "setup.c"),
            rc_obj,
            "-o", out_stub,
            "-Wl,-e,_WinMainCRTStartup@0",
            "-Wl,--subsystem,windows:4.0",
            "-Wl,--major-os-version,4", "-Wl,--minor-os-version,0",
            "-Wl,--major-subsystem-version,4", "-Wl,--minor-subsystem-version,0",
            "-Wl,-s",
            "-lkernel32", "-luser32", "-lgdi32", "-ladvapi32", "-lshell32", "-lcomctl32",
        ]
        subprocess.check_call(gcc_args)
    verify_win95_pe(out_stub)


def collect_payload_files(repo_root: str, exe_dir: str):
    """Return list of (comp_id, flags, rel_win_path, raw_bytes)."""
    entries = []

    # Component 0: 15 rebuilt executables
    exes = sorted(glob.glob(os.path.join(exe_dir, "*.exe")))
    if len(exes) < 15:
        raise RuntimeError(f"Expected 15 built .exe files in {exe_dir}, found {len(exes)}")
    for path in exes:
        rel = os.path.basename(path)
        entries.append((C2COMP_EXES, C2FLAG_BACKUP_EXE, rel, open(path, "rb").read()))

    # Helper for walking addon directories
    def add_tree(comp_id: int, root_dir: str):
        for dp, _, fns in sorted(os.walk(root_dir)):
            for fn in sorted(fns):
                full = os.path.join(dp, fn)
                rel = os.path.relpath(full, root_dir).replace("/", "\\")
                entries.append((comp_id, 0, rel, open(full, "rb").read()))

    # Component 1: Official 1.0.38 updates + fixed base genomes + Puffer Fish COB + CRLF Changelog
    add_tree(C2COMP_OFFICIAL, os.path.join(repo_root, "addons", "official_updates"))
    readme_txt = open(os.path.join(repo_root, "README.md"), "rb").read()
    # Convert LF -> CRLF for Windows 95/98/2000 Notepad
    readme_crlf = readme_txt.replace(b"\r\n", b"\n").replace(b"\n", b"\r\n")
    entries.append((C2COMP_OFFICIAL, 0, "UpdatePack_Changelog.txt", readme_crlf))

    # Component 2: Life Kit #1
    add_tree(C2COMP_LK1, os.path.join(repo_root, "addons", "life_kit_1"))

    # Component 3: Life Kit #2
    add_tree(C2COMP_LK2, os.path.join(repo_root, "addons", "life_kit_2"))

    # Component 4: Bony Grendels
    add_tree(C2COMP_BONY, os.path.join(repo_root, "addons", "bony_grendels"))

    return entries


def build_installer(repo_root: str, exe_dir: str, out_exe: str) -> None:
    os.makedirs(os.path.dirname(os.path.abspath(out_exe)), exist_ok=True)
    with tempfile.TemporaryDirectory() as tmp:
        stub_path = os.path.join(tmp, "setup_stub.exe")
        print("1. Compiling zero-CRT Win95/98/2000 installer stub...")
        compile_stub(repo_root, exe_dir, stub_path)
        stub_bytes = open(stub_path, "rb").read()
        print(f"   Stub size: {len(stub_bytes):,} bytes")

        print("2. Collecting & compressing payload files (raw RFC 1951 DEFLATE)...")
        entries = collect_payload_files(repo_root, exe_dir)

        data_chunks = []
        toc_chunks = []
        cur_offset = len(stub_bytes)
        total_orig = 0
        total_comp = 0
        comp_stats = [0] * 5

        for comp_id, base_flags, rel_path, raw in entries:
            path_bytes = rel_path.encode("ascii")
            orig_size = len(raw)
            orig_crc = zlib.crc32(raw) & 0xFFFFFFFF

            co = zlib.compressobj(9, zlib.DEFLATED, -15)
            comp = co.compress(raw) + co.flush()
            if len(comp) < orig_size:
                payload = comp
                flags = base_flags | C2FLAG_DEFLATED
            else:
                payload = raw
                flags = base_flags

            toc_chunks.append(
                struct.pack(
                    "<IIIIIIH",
                    comp_id, flags, cur_offset, len(payload), orig_size, orig_crc, len(path_bytes),
                )
                + path_bytes
            )
            data_chunks.append(payload)
            cur_offset += len(payload)
            total_orig += orig_size
            total_comp += len(payload)
            comp_stats[comp_id] += 1

        toc_bytes = b"".join(toc_chunks)
        toc_offset = cur_offset
        toc_crc = zlib.crc32(toc_bytes) & 0xFFFFFFFF
        footer = struct.pack("<8sIIII", C2PACK_MAGIC, toc_offset, len(toc_bytes), len(entries), toc_crc)

        with open(out_exe, "wb") as f:
            f.write(stub_bytes)
            for chunk in data_chunks:
                f.write(chunk)
            f.write(toc_bytes)
            f.write(footer)

        final_size = os.path.getsize(out_exe)
        ratio = 100.0 * total_comp / total_orig if total_orig else 100.0
        print(f"3. Built {out_exe}")
        print(f"   Files packed: {len(entries)} (EXEs={comp_stats[0]}, Official={comp_stats[1]}, LK1={comp_stats[2]}, LK2={comp_stats[3]}, Bony={comp_stats[4]})")
        print(f"   Uncompressed: {total_orig / (1024*1024):.2f} MB -> Compressed: {total_comp / (1024*1024):.2f} MB ({ratio:.1f}%)")
        print(f"   Final Setup EXE size: {final_size / (1024*1024):.2f} MB ({final_size:,} bytes)")


def main() -> int:
    repo_root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    parser = argparse.ArgumentParser(description="Build the Win95/98/2000 Creatures 2 Update Pack Setup EXE.")
    parser.add_argument("--exe-dir", default=os.path.join(repo_root, "build-clang"),
                        help="Directory containing the 15 rebuilt .exe files")
    parser.add_argument("--out", default=os.path.join(repo_root, "dist", "Creatures2_Community_Update_Pack_Setup.exe"),
                        help="Output setup executable path")
    args = parser.parse_args()
    build_installer(repo_root, os.path.abspath(args.exe_dir), os.path.abspath(args.out))
    return 0


if __name__ == "__main__":
    sys.exit(main())
