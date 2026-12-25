// Music loop layer: plays and updates one looping wave. Class declaration: src/music_loop_layer.h. Also holds the
// volume / pan conversions to DirectSound units used by all layers.
// Compiler-generated, not written as source: 0x004344e0 scalar deleting destructor, the exception frames.
#include <windows.h>
#include <math.h>
#include <string.h>
#include "music_loop_layer.h"
#include "music_tokenizer.h"

// RE_CLASS(MusicLoopLayer)
// RE_HOOK(MusicLoopLayer, 0x004344b0)
// RE_HOOK(~MusicLoopLayer, 0x00434500)
// RE_HOOK(LoadSettings, 0x00434550)
// RE_HOOK(Update, 0x004348f0)
// RE_HOOK(GetVariable, 0x00434950)
// RE_HOOK(Start, 0x004349b0)
// RE_HOOK(Clear, 0x00434a10)
// RE_HOOK(StartSound, 0x00434270)
// RE_HOOK(UpdateSound, 0x004342d0)
// RE_HOOK(VolumeToAttenuation, 0x00434440)
// RE_HOOK(PanToValue, 0x00434480)

static const float kLookahead = 0.1f;        // seconds: an update due this soon happens now
static const int kSoundIdBase = 0x1000000;   // subtracting it wraps a wave index to 0xff000000 + index, the sound manager's Music.mng ids
static const int kSilentAttenuation = -5000; // hundredths of a decibel: the quietest level used
static const int kPanExtent = 10000;         // the sound manager's pan runs -kPanExtent .. kPanExtent

// Creates a layer with no wave, centred, updating every 0.2 s.
// 0x004344b0
MusicLoopLayer::MusicLoopLayer()
{
    m_interval = 0.2f;
    m_sound = -1;
    m_handle = -1;
    m_pan = 0.0f;
    m_panStart = 0.0f;
    m_nextTime = 0.0f;
}

// Stops the loop.
// 0x00434500
MusicLoopLayer::~MusicLoopLayer()
{
    MusicLoopLayer::Clear();
}

// Second parsing pass over the layer's "{ ... }" settings block: Initialise, Update, UpdateRate, Pan, Volume,
// Rate (seconds between level updates) and Wave ( name ).
// 0x00434550
int MusicLoopLayer::LoadSettings(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track)
{
    if (tokenizer->m_type != kTokenOpenBrace) {
        return 1;
    }
    tokenizer->Next();
    while (tokenizer->m_type != kTokenCloseBrace) {
        if (tokenizer->m_type != kTokenName) {
            return 1;
        }
        bool found = false;
        if (strcmp(tokenizer->m_token.m_pchData, "Variable") == 0) {
            tokenizer->Next();
            if (tokenizer->m_type != kTokenOpenParen) {
                return 1;
            }
            tokenizer->Next();
            tokenizer->Next();
            tokenizer->Next();
            tokenizer->Next();
            if (tokenizer->m_type != kTokenCloseParen) {
                return 1;
            }
            tokenizer->Next();
            found = true;
        }
        if (strcmp(tokenizer->m_token.m_pchData, "Initialise") == 0) {
            int result = LoadInitialise(tokenizer, manager, track, this);
            if (result != 0) {
                return result;
            }
            found = true;
        }
        if (strcmp(tokenizer->m_token.m_pchData, "Update") == 0) {
            int result = LoadUpdate(tokenizer, manager, track, this);
            if (result != 0) {
                return result;
            }
            found = true;
        }
        if (strcmp(tokenizer->m_token.m_pchData, "UpdateRate") == 0) {
            int result = LoadUpdateRate(tokenizer);
            if (result != 0) {
                return result;
            }
            found = true;
        }
        if (strcmp(tokenizer->m_token.m_pchData, "Pan") == 0) {
            tokenizer->Next();
            int result = tokenizer->ParseNumberArg(&m_pan);
            if (result != 0) {
                return result;
            }
            found = true;
            m_panStart = m_pan;
        }
        if (strcmp(tokenizer->m_token.m_pchData, "Volume") == 0) {
            tokenizer->Next();
            int result = tokenizer->ParseNumberArg(&m_volume);
            if (result != 0) {
                return result;
            }
            found = true;
            m_field5c = m_volume;
        }
        if (strcmp(tokenizer->m_token.m_pchData, "Rate") == 0) {
            tokenizer->Next();
            int result = tokenizer->ParseNumberArg(&m_interval);
            if (result != 0) {
                return result;
            }
            found = true;
        }
        if (strcmp(tokenizer->m_token.m_pchData, "Wave") == 0) {
            tokenizer->Next();
            CString name;
            int result = tokenizer->ParseNameArg(&name);
            if (result != 0) {
                return result;
            }
            m_sound = FindOrAddWave((const unsigned char*)name.m_pchData);
            if (m_sound == -1) {  // ORIGINAL QUIRK: never true, FindOrAddWave always returns an index
                return 1;
            }
        } else if (!found) {
            return 1;
        }
    }
    tokenizer->Next();
    return 0;
}

// Per tick: the base layer's work, then every Rate seconds re-applies the loop's volume and pan.
// 0x004348f0
void MusicLoopLayer::Update(float volume, float time, float rate, float value)
{
    MusicLayer::Update(volume, time, rate, value);
    if (m_nextTime <= (double)kLookahead + time) {
        if (m_handle != -1) {
            UpdateSound(volume, m_handle, 1.0f, m_pan);
        }
        m_nextTime = m_interval + m_nextTime;
    }
}

// Looks up a variable for the music script: the built-in "Pan", else as MusicLayer.
// 0x00434950
DWORD* MusicLoopLayer::GetVariable(const unsigned char* name, int unused)
{
    if (strcmp((const char*)name, "Pan") == 0) {
        return (DWORD*)&m_pan;
    }
    return MusicLayer::GetVariable(name, unused);
}

// (Re)starts the loop from the script's pan and volume; the first level update follows on the next tick.
// 0x004349b0
void MusicLoopLayer::Start(int unused, float time)
{
    if (m_handle != -1) {
        StopSound(m_handle);
        m_handle = -1;
    }
    MusicLayer::Start(unused, time);
    m_pan = m_panStart;
    m_handle = StartSound(unused, m_sound, m_volume, m_panStart);
    m_nextTime = 0.0f;
}

// Forgets the layer's sounds and stops the loop.
// 0x00434a10
void MusicLoopLayer::Clear()
{
    MusicLayer::Clear();
    if (m_handle != -1) {
        StopSound(m_handle);
        m_handle = -1;
    }
}

// Starts wave `sound` looping; returns its handle, or -1.
// ORIGINAL QUIRK: MusicTrack::Begin passes 0 as the factor, so the loop always starts silent (-50 dB) and only
// reaches its proper level at the first Update, one tick later.
// 0x00434270
int MusicLoopLayer::StartSound(int factorBits, int sound, float volume, float pan)
{
    if (sound == -1) {
        return -1;
    }
    float factor;  // the first argument carries a float in an int slot
    memcpy(&factor, &factorBits, sizeof(factor));
    int panValue = PanToValue(pan);
    int attenuation = VolumeToAttenuation(factor * m_volume * volume);
    int handle = -1;
    if (g_soundManager->Play(sound - kSoundIdBase, &handle, attenuation, panValue, 1) == 0) {
        return handle;
    }
    return -1;
}

// Re-applies volume and pan to a playing sound.
// 0x004342d0
void MusicLoopLayer::UpdateSound(float volume, int handle, float scale, float pan)
{
    int panValue = PanToValue(pan);
    int attenuation = VolumeToAttenuation(volume * m_volume * scale);
    g_soundManager->SetLevels(handle, attenuation, panValue);
}

// Converts a 0..1 volume to DirectSound attenuation in hundredths of a dB (square-root curve, -5000 to 0).
// 0x00434440
int __stdcall VolumeToAttenuation(float volume)
{
    if (volume <= 0.0f) {
        return kSilentAttenuation;
    }
    int value = kSilentAttenuation - (int)(sqrt((double)volume) * (double)kSilentAttenuation);
    if (value < kSilentAttenuation) {
        return kSilentAttenuation;
    }
    if (value > 0) {
        return 0;
    }
    return value;
}

// Converts a -1..1 pan to DirectSound's -10000..10000.
// 0x00434480
int __stdcall PanToValue(float pan)
{
    int value = (int)(pan * (double)kPanExtent);
    if (value < -kPanExtent) {
        return -kPanExtent;
    }
    if (value > kPanExtent) {
        value = kPanExtent;
    }
    return value;
}
