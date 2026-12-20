# Link gaps

Symbols that an executable's reconstructed code uses but that no reconstructed source file defines, other than imports
from MFC42.DLL, the C runtime, the old iostream library (MSVCIRT) and Windows. Only Creatures2.exe and NornVerter.exe
had any. The XP check did not need them: it ran the code inside the original game, which supplied them. All are now
provided for the link (see [BUILDING.md](BUILDING.md#changes-made-for-linking)); the tables below are the record, with
their original addresses.

- **Functions** are not missing code. Some are reconstructed under another name (`MainView` stands for `SFCView`,
  `MainFrame` for `CMainFrame`, `EyeView` for `CEyeView`), and some are one body that the original compiler shared
  between several functions (`Object::Handle18` to `Handle3c` all use `Object::Handle14`'s code at 0x00439be0). Each
  is an alias to the function at the same address, in `<program>/link/link_aliases.txt`.
- **Global variables** are defined in `<program>/src/link_globals.cpp`, with the starting values found at their
  addresses in the original executables.
- **MFC template code** (`CMap`, `CArray::Serialize`) is defined in the program's `mfc_min.h`, as MFC 4.2's
  `afxtempl.h` has it.
- **Class records and destructors** that the original compiler generated (`CRoom::classCRoom` and `Voice::~Voice` in
  NornVerter.exe) are written out in their classes' source files.

## Creatures2.exe

### Functions (29)

| Original address | Function | Declared in |
|---|---|---|
| `0x004598f0` | `class CFile * __cdecl OpenGalleryFile(int)` | `cursor_sprite.cpp` |
| `0x00451f10` | `public: class CPoint __thiscall MainView::GetScrollVelocity(void)` | `object.h` |
| `0x00409d10` | `public: int __thiscall MacroTargetBody::Format(char *, int, int)` | `macro_holder.h` |
| `0x0042e3a0` | `public: int __thiscall MainFrame::CanOpenKit(int)` | `creature.h` |
| `0x004529a0` | `public: int __thiscall MainView::GetToolTip(char *)` | `object.h` |
| `0x00451a40` | `public: int __thiscall MainView::OnQueryNewPalette(void)` | `object.h` |
| `0x0041ec80` | `public: int __thiscall ViewCamera::OnQueryNewPalette(void)` | `object.h` |
| `0x004217f0` | `public: unsigned int __thiscall CGeneReader::ReadRange(int, int)` | `instinct.h` |
| `0x0041e9c0` | `public: void __thiscall EyeView::Retarget(void)` | `creature.h` |
| `0x0041ec10` | `public: void __thiscall EyeView::SavePosition(void)` | `creature.h` |
| `0x0044eb40` | `public: void __thiscall MainFrame::UpdateCreatureBar(void)` | `creature.h` |
| `0x0042eef0` | `public: void __thiscall MainFrame::UpdateTitle(void)` | `creature.h` |
| `0x004519c0` | `public: void __thiscall MainView::GetPointerPosition(int *, int *)` | `object.h` |
| `0x00451a20` | `public: void __thiscall MainView::OnPaletteChanged(class CWnd *)` | `object.h` |
| `0x004527d0` | `public: void __thiscall MainView::Redraw(void)` | `object.h` |
| `0x00452540` | `public: void __thiscall MainView::SetRedrawMode(int)` | `object.h` |
| `0x00455530` | `public: void __thiscall Object::GetCarryPoint(int *, int *, int *)` | `object.h` |
| `0x0041e1e0` | `public: void __thiscall ObjectList::Remove(class Object *, int)` | `object.h` |
| `0x0041a030` | `public: void __thiscall ViewCamera::OnPaletteChanged(class CWnd *)` | `object.h` |
| `0x00480504` | `unsigned long (__stdcall *g_mapiLogoff)(unsigned long, unsigned long, unsigned long, unsigned long)` | `sfc_doc.h` |
| `0x00480500` | `unsigned long (__stdcall *g_mapiLogon)(unsigned long, char *, char *, unsigned long, unsigned long, unsigned long *)` | `sfc_doc.h` |
| `0x004804fc` | `unsigned long (__stdcall *g_mapiSendMail)(unsigned long, unsigned long, struct SfcMapiMessage *, unsigned long, unsigned long)` | `sfc_doc.h` |
| `0x00420ff0` | `unsigned long __cdecl NewMoniker(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long)` | `sfc_doc.h` |
| `0x00439800` | `void * __cdecl FindByHandle(unsigned int)` | `macro.h` |
| `0x0045a950` | `void __cdecl FreeImageMemory(void)` | `cursor_sprite.cpp` |
| `0x0041f8c0` | `void __cdecl InitialiseKit(void)` | `sfc_app.h` |
| `0x00420840` | `void __cdecl ProcessKeyboardInput(void)` | `sfc_view.h` |
| `0x0042e870` | `void __cdecl UpdateCreatureMenu(void)` | `creature.h` |
| `0x004582d0` | `void __fastcall CheckCrashDetector(unsigned char *)` | `skeleton.cpp` |

### Global variables (99)

| Original address | Variable | Declared in |
|---|---|---|
| `0x004641a8` | `struct CRuntimeClass const g_rtcMainFrame` | `sfc_app.cpp` |
| `0x00466678` | `struct CRuntimeClass const g_rtcSFCView` | `sfc_app.cpp` |
| `0x00470b58` | `int g_forcedExpression` | `sfc_doc.h` |
| `0x00470b5c` | `int g_forcedGait` | `sfc_doc.h` |
| `0x00470b60` | `struct Stimulus **g_stimulusTemplates` | `creature.h` |
| `0x00471788` | `char *g_fileName` | `file_path.h` |
| `0x00471e5c` | `int g_firstActivation` | `main_frame.h` |
| `0x00471e60` | `int g_restoreShowCmd` | `main_frame.h` |
| `0x00472190` | `struct ObjectMessage *g_messageHead` | `object.h` |
| `0x00472194` | `struct ObjectMessage *g_messageTail` | `object.h` |
| `0x00472198` | `struct Stimulus *g_stimulusHead` | `creature.h` |
| `0x0047219c` | `struct Stimulus *g_stimulusTail` | `creature.h` |
| `0x004728a0` | `unsigned long g_nextHandle` | `object.h` |
| `0x004738e8` | `int g_fileVersion` | `sfc_doc.h` |
| `0x004738ec` | `int g_mailAvailable` | `sfc_doc.h` |
| `0x004738f0` | `int g_autoSave` | `sfc_doc.h` |
| `0x004738f4` | `int g_cleanShutdown` | `sfc_app.h` |
| `0x004738f8` | `struct CRuntimeClass const g_rtcSFCDoc` | `sfc_app.cpp` |
| `0x00474240` | `int g_scrollHalfHeight` | `sfc_view.h` |
| `0x00474244` | `int g_scrollHalfWidth` | `sfc_view.h` |
| `0x0047447c` | `char (*g_links)[260]` | `sfc_app.h` |
| `0x00479adc` | `char *g_filePath` | `file_path.h` |
| `0x00479bf0` | `int volatile g_tick` | `sfc_view.h` |
| `0x00479d40` | `struct ScriptEntry *g_scripts` | `macro.h` |
| `0x0047eb60` | `class Macro **g_macros` | `macro.h` |
| `0x0047f070` | `int g_macroCount` | `macro.h` |
| `0x0047f074` | `int g_scriptCount` | `macro.h` |
| `0x0047f078` | `unsigned long g_macroInitial204` | `macro.h` |
| `0x0047f0a0` | `unsigned long g_randomSeed` | `random.h` |
| `0x0047f0a8` | `struct Stimulus *g_stimulusRing` | `creature.h` |
| `0x0047f648` | `struct ObjectMessage *g_delayedMessages` | `object.h` |
| `0x0047fa08` | `struct ObjectMessage *g_messageRing` | `object.h` |
| `0x0047fdd0` | `int g_delayedCount` | `object.h` |
| `0x0047fde0` | `class CPtrArray g_expressionConstants` | `music_expression.h` |
| `0x0047fdf4` | `int g_expressionCount` | `music_expression.h` |
| `0x0047fdf8` | `class SoundManager *g_soundManager` | `sfc_app.h` |
| `0x0047fe08` | `class CPtrArray g_waves` | `music_wave.h` |
| `0x0047fe20` | `class CPtrArray g_musicPool` | `music_layer.h` |
| `0x0047fe34` | `int g_layerCount` | `music_layer.h` |
| `0x0047ff58` | `class CMap<unsigned long, unsigned long, class Object *, class Object *> g_objects` | `object.h` |
| `0x0047ff64` | `int g_value47ff64` | `dde_server.cpp` |
| `0x0047ff78` | `class CPoint g_invalidPoint` | `object.h` |
| `0x0047ff80` | `unsigned int g_killCount` | `object.h` |
| `0x0047ff84` | `unsigned char g_handlesDirty` | `object.h` |
| `0x00480030` | `class Object *g_object480030` | `object.h` |
| `0x00480034` | `char *g_lastFilePath` | `file_path.h` |
| `0x004804f0` | `int g_musicEventDelay` | `sfc_doc.h` |
| `0x00480508` | `struct HINSTANCE__*g_mapiLibrary` | `sfc_doc.h` |
| `0x0048050c` | `int g_defaultEntityField14` | `world_geometry.h` |
| `0x0048050c` | `int g_worldHeight` | `sfc_view.h` |
| `0x00480510` | `int g_mapWidth` | `map_data.h` |
| `0x00480514` | `int g_mapHeight` | `map_data.h` |
| `0x00480518` | `int g_value480518` | `sfc_doc.h` |
| `0x0048051c` | `int g_value48051c` | `sfc_doc.h` |
| `0x00480520` | `int g_buildNumber` | `sfc_doc.h` |
| `0x00480524` | `struct MacroTarget *g_macroTarget` | `macro.h` |
| `0x00480528` | `class MapData *g_map` | `map_data.h` |
| `0x00480530` | `class CObArray g_handleObjects` | `object.h` |
| `0x00480548` | `class CObArray g_creatureList` | `creature.h` |
| `0x00480560` | `class CObArray g_creatures` | `creature.h` |
| `0x00480568` | `int g_value480568` | `dde_server.cpp` |
| `0x00480578` | `class CObArray g_updateList` | `object.h` |
| `0x00480590` | `class CPtrArray g_entities` | `entity.h` |
| `0x004805a4` | `int g_defaultEntityField10` | `world_geometry.h` |
| `0x004805a4` | `int g_worldWidth` | `sfc_view.h` |
| `0x004805b0` | `class Object *g_object4805b0` | `object.h` |
| `0x004805b4` | `class Object *g_pointer` | `object.h` |
| `0x004805b8` | `class Object *g_object4805b8` | `object.h` |
| `0x004805bc` | `unsigned long g_nextSpeakTick` | `sfc_doc.h` |
| `0x004805c0` | `int g_tickPhase` | `sfc_doc.h` |
| `0x004805c4` | `int g_inTick` | `sfc_doc.h` |
| `0x004805c8` | `int g_creatureParity` | `sfc_doc.h` |
| `0x004805cc` | `int g_subPhase` | `sfc_doc.h` |
| `0x004805d8` | `class Object *g_lastUnderPointer` | `sfc_view.h` |
| `0x00481e00` | `unsigned char *g_app` | `file_path.h` |
| `0x00481e04` | `unsigned char *g_doc` | `pointer_tool.h` |
| `0x00481e08` | `class MainFrame *g_mainFrame` | `creature.h` |
| `0x00481e0c` | `class CFlatToolBar *g_mainToolBar` | `main_frame.h` |
| `0x00481e10` | `unsigned char *g_speechBar` | `pointer_tool.h` |
| `0x00481e14` | `class CFlatToolBar *g_kitToolBar` | `main_frame.h` |
| `0x00481e18` | `class CFlatToolBar *g_pointerToolBar` | `main_frame.h` |
| `0x00481e1c` | `class MainView *g_mainView` | `sfc_app.h` |
| `0x00481e1c` | `struct MainView *g_mainView` | `sfc_app.h` |
| `0x00481e20` | `class EyeView *g_eyeView` | `creature.h` |
| `0x00481e24` | `class SoundManager *g_objectSounds` | `sfc_app.h` |
| `0x00481e28` | `class MusicManager *g_musicManager` | `sfc_app.h` |
| `0x00481e2c` | `class ObjectList *g_list481e2c` | `object.h` |
| `0x00481e34` | `int g_value481e34` | `sfc_app.h` |
| `0x00481e3c` | `int g_idleAverage` | `sfc_app.h` |
| `0x00481e40` | `int g_idleCount` | `sfc_app.h` |
| `0x00481e50` | `int g_soundRefs` | `sound_manager.h` |
| `0x00481e54` | `struct DsObject *g_ds` | `sound_manager.h` |
| `0x00481e58` | `struct DsBuffer *g_dsPrimary` | `sound_manager.h` |
| `0x00482c68` | `class CPtrArray g_galleries` | `gallery.h` |
| `0x00482c90` | `int g_imageCount` | `image.h` |
| `0x00482c94` | `int g_imagePixels` | `image.h` |
| `0x00482c98` | `int g_value482c98` | `sfc_doc.h` |
| `0x00482ce0` | `class CWeatherEffect *g_weatherEffects` | `weather_effect.h` |
| `0x00482ce4` | `int g_value482ce4` | `sfc_doc.h` |

### Without an address comment

| Original address | Function | Note |
|---|---|---|
| `0x00439be0` | `Object::Handle18` to `Object::Handle3c` (10 functions) | One body shared with `Object::Handle14` (object.h); each can be an alias of it. |
| `0x004423f0` | `CMap<DWORD, DWORD, Object*, Object*>::operator[]` | MFC template code instantiated in the original (CObjectMap, object.h). |
| none | `CMap<DWORD, DWORD, Object*, Object*>::RemoveAll` | MFC template code; the real `afxtempl.h` generates it. |

## NornVerter.exe

### Functions (4)

| Original address | Function | Declared in |
|---|---|---|
| `0x0040b070` | `public: virtual void __thiscall CBacterium::Serialize(class CArchive &)` | `bacterium.h` |
| `0x0040b070` | `public: virtual void __thiscall MapData::Serialize(class CArchive &)` | `map_data.h` |
| `0x0040b990` | `public: void __thiscall Entity::Register(void)` | `entity.h` |
| `0x0040b990` | `public: void __thiscall Entity::Unregister(void)` | `entity.h` |

### Global variables (10)

| Original address | Variable | Declared in |
|---|---|---|
| `0x00416c90` | `unsigned char const *const g_roomTypeSenses` | `creature.h` |
| `0x0041aa50` | `unsigned long g_nextHandle` | `object.h` |
| `0x0041ac40` | `public: static struct CRuntimeClass const CRoom::classCRoom` | `room.h` |
| `0x0041b5b0` | `struct ScriptEntry *g_scripts` | `macro.h` |
| `0x0041e9a4` | `int g_scriptCount` | `macro.h` |
| `0x0041e9a8` | `class Object *g_macroInitial204` | `macro.h` |
| `0x0041f568` | `class CMap<unsigned long, unsigned long, class Object *, class Object *> g_objects` | `object.h` |
| `0x0041f590` | `unsigned int g_killCount` | `object.h` |
| `0x0041f594` | `unsigned char g_handlesDirty` | `object.h` |
| `0x0042080c` | `int g_value482ce4` | `weather_effect.h` |

### Without an address comment

| Original address | Function | Note |
|---|---|---|
| `0x00406dc0` | `Voice::~Voice` | The shared destructor body (voice.h). |
| `0x0040be10` | `CMap<DWORD, DWORD, Object*, Object*>::operator[]` | MFC template code instantiated in the original (object.h). |
