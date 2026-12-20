// Music track (Creatures2.exe declaration): one piece of the game's adaptive music, a music section with an array of
// owned layers and playback settings. Members are in src/music_track.cpp of Creatures 2.
// Nothing in NornVerter's source includes this file: it is kept with the other Creatures 2 declarations for
// reference, and NornVerter.exe links none of its code (the addresses are Creatures2.exe's).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "music_section.h"
#include "music_layer.h"

class MusicTrackArray : public CPtrArray {  // typed pointer array, compiler generated: vtable Creatures2.exe 0x004648c8
public:
};

class MusicTrack : public MusicSection {  // vtable Creatures2.exe 0x004648ac
public:
    MusicTrackArray m_items;  // +0x30: m_pData +0x34, m_nSize +0x38, m_nMaxSize +0x3c, m_nGrowBy +0x40; owned objects
    BYTE m_byte44;            // +0x44
    BYTE m_byte45;            // +0x45
    float m_float48;          // +0x48  1.0 when constructed
    float m_float4c;          // +0x4c  1.0
    float m_float50;          // +0x50  2.0
    float m_float54;          // +0x54  2.0
    int m_state;          // +0x58
    float m_float5c;          // +0x5c  not set by the constructor
    float m_float60;          // +0x60  not set by the constructor
    float m_float64;          // +0x64
    float m_float68;          // +0x68
    float m_float6c;          // +0x6c  4.0
    float m_float70;          // +0x70
    float m_float74;          // +0x74
    float m_float78;          // +0x78
    float m_float7c;          // +0x7c  not set by the constructor

    MusicTrack();             // Creatures2.exe 0x00435f20
    virtual ~MusicTrack();    // vtable +0x04 (scalar deleting Creatures2.exe 0x00435fc0), body Creatures2.exe 0x00435fe0
    // the owned items are MusicLayer objects
    void Begin(float volume, float time);         // Creatures2.exe 0x00436a80 (the volume is not used)
    void Stop();                                  // Creatures2.exe 0x00436c40 (not reconstructed yet)
    MusicLayer* FindItem(const unsigned char* name);  // Creatures2.exe 0x00436c70
    // Creatures2.exe 0x00436320 the "{ ... }" settings block of a track (called by the manager's loader Creatures2.exe 0x00435020): Variable, Initialise, Update,
    // UpdateRate, Volume, BeatLength, BarLength, FadeIn, FadeOut, and AleotoricLayer / LoopLayer ( name ) followed by that
    // layer's own LoadSettings block; 0 when it parsed, else 1 or the failing sub-parser's result
    int LoadSettings(MusicTokenizer* tokenizer, MusicManager* manager);
    int Load(MusicTokenizer* tokenizer);  // Creatures2.exe 0x00436070 "Track ( name ) { LoopLayer / AleotoricLayer / Variable ... }": names the track, adds the loaded layers; 0 when the block closed, else 1 or the failing loader's result
    void FadeOut(float time);                     // Creatures2.exe 0x00436b40 (not reconstructed yet)
    void FadeOutFor(float time, float duration);  // Creatures2.exe 0x00436bc0 (not reconstructed yet)
    void Update(float volume, float time);        // Creatures2.exe 0x004367d0 (not reconstructed yet)
    // Creatures2.exe 0x00436910 the address of a built-in track variable (BarCount m_float74, BarLength m_float6c, CurrentBeat m_float78: only when
    // forWriting is 0; Volume m_float48, BeatLength m_float64), else MusicVariableContainer::FindVariable(name, forWriting)
    DWORD* GetVariable(const unsigned char* name, char forWriting);
};
VALIDATE_SIZE(MusicTrack, 0x80);
VALIDATE_OFFSET(MusicTrack, m_items, 0x30);
VALIDATE_OFFSET(MusicTrack, m_byte44, 0x44);
VALIDATE_OFFSET(MusicTrack, m_float48, 0x48);
VALIDATE_OFFSET(MusicTrack, m_float6c, 0x6c);
VALIDATE_OFFSET(MusicTrack, m_float78, 0x78);
