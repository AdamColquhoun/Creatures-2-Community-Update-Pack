// Music aleatoric layer: chooses and plays random voices. Class declaration: src/music_aleotoric_layer.h.
// Compiler-generated, not written as source: 0x00431640 scalar deleting destructor, the exception frames.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "music_aleotoric_layer.h"
#include "music_tokenizer.h"

// RE_CLASS(MusicAleotoricLayer)
// RE_HOOK(MusicAleotoricLayer, 0x004315c0)
// RE_HOOK(~MusicAleotoricLayer, 0x00431660)
// RE_HOOK(LoadSettings, 0x00431710)
// RE_HOOK(Update, 0x00431b40)
// RE_HOOK(GetVariable, 0x00431cd0)
// RE_HOOK(Start, 0x00431d30)

static const float kLookahead = 0.1f;      // seconds: a voice due this soon plays now
static const float kRetryInterval = 0.1f;  // seconds to the next try when no entry is playable

// Creates a layer with a one-second interval and no voices or default effect.
// 0x004315c0
MusicAleotoricLayer::MusicAleotoricLayer()
    : MusicLayer(), m_interval(1.0f), m_intervalStart(1.0f), m_startTime(0.0f), m_field6c(-1), m_entries(), m_buffer(NULL), m_lastEntry(NULL), m_field8c(0.0f), m_field90(0.0f)
{
}

// Deletes the voices and the pick buffer, then stops the layer's sounds.
// 0x00431660
MusicAleotoricLayer::~MusicAleotoricLayer()
{
    UINT count = m_entries.m_nSize;
    for (UINT i = 0; i < count; i++) {
        MusicAleotoricLayer::Voice* entry = (MusicAleotoricLayer::Voice*)m_entries.m_pData[i];
        if (entry != NULL) {
            entry->Release();
            operator delete(entry);
        }
    }
    m_entries.SetSize(0, -1);
    operator delete(m_buffer);
    MusicLayer::Clear();
}

// Second parsing pass over the layer's "{ ... }" settings block: Initialise, Update, UpdateRate, Effect, Interval,
// BeatSynch, Volume and the Voice entries. Finally sizes the pick buffer for the voices.
// 0x00431710
int MusicAleotoricLayer::LoadSettings(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track)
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

        if (strcmp(tokenizer->m_token, "Variable") == 0) {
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

        if (strcmp(tokenizer->m_token, "Initialise") == 0) {
            int result = LoadInitialise(tokenizer, manager, track, this);
            if (result != 0) {
                return result;
            }
            found = true;
        }

        if (strcmp(tokenizer->m_token, "Update") == 0) {
            int result = LoadUpdate(tokenizer, manager, track, this);
            if (result != 0) {
                return result;
            }
            found = true;
        }

        if (strcmp(tokenizer->m_token, "UpdateRate") == 0) {
            int result = LoadUpdateRate(tokenizer);
            if (result != 0) {
                return result;
            }
            found = true;
        }

        if (strcmp(tokenizer->m_token, "Effect") == 0) {
            tokenizer->Next();
            if (tokenizer->m_type != kTokenOpenParen) {
                return 1;
            }
            tokenizer->Next();
            if (tokenizer->m_type != kTokenName) {
                return 1;
            }
            m_field6c = FindPooledItem((const unsigned char*)tokenizer->m_token.m_pchData);
            if (m_field6c == -1) {
                return 1;
            }
            tokenizer->Next();
            if (tokenizer->m_type != kTokenCloseParen) {
                return 1;
            }
            tokenizer->Next();
            found = true;
        }

        if (strcmp(tokenizer->m_token, "Interval") == 0) {
            tokenizer->Next();
            int result = tokenizer->ParseNumberArg(&m_interval);
            if (result != 0) {
                return result;
            }
            found = true;
            m_intervalStart = m_interval;
        }

        if (strcmp(tokenizer->m_token, "BeatSynch") == 0) {
            tokenizer->Next();
            int result = tokenizer->ParseNumberArg(&m_field8c);
            if (result != 0) {
                return result;
            }
            found = true;
        }

        if (strcmp(tokenizer->m_token, "Volume") == 0) {
            tokenizer->Next();
            int result = tokenizer->ParseNumberArg(&m_volume);
            if (result != 0) {
                return result;
            }
            found = true;
            m_field5c = m_volume;
        }

        if (strcmp(tokenizer->m_token, "Voice") == 0) {
            MusicAleotoricLayer::Voice* entry = new MusicAleotoricLayer::Voice;
            // FIXED (was ORIGINAL BUG): release and free entry if Voice::Load fails to avoid leaking it.
            int result = entry->Load(tokenizer, manager, track, this);
            if (result != 0) {
                entry->Release();
                operator delete(entry);
                return result;
            }
            m_entries.SetAtGrow(m_entries.m_nSize, entry);
        } else if (!found) {
            return 1;
        }
    }
    tokenizer->Next();
    operator delete(m_buffer);
    m_buffer = (MusicAleotoricLayer::Voice**)operator new(m_entries.m_nSize * sizeof(MusicAleotoricLayer::Voice*));  // room for every entry
    return 0;
}

// Per tick: when the next voice is due (by time, or by beat count with BeatSynch), picks a random voice whose
// conditions hold, avoiding the one played last, and plays it. With none playable it tries again in 0.1 s.
// 0x00431b40
void MusicAleotoricLayer::Update(float volume, float time, float rate, float value)
{
    MusicLayer::Update(volume, time, rate, value);
    bool due = false;
    // FIXED (was ORIGINAL QUIRK): treat BeatSynch <= 0 as time-interval mode so a negative BeatSynch does not silence the layer.
    if (m_field8c <= 0.0f) {
        if ((double)kLookahead + (double)time >= m_startTime) {
            due = true;
        }
    }
    if (!due) {
        if (!(m_field8c > 0.0f)) {
            return;
        }
        if (!(value >= m_field90)) {
            return;
        }
    }
    float interval = kRetryInterval;
    int count = m_entries.m_nSize;
    int playable = 0;
    for (int i = 0; i < count; ++i) {
        MusicAleotoricLayer::Voice* entry = (MusicAleotoricLayer::Voice*)m_entries.m_pData[i];
        if (entry->ConditionsMet()) {
            m_buffer[playable++] = entry;
        }
    }
    if (playable != 0) {
        int k;
        do {
            k = rand() % playable;
        } while (playable > 1 && m_buffer[k] == m_lastEntry);
        int sound = -1;
        int effect = m_field6c;
        interval = m_interval;
        float soundVolume = 1.0f;
        m_buffer[k]->GetPlayParams(&sound, &effect, &interval, &soundVolume);
        PlaySound(volume, time, rate, sound, soundVolume, effect);
        m_lastEntry = m_buffer[k];
    }
    m_startTime = (float)((double)interval + m_startTime);
    if (m_field8c > 0.0f) {
        m_field90 = (float)((double)m_field90 + m_field8c);
    }
}

// Looks up a variable for the music script: the built-in "Interval", else as MusicLayer.
// 0x00431cd0
DWORD* MusicAleotoricLayer::GetVariable(const unsigned char* name, int unused)
{
    unsigned char bVar1;
    const unsigned char* pbVar2;
    const unsigned char* pcVar5;
    bool bVar6;
    int iVar3;

    // RECONSTRUCTION NOTE: the loop is the compiler's inline expansion of strcmp(name, "Interval"), written out (with
    // decompiler-style names) to match the original's code.
    pcVar5 = (const unsigned char*)"Interval";
    pbVar2 = name;
    do {
        bVar1 = *pbVar2;
        bVar6 = bVar1 < *pcVar5;
        if (bVar1 != *pcVar5) {
        mismatch:
            iVar3 = (1 - (unsigned int)bVar6) - (unsigned int)(bVar6 != 0);
            goto compared;
        }
        if (bVar1 == 0) {
            break;
        }
        bVar1 = pbVar2[1];
        bVar6 = bVar1 < pcVar5[1];
        if (bVar1 != pcVar5[1]) {
            goto mismatch;
        }
        pbVar2 = pbVar2 + 2;
        pcVar5 = pcVar5 + 2;
    } while (bVar1 != 0);
    iVar3 = 0;
compared:
    if (iVar3 == 0) {
        return (DWORD*)&m_interval;
    }
    return MusicLayer::GetVariable(name, unused);
}

// Starts the layer: restores the script's Interval and makes the first voice due at once.
// 0x00431d30
void MusicAleotoricLayer::Start(int unused, float time)
{
    m_interval = m_intervalStart;
    m_startTime = time;
    m_field90 = 0;
    MusicLayer::Start(unused, time);
}
