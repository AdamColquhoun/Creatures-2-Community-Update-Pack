// Music track: one piece of the game's adaptive music (for example the one that plays near death). A track owns
// its layers, keeps the beat and bar count, and fades itself in and out when the manager switches tracks.
// Members are in src/music_track.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "music_updatable.h"
#include "music_layer.h"

class MusicLayer;
typedef CTypedPtrArray<CPtrArray, MusicLayer*> MusicTrackArray;  // the original's instantiation (RTTI), vtable 0x004648c8

class MusicTrack : public MusicUpdatable {  // vtable 0x004648ac
public:
    MusicTrackArray m_items;  // +0x30: m_pData +0x34, m_nSize +0x38, m_nMaxSize +0x3c, m_nGrowBy +0x40; owned objects
    BYTE m_byte44;            // +0x44  set when a beat has passed (also by Begin when there is a beat); not cleared here
    BYTE m_byte45;            // +0x45  set when a bar has passed (likewise)
    float m_float48;          // +0x48  1.0 when constructed; current volume (script variable "Volume")
    float m_float4c;          // +0x4c  1.0; the script's initial Volume, restored by Begin
    float m_float50;          // +0x50  2.0; FadeIn time in seconds
    float m_float54;          // +0x54  2.0; FadeOut time in seconds
    int m_state;          // +0x58  0 fading in, 1 playing, 2 fading out, 3 stopped
    float m_float5c;          // +0x5c  not set by the constructor; time the current fade ends
    float m_float60;          // +0x60  not set by the constructor; length of the current fade
    float m_float64;          // +0x64  current beat length in seconds ("BeatLength"; 0: no beat)
    float m_float68;          // +0x68  the script's initial BeatLength, restored by Begin
    float m_float6c;          // +0x6c  4.0; beats per bar ("BarLength")
    float m_float70;          // +0x70  beats since Begin (passed to the layers as `value`)
    float m_float74;          // +0x74  bars since Begin ("BarCount")
    float m_float78;          // +0x78  beat within the bar ("CurrentBeat")
    float m_float7c;          // +0x7c  not set by the constructor; time of the next beat

    MusicTrack();             // 0x00435f20
    virtual ~MusicTrack();    // vtable +0x04 (scalar deleting 0x00435fc0), body 0x00435fe0
    // the owned items are MusicLayer objects
    void Begin(float volume, float time);         // 0x00436a80 (the volume is not used)
    void Stop();                                  // 0x00436c40 silences every layer
    MusicLayer* FindItem(const unsigned char* name);  // 0x00436c70
    // 0x00436320 the "{ ... }" settings block of a track (called by the manager's loader 0x00435020): Variable, Initialise, Update,
    // UpdateRate, Volume, BeatLength, BarLength, FadeIn, FadeOut, and AleotoricLayer / LoopLayer ( name ) followed by that
    // layer's own LoadSettings block; 0 when it parsed, else 1 or the failing sub-parser's result
    int LoadSettings(MusicTokenizer* tokenizer, MusicManager* manager);
    int Load(MusicTokenizer* tokenizer);  // 0x00436070 "Track ( name ) { LoopLayer / AleotoricLayer / Variable ... }": names the track, adds the loaded layers; 0 when the block closed, else 1 or the failing loader's result
    void FadeOut(float time);                     // 0x00436b40 fades out over the script's FadeOut time
    void FadeOutFor(float time, float duration);  // 0x00436bc0 fades out over `duration` seconds
    void Update(float volume, float time);        // 0x004367d0 one tick: beat counting, fades, the layers
    // 0x00436910 the address of a built-in track variable (BarCount m_float74, BarLength m_float6c, CurrentBeat m_float78: only when
    // forWriting is 0; Volume m_float48, BeatLength m_float64), else MusicVariableContainer::FindVariable(name, forWriting)
    DWORD* GetVariable(const unsigned char* name, char forWriting);
};
VALIDATE_SIZE(MusicTrack, 0x80);
VALIDATE_OFFSET(MusicTrack, m_items, 0x30);
VALIDATE_OFFSET(MusicTrack, m_byte44, 0x44);
VALIDATE_OFFSET(MusicTrack, m_float48, 0x48);
VALIDATE_OFFSET(MusicTrack, m_float6c, 0x6c);
VALIDATE_OFFSET(MusicTrack, m_float78, 0x78);
