#!/usr/bin/env python3
"""Writes the MFC42.DLL, MSVCRT.DLL and MSVCIRT.DLL import libraries for one program.

MFC42.DLL exports by ordinal only: the ordinals come from the program's own MFC headers (mfc_ordinals.tsv, from
mfc_ordinals.py) plus extra_imports.tsv. MSVCRT.DLL's names come from msvcrt_exports.txt, plus the aliases in
extra_imports.tsv. Variables MFC exports are marked DATA: the code reaches them through the start-up code's
import fix-ups (see toolchain/crt0/c2_crt0.cpp).

Usage: make_implibs.py <mfc_ordinals.tsv> <out dir>
"""
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).parent


def main():
    tsv, out = Path(sys.argv[1]), Path(sys.argv[2])
    out.mkdir(parents=True, exist_ok=True)
    mfc, crt_alias = {}, {}
    for line in tsv.read_text().splitlines():
        f = line.split("\t")
        if len(f) >= 2:
            mfc[f[0]] = (int(f[1]), len(f) > 2 and f[2] == "data")
    for line in (HERE / "extra_imports.tsv").read_text().splitlines():
        if not line or line.startswith("#"):
            continue
        sym, target = line.split("\t")[:2]
        dll, what = target.split(":")
        if dll == "mfc42":
            mfc.setdefault(sym, (int(what), False))
        else:
            crt_alias[sym] = what
    # MFC42: "name @ordinal NONAME [DATA]". cdecl C names in a .def lose their leading underscore (dlltool adds it).
    lines = ["LIBRARY MFC42.DLL", "EXPORTS"]
    for sym, (o, data) in sorted(mfc.items()):
        lines.append(f"{sym} @{o} NONAME" + (" DATA" if data else ""))
    (out / "mfc42.def").write_text("\n".join(lines) + "\n")
    lines = ["LIBRARY MSVCRT.DLL", "EXPORTS"]
    for name in (HERE / "msvcrt_exports.txt").read_text().splitlines():
        if name and not name.startswith("#"):
            lines.append(name)
    for sym, export in sorted(crt_alias.items()):
        lines.append(f"{sym[1:] if sym.startswith('_') and not sym.startswith('?') else sym} == {export}")
    (out / "msvcrt.def").write_text("\n".join(lines) + "\n")
    lines = ["LIBRARY MSVCIRT.DLL", "EXPORTS"]
    lines += [n for n in (HERE / "msvcirt_exports.txt").read_text().splitlines() if n and not n.startswith("#")]
    (out / "msvcirt.def").write_text("\n".join(lines) + "\n")
    for name in ("mfc42", "msvcrt", "msvcirt"):
        subprocess.run(["llvm-dlltool", "-m", "i386", "-d", str(out / f"{name}.def"), "-l", str(out / f"{name}.lib")],
                       check=True)


if __name__ == "__main__":
    main()
