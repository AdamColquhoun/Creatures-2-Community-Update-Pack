# Creatures 2 (1998): reconstructed source code

![Creatures 2 title screen](docs/title.png)

The source code of **Creatures 2** (Cyberlife / Mindscape, 1998), rebuilt function by function from its 15 Windows
executables (C++, MFC 4.2, Win32, DirectX).

The aim is **faithful behaviour, not improvement**: the original's bugs are kept and marked. See [docs/BUGS.md](docs/BUGS.md).

## The game's executables

Creatures 2 is split across 15 executables: the main engine, which runs the world, plus the launcher, recovery
tool, Hatchery, NornVerter and ten kits (applets) that connect to the running world.

| Folder | Executable | Functions | What it is |
|---|---|---:|---|
| `creatures2/` | `Creatures2.exe` | 1,583 | Main engine: world, creatures, objects, CAOS scripts, music |
| `launcher/` | `Launcher.exe` | 93 | Splash screen and World Switcher |
| `emergency/` | `Emergency.exe` | 48 | Restores a backed-up or fresh world |
| `hatchery/` | `Hatchery.exe` | 86 | Pick an egg and send it into the world |
| `nornverter/` | `NornVerter.exe` | 300 | Converts Creatures 1 creatures to Creatures 2 |
| `breederskit/` | `BreedersKit.exe` | 247 | Breeding and reproduction |
| `chronicles/` | `ChroniclesKit.exe` | 194 | A creature's diary and history |
| `ecologykit/` | `EcologyKit.exe` | 249 | Weather, plants, disasters |
| `graveyardkit/` | `GraveyardKit.exe` | 212 | Dead creatures and epitaphs |
| `healthkit/` | `HealthKit.exe` | 289 | Drives, fitness, medicines |
| `injectorkit/` | `InjectorKit.exe` | 195 | Inject agents (COB files) |
| `neurosciencekit/` | `NeuroscienceKit.exe` | 235 | Brain layout and activity |
| `observation/` | `ObservationKit.exe` | 202 | Watch creatures, set alarms |
| `ownerkit/` | `OwnerKit.exe` | 256 | Certificates, family tree, photos |
| `sciencekit/` | `ScienceKit.exe` | 337 | Biochemistry, genetics, syringe |
| | **Total** | **4,526** | |

Each folder builds one executable and is self-contained. Shared code (bitmaps, registry, kit framework, MFC
declarations) is repeated in each, because each copy matches its own executable. `<folder>/hooks.csv` lists every
function's original address.

## Verification

Every function was checked against the original machine code in two ways:

1. **Emulator test:** original and reconstruction run on the same inputs; return values, memory writes and calls must match.
2. **Windows XP replay:** calls recorded from the real game are replayed through both and the whole memory compared.
   This covers 4,480 of 4,526 functions; of the rest, 41 never run and 5 could not be followed to their end.

No behavioural difference is known. **Changing code voids these checks** for that function; keep fixes separate.

## Reading the code

Every file starts with a plain-English description and every function has a summary.
See [docs/COMMENTING.md](docs/COMMENTING.md). Four tags mark what is worth knowing:

- `ORIGINAL BUG:` the original gets it wrong, reproduced on purpose
- `ORIGINAL QUIRK:` odd but harmless
- `LOGIC NOTE:` works, but easy to misread
- `RECONSTRUCTION NOTE:` why the code is shaped this way

Start with `creatures2/src/sfc_app.cpp` (start-up), `sfc_doc.cpp` (main loop), `creature.cpp`, `brain.cpp`,
`biochemistry.cpp` and `macro.cpp` (CAOS). Most names are invented; real ones come from RTTI, imports and strings.

## Building

```sh
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-clang-msvc-i686.cmake -DC2_ORIGINAL_DIR=/path/to/Creatures2
cmake --build build -j
```

Builds all 15 executables with clang (Microsoft ABI) and lld; MinGW GCC compiles the code too, without linking.
The resources are copied at build time from your own copy of the game (`C2_ORIGINAL_DIR`), so no game data is in this
repository apart from the title image above (from the game's `Title.bmp`), and running the executables needs a legal copy of Creatures 2. See [docs/BUILD.md](docs/BUILD.md), which
also lists every change made so that the code links.

## Licence and rights

This is an unofficial, non-commercial preservation project, not affiliated with or endorsed by the owners of
Creatures 2. Creatures, Creatures 2 and their characters, artwork and design belong to their respective rights holders.

The [MIT licence](LICENSE) covers only this project's own work: the reconstruction, comments, documentation and build
tools. It grants no rights in Creatures 2 itself. The title image is the game's own artwork. If you hold rights in
Creatures 2 and object to this project, please open an issue and it will be taken down.
