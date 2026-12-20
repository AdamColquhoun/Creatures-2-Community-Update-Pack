// Music layer: the abstract base of the two kinds of layer inside a music track, the loop layer (one looping wave)
// and the aleatoric layer (randomly chosen waves at intervals). It keeps a list of sounds it has started (so their
// volume and pan follow the track's fades) and a queue of sounds an effect has scheduled for later. It also owns,
// shared by all layers, the pool of named effects and the wave table. Members are in src/music_layer.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "music_updatable.h"
#include "music_wave.h"
#include "sound_manager.h"
#include "music_effect.h"

int __stdcall PanToValue(float pan);               // 0x00434480 (src/music_loop_layer.cpp)
int __stdcall VolumeToAttenuation(float volume);   // 0x00434440 (src/music_loop_layer.cpp)

void __stdcall StopSound(int handle);                      // 0x00434310 stops the sound with a fade
int __cdecl FindPooledItem(const unsigned char* name);     // 0x004340d0 index of the g_musicPool item named name (CString at +4), -1 when absent

extern int g_layerCount;       // 0x0047fe34 number of live layers
int __cdecl LoadPooledEffect(MusicTokenizer* tokenizer);  // 0x00433ef0 a new MusicEffect (Load) added to g_musicPool; deleted when Load fails; Load's result
extern CPtrArray g_musicPool;  // 0x0047fe20 shared objects (m_pData 0x0047fe24, m_nSize 0x0047fe28), deleted with the last layer

class MusicTokenizer;

class MusicLayer : public MusicUpdatable {  // vtable 0x00464780
public:
    // the element classes' names are the original's (RTTI of the array instantiations below)
    class QueuedSound;
    class ControlledSound;
    typedef CTypedPtrArray<CPtrArray, QueuedSound*> QueuedSoundArray;          // vtable 0x004647cc
    typedef CTypedPtrArray<CPtrArray, ControlledSound*> ControlledSoundArray;  // vtable 0x004647b4

    QueuedSoundArray m_blocks;         // +0x30: m_pData +0x34, m_nSize +0x38; owned memory blocks
    ControlledSoundArray m_records;    // +0x44: m_pData +0x48, m_nSize +0x4c; owned records
    float m_volume;                   // +0x58  1.0 when constructed; GetVariable("Volume") returns its address
    float m_field5c;                  // +0x5c  1.0 when constructed; the script's initial Volume, restored by Start

    void AddRecord(int handle, int a, int b);           // 0x00434330 appends a new record unless handle is -1
    void PlaySound(float volume, float time, float rate, int sound, float soundVolume, int effect);  // 0x00434120 plays the sound now (effect -1) or through g_musicPool's MusicEffect `effect`: its first item now, the others as blocks (soundVolume is unused)
    void AddBlock(int sound, float volume, float pan, float time);  // 0x004343b0 appends a new MusicLayer::QueuedSound to m_blocks
    MusicLayer();                                       // 0x004339c0
    virtual ~MusicLayer();                              // vtable +0x04 (scalar deleting 0x00433a80), body 0x00433aa0
    virtual int Load(MusicTokenizer* tokenizer);        // vtable +0x18, 0x00433b80 "( name ) { ... }": names the layer, adds its Variable entries; 0 when the block closed, else 1
    virtual int LoadSettings(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track);          // vtable +0x1c, 0x00433c90 ignores its three arguments and returns 0
    virtual void Update(float volume, float time, float rate, float value);  // vtable +0x20, 0x00433ca0 ticks the section, refreshes the playing records' levels (dropping finished ones) and starts the blocks that are due
    virtual void Start(int unused, float time);         // vtable +0x24, 0x00433df0
    virtual void Clear();                               // vtable +0x28, 0x00433e80 releases both lists
    virtual DWORD* GetVariable(const unsigned char* name, int unused);  // vtable +0x2c, 0x00433e20
};
VALIDATE_SIZE(MusicLayer, 0x60);
VALIDATE_OFFSET(MusicLayer, m_blocks, 0x30);
VALIDATE_OFFSET(MusicLayer, m_records, 0x44);
VALIDATE_OFFSET(MusicLayer, m_volume, 0x58);
VALIDATE_OFFSET(MusicLayer, m_field5c, 0x5c);

class MusicLayer::QueuedSound {  // 0x10 bytes, an owned element of m_blocks: a sound waiting to start (the float fields are passed on as their bit patterns)
public:
    int m_sound;   // +0x00 sound id + 0x1000000
    int m_volume;  // +0x04 float volume
    int m_pan;     // +0x08 float pan
    int m_time;    // +0x0c float start time
};
VALIDATE_SIZE(MusicLayer::QueuedSound, 0x10);

class MusicLayer::ControlledSound {  // an owned record of m_records: a playing sound
public:
    int m_handle;  // +0x00 sound handle
    int m_field4;  // +0x04 float volume (bit pattern)
    int m_field8;  // +0x08 float pan (bit pattern)

    ControlledSound(int handle, int a, int b);  // 0x00434400
    void Release();                             // 0x00434420 stops the sound (no fade)
};
VALIDATE_SIZE(MusicLayer::ControlledSound, 0x0c);
