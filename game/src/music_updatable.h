// MusicUpdatable (the original's RTTI name): the common base of the music manager, tracks and layers. Each of these
// has its own named variables plus two optional script blocks: "Update { ... }", run every tick or every UpdateRate
// seconds, and "Initialise { ... }", run when the object starts playing. A block is a chain of "variable = expression"
// assignments (MusicSectionItem / MusicAssignment below; owned at +0x20 and +0x24). It has no constructor function
// of its own in the executable: the derived constructors store its vtable and clear its fields inline. Members are
// in src/music_updatable.cpp, src/music_section_item.cpp and src/music_assignment.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "music_variable_container.h"
#include "music_expression.h"

class MusicTokenizer;
class MusicManager;
class MusicTrack;
class MusicLayer;

// "variable = expression": a link of a MusicSectionItem's chain (0x14 bytes, no vtable). Members are in
// src/music_assignment.cpp.
class MusicAssignment {
public:
    DWORD* m_target;            // +0x00 the variable written (a layer / track / manager variable found with forWriting 1)
    MusicExpression m_value;    // +0x04
    MusicAssignment* m_next;    // +0x10 owned

    MusicAssignment();          // 0x00431440 clears m_target / m_next, constructs m_value
    ~MusicAssignment();         // 0x00431460 deletes the rest of the chain
    void Append(MusicAssignment* link);  // 0x004314c0 links it after the last link
    // 0x004314f0 "name = expression" at the current token: 0 when it parsed, else 1
    int Load(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer);
    void Apply();               // 0x00431590 stores every link's value (as float) in its target
};
VALIDATE_SIZE(MusicAssignment, 0x14);

// An owned sub-object of the sections and aleatoric entries: a chain of assignments run by Trigger. Members are in
// src/music_section_item.cpp.
class MusicSectionItem {
public:
    MusicAssignment* m_first;   // +0x00 owned chain, or NULL

    MusicSectionItem();         // 0x00431340
    ~MusicSectionItem();        // 0x00431350 deletes the chain
    // 0x00431370 "{ assignment ... }": 0 when it parsed, else 1 (a link that fails to load is not deleted)
    int Load(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer);
    void Trigger();             // 0x00431430 applies the chain, if any
};
VALIDATE_SIZE(MusicSectionItem, 0x04);

class MusicUpdatable : public MusicVariableContainer {  // vtable 0x004647e4
public:
    float m_field1c;            // +0x1c  set to the start time by SetTime, FLT_MAX after Tick; nothing in these files reads it
    MusicSectionItem* m_itemA;  // +0x20  owned "Update" block
    MusicSectionItem* m_itemB;  // +0x24  owned "Initialise" block
    float m_field28;            // +0x28  UpdateRate: seconds between runs of the Update block (0 or less: every tick)
    float m_field2c;            // +0x2c  time the Update block is next due

    MusicUpdatable() : m_field1c(0), m_itemA(NULL), m_itemB(NULL), m_field28(0), m_field2c(0) {}  // inline in the derived constructors
    virtual ~MusicUpdatable();    // vtable +0x04 (scalar deleting inline), body 0x00436cd0
    void SetTime(float time);   // 0x00436d50 stores time in m_field2c and m_field1c
    void TriggerItemB();        // 0x00436f10 runs the Initialise block (the owned item at +0x24), if any
    void Tick(float now);       // 0x00436d60 runs the Update block when it is due
    // keyword loaders shared by the layer parsers (the current token is the keyword): 0 when it parsed, else the sub-parser's result
    int LoadUpdate(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer);      // 0x00436db0 "Update { ... }" replaces m_itemA
    int LoadUpdateRate(MusicTokenizer* tokenizer);  // 0x00436e50 "UpdateRate ( number )" into m_field28
    int LoadInitialise(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer);  // 0x00436e70 "Initialise { ... }" replaces m_itemB
};
VALIDATE_SIZE(MusicUpdatable, 0x30);
VALIDATE_OFFSET(MusicUpdatable, m_field1c, 0x1c);
VALIDATE_OFFSET(MusicUpdatable, m_itemA, 0x20);
VALIDATE_OFFSET(MusicUpdatable, m_itemB, 0x24);
VALIDATE_OFFSET(MusicUpdatable, m_field28, 0x28);
VALIDATE_OFFSET(MusicUpdatable, m_field2c, 0x2c);
