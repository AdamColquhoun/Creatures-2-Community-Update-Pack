#!/usr/bin/env python3
"""Install the Creatures 2 Update Pack (official updates, Life Kit #1, Life Kit #2, Bony Grendels, and rebuilt executables)."""
import argparse
import glob
import os
import shutil
import sys

SUPERSEDED_STARTER_EGGS = (
    "hm52.egg", "hf52.egg", "im52.egg", "if52.egg", "jm52.egg", "jf52.egg",
    "hm54.egg", "hf54.egg", "im54.egg", "if54.egg", "jm54.egg", "jf54.egg",
)


def copy_tree(src_root: str, dst_root: str) -> int:
    copied = 0
    for dirpath, _, filenames in os.walk(src_root):
        rel = os.path.relpath(dirpath, src_root)
        target_dir = dst_root if rel == "." else os.path.join(dst_root, rel)
        os.makedirs(target_dir, exist_ok=True)
        for fname in filenames:
            shutil.copy2(os.path.join(dirpath, fname), os.path.join(target_dir, fname))
            copied += 1
    return copied


def backup_superseded_files(target: str) -> int:
    moved = 0
    backup_dir = os.path.join(target, "Backup")
    eggs_dir = os.path.join(target, "Eggs")
    if os.path.isdir(eggs_dir):
        for name in os.listdir(eggs_dir):
            if name.lower() in SUPERSEDED_STARTER_EGGS:
                os.makedirs(backup_dir, exist_ok=True)
                shutil.move(os.path.join(eggs_dir, name), os.path.join(backup_dir, name))
                moved += 1
    obsolete_cage = os.path.join(target, "Objects", "Cage Swing.cob")
    if os.path.isfile(obsolete_cage):
        os.makedirs(backup_dir, exist_ok=True)
        shutil.move(obsolete_cage, os.path.join(backup_dir, "Cage Swing.cob"))
        moved += 1
    return moved


def install_executables(exe_dir: str, target: str) -> int:
    exes = sorted(glob.glob(os.path.join(exe_dir, "*.exe")))
    if not exes:
        raise FileNotFoundError(f"No .exe files found in {exe_dir}")
    backup_dir = os.path.join(target, "Backup", "original_exes")
    installed = 0
    for src in exes:
        name = os.path.basename(src)
        dst = os.path.join(target, name)
        if os.path.isfile(dst):
            os.makedirs(backup_dir, exist_ok=True)
            bak = os.path.join(backup_dir, name)
            if not os.path.exists(bak):
                shutil.copy2(dst, bak)
        shutil.copy2(src, dst)
        installed += 1
    return installed


def main() -> int:
    repo_root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    addons_dir = os.path.join(repo_root, "addons")

    parser = argparse.ArgumentParser(
        description="Install the Creatures 2 Update Pack into a Creatures 2 installation directory."
    )
    parser.add_argument("target_dir", help="Path to your Creatures 2 installation directory")
    parser.add_argument("--exe-dir", help="Directory containing the 15 rebuilt .exe files (e.g. build-clang)")
    parser.add_argument("--no-official", action="store_true", help="Skip official 1.0.38 & base genome updates")
    parser.add_argument("--no-lk1", action="store_true", help="Skip Life Kit #1")
    parser.add_argument("--no-lk2", action="store_true", help="Skip Life Kit #2")
    parser.add_argument("--no-bony", action="store_true", help="Skip Bony Grendels")
    args = parser.parse_args()

    target = os.path.abspath(args.target_dir)
    os.makedirs(target, exist_ok=True)

    total = 0
    if args.exe_dir:
        n = install_executables(os.path.abspath(args.exe_dir), target)
        print(f"Installed rebuilt executables ({n} files) -> {target}")
        total += n

    if not args.no_official:
        moved = backup_superseded_files(target)
        if moved:
            print(f"Moved {moved} superseded file(s) -> {os.path.join(target, 'Backup')}")
        n = copy_tree(os.path.join(addons_dir, "official_updates"), target)
        print(f"Installed Official 1.0.38 & Base Genomes Update ({n} files) -> {target}")
        total += n

    if not args.no_lk1:
        n = copy_tree(os.path.join(addons_dir, "life_kit_1"), target)
        print(f"Installed Life Kit #1 ({n} files) -> {target}")
        total += n

    if not args.no_lk2:
        n = copy_tree(os.path.join(addons_dir, "life_kit_2"), target)
        print(f"Installed Life Kit #2 ({n} files) -> {target}")
        total += n

    if not args.no_bony:
        n = copy_tree(os.path.join(addons_dir, "bony_grendels"), target)
        print(f"Installed Bony Grendels ({n} files) -> {target}")
        total += n

    print(f"Total files installed: {total}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
