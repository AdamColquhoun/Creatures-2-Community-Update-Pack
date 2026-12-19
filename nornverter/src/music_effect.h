// Music effect (Creatures2.exe declaration): a named, scripted pattern for playing one wave several times, such as
// an echo; it owns a list of effect items, one per "Stage". Members are in src/music_effect.cpp of Creatures 2.
// Nothing in NornVerter's source includes this file: it is kept with the other Creatures 2 declarations for
// reference, and NornVerter.exe links none of its code (the addresses are Creatures2.exe's).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "music_named_item.h"

// MusicEffectItem, one Stage: a node of the effect item list (a chain through +0x1c); its destructor deletes the rest of the chain.
class MusicTokenizer;

class MusicEffectItem {  // 0x20 bytes, a link of a MusicEffect's item chain: base values plus random ranges
public:
    float m_pan;          // +0x00
    float m_panRange;     // +0x04 the random part is rand() * (1 / 32767) * range
    float m_volume;       // +0x08 1.0 when constructed
    float m_volumeRange;  // +0x0c
    float m_delay;        // +0x10 1.0 when constructed
    float m_delayRange;   // +0x14
    BYTE m_scaleDelay;    // +0x18 1 when constructed; non-zero: the delay is multiplied by the rate
    MusicEffectItem* m_next;  // +0x1c owned

    MusicEffectItem();    // Creatures2.exe 0x00432960
    ~MusicEffectItem();   // Creatures2.exe 0x00432990 deletes the rest of the chain
    void Append(MusicEffectItem* item);  // Creatures2.exe 0x00432e10 links item after the last link of the chain
    // Creatures2.exe 0x004329b0 "Stage { Pan|Volume|Delay|TempoDelay ( number | Random ( a , b ) ) ... }": value and range (b - a); 0 when it parsed, else 1
    int Load(MusicTokenizer* tokenizer);
    void Generate(float rate, float* volume, float* pan, float* delay);  // Creatures2.exe 0x00432d30 the item's values with their random parts
};

class MusicEffect : public MusicNamedItem {  // vtable Creatures2.exe 0x004646f4
public:
    MusicEffectItem* m_items;  // +0x08  owned, deleted by the destructor
    MusicEffectItem* m_cursor; // +0x0c  the next item Next generates from (Begin sets it to m_items)
    float m_rate;              // +0x10  Begin's rate: multiplies the delays of the items that scale theirs

    MusicEffect();             // Creatures2.exe 0x00432500
    virtual ~MusicEffect();    // vtable +0x04 (scalar deleting Creatures2.exe 0x00432560), body Creatures2.exe 0x00432580
    bool Begin(float rate);    // Creatures2.exe 0x00432900 starts generating at m_items: false when there are no items
    bool Next(float* volume, float* pan, float* delay);  // Creatures2.exe 0x00432920 generates the values of the current item and moves on: false past the end
    // Creatures2.exe 0x00432660 "Effect ( name ) { Stage ... }": names the effect and appends the loaded items; 0 when it parsed, else 1 (or the item's error)
    int Load(MusicTokenizer* tokenizer);
};
VALIDATE_SIZE(MusicEffect, 0x14);
VALIDATE_OFFSET(MusicEffect, m_items, 0x08);
VALIDATE_OFFSET(MusicEffect, m_cursor, 0x0c);
VALIDATE_OFFSET(MusicEffect, m_rate, 0x10);
