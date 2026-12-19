#!/usr/bin/env python3
"""Copies the resources (dialogs, menus, bitmaps, strings, icons, version) of an original executable into a .res
file that the linker can take.

The resources are Cyberlife's data, so the repository does not contain them: the build reads them from the user's
own copy of the game. Standard library only.

Usage: extract_res.py <original .exe> <out .res>
"""
import struct
import sys


def read_pe_resources(data):
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    if data[pe:pe + 4] != b"PE\0\0":
        raise SystemExit("not a PE file")
    nsections = struct.unpack_from("<H", data, pe + 6)[0]
    opt = pe + 24
    if struct.unpack_from("<H", data, opt)[0] != 0x10B:
        raise SystemExit("not a 32-bit executable")
    rsrc_rva = struct.unpack_from("<I", data, opt + 96 + 2 * 8)[0]   # data directory 2: resources
    sections = []
    sec = opt + struct.unpack_from("<H", data, pe + 20)[0]
    for i in range(nsections):
        vsize, va, rawsize, rawptr = struct.unpack_from("<IIII", data, sec + 40 * i + 8)
        sections.append((va, max(vsize, rawsize), rawptr))

    def at(rva):
        for va, size, raw in sections:
            if va <= rva < va + size:
                return raw + rva - va
        raise SystemExit(f"RVA {rva:#x} is outside every section")

    base = at(rsrc_rva)

    def name_of(entry_name):
        if entry_name & 0x80000000:                      # a counted UTF-16 string
            off = base + (entry_name & 0x7FFFFFFF)
            n = struct.unpack_from("<H", data, off)[0]
            return data[off + 2:off + 2 + 2 * n].decode("utf-16-le")
        return entry_name & 0xFFFF

    def directory(off):
        named, ids = struct.unpack_from("<HH", data, base + off + 12)
        for i in range(named + ids):
            name, target = struct.unpack_from("<II", data, base + off + 16 + 8 * i)
            yield name_of(name), target

    for rtype, t in directory(0):
        for rname, n in directory(t & 0x7FFFFFFF):
            for lang, leaf in directory(n & 0x7FFFFFFF):
                rva, size, codepage = struct.unpack_from("<III", data, base + leaf)
                yield rtype, rname, lang, data[at(rva):at(rva) + size]


def res_id(value):
    if isinstance(value, int):
        return struct.pack("<HH", 0xFFFF, value)
    return value.upper().encode("utf-16-le") + b"\0\0"


def pad4(b):
    return b + b"\0" * (-len(b) % 4)


def main():
    data = open(sys.argv[1], "rb").read()
    out = [pad4(struct.pack("<II", 0, 32) + res_id(0) + res_id(0)) + struct.pack("<IHHII", 0, 0, 0, 0, 0)]
    count = 0
    for rtype, rname, lang, blob in read_pe_resources(data):
        names = pad4(res_id(rtype) + res_id(rname))
        header_size = 8 + len(names) + 16
        # memory flags 0x1030: moveable, pure, discardable (what rc.exe writes; the linker ignores them)
        header = struct.pack("<II", len(blob), header_size) + names + struct.pack("<IHHII", 0, 0x1030, lang, 0, 0)
        out.append(header + pad4(blob))
        count += 1
    open(sys.argv[2], "wb").write(b"".join(out))
    print(f"{count} resources")


if __name__ == "__main__":
    main()
