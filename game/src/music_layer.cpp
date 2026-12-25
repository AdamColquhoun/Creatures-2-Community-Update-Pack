// Music layer: shared behaviour of the loop and aleatoric layers: starting sounds, applying effects, keeping playing
// sounds' levels up to date. Class declaration: src/music_layer.h.
// Compiler-generated, not written as source: 0x00433a80 scalar deleting destructor, the exception frames.
#include <windows.h>
#include <string.h>
#include "music_layer.h"
#include "music_tokenizer.h"
#include "music_effect.h"

// RE_CLASS(MusicLayer)
// RE_HOOK(MusicLayer, 0x004339c0)
// RE_HOOK(~MusicLayer, 0x00433aa0)
// RE_HOOK(LoadSettings, 0x00433c90)
// RE_HOOK(Update, 0x00433ca0)
// RE_HOOK(Start, 0x00433df0)
// RE_HOOK(GetVariable, 0x00433e20)
// RE_HOOK(Clear, 0x00433e80)
// RE_HOOK(FindPooledItem, 0x004340d0)
// RE_HOOK(StopSound, 0x00434310)
// RE_HOOK(PlaySound, 0x00434120)
// RE_HOOK(AddRecord, 0x00434330)
// RE_HOOK(AddBlock, 0x004343b0)
// RE_HOOK(ControlledSound, 0x00434400)
// RE_HOOK(Release, 0x00434420)
// RE_HOOK(Load, 0x00433b80)
// RE_HOOK(LoadPooledEffect, 0x00433ef0)

static const float kLookahead = 0.1f;  // seconds: a block due this soon starts now
static const int kSoundIdBase = 0x1000000;  // m_sound holds the sound manager's id + kSoundIdBase

// Sets full volume and counts the layer (the shared effect pool and wave table live while any layer does).
// 0x004339c0
MusicLayer::MusicLayer()
{
    m_volume = 1.0f;
    m_field5c = 1.0f;
    g_layerCount++;
}

// Stops the layer's sounds; the last layer to go also frees the shared effect pool and the wave table.
// 0x00433aa0
MusicLayer::~MusicLayer()
{
    MusicLayer::Clear();
    g_layerCount--;
    if (g_layerCount == 0) {
        UINT count = g_musicPool.m_nSize;
        for (UINT i = 0; i < count; i++) {
            CObject* item = (CObject*)g_musicPool.m_pData[i];
            if (item != NULL) {
                delete item;
            }
        }
        g_musicPool.SetSize(0, -1);
        count = g_waves.m_nSize;
        for (UINT i = 0; i < count; i++) {
            CObject* wave = (CObject*)g_waves.m_pData[i];
            if (wave != NULL) {
                delete wave;
            }
        }
        g_waves.SetSize(0, -1);
    }
}

// Default settings parser: accepts nothing and reports success (the derived layers override it).
// 0x00433c90
int MusicLayer::LoadSettings(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track)
{
    return 0;
}

// Once per tick: runs the Update block, re-applies volume and pan to sounds still playing (forgetting finished
// ones), and starts any queued effect sound that is due within 0.1 s.
// 0x00433ca0
void MusicLayer::Update(float volume, float time, float rate, float value)
{
    Tick(time);

    for (int i = m_records.m_nSize - 1; i >= 0; --i) {
        MusicLayer::ControlledSound* record = (MusicLayer::ControlledSound*)m_records.m_pData[i];
        if (record == NULL) {
            m_records.RemoveAt(i, 1);
            continue;
        }
        if (g_soundManager->IsFinished(record->m_handle) == 0) {
            float recordVolume;
            float recordPan;
            memcpy(&recordVolume, &record->m_field4, 4);
            memcpy(&recordPan, &record->m_field8, 4);
            int pan = PanToValue(recordPan);
            int attenuation = VolumeToAttenuation((float)((double)recordVolume * m_volume * volume));
            g_soundManager->SetLevels(record->m_handle, attenuation, pan);
        } else {
            m_records.RemoveAt(i, 1);
            record->Release();
            operator delete(record);
        }
    }

    for (int i = m_blocks.m_nSize - 1; i >= 0; --i) {
        MusicLayer::QueuedSound* block = (MusicLayer::QueuedSound*)m_blocks.m_pData[i];
        if (block == NULL) {
            m_blocks.RemoveAt(i, 1);
            continue;
        }
        float blockVolume;
        float blockPan;
        float blockTime;
        memcpy(&blockVolume, &block->m_volume, 4);
        memcpy(&blockPan, &block->m_pan, 4);
        memcpy(&blockTime, &block->m_time, 4);
        if ((double)blockTime <= (double)kLookahead + (double)time) {
            int pan = PanToValue(blockPan);
            int attenuation = VolumeToAttenuation((float)((double)blockVolume * m_volume * volume));
            // FIXED (was ORIGINAL BUG): initialize handle and only call AddRecord when Play succeeds (returns 0).
            int handle = -1;
            if (g_soundManager->Play(block->m_sound - kSoundIdBase, &handle, attenuation, pan, 0) == 0) {
                AddRecord(handle, block->m_volume, block->m_pan);
            }
            m_blocks.RemoveAt(i, 1);
            operator delete(block);
        }
    }
}

// Starts the layer with its track: resets its variables, runs Initialise, restarts the Update timer and restores the
// script's volume.
// 0x00433df0
void MusicLayer::Start(int unused, float time)
{
    ResetValues();
    TriggerItemB();
    SetTime(time);
    m_volume = m_field5c;
}

// Looks up a variable for the music script: the built-in "Volume", else one of the layer's own variables.
// 0x00433e20
DWORD* MusicLayer::GetVariable(const unsigned char* name, int unused)
{
    if (strcmp((const char*)name, "Volume") == 0) {
        return (DWORD*)&m_volume;
    }
    return MusicVariableContainer::FindVariable(name, unused);
}

// Forgets all queued sounds and stops (without a fade) every sound the layer has playing.
// 0x00433e80
void MusicLayer::Clear()
{
    UINT i = 0;
    UINT count = m_blocks.m_nSize;
    if (count != 0) {
        do {
            void* block = m_blocks.m_pData[i];
            if (block != NULL) {
                operator delete(block);
            }
            i = i + 1;
        } while (i < count);
    }
    m_blocks.SetSize(0, -1);

    count = m_records.m_nSize;
    i = 0;
    if (count != 0) {
        do {
            MusicLayer::ControlledSound* record = (MusicLayer::ControlledSound*)m_records.m_pData[i];
            if (record != NULL) {
                record->Release();
                operator delete(record);
            }
            i = i + 1;
        } while (i < count);
    }
    m_records.SetSize(0, -1);
}

// Returns the index of the pooled effect called `name`, or -1.
// 0x004340d0
int __cdecl FindPooledItem(const unsigned char* name)
{
    int count = g_musicPool.m_nSize;
    for (int i = 0; i < count; i++) {
        MusicNamedItem* item = (MusicNamedItem*)g_musicPool.m_pData[i];
        if (_mbscmp((const unsigned char*)(LPCSTR)item->m_name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Plays wave `sound` at `volume`. With no effect it plays once, centred. With an effect, the effect's first stage
// plays now and each later stage is queued, separated by the stage delays.
// 0x00434120
void MusicLayer::PlaySound(float volume, float time, float rate, int sound, float soundVolume, int effect)
{
    if (sound != -1) {
        int id = sound - 0x1000000;  // wave index + 0xff000000: the sound manager's id range for waves inside Music.mng
        if (effect == -1) {
            // FIXED (was ORIGINAL BUG): initialize handle and only call AddRecord when Play succeeds (returns 0).
            int handle = -1;
            int attenuation = VolumeToAttenuation((float)((double)volume * m_volume));
            if (g_soundManager->Play(id, &handle, attenuation, 0, 0) == 0) {
                AddRecord(handle, 0x3f800000, 0);  // 1.0f (0x3f800000): full volume, centre pan
            }
            return;
        }
        MusicEffect* fx = (MusicEffect*)g_musicPool.m_pData[effect];
        if (fx->Begin(rate)) {
            float fxVolume;
            float fxPan;
            float delay;
            fx->Next(&fxVolume, &fxPan, &delay);
            int pan = PanToValue(fxPan);
            int attenuation = VolumeToAttenuation((float)((double)fxVolume * m_volume * volume));
            int handle = -1;
            if (g_soundManager->Play(id, &handle, attenuation, pan, 0) == 0) {
                int volumeBits;
                int panBits;
                memcpy(&volumeBits, &fxVolume, 4);
                memcpy(&panBits, &fxPan, 4);
                AddRecord(handle, volumeBits, panBits);
            }
            float start = (float)((double)delay + time);
            if (fx->Next(&fxVolume, &fxPan, &delay)) {
                do {
                    AddBlock(sound, fxVolume, fxPan, start);
                    start = (float)((double)start + delay);
                } while (fx->Next(&fxVolume, &fxPan, &delay));
            }
        }
    }
}

// Stops a playing sound with a short fade-out.
// 0x00434310
void __stdcall StopSound(int handle)
{
    g_soundManager->Stop(handle, 1);
}

// Remembers a sound the layer has started, so Update can adjust and later stop it (a failed start, -1, is ignored).
// 0x00434330
void MusicLayer::AddRecord(int handle, int a, int b)
{
    if (handle != -1) {
        MusicLayer::ControlledSound* record = new MusicLayer::ControlledSound(handle, a, b);
        m_records.SetAtGrow(m_records.m_nSize, record);
    }
}

// Queues a sound to start at `time`.
// 0x004343b0
void MusicLayer::AddBlock(int sound, float volume, float pan, float time)
{
    MusicLayer::QueuedSound* block = (MusicLayer::QueuedSound*)operator new(sizeof(MusicLayer::QueuedSound));
    if (block == NULL) {
        // FIXED (was ORIGINAL BUG): do not append a NULL entry to m_blocks on allocation failure.
        return;
    }
    block->m_sound = sound;
    memcpy(&block->m_volume, &volume, sizeof(volume));
    memcpy(&block->m_pan, &pan, sizeof(pan));
    memcpy(&block->m_time, &time, sizeof(time));
    m_blocks.SetAtGrow(m_blocks.m_nSize, block);
    return;
}

// Records a playing sound's handle with its volume and pan (float bit patterns).
// 0x00434400
MusicLayer::ControlledSound::ControlledSound(int handle, int a, int b)
{
    m_handle = handle;
    m_field4 = a;
    m_field8 = b;
}

// Stops the recorded sound at once (no fade).
// 0x00434420
void MusicLayer::ControlledSound::Release()
{
    g_soundManager->Stop(m_handle, 0);
}

// First parsing pass over "LoopLayer / AleotoricLayer ( name ) { ... }": takes the name and declares every
// "Variable" in the block (at any depth); everything else is skipped and parsed later by LoadSettings.
// 0x00433b80
int MusicLayer::Load(MusicTokenizer* tokenizer)
{
    tokenizer->Next();
    if (tokenizer->m_type == kTokenOpenParen) {
        tokenizer->Next();
        if (tokenizer->m_type == kTokenName) {
            m_name = tokenizer->m_token.m_pchData;
            tokenizer->Next();
            if (tokenizer->m_type == kTokenCloseParen) {
                tokenizer->Next();
                if (tokenizer->m_type == kTokenOpenBrace) {
                    tokenizer->Next();
                    int type = tokenizer->m_type;
                    int depth = 1;
                    if (type != kTokenEnd) {
                        do {
                            bool advance = true;
                            if (type == kTokenName) {
                                // RECONSTRUCTION NOTE: this loop is the compiler's inline expansion of strcmp(token, "Variable"), written out
                                // to match the original's code.
                                const unsigned char* a = (const unsigned char*)tokenizer->m_token.m_pchData;
                                const unsigned char* b = (const unsigned char*)"Variable";
                                int cmp;
                                for (;;) {
                                    unsigned char c = a[0];
                                    bool less = c < b[0];
                                    if (c != b[0]) {
                                        cmp = (1 - (unsigned)less) - (unsigned)(less != 0);
                                        break;
                                    }
                                    if (c == 0) {
                                        cmp = 0;
                                        break;
                                    }
                                    c = a[1];
                                    less = c < b[1];
                                    if (c != b[1]) {
                                        cmp = (1 - (unsigned)less) - (unsigned)(less != 0);
                                        break;
                                    }
                                    a += 2;
                                    b += 2;
                                    if (c == 0) {
                                        cmp = 0;
                                        break;
                                    }
                                }
                                if (cmp == 0) {
                                    int result = AddVariable(tokenizer);
                                    if (result != 0) {
                                        return result;
                                    }
                                    advance = false;
                                }
                            } else {
                                if (type == kTokenOpenBrace) {
                                    depth = depth + 1;
                                } else if (type == kTokenCloseBrace) {
                                    depth = depth - 1;
                                    tokenizer->Next();
                                    if (depth == 0) {
                                        return 0;
                                    }
                                    advance = false;
                                }
                            }
                            if (advance) {
                                tokenizer->Next();
                            }
                            type = tokenizer->m_type;
                            if (type == kTokenEnd) {
                                return 1;
                            }
                        } while (true);
                    }
                }
            }
        }
    }
    return 1;
}

// Parses one "Effect ( name ) { ... }" block into the shared effect pool; returns the parse result (0 = success).
// 0x00433ef0
int __cdecl LoadPooledEffect(MusicTokenizer* tokenizer)
{
    MusicEffect* effect = new MusicEffect;
    int result = effect->Load(tokenizer);
    if (result == 0) {
        g_musicPool.Add(effect);
    } else {
        delete effect;
    }
    return result;
}
