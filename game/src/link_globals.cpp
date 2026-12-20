// Definitions of the global variables Creatures2.exe's code shares between source files.
//
// ADDED FOR LINKING (not reconstructed code): each is declared, with its meaning, in the header named beside it;
// the original addresses are in the comments. The starting values are the original's: the bytes at that address
// in Creatures2.exe, or what its start-up code stores (g_invalidPoint, the stimulus templates). See docs/BUILDING.md.
#include <windows.h>
#include "creature.h"
#include "entity.h"
#include "file_path.h"
#include "gallery.h"
#include "image.h"
#include "macro.h"
#include "main_frame.h"
#include "map_data.h"
#include "music_expression.h"
#include "music_layer.h"
#include "music_wave.h"
#include "object.h"
#include "pointer_tool.h"
#include "random.h"
#include "sfc_app.h"
#include "sfc_doc.h"
#include "sfc_view.h"
#include "sound_manager.h"
#include "weather_effect.h"

int g_forcedExpression = -1;  // 0x00470b58 sfc_doc.h
int g_forcedGait = -1;  // 0x00470b5c sfc_doc.h
int g_firstActivation = 1;  // 0x00471e5c main_frame.h
int g_restoreShowCmd = SW_SHOWMAXIMIZED;  // 0x00471e60 main_frame.h
ObjectMessage* g_messageHead = g_messageRing;  // 0x00472190 object.h
ObjectMessage* g_messageTail = g_messageRing;  // 0x00472194 object.h
Stimulus* g_stimulusHead = g_stimulusRing;  // 0x00472198 creature.h
Stimulus* g_stimulusTail = g_stimulusRing;  // 0x0047219c creature.h
DWORD g_nextHandle = 1;  // 0x004728a0 object.h
int g_fileVersion = 0x7fffffff;  // 0x004738e8 sfc_doc.h
int g_mailAvailable = 1;  // 0x004738ec sfc_doc.h
int g_autoSave = 1;  // 0x004738f0 sfc_doc.h
int g_cleanShutdown = 1;  // 0x004738f4 sfc_app.h
int g_scrollHalfHeight = 250;  // 0x00474240 sfc_view.h
int g_scrollHalfWidth = 400;  // 0x00474244 sfc_view.h
char g_filePath[MAX_PATH];  // 0x00479adc file_path.h
volatile int g_tick;  // 0x00479bf0 sfc_view.h
ScriptEntry g_scripts[1000];  // 0x00479d40 macro.h
Macro* g_macros[320];  // 0x0047eb60 macro.h
int g_macroCount;  // 0x0047f070 macro.h
int g_scriptCount;  // 0x0047f074 macro.h
DWORD g_macroInitial204;  // 0x0047f078 macro.h
DWORD g_randomSeed;  // 0x0047f0a0 random.h
Stimulus g_stimulusRing[40];  // 0x0047f0a8 creature.h
ObjectMessage g_delayedMessages[40];  // 0x0047f648 object.h
ObjectMessage g_messageRing[40];  // 0x0047fa08 object.h
int g_delayedCount;  // 0x0047fdd0 object.h
CPtrArray g_expressionConstants;  // 0x0047fde0 music_expression.h
int g_expressionCount;  // 0x0047fdf4 music_expression.h
SoundManager* g_soundManager;  // 0x0047fdf8 sfc_app.h
CPtrArray g_waves;  // 0x0047fe08 music_wave.h
CPtrArray g_musicPool;  // 0x0047fe20 music_layer.h
int g_layerCount;  // 0x0047fe34 music_layer.h
CObjectMap g_objects;  // 0x0047ff58 object.h
UINT g_killCount;  // 0x0047ff80 object.h
BYTE g_handlesDirty;  // 0x0047ff84 object.h
Object* g_object480030;  // 0x00480030 object.h
char g_lastFilePath[MAX_PATH];  // 0x00480034 file_path.h
int g_musicEventDelay;  // 0x004804f0 sfc_doc.h
// 0x004804fc sfc_doc.h
ULONG (__stdcall* g_mapiSendMail)(ULONG session, ULONG ui, SfcMapiMessage* message, ULONG flags, ULONG reserved);
// 0x00480500 sfc_doc.h
ULONG (__stdcall* g_mapiLogon)(ULONG ui, LPSTR name, LPSTR password, ULONG flags, ULONG reserved, ULONG* session);
ULONG (__stdcall* g_mapiLogoff)(ULONG session, ULONG ui, ULONG flags, ULONG reserved);  // 0x00480504 sfc_doc.h
HINSTANCE g_mapiLibrary;  // 0x00480508 sfc_doc.h
int g_worldHeight;  // 0x0048050c sfc_view.h (world_geometry.h's g_defaultEntityField14 is an alias: link.rsp)
int g_mapWidth;  // 0x00480510 map_data.h
int g_mapHeight;  // 0x00480514 map_data.h
int g_value480518;  // 0x00480518 sfc_doc.h
int g_value48051c;  // 0x0048051c sfc_doc.h
int g_buildNumber;  // 0x00480520 sfc_doc.h
MacroTarget* g_macroTarget;  // 0x00480524 macro.h
MapData* g_map;  // 0x00480528 map_data.h
CObArray g_handleObjects;  // 0x00480530 object.h
CObArray g_creatureList;  // 0x00480548 creature.h
CObArray g_creatures;  // 0x00480560 creature.h
CObArray g_updateList;  // 0x00480578 object.h
CPtrArray g_entities;  // 0x00480590 entity.h
int g_worldWidth;  // 0x004805a4 sfc_view.h (world_geometry.h's g_defaultEntityField10 is an alias: link.rsp)
Object* g_object4805b0;  // 0x004805b0 object.h
Object* g_pointer;  // 0x004805b4 object.h
Object* g_object4805b8;  // 0x004805b8 object.h
DWORD g_nextSpeakTick;  // 0x004805bc sfc_doc.h
int g_tickPhase;  // 0x004805c0 sfc_doc.h
int g_inTick;  // 0x004805c4 sfc_doc.h
int g_creatureParity;  // 0x004805c8 sfc_doc.h
int g_subPhase;  // 0x004805cc sfc_doc.h
Object* g_lastUnderPointer;  // 0x004805d8 sfc_view.h
unsigned char* g_app;  // 0x00481e00 file_path.h
unsigned char* g_doc;  // 0x00481e04 pointer_tool.h
MainFrame* g_mainFrame;  // 0x00481e08 creature.h
CFlatToolBar* g_mainToolBar;  // 0x00481e0c main_frame.h
unsigned char* g_speechBar;  // 0x00481e10 pointer_tool.h
CFlatToolBar* g_kitToolBar;  // 0x00481e14 main_frame.h
CFlatToolBar* g_pointerToolBar;  // 0x00481e18 main_frame.h
MainView* g_mainView;  // 0x00481e1c sfc_app.h
EyeView* g_eyeView;  // 0x00481e20 creature.h
SoundManager* g_objectSounds;  // 0x00481e24 sfc_app.h
MusicManager* g_musicManager;  // 0x00481e28 sfc_app.h
ObjectList* g_list481e2c;  // 0x00481e2c object.h
int g_value481e34;  // 0x00481e34 sfc_app.h
int g_idleAverage;  // 0x00481e3c sfc_app.h
int g_idleCount;  // 0x00481e40 sfc_app.h
int g_soundRefs;  // 0x00481e50 sound_manager.h
DsObject* g_ds;  // 0x00481e54 sound_manager.h
DsBuffer* g_dsPrimary;  // 0x00481e58 sound_manager.h
CPtrArray g_galleries;  // 0x00482c68 gallery.h
int g_imageCount;  // 0x00482c90 image.h
int g_imagePixels;  // 0x00482c94 image.h
int g_value482c98;  // 0x00482c98 sfc_doc.h
CWeatherEffect* g_weatherEffects;  // 0x00482ce0 weather_effect.h
int g_value482ce4;  // 0x00482ce4 sfc_doc.h

// Read by DdeServer's SysInfo (declared in src/dde_server.cpp).
int g_value47ff64;   // 0x0047ff64
int g_value480568;   // 0x00480568

// "####.###": MakeFilePath writes the four-character name over the first four and the extension after the dot.
char g_fileName[] = "####.###";  // 0x00471788 file_path.h

// The internet shortcuts and help page SFCApp::OpenLink opens (by index), in the main directory.
char g_links[6][0x104] = {  // 0x0047447c sfc_app.h
    "Free Stuff.url", "Product News.url", "FAQ.url", "Online Support.url", "Creatures2.url",
    "Life Kit 1 Help\\C2_Life1HelpT.html"};

// The "no point" value; set by a start-up routine of the original (0x004372d0).
CPoint g_invalidPoint = {{-1, -1}};  // 0x0047ff78 object.h

// The stimuli each creature starts with copies of. In the original each is a separate global, built by its own
// start-up routine (0x0040e950 onwards) with Stimulus's constructor 0x00430e50, and the table 0x00470b60 points to
// them. The arguments are those routines' constants: significance, input, intensity, flags, then four chemical /
// amount pairs.
static Stimulus s_stimulusTemplates[46] = {
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  //  0, at 0x00475c10 in the original
    Stimulus(NULL, NULL, 32, 0, 255, 4, 0, 0, 0, 0, 0, 0, 0, 0),  //  1, at 0x00475be8 in the original
    Stimulus(NULL, NULL, 80, 0, 255, 4, 0, 0, 0, 0, 0, 0, 0, 0),  //  2, at 0x00475bc0 in the original
    Stimulus(NULL, NULL, 32, 1, 255, 4, 0, 0, 0, 0, 0, 0, 0, 0),  //  3, at 0x00475b98 in the original
    Stimulus(NULL, NULL, 120, 1, 255, 4, 0, 0, 0, 0, 0, 0, 0, 0),  //  4, at 0x00475b70 in the original
    Stimulus(NULL, NULL, 90, 10, 255, 1, 0, 0, 0, 0, 0, 0, 0, 0),  //  5, at 0x00475b48 in the original
    Stimulus(NULL, NULL, 30, 11, 255, 1, 0, 0, 0, 0, 0, 0, 0, 0),  //  6, at 0x00475b20 in the original
    Stimulus(NULL, NULL, 0, 2, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0),  //  7, at 0x00475af8 in the original
    Stimulus(NULL, NULL, 255, 255, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0),  //  8, at 0x00475ad0 in the original
    Stimulus(NULL, NULL, 0, 8, 128, 4, 0, 0, 0, 0, 0, 0, 0, 0),  //  9, at 0x00475aa8 in the original
    Stimulus(NULL, NULL, 0, 255, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 10, at 0x00475a80 in the original
    Stimulus(NULL, NULL, 0, 255, 180, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 11, at 0x00475a58 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 12, at 0x00475a30 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 13, at 0x00475a08 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 14, at 0x004759e0 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 15, at 0x004759b8 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 16, at 0x00475990 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 17, at 0x00475968 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 18, at 0x00475940 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 19, at 0x00475918 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 20, at 0x004758f0 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 21, at 0x004758c8 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 22, at 0x004758a0 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 23, at 0x00475878 in the original
    Stimulus(NULL, NULL, 0, 20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 24, at 0x00475850 in the original
    Stimulus(NULL, NULL, 0, 21, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 25, at 0x00475828 in the original
    Stimulus(NULL, NULL, 64, 255, 0, 0, 35, 8, 43, 16, 42, 8, 40, 8),  // 26, at 0x00475800 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 27, at 0x004757d8 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 28, at 0x004757b0 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 29, at 0x00475788 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 30, at 0x00475760 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 31, at 0x00475738 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 32, at 0x00475710 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 33, at 0x004756e8 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 34, at 0x004756c0 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),  // 35, at 0x00475698 in the original
    Stimulus(NULL, NULL, 0, 28, 255, 1, 27, 255, 0, 0, 45, 64, 36, 64),  // 36, at 0x00475670 in the original
    Stimulus(NULL, NULL, 0, 29, 255, 1, 44, 255, 0, 0, 0, 0, 0, 0),  // 37, at 0x00475648 in the original
    Stimulus(NULL, NULL, 0, 30, 255, 1, 27, 127, 36, 64, 45, 255, 172, 255),  // 38, at 0x00475620 in the original
    Stimulus(NULL, NULL, 0, 31, 255, 1, 18, 255, 0, 0, 0, 0, 0, 0),  // 39, at 0x004755f8 in the original
    Stimulus(NULL, NULL, 64, 5, 255, 0, 36, 64, 42, 64, 52, 32, 0, 0),  // 40, at 0x004755d0 in the original
    Stimulus(NULL, NULL, 64, 6, 255, 0, 36, 64, 42, 64, 52, 32, 0, 0),  // 41, at 0x004755a8 in the original
    Stimulus(NULL, NULL, 64, 5, 255, 0, 19, 64, 42, 16, 53, 32, 0, 0),  // 42, at 0x00475580 in the original
    Stimulus(NULL, NULL, 64, 6, 255, 0, 19, 64, 42, 16, 29, 32, 53, 32),  // 43, at 0x00475558 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 18, 16, 46, 64, 51, 64, 0, 0),  // 44, at 0x00475530 in the original
    Stimulus(NULL, NULL, 0, 255, 0, 0, 47, 128, 36, 128, 26, 32, 22, 32),  // 45, at 0x00475508 in the original
};
Stimulus* g_stimulusTemplates[46] = {  // 0x00470b60 creature.h
    &s_stimulusTemplates[0], &s_stimulusTemplates[1], &s_stimulusTemplates[2], &s_stimulusTemplates[3],
    &s_stimulusTemplates[4], &s_stimulusTemplates[5], &s_stimulusTemplates[6], &s_stimulusTemplates[7],
    &s_stimulusTemplates[8], &s_stimulusTemplates[9], &s_stimulusTemplates[10], &s_stimulusTemplates[11],
    &s_stimulusTemplates[12], &s_stimulusTemplates[13], &s_stimulusTemplates[14], &s_stimulusTemplates[15],
    &s_stimulusTemplates[16], &s_stimulusTemplates[17], &s_stimulusTemplates[18], &s_stimulusTemplates[19],
    &s_stimulusTemplates[20], &s_stimulusTemplates[21], &s_stimulusTemplates[22], &s_stimulusTemplates[23],
    &s_stimulusTemplates[24], &s_stimulusTemplates[25], &s_stimulusTemplates[26], &s_stimulusTemplates[27],
    &s_stimulusTemplates[28], &s_stimulusTemplates[29], &s_stimulusTemplates[30], &s_stimulusTemplates[31],
    &s_stimulusTemplates[32], &s_stimulusTemplates[33], &s_stimulusTemplates[34], &s_stimulusTemplates[35],
    &s_stimulusTemplates[36], &s_stimulusTemplates[37], &s_stimulusTemplates[38], &s_stimulusTemplates[39],
    &s_stimulusTemplates[40], &s_stimulusTemplates[41], &s_stimulusTemplates[42], &s_stimulusTemplates[43],
    &s_stimulusTemplates[44], &s_stimulusTemplates[45]
};
