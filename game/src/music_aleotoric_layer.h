// Music aleatoric layer ("Aleotoric" is the original's spelling): a layer of a music track that every Interval
// seconds, or every BeatSynch beats, picks one of its Voices at random and plays it. A voice can have conditions
// (for example on Mood or Threat), so the choice follows the game's state. Members are in
// src/music_aleotoric_layer.cpp, src/music_aleotoric_voice.cpp and src/music_voice_condition.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "music_layer.h"
#include "music_expression.h"

class MusicAleotoricLayer : public MusicLayer {  // vtable 0x00464684
public:
    // the element class names are the original's (RTTI of the array instantiations)
    class Voice;
    typedef CTypedPtrArray<CPtrArray, Voice*> VoiceArray;  // vtable 0x004646b8

    float m_interval;                  // +0x60  1.0 when constructed; GetVariable("Interval") returns its address
    float m_intervalStart;             // +0x64  1.0 when constructed; Start copies it into m_interval
    float m_startTime;                 // +0x68  set to the start time by Start, then the time the next voice is due
    int m_field6c;                     // +0x6c  -1 when constructed; the layer's default effect (g_musicPool index), -1 none
    VoiceArray m_entries;              // +0x70: m_pData +0x74, m_nSize +0x78; owned entries
    Voice** m_buffer;                  // +0x84  owned block (room for one pointer per entry), freed by the destructor; Update collects the playable entries in it
    Voice* m_lastEntry;                // +0x88  the entry Update played last (not repeated while another one is playable)
    float m_field8c;                   // +0x8c  BeatSynch: beats between voices (0: use the time interval instead)
    float m_field90;                   // +0x90  beat count at which the next voice is due (BeatSynch mode)

    MusicAleotoricLayer();                                // 0x004315c0
    virtual ~MusicAleotoricLayer();                       // vtable +0x04 (scalar deleting 0x00431640), body 0x00431660
    virtual int LoadSettings(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track);  // vtable +0x1c, 0x00431710 parses the "{ ... }" settings block and its Voice entries
    virtual void Update(float volume, float time, float rate, float value);  // vtable +0x20, 0x00431b40 plays a random playable entry when one is due
    virtual void Start(int unused, float time);           // vtable +0x24, 0x00431d30
    virtual DWORD* GetVariable(const unsigned char* name, int unused);  // vtable +0x2c, 0x00431cd0
};
VALIDATE_SIZE(MusicAleotoricLayer, 0x94);
VALIDATE_OFFSET(MusicAleotoricLayer, m_interval, 0x60);
VALIDATE_OFFSET(MusicAleotoricLayer, m_field6c, 0x6c);
VALIDATE_OFFSET(MusicAleotoricLayer, m_entries, 0x70);
VALIDATE_OFFSET(MusicAleotoricLayer, m_buffer, 0x84);
VALIDATE_OFFSET(MusicAleotoricLayer, m_field90, 0x90);

class MusicAleotoricLayer::Voice {  // 0x28 bytes, an owned entry of m_entries
public:
    class Condition;
    typedef CTypedPtrArray<CPtrArray, Condition*> ConditionArray;  // vtable 0x004646dc

    int m_sound;                 // +0x00 wave index (g_waves; MusicLayer::PlaySound subtracts 0x1000000), -1 when constructed
    int m_effect;                // +0x04 index into g_musicPool, -1 (none) when constructed
    MusicExpression* m_interval; // +0x08 owned, or NULL
    MusicExpression* m_volume;   // +0x0c owned, or NULL
    ConditionArray m_conditions; // +0x10: m_pData +0x14, m_nSize +0x18; owned conditions (InRange)
    MusicSectionItem* m_item;    // +0x24 owned, or NULL

    Voice();                // 0x00431d60
    void Release();         // 0x00431da0 the entry's destructor body: deletes what it owns, empties and destroys m_conditions
    bool ConditionsMet();   // 0x00432380 true when every condition is InRange (stops at the first that is not)
    void GetPlayParams(int* sound, int* effect, float* interval, float* volume);  // 0x004323b0 triggers m_item and reports the entry's values
    // 0x00431e70 "Voice { Update ... Effect ( name ) Interval ( expression ) Volume ( expression ) Wave ( name ) Condition ( ... ) }":
    // 0 when it parsed, else 1 or the failing sub-parser's result
    int Load(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer);
};
VALIDATE_SIZE(MusicAleotoricLayer::Voice, 0x28);

// a condition: an expression with a range (new(0x14) for the aleatoric entries' Condition entries; the plain expressions are 0xc)
class MusicAleotoricLayer::Voice::Condition : public MusicExpression {  // no vtable
public:
    float m_min;     // +0x0c InRange lower bound
    float m_max;     // +0x10 InRange upper bound

    int InRange();      // 0x004324d0 1 when m_min <= Evaluate() <= m_max, else 0
    // 0x00432400 "keyword ( expression , min , max )": skips the current token; 0 when it parsed, else 1
    int ParseRange(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer);
};
VALIDATE_SIZE(MusicAleotoricLayer::Voice::Condition, 0x14);
VALIDATE_OFFSET(MusicAleotoricLayer::Voice::Condition, m_min, 0x0c);
