# Bundled Official Updates & Add-Ons

This folder contains the updated game data and official add-ons included in the *Creatures 2* Community Update Pack, organized to match the game's directory layout.

## Contents

- **`official_updates/`** — Official v1.0.38 world (`Eden.sfc`) with script fixes, `allchemicals.str`, Euro character set, repaired base genomes and 56-series starter eggs (`norn`, `test`, `ettn`, `gren`), and the repaired `Puffer Fish.cob`.
- **`life_kit_1/`** — Official Life Kit #1 (English): Golden Desert Norns, Female Grendel & Ettin sprites, 8 repaired agents, and Life Kit #1 Help.
- **`life_kit_2/`** — Official Life Kit #2 (Creation Pack, Diversity Pack & Missing Files fix): Frog Norns, 9 repaired agents, `Pigeon Monitor.exe`, and Help.
- **`bony_grendels/`** — Official Bony Grendels pack: repaired genome, starter eggs, exported creatures (`Figgle` & `Grendenile`), sprites, body data, and `bony.cob`.

## Alternative Installation Scripts

Most users should run `Creatures2_Community_Update_Pack_Setup.exe` from the Releases page. If you prefer installing from these files directly:

- **Python (Linux / macOS / Windows):**
  ```sh
  python3 tools/install_addons.py /path/to/Creatures2
  ```
- **Windows 95 / 98 / 2000 Batch Script** (data & add-ons only, run from inside `addons\`):
  ```bat
  install_addons.bat "C:\Program Files\Creatures 2"
  ```
