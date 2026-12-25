# Creatures 2 Update Pack — Bundled Official Data & Add-Ons

This directory holds official CyberLife *Creatures 2* update data, audited/fixed base-game genomes, and add-on packs organized directly in *Creatures 2*'s game folder structure (`Body Data/`, `Creatures/`, `Eggs/`, `Genetics/`, `Images/`, `Objects/`, `Sounds/`, `Help/`, `Life Kit 1 Help/`).

## Included Packs

### 1. Official Updates & Fixed Base Genomes (`addons/official_updates/`)
Official v1.0.38 world/charset data plus audited & fixed base-game genomes:
- `Eden.sfc` — updated v1.0.38 default world with Object Pack 1 & 2 fixes plus community script fixes (coughing stimulus `31`, missing `drp1.wav` -> `drp2.wav`, dead `2 20 8` scripts removed, debug leftovers stripped; 611/1000 script slots)
- `allchemicals.str`, `Images/dos2.s16`, `Images/EuroCharset.dta`
- `Objects/Puffer Fish.cob` — official Extra COB bundled and fixed (spawn coordinate typo, per-fish water sensors, left-facing inflate/deflate animations, `rtar`/`ov05` guards, `rscr` script cleanup)
- `Genetics/norn.gen`, `test.gen` (+ `.gno`) & `Eggs/{h56f,h56m,i56f,i56m,j56f,j56m}.egg` — updated 787-gene 56-series Stock Norns (includes Dancing receptor/gait, `Protease` fix, `3:3 -> 1` anti-OHSS drives, fixed Hunger instincts, healthier aging curve, myoglobin/oxymyoglobin, moderated edge & egg-laying stimuli)
- `Genetics/ettn.gen` (+ `.gno`) — audited & fixed Base Ettin genome (`3:3 -> 1` anti-OHSS drives, Time's Arrow repair receptor, Cyanide cure + HL `72`, 6 myoglobin/oxymyoglobin reactions, Heavy Metals gain `8`, active Drive 15/16, moderated egg-laying)
- `Genetics/gren.gen` (+ `.gno`) — audited & fixed Base Bulbous Grendel genome (`3:3 -> 1` anti-OHSS drives, Time's Arrow repair receptor, Cyanide & Glycotoxin cures in Liver, 6 myoglobin/oxymyoglobin reactions, Heavy Metals gain `2`, active Drive 14–17)

### 2. Life Kit #1 (`addons/life_kit_1/`)
Official Life Kit #1 (Yellow Edition, English):
- **Golden Desert Norns:** `Genetics/gold.gen` & `gold.gno`, `Eggs/goldy1`–`goldy4.egg` (with moderated edge & egg-laying stimuli), and `k`-breed `.s16`/`.att` files
- **Female Grendels & Female Ettins:** `a50a`–`n53a` & `a60a`–`n60a` `.s16`/`.att` files
- **Agents (8 COBs, audited & fixed):** `aubergine.cob`, `CageSwingNew.cob` (obsolete duplicate `Cage Swing.cob` removed), `Flying Saucer TNG.cob`, `Freeze Gun.cob`, `Metamorphosis device.cob`, `Solar Powered Helicopter.cob`, `Stone of Knowledge.cob`, `UFO Lander.cob`
- **Help:** `Life Kit 1 Help/C2_Life1HelpT.html` (opened directly by `Creatures2.exe` v1.0.38's Help menu)

### 3. Life Kit #2 (`addons/life_kit_2/`)
Both official 1999 Life Kit #2 packs plus the missing-files fix (`bup_.s16`, `ufo3.s16`, `ufo_.wav`, `updn.wav`, `upup.wav`):
- **Creation Pack:** `Nesting Bluebirds and grass.cob`, `Nutrient Plants.cob`, `Pigeon Launcher.cob` + `Pigeon Monitor.exe`, `Plant Killer.cob`, and HTML help
- **Diversity Pack:** `Anteater.cob`, `Frog.cob`, `Hummingbirds.cob`, `Scorpion.cob`, `Wasps Nests.cob`, **Frog Norns** (`Genetics/frog.gen` with moderated edge & egg-laying stimuli, 28 `a00l`–`n40l` `.s16` sprites, 28 `.att` files), and HTML help

### 4. Bony Grendels (`addons/bony_grendels/`)
Official CyberLife / Lis Morris Bony Grendel breed pack (audited & fixed):
- `Genetics/bone.gen`, `Eggs/bone1.egg` & `bone2.egg`, `Creatures/Figgle.exp` & `Grendenile.exp` (all updated with Time's Arrow/Gonad/Uterus repair receptors, Cyanide & Glycotoxin cures, 6 myoglobin/oxymyoglobin reactions, Heavy Metals gain `2`, Drive 14–17, Courting/Mating instincts, and moderated egg-laying)
- 28 `.s16` sprites, 28 `.att` files, and `Objects/bony.cob` (breeding update)

## Installation

- **Full Update Pack via CMake** (installs all 15 rebuilt `.exe` files + all data & add-ons into `C2_ORIGINAL_DIR`, backing up originals to `Backup/`):
  ```bash
  cmake --build build-clang --target install_update_pack
  ```
- **From Linux / macOS / Python:**
  ```bash
  python3 tools/install_addons.py /path/to/Creatures2 --exe-dir build-clang
  ```
- **On Windows 98 / Windows 2000** (data & add-ons):
  ```bat
  cd addons
  install_addons.bat "C:\Program Files\Creatures 2"
  ```
