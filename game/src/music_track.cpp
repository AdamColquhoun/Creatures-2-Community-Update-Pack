// Music track: playback (beats, fades) and parsing of one music track. Class declaration: src/music_track.h.
// Compiler-generated, not written as source: 0x00435fc0 scalar deleting destructor.
#include <windows.h>
#include <string.h>
#include "music_track.h"
#include "music_tokenizer.h"
#include "music_loop_layer.h"
#include "music_aleotoric_layer.h"

// RE_CLASS(MusicTrack)
// RE_HOOK(MusicTrack, 0x00435f20)
// RE_HOOK(~MusicTrack, 0x00435fe0)

// m_state
enum { kTrackFadingIn = 0, kTrackPlaying = 1, kTrackFadingOut = 2, kTrackStopped = 3 };
static const float kLookahead = 0.1f;  // seconds: a beat due this soon counts now

// Sets the defaults: full volume, two-second fades, four beats to the bar, no beat.
// 0x00435f20
MusicTrack::MusicTrack()
{
    m_float48 = 1.0f;
    m_float4c = 1.0f;
    m_float50 = 2.0f;
    m_float54 = 2.0f;
    m_byte44 = 0;
    m_byte45 = 0;
    m_state = kTrackFadingIn;
    m_float64 = 0;
    m_float68 = 0;
    m_float6c = 4.0f;
    m_float70 = 0;
    m_float74 = 0;
    m_float78 = 0;
}

// Deletes the track's layers.
// 0x00435fe0
MusicTrack::~MusicTrack()
{
    UINT count = m_items.m_nSize;
    for (UINT i = 0; i < count; i++) {
        CObject* item = (CObject*)m_items.m_pData[i];
        if (item != NULL) {
            delete item;
        }
    }
    m_items.SetSize(0, -1);
}

// RE_HOOK(Update, 0x004367d0)
// RE_HOOK(Begin, 0x00436a80)
// RE_HOOK(FadeOut, 0x00436b40)
// RE_HOOK(FadeOutFor, 0x00436bc0)
// RE_HOOK(Stop, 0x00436c40)
// RE_HOOK(FindItem, 0x00436c70)
// RE_HOOK(GetVariable, 0x00436910)
// RE_HOOK(LoadSettings, 0x00436320)
// RE_HOOK(Load, 0x00436070)

// One music tick: runs the Update block, counts beats and bars, applies the fade in or out to the volume and
// updates every layer. A finished fade-out stops the track.
// 0x004367d0
void MusicTrack::Update(float volume, float time)
{
    if (m_state == kTrackStopped) {
        return;
    }
    Tick(time);
    if (0.0 < m_float64 && m_float7c < (double)kLookahead + time) {
        m_byte44 = 1;
        m_float70 = m_float70 + 1.0f;
        if (0.0 < m_float6c) {
            m_float78 = m_float78 + 1.0;
            if (m_float6c <= m_float78) {
                m_float78 = 0;
                m_byte45 = 1;
                m_float74 = m_float74 + 1.0;
            }
        }
        m_float7c = m_float7c + m_float64;
    }
    volume = volume * m_float48;
    if (m_state == kTrackFadingIn) {
        if (m_float5c <= time) {
            m_state = kTrackPlaying;
        } else {
            volume = (1.0f - (m_float5c - time) / m_float60) * volume;
        }
    } else if (m_state == kTrackFadingOut) {
        if (m_float5c <= time) {
            m_state = kTrackStopped;
            Stop();
            return;
        }
        volume = ((m_float5c - time) / m_float60) * volume;
    }
    int count = m_items.m_nSize;
    for (int i = 0; i < count; i++) {
        ((MusicLayer*)m_items.m_pData[i])->Update(volume, time, m_float64, m_float70);
    }
}

// Starts the track at `time`: restores script values, runs Initialise, begins the fade-in (if FadeIn is above 0),
// resets the beat counters and starts every layer.
// 0x00436a80
void MusicTrack::Begin(float volume, float time)
{
    m_float64 = m_float68;
    m_float48 = m_float4c;
    ResetValues();
    TriggerItemB();
    if (m_float50 <= 0.0) {
        m_state = 1;
    } else {
        m_state = 0;
        m_float60 = m_float50;
        m_float5c = time + m_float50;
    }
    m_float70 = 0;
    m_float74 = 0;
    m_float78 = 0;
    if (m_float64 <= 0.0) {
        m_byte45 = 0;
        m_byte44 = 0;
    } else {
        m_byte45 = 1;
        m_byte44 = 1;
    }
    m_float7c = time + m_float64;
    SetTime(time);
    int count = m_items.m_nSize;
    int i = 0;
    if (0 < count) {
        do {
            ((MusicLayer*)m_items.m_pData[i])->Start(0, time);  // the 0 reaches MusicLoopLayer::StartSound as a 0.0f volume factor
            i++;
        } while (i < count);
    }
}

// Begins fading out over FadeOut seconds (stops at once if that is 0 or less). If it is still fading in, the
// fade-out starts from the level already reached.
// 0x00436b40
void MusicTrack::FadeOut(float time)
{
    int state = m_state;
    if (state != 2 && state != 3) {
        if (m_float54 <= 0.0) {
            m_state = 3;
            Stop();
            return;
        }
        if (state == 0) {
            m_state = 2;
            m_float60 = m_float54;
            m_float5c = (1.0f - (m_float5c - time) / m_float50) * m_float54 + time;
            return;
        }
        m_state = 2;
        m_float60 = m_float54;
        m_float5c = time + m_float54;
    }
}

// As FadeOut, but over `duration` seconds (used to cut quickly to another track).
// 0x00436bc0
void MusicTrack::FadeOutFor(float time, float duration)
{
    UINT state = (UINT)m_state;
    if (state != 2 && state != 3) {
        if (duration <= (float)0.0) {
            m_state = 3;
            Stop();
            return;
        }
        if (state == 0) {
            m_state = 2;
            m_float60 = duration;
            m_float5c = (1.0f - (m_float5c - time) / m_float50) * duration + time;
            return;
        }
        m_state = 2;
        m_float60 = duration;
        m_float5c = time + duration;
    }
}

// Stops every layer's sounds and marks the track stopped.
// 0x00436c40
void MusicTrack::Stop()
{
    int count = m_items.m_nSize;
    for (int i = 0; i < count; i++) {
        ((MusicLayer*)m_items.m_pData[i])->Clear();
    }
    m_state = kTrackStopped;
}

// Returns the layer called `name`, or NULL.
// 0x00436c70
MusicLayer* MusicTrack::FindItem(const unsigned char* name)
{
    int i = 0;
    int count = m_items.m_nSize;
    if (0 < count) {
        do {
            MusicLayer* layer = (MusicLayer*)m_items.m_pData[i];
            if (_mbscmp((const unsigned char*)(LPCSTR)layer->m_name, name) == 0) {
                return layer;
            }
            i++;
        } while (i < count);
    }
    return NULL;
}

// Looks up a variable for the music script: the built-ins first, then the track's own variables. BarCount,
// BarLength and CurrentBeat can only be read.
// 0x00436910
DWORD* MusicTrack::GetVariable(const unsigned char* name, char forWriting)
{
    if (strcmp((const char*)name, "BarCount") == 0 && forWriting == 0) {
        return (DWORD*)&m_float74;
    }
    if (strcmp((const char*)name, "BarLength") == 0 && forWriting == 0) {
        return (DWORD*)&m_float6c;
    }
    if (strcmp((const char*)name, "CurrentBeat") == 0 && forWriting == 0) {
        return (DWORD*)&m_float78;
    }
    if (strcmp((const char*)name, "Volume") == 0) {
        return (DWORD*)&m_float48;
    }
    if (strcmp((const char*)name, "BeatLength") == 0) {
        return (DWORD*)&m_float64;
    }
    return MusicVariableContainer::FindVariable(name, forWriting);
}

// Second parsing pass over a track's "{ ... }" settings block: track settings and the settings block of each layer.
// LOGIC NOTE: the keyword tests run one after another on whatever token is current, so after one setting is
// parsed the next setting can be handled in the same loop pass. The result is the same either way.
// 0x00436320
int MusicTrack::LoadSettings(MusicTokenizer* tokenizer, MusicManager* manager)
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
        // "Variable ( name , number )" was declared by the first pass: skip its four inner tokens unchecked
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
            int result = LoadInitialise(tokenizer, manager, this, NULL);
            if (result != 0) {
                return result;
            }
            found = true;
        }
        if (strcmp(tokenizer->m_token.m_pchData, "Update") == 0) {
            int result = LoadUpdate(tokenizer, manager, this, NULL);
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
        if (strcmp(tokenizer->m_token.m_pchData, "Volume") == 0) {
            tokenizer->Next();
            int result = tokenizer->ParseNumberArg(&m_float48);
            if (result != 0) {
                return result;
            }
            found = true;
            m_float4c = m_float48;
        }
        if (strcmp(tokenizer->m_token.m_pchData, "BeatLength") == 0) {
            tokenizer->Next();
            int result = tokenizer->ParseNumberArg(&m_float64);
            if (result != 0) {
                return result;
            }
            found = true;
            m_float68 = m_float64;
        }
        if (strcmp(tokenizer->m_token.m_pchData, "BarLength") == 0) {
            tokenizer->Next();
            int result = tokenizer->ParseNumberArg(&m_float6c);
            if (result != 0) {
                return result;
            }
            found = true;
        }
        if (strcmp(tokenizer->m_token.m_pchData, "FadeIn") == 0) {
            tokenizer->Next();
            int result = tokenizer->ParseNumberArg(&m_float50);
            if (result != 0) {
                return result;
            }
            found = true;
        }
        if (strcmp(tokenizer->m_token.m_pchData, "FadeOut") == 0) {
            tokenizer->Next();
            int result = tokenizer->ParseNumberArg(&m_float54);
            if (result != 0) {
                return result;
            }
            found = true;
        }
        if (strcmp(tokenizer->m_token.m_pchData, "AleotoricLayer") == 0 ||
            strcmp(tokenizer->m_token.m_pchData, "LoopLayer") == 0) {
            tokenizer->Next();
            CString name;
            int result = tokenizer->ParseNameArg(&name);
            if (result != 0) {
                return result;
            }
            MusicLayer* layer = FindItem((const unsigned char*)name.m_pchData);
            if (layer == NULL) {
                return 1;
            }
            result = layer->LoadSettings(tokenizer, manager, this);
            if (result != 0) {
                return result;
            }
        } else if (!found) {
            return 1;
        }
    }
    tokenizer->Next();
    return 0;
}

// First parsing pass over "Track ( name ) { ... }": takes the name, creates and loads each LoopLayer /
// AleotoricLayer and declares the track's Variables. Other tokens are skipped until the matching "}".
// 0x00436070
int MusicTrack::Load(MusicTokenizer* tokenizer)
{
    tokenizer->Next();
    if (tokenizer->m_type != kTokenOpenParen) {
        return 1;
    }
    tokenizer->Next();
    if (tokenizer->m_type != kTokenName) {
        return 1;
    }
    m_name = (LPCSTR)tokenizer->m_token;
    tokenizer->Next();
    if (tokenizer->m_type != kTokenCloseParen) {
        return 1;
    }
    tokenizer->Next();
    if (tokenizer->m_type != kTokenOpenBrace) {
        return 1;
    }
    tokenizer->Next();
    int depth = 1;
    while (tokenizer->m_type != kTokenEnd) {
        if (tokenizer->m_type == kTokenName) {
            MusicLayer* layer;
            if (strcmp(tokenizer->m_token, "LoopLayer") == 0) {
                layer = new MusicLoopLayer;
            } else if (strcmp(tokenizer->m_token, "AleotoricLayer") == 0) {
                layer = new MusicAleotoricLayer;
            } else if (strcmp(tokenizer->m_token, "Variable") == 0) {
                int result = AddVariable(tokenizer);
                if (result != 0) {
                    return result;
                }
                continue;
            } else {
                tokenizer->Next();
                continue;
            }
            int result = layer->Load(tokenizer);
            if (result != 0) {
                delete layer;
                return result;
            }
            m_items.Add(layer);
        } else if (tokenizer->m_type == kTokenOpenBrace) {
            depth++;
            tokenizer->Next();
        } else if (tokenizer->m_type == kTokenCloseBrace) {
            depth--;
            tokenizer->Next();
            if (depth == 0) {
                return 0;
            }
        } else {
            tokenizer->Next();
        }
    }
    return 1;
}
