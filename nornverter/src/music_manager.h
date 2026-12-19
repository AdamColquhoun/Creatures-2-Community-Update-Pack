// Music manager (Creatures2.exe declaration): the top-level controller of the game's adaptive music, a music section
// with a name, a list of owned objects and the current / next track. Members are in src/music_manager.cpp of
// Creatures 2; the DECLARE_SERIAL members are written out.
// Nothing in NornVerter's source includes this file: it is kept with the other Creatures 2 declarations for
// reference, and NornVerter.exe links none of its code (the addresses are Creatures2.exe's).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "music_section.h"
#include "music_track.h"

class MusicManagerArray : public CPtrArray {  // typed pointer array, compiler generated: vtable Creatures2.exe 0x00464884
public:
};

class MusicManager : public MusicSection {  // vtable Creatures2.exe 0x00464868, CRuntimeClass Creatures2.exe 0x004725b0
public:
    // DECLARE_SERIAL members first
    static CObject* __stdcall CreateObject();         // Creatures2.exe 0x00434a40
    static const CRuntimeClass classMusicManager;     // Creatures2.exe 0x004725b0 (schema 1; its _GetBaseClass, Creatures2.exe 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, Creatures2.exe 0x00434aa0

    int m_active;               // +0x30  non-zero while the manager plays; Halt clears it
    int m_field34;              // +0x34  request for Update: 1 start, 2 halt
    int m_field38;              // +0x38  track request for Update: 1 play m_name, 2 cut to m_name, 3 fade out
    CString m_name;             // +0x3c
    float m_field40;            // +0x40  1.0 when constructed
    float m_field44;            // +0x44  the mood, moved towards m_field48 by Update
    float m_field48;            // +0x48  the mood UpdateMood asks for (0..1)
    float m_field4c;            // +0x4c  the threat, moved towards m_field50 by Update
    float m_field50;            // +0x50  the threat UpdateMood asks for (0..1)
    MusicManagerArray m_items;  // +0x54: m_pData +0x58, m_nSize +0x5c; owned objects
    MusicTrack* m_current;      // +0x68
    MusicTrack* m_next;         // +0x6c
    float m_field70;            // +0x70  the music time, 0.1 per Update while active
    int m_field74;              // +0x74

    MusicManager();                                   // Creatures2.exe 0x00434ad0
    virtual ~MusicManager();                          // vtable +0x04 (scalar deleting Creatures2.exe 0x00434b70), body Creatures2.exe 0x00434b90
    // (class 147) vtable +0x08, Creatures2.exe 0x00435860: the current track's name ("Silence" without one), m_field40, m_field48, m_field50;
    // loading sets m_field38 to 2 and the name read into m_name
    virtual void Serialize(CArchive& ar);
    void Halt();                                      // Creatures2.exe 0x00435570 stops the tracks when active
    const char* GetTrackName();                       // Creatures2.exe 0x00435850 the current track's name, NULL without one
    void UpdateMood(float mood, float threat);        // Creatures2.exe 0x004353b0 the mood / threat targets, clamped to 0..1
    MusicNamedItem* FindItem(const unsigned char* name);  // Creatures2.exe 0x004352f0 the owned item with that name, NULL without one
    void Update();                                    // Creatures2.exe 0x00435430 one tick: the requests, the time, mood / threat, the tracks
    void Start();                                     // Creatures2.exe 0x00435530 starts playing (time 0) when not active
    void PlayTrack(const unsigned char* name);        // Creatures2.exe 0x00435650 switches to the named track, fading the old one out
    void CutToTrack(const unsigned char* name);       // Creatures2.exe 0x00435730 the same with a one second fade
    void FadeOutCurrent();                            // Creatures2.exe 0x00435810 fades the current track out
    void SetVolume(float volume);                     // Creatures2.exe 0x00435840 m_field40
    // Creatures2.exe 0x00434da0 reads the music script from "Sounds\\Music.mng" (offset and length of the text at file offsets 4 and 8),
    // decodes it with DecodeScript and parses it; true when the parse succeeded, false when the file does not open or it failed
    bool Initialise();
    // Creatures2.exe 0x00434c30 parses a music script: LoadTracks over the whole text, then (tokenizer reset) LoadSettings, then TriggerItemB;
    // NULL on success, else the position in text where the failing pass stopped
    char* Parse(char* text);
    // Creatures2.exe 0x00434ec0 first pass: every "Track" creates a MusicTrack (MusicTrack::Load; deleted when it fails) added to m_items,
    // every "Variable" goes to AddVariable, other tokens are skipped; 0, or the failing loader's result
    int LoadTracks(MusicTokenizer* tokenizer);
    // Creatures2.exe 0x00435020 second pass over names: "Variable ( . . . . )" is skipped (declared by the first pass), Initialise / Update /
    // UpdateRate go to the MusicSection loaders, "Track ( name )" to the named track's LoadSettings, "Effect" to LoadPooledEffect;
    // 0 at the end of the text, 1 for a non-name token, an unknown name or a missing track, else the failing loader's result
    int LoadSettings(MusicTokenizer* tokenizer);
    // Creatures2.exe 0x004355b0 when forWriting is 0: Mood -> &m_field44, Threat -> &m_field4c; else MusicVariableContainer::FindVariable(name, forWriting)
    DWORD* GetVariable(const unsigned char* name, char forWriting);
};
VALIDATE_SIZE(MusicManager, 0x78);

void __stdcall MoveTowards(float* value, float target, float step);  // Creatures2.exe 0x00435350
void __cdecl DecodeScript(char* data, int length);  // Creatures2.exe 0x0044b410 XORs each byte with a key that starts at 5 and drops by 0x3f per byte
VALIDATE_OFFSET(MusicManager, m_active, 0x30);
VALIDATE_OFFSET(MusicManager, m_name, 0x3c);
VALIDATE_OFFSET(MusicManager, m_field40, 0x40);
VALIDATE_OFFSET(MusicManager, m_items, 0x54);
VALIDATE_OFFSET(MusicManager, m_current, 0x68);
VALIDATE_OFFSET(MusicManager, m_field74, 0x74);
