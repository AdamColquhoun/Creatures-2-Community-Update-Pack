# Creatures 2 — Community Update Pack (Windows 95 / Windows 98 / Windows 2000)

![Creatures 2 title screen](docs/title.png)

A standalone bug-fix, hardening, and official content **Update Pack for *Creatures 2* (1998)** targeting authentic **Windows 95, Windows 98, and Windows 2000** systems. Rebuilt from the reconstructed C++/MFC 4.2 source code of all 15 executables and paired with audited, bug-fixed official patches, genomes, world scripts, COB agents, and a zero-dependency native Win95/98/2000 GUI installer.

Based on upstream [AdamColquhoun/Creatures-2-Decompilation](https://github.com/AdamColquhoun/Creatures-2-Decompilation).

---

## Developer Changelog

### Build & Platform Compatibility
- **Target OS:** Strict **Windows 95, Windows 98, and Windows 2000** compatibility across all 15 executables and the standalone installer (PE Subsystem `4.0` / `WINDOWS_GUI`, zero Win98+/NT+/XP+ API imports, binary-compatible MFC 4.2 / VC6 object layout with `layout_check.h` preserved).
- **Standalone Win95/98/2000 Installer ([installer/](installer/), [tools/build_installer.py](tools/build_installer.py)):** Self-contained single-file GUI Setup (`dist/Creatures2_Community_Update_Pack_Setup.exe`, ~11.7 MB) compiled with `-nostdlib` (zero `MSVCRT.DLL` dependency — imports only 61 Windows 95 RTM core DLL functions). Includes registry auto-detection of `Main Directory`, Win95 `SHBrowseForFolderA`, per-component checkboxes, raw RFC 1951 DEFLATE decompression with per-file IEEE CRC32 verification, automatic backups to `Backup\`, CRLF `UpdatePack_Changelog.txt`, and unattended CLI mode (`/S /D=C:\Path\To\Creatures 2`).
- **Resource Linking:** All 15 executables link directly against original retail `.rsrc` resources extracted from a legal *Creatures 2* installation (`-DC2_ORIGINAL_DIR`).
- **Build Cleanliness:** Compiles and links with 0 errors and 0 warnings across both Clang (`clang-msvc-i686` + `lld-link`) and MinGW targets.
- **No-CD Patch:** Removed CD-ROM volume/media verification checks from both `Creatures2.exe` and `Launcher.exe`.
- **Developer Mode Enabled by Default:** Set `m_privilege = 1` by default in `Creatures2.exe` so developer menus, CAOS/diagnostic tools, and expression/gait debug commands are active out of the box (can still be turned off by setting registry value `"Privileges"` to `"Off"` or `"0"`).

---

### Engine & Utility Executables (All 15 Programs)
- **462 / 462 Original Bugs Fixed:** Resolved every documented `ORIGINAL BUG:` defect across `Creatures2.exe` and all 14 kits/utilities (0 bugs remaining; 81 intentional quirks preserved — see [docs/BUGS_AND_QUIRKS.md](docs/BUGS_AND_QUIRKS.md)).
- **Buffer & String Safety:** Replaced unbounded `strcpy`, `strcat`, `sprintf`, and `wsprintf` calls codebase-wide with Win98/2000-safe `lstrcpynA` and `_snprintf` with explicit NUL-termination.
- **Timing & Wraparound Fixes:** Fixed signed/unsigned `timeGetTime()` 24.85-day and 49.7-day rollover stalls across engine timers, animations, audio, and kits.
- **Resource & Handle Safety:** Fixed GDI `GetDC`/`ReleaseDC` leaks, unchecked file/archive short reads, `sscanf` return-value handling, DDE reply truncation/validation, and out-of-bounds array accesses.
- **Win98 Memory Tuning:** Replaced fixed sprite cache assumptions with `GlobalMemoryStatus`-scaled caching suitable for Win98/2000 RAM budgets.
- **Built-In Automatic Retail Genome Upgrade ([game/src/genome.cpp](game/src/genome.cpp), [game/src/official_genome_fix.h](game/src/official_genome_fix.h)):**
  - Automatically detects unfixed 1998 retail stock Norn genomes (`52`-series eggs, retail `test.gen`, and `52`-series offspring lacking myoglobin/oxymyoglobin reactions) at load/hatch time and transparently upgrades them to the fixed 787-gene `56`-series template while preserving breed appearance genes (`0x0034`, `0x16d8`, `0x1fa0`, `0x2ad8`, `0x3362`) and parent monikers.
  - Leaves `54`/`56`-series Norns, Golden Desert Norns, Frog Norns, Grendels, Ettins, and custom third-party breeds untouched.

---

### Official CyberLife Updates Integrated
- **Executable Update v1.0.38 (Feb 2, 1999):**
  - Updated build number to `1.0.38` (`g_buildNumber = 38`).
  - Added Life Kit #1 Help menu command (`0x811a`) launching `Life Kit 1 Help/C2_Life1HelpT.html`.
  - Integrated non-admin Windows 2000 `RegKey::Exists` fix (`KEY_READ` instead of `KEY_ALL_ACCESS`).
  - Bundled v1.0.38 `Eden.sfc`, `allchemicals.str`, `Images/dos2.s16`, and `Images/EuroCharset.dta`.
- **Advanced Hatchery v1.1 (June 16, 1999):**
  - Integrated into `Hatchery.exe`: displays each hovered egg's filename and embedded description directly in the Hatchery window (fully compatible with retail `Hatchery.exe` resources).
- **Official Add-On Packs Bundled ([addons/](addons/README.md)):**
  - **Life Kit #1 (Yellow Edition, English):** Golden Desert Norns, Female Grendel & Female Ettin sprites, 8 audited COB agents, and `Life Kit 1 Help/`.
  - **Life Kit #2 (Creation Pack + Diversity Pack + Missing Files Fix):** All 9 audited COB agents, `Pigeon Monitor.exe`, Frog Norns, HTML Help, and missing UFO sprite/sound assets (`bup_.s16`, `ufo3.s16`, `ufo_.wav`, `updn.wav`, `upup.wav`).
  - **Bony Grendels:** Official CyberLife / Lis Morris breed (`bone.gen`, sprites, body data, `bone1.egg`, `bone2.egg`, `Figgle.exp`, `Grendenile.exp`, and `bony.cob`).
  - **Extra Official Agent:** Bundled and repaired `Puffer Fish.cob` from the retail `Extra/` folder into `addons/official_updates/Objects/`.

---

### Genetics Audit & Fixes (All Base-Game & Add-On Breeds)
Every retail and add-on genome in the game was audited and repaired while preserving breed identity and C2 genome ABI:

- **Stock Norns (`addons/official_updates/Genetics/norn.gen`, `test.gen`, `Eggs/h56f`–`j56m.egg` — 787-gene 56-series):**
  - Integrated full 56-series fixes: Dancing receptor/gait, `Protease` enzyme fix, `3:3 -> 1` anti-OHSS drive reduction, fixed Hunger instincts, healthier aging curve, and 6 myoglobin/oxymyoglobin reactions.
  - Moderated excessive cliff-edge fear and egg-laying stress stimuli.
  - Installer automatically backs up superseded `52`-series and `54`-series starter eggs to `Backup/`.
- **Base Ettins (`addons/official_updates/Genetics/ettn.gen`):**
  - Fixed `3:3 -> 1` anti-OHSS drives, added Time's Arrow repair receptor, added Cyanide cure + raised Cyanide half-life (`72`), added 6 myoglobin/oxymyoglobin reactions, tuned Heavy Metals gain (`8`), activated Drives 15–16, and moderated egg-laying stimulus.
- **Base Bulbous Grendels (`addons/official_updates/Genetics/gren.gen`):**
  - Fixed `3:3 -> 1` anti-OHSS drives, added Time's Arrow repair receptor, added Cyanide & Glycotoxin liver cures, added 6 myoglobin/oxymyoglobin reactions, tuned Heavy Metals gain (`2`), and activated Drives 14–17.
- **Golden Desert Norns (`addons/life_kit_1/Genetics/gold.gen`, `Eggs/goldy1`–`goldy4.egg`) & Frog Norns (`addons/life_kit_2/Genetics/frog.gen`):**
  - Moderated cliff-edge and egg-laying stress stimuli.
- **Bony Grendels (`addons/bony_grendels/Genetics/bone.gen`, `Eggs/bone1.egg`, `bone2.egg`, `Creatures/Figgle.exp`, `Grendenile.exp`):**
  - Added Time's Arrow, Gonad, and Uterus repair receptors; added Cyanide & Glycotoxin cures; added 6 myoglobin/oxymyoglobin reactions; tuned Heavy Metals gain (`2`); activated Drives 14–17; added Courting & Mating instincts; moderated egg-laying stimulus; synchronized embedded genomes inside `Figgle.exp` and `Grendenile.exp`.

---

### Base World Script Fixes (`addons/official_updates/Eden.sfc`)
Audited all 613 base scripts (611 after cleanup; 0 missing sprites, 0 unbalanced blocks, trailing save-file data preserved byte-for-byte):

- **Fixed Coughing Stimulus Mismatch (All 3 Species):** Scripts `(4, 0, 0, 67)` (Norn), `(4, 2, 0, 67)` (Grendel), and `(4, 3, 0, 67)` (Ettin) all erroneously fired `stm# writ ownr 30` (sneeze) instead of `stm# writ ownr 31` (`024 response to coughing` in the genome). Fixed all three to `31`.
- **Fixed Missing Sound Reference:** Scripts `(2, 13, 2, 6)` and `(2, 13, 14, 6)` referenced non-existent sound `drp1.wav`; updated to existing `drp2.wav`.
- **Removed Dead Colliding Scripts:** Removed unused leftover scripts `(2, 20, 8, 6)` and `(2, 20, 8, 9)` (no `2 20 8` objects exist in `Eden.sfc`), eliminating a script classifier collision with Life Kit #2's `Hummingbirds.cob` and freeing 2 scriptorium slots (`613 -> 611 / 1,000`).
- **Stripped Leftover Debug Calls:** Removed leftover `dbgm`/`dbgv` statements from 6 scripts (`0 1 0 0`, `2 1 5 1`, `2 16 2 9`, `2 17 2 120`, `4 0 0 28`, `4 0 0 41`), eliminating wasted tick stalls on `dbgv`.

---

### COB Agent Audit & Fixes (All 19 Add-On / Extra COBs)
Audited all 32 English/add-on `.cob` files (19 add-on/extra COBs + `Cheese.cob` + 11 Applet Data COBs). Fixed all script leaks (`rscr` now cleanly unregisters every installed script to protect the 1,000-scriptorium-slot ceiling), NULL-target aborts, and gameplay bugs:

- **`Plant Killer.cob` (Life Kit #2):** Fixed uninitialized `ov01`/`ov02` in `ISCR` (`setv ov00 0, setv ov01 15, setv ov02 1`). Previously, spraying before clicking the mode selector ran `etch 2 0 0`, corrupting `ov00` and `tick` on every family-2 object in the room.
- **`Cage Swing.cob` & `CageSwingNew.cob` (Life Kit #1):** Removed obsolete duplicate `Cage Swing.cob` (installer also moves any pre-existing copy to `Backup/`). In `CageSwingNew.cob`, removed dangerous `kill var0` in `subr remo` (where `var0` held integer `posx ~2827`, risking deletion of a random unrelated game object), added cleanup/unregistration of `2 1 61` / `scrx 2 1 61 256`, and made `rscr` clean up safely even when no swing exists.
- **`Freeze Gun.cob` (Life Kit #1):** Fixed permanent freezing in cold rooms (`temp <= 48`) by clamping melt step to at least `5` in `3 1 3 9`; updated `rscr` to release frozen creatures (`enum 3 1 3, dps2 0, kill targ`), remove beams/effects (`2 13 11`, `2 3 29`), and unregister `2 13 11 9` and `3 1 3 9`.
- **`Flying Saucer TNG.cob` (Life Kit #1):** Rewrote `rscr` with `enum ... next`, `dpas`, and `xist`-guarded `ov01` unfreezing so removal no longer aborts on NULL when no creature is abducted or no beam exists; stripped stray `dbgv posy` from `3 1 4 9`.
- **`Solar Powered Helicopter.cob` (Life Kit #1):** Updated `rscr` to clean up orphaned `2 1 57` dummies and all 6 scripts when no helicopter exists; added `xist ov02` guards in `evt[0]` and `evt[3]`.
- **`Frog.cob` (Life Kit #2):** Fixed Hand-click on adult frogs (`2 20 18 1`) spawning invalid gender `-1` Frog Norns (`doif fmly eq 4` else random `1..2`); guarded lake-tether controller (`2 1 94 9`) with `xist ov00` so it self-terminates when the Frog Norn dies or is exported; stripped 13 `dbgm` and `dbgv` calls.
- **`Anteater.cob` (Life Kit #2):** Raised `subr find` squared-distance cap from `9999999` (~3,162 px) to `99999999` (full Albia width) and initialized `var8 = 0`; added `xist ov08` guards in `hunt`/`eata`; removed duplicate `setv ov02 2` after `gsub eata` that caused double-eating dead ants.
- **`Hummingbirds.cob` (Life Kit #2):** Resolved `(2, 20, 8)` classifier collision with `Eden.sfc`; added `xist ov02`/`ov04`/`_p1_` guards across `504`–`511` so missing flowers/nests don't abort scripts; stripped 2 leftover `dbgm` calls.
- **`Nutrient Plants.cob` (Life Kit #2):** Fixed `Nutrient Plant 1` `rscr` typo (`2 1 101` -> `2 1 103`) so spray particles and script `2 1 103 9` are properly removed.
- **`Wasps Nests.cob` (Life Kit #2):** Added wasp population cap (`totl 2 17 7 lt 10`) in `2 16 3 256`; added `xist ov01` guards in `subr nest`/`goin`; added missing `scrx 2 16 3 2` and `scrx 2 16 3 256` to `rscr`.
- **`Nesting Bluebirds and grass.cob` (Life Kit #2):** Fixed wall-bounce typo (`setv ov10` -> `setv ov00` on `obst 0`/`obst 1`); changed `reps 12` -> `reps 13` in `ISCR` and `subr pick` so nest site `12` is reachable; added `xist` guards for `ov05` (mate), `ov08` (target), and `ov22` (nest).
- **`Pigeon Launcher.cob` (Life Kit #2):** Fixed out-of-range left-facing flight frame typo (`anim [0135R]` -> `anim [0123R]` in `2 20 24 9` `subr touc`).
- **`Scorpion.cob` (Life Kit #2):** Added missing `scrx 2 19 10 1`, `scrx 2 19 10 2`, and `scrx 2 19 10 9` to `rscr`.
- **`bony.cob` (Bony Grendels):** Added `rscr` (`scrx 4 2 0 200`) for clean uninstall.
- **`Puffer Fish.cob` (`addons/official_updates/Objects/`, bundled from `Extra/`):** Fixed `mulv var0 10` -> `addv var0 10` spawn typo (2nd fish no longer spawns out of water at `x = 6860`); gave each fish its own `2 1 60` water-sensor dummy; fixed `subr expa`/`cont` direction checks (`ov00 eq 0` -> `ov50 lt 0`) so left-facing animations play; added `rtar`/`xist ov05` guards; updated `rscr` to release carried creatures and unregister `scrx 2 20 13 9`.

---

## The 15 Executables

| Folder | Executable | What it is |
|---|---|---|
| `game/` | `Creatures2.exe` | Main engine (v1.0.38 + 462 fixes + no-CD + Dev Mode + built-in genome upgrade) |
| `kits/launcher/` | `Launcher.exe` | Splash screen and World Switcher (no-CD) |
| `kits/emergency/` | `Emergency.exe` | World backup & recovery tool |
| `kits/hatchery/` | `Hatchery.exe` | Egg hatchery (with AdvHatchery v1.1 hover description overlay) |
| `kits/nornverter/` | `NornVerter.exe` | Creatures 1 → Creatures 2 converter |
| `kits/breederskit/` | `BreedersKit.exe` | Breeding and reproduction |
| `kits/chronicles/` | `ChroniclesKit.exe` | Creature diary and history |
| `kits/ecologykit/` | `EcologyKit.exe` | Weather, plants, disasters |
| `kits/graveyardkit/` | `GraveyardKit.exe` | Dead creatures and epitaphs |
| `kits/healthkit/` | `HealthKit.exe` | Drives, fitness, medicines |
| `kits/injectorkit/` | `InjectorKit.exe` | COB agent injector |
| `kits/neurosciencekit/` | `NeuroscienceKit.exe` | Brain layout and activity |
| `kits/observation/` | `ObservationKit.exe` | Watch creatures, set alarms |
| `kits/ownerkit/` | `OwnerKit.exe` | Certificates, family tree, photos |
| `kits/sciencekit/` | `ScienceKit.exe` | Biochemistry, genetics, syringe |

---

## Building & Installing

You need a legal copy of *Creatures 2* (its original `.exe` resources are extracted at link time via `C2_ORIGINAL_DIR`; see [docs/BUILDING.md](docs/BUILDING.md)):

```sh
# Configure & build all 15 executables (Clang Microsoft ABI + lld-link)
cmake -S . -B build-clang -DCMAKE_TOOLCHAIN_FILE=toolchain/clang-msvc-i686.cmake -DC2_ORIGINAL_DIR=/path/to/Creatures2
cmake --build build-clang -j

# Build the self-contained Windows 95 / Windows 98 / Windows 2000 Setup EXE
# Output: dist/Creatures2_Community_Update_Pack_Setup.exe
cmake --build build-clang --target build_installer

# Or install directly into C2_ORIGINAL_DIR via CMake
cmake --build build-clang --target install_update_pack
```

### Installing on Windows 95 / Windows 98 / Windows 2000
- **Recommended (GUI Installer):** Copy `dist/Creatures2_Community_Update_Pack_Setup.exe` to your Windows 95, Windows 98, or Windows 2000 machine and double-click it. It auto-detects your *Creatures 2* folder from the registry, lets you choose components, backs up original executables and superseded eggs/COBs to `Backup\`, and verifies every extracted file with CRC32.
- **Unattended / Silent Install:** `Creatures2_Community_Update_Pack_Setup.exe /S /D=C:\Program Files\Creatures 2`
- **From Linux / macOS / Python:** `python3 tools/install_addons.py /path/to/Creatures2 --exe-dir build-clang`
- **Batch Script (data & add-ons only):** Run `addons\install_addons.bat "C:\Program Files\Creatures 2"` from inside `addons\`, then copy the 15 rebuilt `.exe` files into your *Creatures 2* folder.

Both installers automatically back up original executables, superseded `52`/`54`-series starter eggs, and obsolete `Objects\Cage Swing.cob` into `Backup\`.

---

## Licence & Attribution

This is an unofficial, non-commercial preservation and bug-fix update pack, not affiliated with or endorsed by the rights holders of *Creatures 2*. Upstream decompilation work is by [Adam Colquhoun](https://github.com/AdamColquhoun/Creatures-2-Decompilation) under the [MIT licence](LICENSE). *Creatures 2*, its artwork, official patches, Life Kits, and Bony Grendels belong to their respective rights holders.
