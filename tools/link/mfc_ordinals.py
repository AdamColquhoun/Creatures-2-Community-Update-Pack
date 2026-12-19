#!/usr/bin/env python3
"""Mangled MFC name -> MFC42.DLL ordinal, for one program, from its own MFC headers.

src/mfc_min.h, src/mfc_app.h and src/mfc_gdi.h mark each MFC declaration with `// ordinal N`. MFC42.DLL exports
by ordinal only, so these comments are the map. clang's JSON AST of a probe file gives each declaration's line and
its exact MSVC mangled name, which separates overloads. Variables are marked data. Adapted from the validation
project's replay/mfc_ordinals.py.

Usage: mfc_ordinals.py <program folder> <out .tsv> [clang flags...]  -> "mangled<TAB>ordinal[<TAB>data]" lines
"""
import re
import subprocess
import sys
import tempfile
from pathlib import Path

HEADERS = ["mfc_min.h", "mfc_app.h", "mfc_gdi.h"]


def table(src: Path, extra_flags):
    with tempfile.TemporaryDirectory() as tmp:
        probe = Path(tmp) / "mfc_probe.cpp"
        probe.write_text("".join(f'#include "{h}"\n' for h in HEADERS if (src / h).exists()))
        cmd = ["clang++", "--target=i686-pc-windows-msvc", "-std=c++17", "-w", "-fsyntax-only", f"-I{src}",
               *extra_flags, "-Xclang", "-ast-dump=json", str(probe)]
        ast = subprocess.run(cmd, capture_output=True, text=True, check=True).stdout
    ordinals = {}
    for h in HEADERS:
        if not (src / h).exists():
            continue
        lines = (src / h).read_text(errors="replace").split("\n")
        for n, line in enumerate(lines, 1):
            m = re.search(r"//.*?\b(data )?ordinal (\d+)", line)
            if m:
                value = (int(m.group(2)), bool(m.group(1)))
                ordinals[(h, n)] = value
                # a declaration split over several lines carries its comment on the last: map the earlier lines too
                k = n - 1
                while k >= 1 and lines[k - 1].rstrip().endswith(",") and "//" not in lines[k - 1]:
                    ordinals.setdefault((h, k), value)
                    k -= 1
    # clang's JSON leaves out "file" and "line" when unchanged since the last printed location, so both are tracked
    # across every location; a declaration's position is read at its loc's "col".
    result = {}
    cur_file = cur_line = decl_file = decl_line = None
    in_loc = skip_file = in_spelling = False
    token = re.compile(r'"(loc|range|spellingLoc|expansionLoc|file|line|col|mangledName|includedFrom)": ("[^"]*"|\d+|\{)')
    for m in token.finditer(ast):
        key, val = m.group(1), m.group(2)
        if key == "loc":
            in_loc = True
        elif key == "spellingLoc":
            in_spelling = in_loc             # a macro-expanded name: its position is the expansion's, not the macro's
        elif key == "expansionLoc":
            in_spelling = False
        elif key == "range":
            in_loc = False
        elif key == "includedFrom":
            skip_file = True                     # its "file" is the includer, not the location's file
        elif key == "file":
            if skip_file:
                skip_file = False
            else:
                cur_file = val.strip('"')
        elif key == "line":
            cur_line = int(val)
        elif key == "col" and in_loc and not in_spelling:
            decl_file, decl_line, in_loc = cur_file, cur_line, False
        elif key == "mangledName" and decl_file:
            name = Path(decl_file).name
            if name in HEADERS and (name, decl_line) in ordinals:
                mangled = val.strip('"')
                # clang names a destructor by a helper variant (??_D, ??_G); the code links against ??1
                # (QAE non-virtual, UAE virtual: clang's JSON does not say which, so both are listed)
                d = re.match(r"\?\?_[DGE](\w+)@@[A-Z]", mangled)
                for m2 in ([f"??1{d.group(1)}@@QAE@XZ", f"??1{d.group(1)}@@UAE@XZ"] if d else [mangled]):
                    result.setdefault(m2, ordinals[(name, decl_line)])
    return result


if __name__ == "__main__":
    rows = sorted(table(Path(sys.argv[1]) / "src", sys.argv[3:]).items())
    # a variable is data whatever its comment says: MSVC mangles a static member as "@@2...", a global as "@@3..."
    is_data = lambda name, data: data or re.search(r"@@[23]", name) is not None
    Path(sys.argv[2]).write_text("".join(f"{k}\t{o}" + ("\tdata" if is_data(k, data) else "") + "\n"
                                         for k, (o, data) in rows))
