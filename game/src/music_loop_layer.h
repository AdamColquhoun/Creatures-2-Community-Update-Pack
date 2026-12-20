// Music loop layer: a layer of a music track that plays one wave on a continuous loop, re-applying its volume and
// pan (which the script can change) every Rate seconds. Members are in src/music_loop_layer.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "music_layer.h"

class MusicLoopLayer : public MusicLayer {  // vtable 0x00464830
public:
    int m_sound;       // +0x60  wave index (g_waves), -1 when none
    int m_handle;      // +0x64  playing sound handle, -1 when not playing
    float m_pan;       // +0x68  current pan; GetVariable("Pan") returns its address
    float m_panStart;  // +0x6c  the pan Start begins with
    float m_nextTime;  // +0x70  next time the playing sound is updated
    float m_interval;  // +0x74  0.2 when constructed

    MusicLoopLayer();                                     // 0x004344b0
    virtual ~MusicLoopLayer();                            // vtable +0x04 (scalar deleting 0x004344e0), body 0x00434500
    virtual int LoadSettings(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track);  // vtable +0x1c, 0x00434550 parses the "{ ... }" settings block
    virtual void Update(float volume, float time, float rate, float value);  // vtable +0x20, 0x004348f0
    virtual void Start(int unused, float time);           // vtable +0x24, 0x004349b0
    virtual void Clear();                                 // vtable +0x28, 0x00434a10
    virtual DWORD* GetVariable(const unsigned char* name, int unused);  // vtable +0x2c, 0x00434950
    // sound helpers; the first argument of StartSound is really a float volume factor passed through Start's `unused`
    int StartSound(int unused, int sound, float volume, float pan);       // 0x00434270 returns the handle or -1
    void UpdateSound(float volume, int handle, float scale, float pan);   // 0x004342d0
};
int __stdcall PanToValue(float pan);               // 0x00434480 pan * 10000 truncated, limited to -10000..10000
int __stdcall VolumeToAttenuation(float volume);   // 0x00434440 -5000 - (int)(sqrt(volume) * -5000.0), limited to -5000..0
VALIDATE_SIZE(MusicLoopLayer, 0x78);
VALIDATE_OFFSET(MusicLoopLayer, m_sound, 0x60);
VALIDATE_OFFSET(MusicLoopLayer, m_handle, 0x64);
VALIDATE_OFFSET(MusicLoopLayer, m_pan, 0x68);
VALIDATE_OFFSET(MusicLoopLayer, m_interval, 0x74);
