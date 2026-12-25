# Creatures 2 — Community Update Pack
![Creatures 2 title screen](assets/title.png)

A standalone bug-fix, stability, and official content **Update Pack for *Creatures 2* (1998)**.

---

## Changelog

### Compatibility & Installer
- **Windows 95, 98 & 2000 Support:** Fully compatible across Windows 95, Windows 98, and Windows 2000 with no extra runtime packages required.
- **Standalone Windows Installer:** Single-file setup (`Creatures2_Community_Update_Pack_Setup.exe`) that automatically detects your *Creatures 2* folder, lets you choose which packs to install, backs up original files into `Backup\`, verifies every extracted file, and supports silent installs (`/S /D=C:\Program Files\Creatures 2`).
- **Developer Mode On by Default:** Developer menus and debug tools are enabled out of the box (can be disabled in the registry by setting `"Privileges"` to `"Off"` or `"0"`).

### Engine & Utility Fixes
- **Stability & Bug Fixes:** Fixed over 460 bugs across the main game and all kits/utilities, including crashes, memory and graphics leaks, text truncation, file-reading errors, and long-running timer stalls.
- **Better Memory Management:** Improved sprite caching to scale cleanly with available system RAM on Windows 95/98/2000.
- **Automatic Retail Genome Repair:** Automatically upgrades unfixed 1998 starter Norn eggs and offspring when loaded or hatched, preserving their breed appearance and family history while leaving custom breeds untouched.

### Official Updates & Add-Ons Included
- **Official v1.0.38 Update:** Includes the v1.0.38 game update, Windows 2000 non-admin registry fix, updated default world (`Eden.sfc`), Euro character set, and chemical list.
- **Advanced Hatchery v1.1:** Displays each hovered egg's filename and description right inside the Hatchery window.
- **Life Kit #1:** Golden Desert Norns, Female Grendel and Ettin sprites, 8 fixed agents, and Help files.
- **Life Kit #2:** Creation Pack, Diversity Pack, Frog Norns, 9 fixed agents, Pigeon Monitor, Help files, and the missing UFO sprite/sound fix.
- **Bony Grendels:** Official Bony Grendel breed with repaired genetics, eggs, exported creatures (`Figgle` and `Grendenile`), sprites, and breeding update.
- **Puffer Fish:** Bundled and repaired from the official Extras folder.

### Genetics Fixes (All Base & Add-On Breeds)
- **Stock Norns:** Upgraded to the fixed 56-series genome (dancing gait, enzyme and hunger fixes, healthier aging, oxygen/myoglobin reactions, and calmer cliff-edge and egg-laying stress). Superseded 52/54-series starter eggs are automatically moved to `Backup\`.
- **Base Ettins & Bulbous Grendels:** Fixed hormone/drive imbalances, added organ repair receptors and toxin cures (Cyanide and Glycotoxin), added missing oxygen/myoglobin reactions, and activated missing drives.
- **Golden Desert Norns & Frog Norns:** Moderated excessive cliff-edge fear and egg-laying stress.
- **Bony Grendels:** Added missing organ repair receptors, toxin cures, oxygen/myoglobin reactions, drives, and courting/mating instincts across `bone.gen`, both starter eggs, and both exported creatures.

### World & Agent Fixes
- **Default World (`Eden.sfc`):** Fixed coughing triggering the sneeze response on all three species, replaced a missing toy drop sound, removed two unused scripts that clashed with Hummingbirds, and cleaned up leftover debug messages.
- **Agent Script & Cleanup Fixes:** Fixed remove scripts across all add-on agents so uninstalling them no longer leaks script slots or leaves stray objects behind, and added safety checks so missing targets no longer freeze agents.
- **Specific Agent Repairs:**
  - **Plant Killer:** Fixed an initialization bug where spraying before changing modes could corrupt other objects in the room.
  - **Cage Swing:** Removed the obsolete duplicate file and fixed a removal bug that could accidentally delete an unrelated object in the world.
  - **Freeze Gun:** Ice blocks now slowly melt even in cold rooms instead of trapping creatures permanently, and uninstalling releases frozen creatures.
  - **Flying Saucer TNG & Solar Powered Helicopter:** Fixed broken uninstall scripts and missing-object crashes.
  - **Frogs:** Clicking an adult frog with the Hand no longer spawns a broken-gender Frog Norn, and lake tethers clean up properly if the Frog Norn dies or is exported.
  - **Anteater:** Fixed freezing when ants are far away and fixed double-eating the same ant.
  - **Hummingbirds:** Fixed script collision with `Eden.sfc` and crashes when flowers or nests are removed.
  - **Nutrient Plants:** Fixed a typo that prevented Nutrient Plant 1 spray particles from being cleaned up.
  - **Wasps Nests:** Added a wasp population cap and fixed crashes if a nest is removed.
  - **Nesting Bluebirds:** Fixed wall-bouncing, unlocked the 13th nest site, and guarded against missing mates or nests.
  - **Pigeon Launcher:** Fixed a broken left-facing flight animation frame.
  - **Puffer Fish:** Fixed the second fish spawning far out of water, gave each fish its own water sensor so one dying doesn't break the other, and restored left-facing inflate/deflate animations.
  - **Scorpion & Bony Grendel Update:** Fixed incomplete/missing uninstall scripts.

---

## Installing

1. Download **`Creatures2_Community_Update_Pack_Setup.exe`** from the [Releases](../../releases) page.
2. Double-click the installer on Windows 95, Windows 98, or Windows 2000, confirm your *Creatures 2* folder, and click **Install**.

Original executables, old starter eggs, and the obsolete `Cage Swing.cob` are automatically backed up into your game's `Backup\` folder.

- **Silent Install:** `Creatures2_Community_Update_Pack_Setup.exe /S /D=C:\Program Files\Creatures 2`
- **Alternative Scripts:** See [addons/README.md](addons/README.md) for standalone Python and Windows batch installation scripts.
