// Music section (Creatures2.exe declaration): a music variable container that also owns two sub-objects (+0x20, +0x24),
// the common base of the manager, tracks and layers. It has no constructor function of its own in the executable (the
// derived constructors store its vtable and clear its fields inline). Members are in src/music_section.cpp of Creatures 2.
// Nothing in NornVerter's source includes this file: it is kept with the other Creatures 2 declarations for
// reference, and NornVerter.exe links none of its code (the addresses are Creatures2.exe's).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "music_variable_container.h"
#include "music_expression.h"

class MusicTokenizer;
class MusicManager;
class MusicTrack;
class MusicLayer;

// "variable = expression": a link of a MusicSectionItem's chain (0x14 bytes, no vtable). Members not reconstructed yet.
class MusicAssignment {
public:
    DWORD* m_target;            // +0x00 the variable written (a layer / track / manager variable found with forWriting 1)
    MusicExpression m_value;    // +0x04
    MusicAssignment* m_next;    // +0x10 owned

    MusicAssignment();          // Creatures2.exe 0x00431440 clears m_target / m_next, constructs m_value
    ~MusicAssignment();         // Creatures2.exe 0x00431460 deletes the rest of the chain
    void Append(MusicAssignment* link);  // Creatures2.exe 0x004314c0 links it after the last link
    // Creatures2.exe 0x004314f0 "name = expression" at the current token: 0 when it parsed, else 1
    int Load(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer);
    void Apply();               // Creatures2.exe 0x00431590 stores every link's value (as float) in its target
};
VALIDATE_SIZE(MusicAssignment, 0x14);

// An owned sub-object of the sections and aleatoric entries: a chain of assignments run by Trigger. Members are in
// src/music_section_item.cpp.
class MusicSectionItem {
public:
    MusicAssignment* m_first;   // +0x00 owned chain, or NULL

    MusicSectionItem();         // Creatures2.exe 0x00431340
    ~MusicSectionItem();        // Creatures2.exe 0x00431350 deletes the chain
    // Creatures2.exe 0x00431370 "{ assignment ... }": 0 when it parsed, else 1 (a link that fails to load is not deleted)
    int Load(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer);
    void Trigger();             // Creatures2.exe 0x00431430 applies the chain, if any
};
VALIDATE_SIZE(MusicSectionItem, 0x04);

class MusicSection : public MusicVariableContainer {  // vtable Creatures2.exe 0x004647e4
public:
    float m_field1c;            // +0x1c  FLT_MAX after Tick
    MusicSectionItem* m_itemA;  // +0x20  owned
    MusicSectionItem* m_itemB;  // +0x24  owned
    float m_field28;            // +0x28  interval
    float m_field2c;            // +0x2c  next time

    MusicSection() : m_field1c(0), m_itemA(NULL), m_itemB(NULL), m_field28(0), m_field2c(0) {}  // inline in the derived constructors
    virtual ~MusicSection();    // vtable +0x04 (scalar deleting inline), body Creatures2.exe 0x00436cd0
    void SetTime(float time);   // Creatures2.exe 0x00436d50 stores time in m_field2c and m_field1c (not reconstructed yet)
    void TriggerItemB();        // Creatures2.exe 0x00436f10 triggers the owned item at +0x24, if any (not reconstructed yet)
    void Tick(float now);       // Creatures2.exe 0x00436d60 (not reconstructed yet)
    // keyword loaders shared by the layer parsers (the current token is the keyword): 0 when it parsed, else the sub-parser's result
    int LoadUpdate(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer);      // Creatures2.exe 0x00436db0 "Update { ... }" replaces m_itemA
    int LoadUpdateRate(MusicTokenizer* tokenizer);  // Creatures2.exe 0x00436e50 "UpdateRate ( number )" into m_field28
    int LoadInitialise(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer);  // Creatures2.exe 0x00436e70 "Initialise { ... }" replaces m_itemB
};
VALIDATE_SIZE(MusicSection, 0x30);
VALIDATE_OFFSET(MusicSection, m_field1c, 0x1c);
VALIDATE_OFFSET(MusicSection, m_itemA, 0x20);
VALIDATE_OFFSET(MusicSection, m_itemB, 0x24);
VALIDATE_OFFSET(MusicSection, m_field28, 0x28);
VALIDATE_OFFSET(MusicSection, m_field2c, 0x2c);
