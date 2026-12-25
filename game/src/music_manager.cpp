// Music manager: loads the music script, tracks mood and threat, and switches tracks. Class declaration:
// src/music_manager.h. Expanded from IMPLEMENT_SERIAL(MusicManager, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not written as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x00434b70 scalar deleting destructor, the exception frames.
#include <windows.h>
#include <string.h>
#include "music_manager.h"
#include "music_tokenizer.h"

// RE_CLASS(MusicManager)
// RE_HOOK(CreateObject, 0x00434a40)
// RE_HOOK(GetRuntimeClass, 0x00434aa0)
// RE_HOOK(MusicManager, 0x00434ad0)
// RE_HOOK(~MusicManager, 0x00434b90)
// RE_HOOK(Halt, 0x00435570)
// RE_HOOK(GetVariable, 0x004355b0)
// RE_HOOK(Serialize, 0x00435860)
// RE_HOOK(FindItem, 0x004352f0)
// RE_HOOK(MoveTowards, 0x00435350)
// RE_HOOK(UpdateMood, 0x004353b0)
// RE_HOOK(Update, 0x00435430)
// RE_HOOK(Start, 0x00435530)
// RE_HOOK(PlayTrack, 0x00435650)
// RE_HOOK(CutToTrack, 0x00435730)
// RE_HOOK(FadeOutCurrent, 0x00435810)
// RE_HOOK(SetVolume, 0x00435840)
// RE_HOOK(GetTrackName, 0x00435850)
// RE_HOOK(Parse, 0x00434c30)
// RE_HOOK(Initialise, 0x00434da0)
// RE_HOOK(LoadTracks, 0x00434ec0)
// RE_HOOK(LoadSettings, 0x00435020)
// RE_HOOK(DecodeScript, 0x0044b410)

static CRuntimeClass* __stdcall MusicManager_GetBaseClass()  // 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass MusicManager::classMusicManager = {
    "MusicManager", sizeof(MusicManager), 1, &MusicManager::CreateObject, &MusicManager_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_MusicManager(RUNTIME_CLASS(MusicManager));

// MFC factory used when a world file is loaded.
// 0x00434a40
CObject* __stdcall MusicManager::CreateObject()
{
    return new MusicManager;
}

// MFC runtime class (DECLARE_SERIAL).
// 0x00434aa0
CRuntimeClass* MusicManager::GetRuntimeClass() const
{
    return (CRuntimeClass*)&MusicManager::classMusicManager;
}

// Creates an idle manager: no track, full volume, neutral mood and threat.
// 0x00434ad0
MusicManager::MusicManager()
{
    m_active = 0;
    m_field34 = 0;
    m_field38 = 0;
    m_field40 = 1.0f;
    m_field44 = 0;
    m_field48 = 0;
    m_field4c = 0;
    m_field50 = 0;
    m_current = NULL;
    m_next = NULL;
    m_field70 = 0;
    m_field74 = 0;
}

// Stops the music and deletes every track.
// 0x00434b90
MusicManager::~MusicManager()
{
    Halt();
    UINT count = m_items.m_nSize;
    for (UINT i = 0; i < count; i++) {
        CObject* item = (CObject*)m_items.m_pData[i];
        if (item != NULL) {
            delete item;
        }
    }
    m_items.SetSize(0, -1);
}

// Stops the music at once (no fade) if it is playing; the current track is kept for the next Start.
// 0x00435570
void MusicManager::Halt()
{
    if (m_active != 0) {
        m_active = 0;
        if (m_current != NULL) {
            m_current->Stop();
        }
        if (m_next != NULL) {
            m_next->Stop();
            m_next = NULL;
        }
    }
}

// Looks up a variable for the music script: "Mood" and "Threat" (read-only), else the manager's own variables.
// 0x004355b0
DWORD* MusicManager::GetVariable(const unsigned char* name, char forWriting)
{
    if (name == NULL) {
        return NULL;
    }
    if (forWriting == 0) {
        if (strcmp((const char*)name, "Mood") == 0) return (DWORD*)&m_field44;
        if (strcmp((const char*)name, "Threat") == 0) return (DWORD*)&m_field4c;
    }
    return MusicVariableContainer::FindVariable(name, forWriting);
}

// Saves or loads the music state with the world: current track name, master volume and mood / threat targets.
// Loading asks Update to cut to the saved track.
// 0x00435860
void MusicManager::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        CString name;
        name = m_current == NULL ? "Silence" : (LPCSTR)m_current->m_name;
        ar << name;
        ar << m_field40;
        ar << m_field48;
        ar << m_field50;
    } else {
        CString name;
        ar >> name;
        ar >> m_field40;
        ar >> m_field48;
        ar >> m_field50;
        m_field38 = 2;
        m_name = (LPCSTR)name;
    }
}

// Returns the track called `name`, or NULL.
// 0x004352f0
MusicNamedItem* MusicManager::FindItem(const unsigned char* name)
{
    if (name == NULL) {
        return NULL;
    }
    int count = m_items.m_nSize;
    for (int i = 0; i < count; i++) {
        MusicNamedItem* item = (MusicNamedItem*)m_items.m_pData[i];
        if (item != NULL && item->m_name.Compare((LPCSTR)name) == 0) {
            return item;
        }
    }
    return NULL;
}

// Moves *value towards target by at most `step`.
// 0x00435350
void __stdcall MoveTowards(float* value, float target, float step)
{
    if (value == NULL || step < 0.0f) {
        return;
    }
    float difference = target - *value;
    if (difference <= step && difference >= -step) {
        *value = target;
    } else if (difference > 0.0) {
        *value += step;
    } else {
        *value -= step;
    }
}

// Sets the mood and threat the music should drift towards (each clamped to 0..1).
// 0x004353b0
void MusicManager::UpdateMood(float mood, float threat)
{
    if (mood < 0.0) {
        m_field48 = 0.0f;
    } else if (mood > 1.0) {
        m_field48 = 1.0f;
    } else {
        m_field48 = mood;
    }
    if (threat < 0.0) {
        m_field50 = 0.0f;
    } else if (threat > 1.0) {
        m_field50 = 1.0f;
    } else {
        m_field50 = threat;
    }
}

// One music tick (0.1 s of music time): carries out the pending requests, runs the Update block, eases mood and
// threat towards their targets and updates the tracks.
// LOGIC NOTE: while an old track fades out (m_next), only it is updated; the new track begins once the fade ends.
// FIXED (was ORIGINAL BUG): capture and clear m_field34/m_field38 before dispatching, and have PlayTrack/CutToTrack
// handle "Silence" directly (FadeOutCurrent when active, clear m_current when stopped) so the silence request is never lost.
// 0x00435430
void MusicManager::Update()
{
    int stateReq = *(volatile int*)&m_field34;
    int trackReq = *(volatile int*)&m_field38;
    *(volatile int*)&m_field34 = 0;
    *(volatile int*)&m_field38 = 0;
    if (stateReq == 1) {
        Start();
    } else if (stateReq == 2) {
        Halt();
    }
    if (trackReq == 1) {
        PlayTrack((const unsigned char*)(LPCSTR)m_name);
    } else if (trackReq == 2) {
        CutToTrack((const unsigned char*)(LPCSTR)m_name);
    } else if (trackReq == 3) {
        FadeOutCurrent();
    }
    if (m_active == 1) {
        m_field70 += 0.1f;
        Tick(m_field70);
        MoveTowards(&m_field44, m_field48, 0.05f);
        MoveTowards(&m_field4c, m_field50, 0.1f);
        if (m_next != NULL) {
            m_next->Update(m_field40, m_field70);
            if (m_next->m_state == 3) {
                m_next = NULL;
                if (m_current != NULL) {
                    m_current->Begin(m_field40, m_field70);
                }
            }
        } else if (m_current != NULL) {
            m_current->Update(m_field40, m_field70);
        }
    }
}

// Starts the music (time 0) if it is not already playing, beginning the current track.
// 0x00435530
void MusicManager::Start()
{
    if (m_active != 1) {
        m_active = 1;
        m_field70 = 0.0f;
        SetTime(0.0f);
        if (m_current != NULL) {
            m_current->Begin(m_field40, m_field70);
        }
    }
}

// Switches to the named track. The old track fades out first; "Silence" asks for a fade to nothing (see Update).
// While stopped, it only remembers the track.
// 0x00435650
void MusicManager::PlayTrack(const unsigned char* name)
{
    if (name == NULL) {
        return;
    }
    if (strcmp((const char*)name, "Silence") == 0) {
        if (m_active == 1) {
            FadeOutCurrent();
        } else {
            m_current = NULL;
        }
        return;
    }
    MusicTrack* track = (MusicTrack*)FindItem(name);
    if (m_active != 1) {
        m_current = track;
        return;
    }
    if (track == NULL) {
        return;
    }
    if (m_next != NULL) {
        if (m_next == track) {
            m_current = m_next;
            m_next = NULL;
            m_current->Begin(m_field40, m_field70);
        } else {
            m_current = track;
        }
        return;
    }
    if (m_current == NULL) {
        m_current = track;
        track->Begin(m_field40, m_field70);
    } else if (m_current != track) {
        m_next = m_current;
        m_next->FadeOut(m_field70);
        m_current = track;
    }
}

// As PlayTrack, but the old track fades out over one second.
// 0x00435730
void MusicManager::CutToTrack(const unsigned char* name)
{
    if (name == NULL) {
        return;
    }
    if (strcmp((const char*)name, "Silence") == 0) {
        if (m_active == 1) {
            FadeOutCurrent();
        } else {
            m_current = NULL;
        }
        return;
    }
    MusicTrack* track = (MusicTrack*)FindItem(name);
    if (m_active != 1) {
        m_current = track;
        return;
    }
    if (track == NULL) {
        return;
    }
    if (m_next != NULL) {
        if (m_next == track) {
            m_current = m_next;
            m_next = NULL;
            m_current->Begin(m_field40, m_field70);
        } else {
            m_current = track;
        }
        return;
    }
    if (m_current == NULL) {
        m_current = track;
        track->Begin(m_field40, m_field70);
    } else if (m_current != track) {
        m_next = m_current;
        m_next->FadeOutFor(m_field70, 1.0f);
        m_current = track;
    }
}

// Fades the current track out and leaves the music silent.
// 0x00435810
void MusicManager::FadeOutCurrent()
{
    if (m_active == 1) {
        if (m_next == NULL) {
            if (m_current == NULL) {
                return;
            }
            m_next = m_current;
            m_next->FadeOut(m_field70);
        }
        m_current = NULL;
    }
}

// Sets the master music volume.
// 0x00435840
void MusicManager::SetVolume(float volume)
{
    m_field40 = volume;
}

// Returns the current track's name, or NULL when there is none.
// 0x00435850
const char* MusicManager::GetTrackName()
{
    if (m_current == NULL) {
        return NULL;
    }
    return m_current->m_name;
}

// Parses the whole music script in two passes; NULL on success, else a pointer to where parsing stopped.
// 0x00434c30
char* MusicManager::Parse(char* text)
{
    if (text == NULL) {
        return NULL;
    }
    MusicTokenizer tokenizer(text);
    if (LoadTracks(&tokenizer) != 0) {
        return text + (tokenizer.m_cursor - (LPCSTR)tokenizer.m_text);
    }
    tokenizer.Reset();
    if (LoadSettings(&tokenizer) != 0) {
        return text + (tokenizer.m_cursor - (LPCSTR)tokenizer.m_text);
    }
    TriggerItemB();
    return NULL;
}

// Loads Sounds\Music.mng, decodes the script stored in it and parses it; false if the file is missing or the
// script is bad.
// 0x00434da0
bool MusicManager::Initialise()
{
    char* text = NULL;
    try {
        CFile file;
        if (!file.Open("Sounds\\Music.mng", CFile::modeRead)) {
            return false;
        }
        DWORD fileLen = file.GetLength();
        LONG offset = 0;
        UINT length = 0;
        if (fileLen < 12) {
            return false;
        }
        file.Seek(4, CFile::begin);
        if (file.Read(&offset, 4) != 4 || file.Read(&length, 4) != 4) {
            return false;
        }
        if (offset < 0 || (DWORD)offset > fileLen || length == 0 || length > fileLen - (DWORD)offset || length >= 0x7fffffffU) {
            return false;
        }
        file.Seek(offset, CFile::begin);
        text = new char[length + 1];
        if (text == NULL) {
            return false;
        }
        UINT readBytes = file.Read(text, length);
        text[readBytes] = '\0';
        DecodeScript(text, (int)readBytes);
        char* error = Parse(text);
        delete[] text;
        return error == NULL;
    } catch (CFileException* e) {
        e->Delete();
        delete[] text;
        return false;
    }
}

// First parsing pass: creates every track and declares the top-level Variables.
// 0x00434ec0
int MusicManager::LoadTracks(MusicTokenizer* tokenizer)
{
    if (tokenizer == NULL) {
        return 1;
    }
    while (tokenizer->m_type != kTokenEnd) {
        if (tokenizer->m_type == kTokenName && strcmp(tokenizer->m_token, "Track") == 0) {
            MusicTrack* track = new MusicTrack;
            if (track == NULL) {
                return 1;
            }
            int result = track->Load(tokenizer);
            if (result != 0) {
                delete track;
                return result;
            }
            m_items.Add(track);
        } else if (tokenizer->m_type == kTokenName && strcmp(tokenizer->m_token, "Variable") == 0) {
            int result = AddVariable(tokenizer);
            if (result != 0) {
                return result;
            }
        } else {
            tokenizer->Next();
        }
    }
    return 0;
}

// Second parsing pass: top-level Initialise / Update / UpdateRate blocks, each track's settings block, and the
// effects.
// 0x00435020
int MusicManager::LoadSettings(MusicTokenizer* tokenizer)
{
    if (tokenizer == NULL) {
        return 1;
    }
    while (tokenizer->m_type != kTokenEnd) {
        if (tokenizer->m_type != kTokenName) {
            return 1;
        }
        bool parsed = false;
        if (strcmp(tokenizer->m_token, "Variable") == 0) {
            // declared by LoadTracks: skip "( name = value )"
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
            parsed = true;
        }
        if (strcmp(tokenizer->m_token, "Initialise") == 0) {
            int result = LoadInitialise(tokenizer, this, NULL, NULL);
            if (result != 0) {
                return result;
            }
            parsed = true;
        }
        if (strcmp(tokenizer->m_token, "Update") == 0) {
            int result = LoadUpdate(tokenizer, this, NULL, NULL);
            if (result != 0) {
                return result;
            }
            parsed = true;
        }
        if (strcmp(tokenizer->m_token, "UpdateRate") == 0) {
            int result = LoadUpdateRate(tokenizer);
            if (result != 0) {
                return result;
            }
            parsed = true;
        }
        if (strcmp(tokenizer->m_token, "Track") == 0) {
            tokenizer->Next();
            CString name;
            int result = tokenizer->ParseNameArg(&name);
            if (result != 0) {
                return result;
            }
            MusicTrack* track = (MusicTrack*)FindItem((const unsigned char*)(LPCSTR)name);
            if (track == NULL) {
                return 1;
            }
            result = track->LoadSettings(tokenizer, this);
            if (result != 0) {
                return result;
            }
            parsed = true;
        }
        if (strcmp(tokenizer->m_token, "Effect") == 0) {
            int result = LoadPooledEffect(tokenizer);
            if (result != 0) {
                return result;
            }
        } else if (!parsed) {
            return 1;
        }
    }
    return 0;
}

// Decrypts the music script stored in Music.mng (a simple rolling XOR).
// 0x0044b410
void __cdecl DecodeScript(char* data, int length)
{
    if (data == NULL || length <= 0) {
        return;
    }
    BYTE key = 5;
    for (int i = 0; i < length; i++) {
        data[i] ^= key;
        key -= 0x3f;
    }
}
