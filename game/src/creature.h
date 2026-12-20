// Creature: a living norn, grendel or ettin (Creatures2.exe). It is a Skeleton (the body: src/skeleton.h) that is also
// ChemicallyActive (organ 1 of its chemical loci), and adds the game-log register entry, the attention and decision
// tables, the vocabulary, the voice, the brain, the biochemistry and the bacteria. Members are in src/creature.cpp, whose
// header lists what the unnamed m_value... fields mean.
// The layout below is what the constructor 0x004112e0, the field initialisation 0x004110d0 and the destructor 0x004115e0
// show (CreateObject 0x0040e890 allocates 0x44f4 bytes).
#pragma once
#include "mfc_app.h"
#include "sfc_doc.h"
#include "layout_check.h"
#include "skeleton.h"
#include "chemically_active.h"
#include "creature_register.h"
#include "voice.h"
#include "bacterium.h"
#include "brain.h"

class CBiochemistry;
class Creature;

// +0x1aa0 one attention slot per genus index (40 of them; 0x004156a0 constructs one): the object (by handle) or place
// of that kind the creature knows about
struct CreatureSlot14 {
    int m_value00;     // +0x00 0
    BYTE m_value04;    // +0x04 0xff
    BYTE m_value05;    // +0x05 0
    BYTE m_pad06[2];
    int m_value08;     // +0x08 -1
    int m_value0c;     // +0x0c -1
    BYTE m_value10;    // +0x10 1
    BYTE m_value11;    // +0x11 0
    BYTE m_pad12[2];
    CreatureSlot14();  // (class 142) 0x004156a0 the values above
};
// +0x1dc4 a word of the creature's vocabulary (86 of them; 0x0040f4d0 constructs one: both strings empty, strength 0)
struct CreatureEntry38 {
    char m_word[0x19];    // +0x00 the word as taught
    char m_spoken[0x1b];  // +0x19 the creature's own pronunciation of it
    int m_strength;       // +0x34 how well it is known (0 .. 255)
    CreatureEntry38();    // (class 142) 0x0040f4d0 both strings empty, strength 0
    // (class 143) 0x0040f4e0 word copied as taught and as spoken, strength RandomRange(0x15) + 30
    void SetWord(const char* word);
};
// the source of a stimulus: who it came from (0x14 bytes)
struct StimulusSource {
    DWORD m_handle;    // +0x00 0 at first
    int m_genus;       // +0x04 -1 at first: GetGenusIndex, the attention slot it goes to
    DWORD m_hidden;    // +0x08 1 at first: the object's m_flags & 0x10 (the creature attends to its place, not to it)
    int m_x;           // +0x0c -1 at first: Slota0
    int m_y;           // +0x10 -1 at first: Slota4
    StimulusSource();                         // 0x00430db0 (src/stimulus_source.cpp)
    explicit StimulusSource(Object* object);  // 0x00430dd0 nothing for NULL
};
// a stimulus (0x24 bytes, src/stimulus.cpp): the creature's 46 (+0x3b40) are copies of the templates 0x00470b60; queued
// stimuli wait in a ring of 40 (src/stimulus_queue.cpp)
struct Stimulus;
Stimulus* __cdecl NextQueuedStimulus();  // 0x004310b0 the oldest queued stimulus (the tail advances), NULL when none
struct Stimulus {
    StimulusSource m_source;  // +0x00
    Creature* m_creature;     // +0x14
    BYTE m_significance;      // +0x18 to the brain's lobe 2 (the attention slot's cell)
    BYTE m_input;             // +0x19 the sensory cell (lobe 5) when 32 or below
    BYTE m_intensity;         // +0x1a its value
    BYTE m_flags;             // +0x1b 1 scaled by the strength, 2 the strength added to m_input, 4 felt asleep (halved)
    BYTE m_chemicals[4];      // +0x1c the chemicals it releases
    BYTE m_amounts[4];        // +0x20 their amounts

    Stimulus() {}             // the source as StimulusSource() (the dynamic initializer of the ring, 0x00430e30)
    // 0x00430e50 the start-up templates: the source from the object (filled in twice), the creature, the bytes; the
    // chemicals and amounts come in pairs
    Stimulus(Object* source, Creature* creature, BYTE significance, BYTE input, BYTE intensity, BYTE flags, BYTE chemical0,
             BYTE amount0, BYTE chemical1, BYTE amount1, BYTE chemical2, BYTE amount2, BYTE chemical3, BYTE amount3);
    Stimulus& operator=(const Stimulus& other);  // 0x004310e0 (nothing for itself)
    // 0x00430f00 a creature (family 4) receiver: unless the ring is full, this stimulus gets the source (StimulusSource of
    // source) and m_creature = receiver, and a copy is queued
    void Send(Object* source, Object* receiver);
    void SendInSight(Object* source);   // 0x00430f80 Send to every creature of g_creatures but source that CanSeeObject it
    void SendInView(Object* source);    // 0x00430fd0 Send to every creature but source whose CanSee(source, -1) holds
    void SendTouching(Object* source);  // 0x00431020 Send to every creature but source that carries it or meets its bound
};
extern Stimulus g_stimulusRing[40];   // 0x0047f0a8 the queued stimuli
extern Stimulus* g_stimulusHead;      // 0x00472198 where the next one is written (0x0047f0a8 at first)
extern Stimulus* g_stimulusTail;      // 0x0047219c the next one read; == head: empty
// 0x004311f0 in object.h: ApplyStimulus(source, creature, stimulus) sends the creature's own stimulus (below 46)
// 0x00431220 / 0x00431280 / 0x004312e0 the stimulus (below 46) of every creature that CanSeeObject the source / whose
// CanSee(source, -1) holds / whose IsTouching(source) holds, sent to that creature (no check for the source itself)
void __cdecl ApplyStimulusInSight(Object* source, int stimulus);
void __cdecl ApplyStimulusInView(Object* source, int stimulus);
void __cdecl ApplyStimulusTouching(Object* source, int stimulus);

// (class 129) 0x004128e0 the expression (1 .. 5, 0 none) whose weighted drives score highest
int __cdecl ChooseExpression(const BYTE* drives);
// 0x0045c000 tells the automation clients (the open kits) of an event (src/kits.cpp): kind, event, value, extra packed into one DWORD
void __cdecl NotifyClients(UINT kind, UINT event, BYTE value, BYTE extra);
// 0x0045c120 (src/kits.cpp) the event and its data to one open kit
bool __cdecl NotifyKit(int kit, UINT kind, UINT event, BYTE value, BYTE extra, DWORD data);
// 0x0045bd50 (src/kits.cpp) opens kit `kit`, or (file non-NULL) launches file from the main directory
BOOL __cdecl OpenKit(LPCSTR file, int unused, int kit);
extern int g_instinctsProcessed;  // 0x00475c40 the instincts processed so far (all creatures; Creature::Step412770)
// 0x00470b60 the stimulus templates the creature copies (globals the start-up code fills; their module is not reconstructed)
extern Stimulus* g_stimulusTemplates[46];
extern const BYTE g_roomTypeSenses[4];  // 0x00465a48 sense 11 by the type of the room under the head
// 0x00470dd8 the baby words a hatched creature starts with: per genus (norn, grendel, ettin) 4 choices of 6 words (the
// verbs, the nouns, the drives, the four after the drives, the adjectives, the creature's own name)
extern const char* const g_babyWords[3][4][6];

class Creature : public Skeleton, public ChemicallyActive {  // vtable 0x004638f0 (and 0x004638e8 for ChemicallyActive),
                                                            // CRuntimeClass 0x00470b40, size 0x44f4
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();  // (class 140) 0x0040e890 new Creature
    static const CRuntimeClass classCreature;  // 0x00470b40 (schema 0x80000002; its _GetBaseClass is folded with Skeleton's GetRuntimeClass)
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, (class 140) 0x0040e8f0
    Creature();  // (class 142) 0x004112e0 the bases and members (the slots, the vocabulary, the stimuli's sources, the voice, the
                 // bacterium), the vtables, Init(FALSE)
    // (class 144) 0x00417390 a hatched creature: Skeleton(moniker), the members; sex 0 picks one (the rarer of the live norns'
    // sexes is likelier, random when there are none), Init(TRUE), a new biochemistry and brain, m_value14 2, Develop, the
    // parents' names from the game log, InitRegister, UpdateLimits, Slot70 to the default place, InitVocabulary, a
    // biochemistry update, UpdateSenses, m_value44d4 1, the creature menu rebuilt
    Creature(DWORD moniker, int sex);
    // (class 141) vtable +0x04 (scalar deleting 0x00411570, compiler generated), body 0x004115e0: the brain, the biochemistry
    // and the first m_objectCount objects deleted, Unregister; then the members (the bacterium, the voice, the register) and
    // ~Skeleton
    virtual ~Creature();
    // (class 145) vtable +0x08 0x0040f9c0 Skeleton::Serialize, then: the vocabulary (word, spoken, strength; loading through
    // the word lists 0x71 -> 0x74 when the doc's +0xec is set), the slots' m_value08 / m_value0c, the stimuli (loading 36 of
    // them unless the schema m_value1e0 is 2), the brain and biochemistry (loading: the brain gets the biochemistry, its loci
    // resolved), the fields, the senses and drives (loading: schema 2 only), the instincts, the associations, the three
    // objects, m_value4418 / 441c (loading: schema 2 only), m_value1dc0, the voice; then the register
    virtual void Serialize(CArchive& ar);

    // +0x1930 the ChemicallyActive base (organ 1 of the loci)
    CCreatureRegister m_register;      // +0x1934
    int m_value1a94;                   // +0x1a94 0 at first
    BYTE m_bytes1a98[4];               // +0x1a98
    BYTE m_value1a9c;                  // +0x1a9c 0 at first
    BYTE m_value1a9d;                  // +0x1a9d 0 at first
    BYTE m_value1a9e;                  // +0x1a9e 0xff at first
    BYTE m_pad1a9f;
    CreatureSlot14 m_slots[40];        // +0x1aa0
    int m_value1dc0;                   // +0x1dc0 0 at first
    CreatureEntry38 m_entries[86];     // +0x1dc4
    int m_pendingObject;               // +0x3094 -1 at first (none): an instruction waiting for its object (Instruct)
    int m_pendingVerb;                 // +0x3098
    BYTE m_pendingStrength;            // +0x309c
    BYTE m_pendingDelay;               // +0x309d 5 when queued
    BYTE m_pad309e[2];
    int m_associations[40][17];        // +0x30a0 per attention slot, the chemicals 0x23 .. 0x33 its stimuli released (averaged)
    Stimulus m_stimuli[46];            // +0x3b40 copies of the templates 0x00470b60 at first
    Voice m_voice;                     // +0x41b8
    Object* m_object440c;              // +0x440c 0 at first; killed with the creature (sent event 0 first)
    Object* m_object4410;              // +0x4410 0 at first; killed with the creature
    Object* m_object4414;              // +0x4414 0 at first; killed with the creature
    int m_value4418;                   // +0x4418 0 at first
    int m_value441c;                   // +0x441c 0 at first
    CBrain* m_brain;                   // +0x4420 organ 0 of the loci (deleted with the creature)
    CBiochemistry* m_biochemistry;     // +0x4424 (deleted with the creature)
    int m_value4428;                   // +0x4428 0 at first
    BYTE m_senses[0x446e - 0x442c];    // +0x442c the sense inputs (UpdateSenses): 0 / 1 m_value44dc / m_value44e0 set, 4 / 5
                                       // cold / hot, 6 light, 7 crowding, 8 radiation, 9 time of day, 10 season, 11 the room
                                       // type under the head, 12 / 13 wind; 0x0e + stage: grow up, 0x1d tiredness, 0x21 die
    BYTE m_drives[17];                 // +0x446e the drive levels (Hear08 names the strongest)
    BYTE m_value447f;                  // +0x447f
    CObject* m_objects[20];            // +0x4480 the first m_objectCount are deleted with the creature
    int m_objectCount;                 // +0x44d0 0 at first
    int m_value44d4;                   // +0x44d4 0 at first; non-zero while instincts are processed (the creature is held still)
    BYTE m_lifeStage;                  // +0x44d8 0 (newborn) .. 7, raised as the creature ages
    BYTE m_value44d9;                  // +0x44d9 the sex: 1 male, 2 female (the hatch passes it to the genome)
    BYTE m_pad44da[2];
    int m_value44dc;                   // +0x44dc 0 at first; fertile: its own moniker (UpdateSenses), used by Mate / Conceive
    int m_value44e0;                   // +0x44e0 0 at first; pregnant: the unborn child's genome moniker
    BYTE m_value44e4;                  // +0x44e4 0 at first; 0xff once dead (Die)
    BYTE m_pad44e5[3];
    CBacterium m_bacterium;            // +0x44e8

    // the message handlers (class 119): nothing while m_value44e4 is set (but Handle34 / Handle38); the sender found by its handle
    // (message[0]) gets the event SendEvent(event, from, TRUE, 0, 0)
    virtual void Handle14(void* message);   // +0x14 0x00412f20 event 1
    virtual void Handle18(void* message);   // +0x18 0x00412f60 event 2
    virtual void Handle1c(void* message);   // +0x1c 0x00412fa0 event 0
    // (class 122) +0x20 0x00413020 taken by the sender: a vehicle (flag 8) carries it (its plane and limits, inside them);
    // from the hand: picked up (AttachToPointer, event 4) when the app's +200 is set or in a type 2 room not carried, else
    // a norn is selected
    virtual void Handle20(void* message);
    // (class 122) +0x24 0x00413240 put down: carried by the hand, in a room that allows it (IsValue54cSet or the app's +200, and
    // its m_value568): Slot5c(the sender), message 4 to the hand; else the hand's 'lcxe' sound. Not carried: off its vehicle
    virtual void Handle24(void* message);
    virtual void Handle28(void* message);   // +0x28 0x00412fe0 event 3
    // +0x2c 0x004135e0 the sender's words are heard: the pointer's m_text, a creature's vocabulary entry message[3]
    virtual void Handle2c(void* message);
    // +0x30 0x00413650 a word is learnt: a blackboard's (classifier ids 0x0303) current word and its id, a creature's entry
    // message[3] with that id
    virtual void Handle30(void* message);
    virtual void Handle34(void* message);   // +0x34 0x004136d0 event 10
    virtual void Handle38(void* message);   // +0x38 0x00413700 event 11
    // (class 123) 0x00414090 each word of the text (spaces split it) looked up in the vocabulary (taught or spoken form): 16
    // the creature's name, 17 .. 55 objects, the others verbs; unknown words are learnt as the carried object's name (or from
    // the hand as the creature's name); a stimulus (9 nothing known, 10 from the hand, 11 from a creature); the verbs 8 / 9 /
    // 0x49 .. 0x4c act at once; then Instruct(object, verb, strengths scaled by the words' strengths)
    void Hear(Object* from, const char* text);
    // (class 124) 0x004156c0 the stimulus template's source is the object (StimulusSource), then React(a copy, strength)
    void Stimulate(Object* from, int stimulus, int strength);
    void StimulateGenus(int genus, int stimulus, int strength);  // 0x00415720 the template's source genus set, React
    // 0x00415760 nothing while m_value44e4; scaled / shifted by the strength (m_flags 1 / 2); asleep (m_value352 / m_value354)
    // only flag 4, halved; the attention slot of the source's genus (its handle, or its place when hidden; the input and
    // intensity), the brain's lobe 2 (significance) and lobe 5 (the input, for the carried object or nothing); the chemicals
    // added to the biochemistry (at most 255); for another object the slot's associations with 0x23 .. 0x33 averaged
    void React(Stimulus stimulus, int strength);
    // (class 125) 0x00414480 nothing while m_value44e4; the brain's lobe 4 (object) when the creature attends to it; the verb to
    // lobe 3, unless the object is not the carried one (none: not 0), then it waits (m_pendingObject, delay 5)
    void Instruct(int object, int verb, int objectStrength, int verbStrength);
    // (class 126) 0x00416740 the object takes the attention slot of its genus (its place and handle) unless the slot already
    // holds it or the slot's attention (the brain's lobe 7 cell) is above the threshold (lobe 7 cell 1, else m_value1dc0)
    BOOL Attend(Object* object);
    void AppendName(char* text);              // 0x00414770 its own spoken name and a space appended
    void SayTimed(const char* text, int* delay);  // 0x004153f0 Say with the voice's duration: the bubble lasts it + 5
    void Hear08();       // 0x00414a00 verb 8 heard: says how the creature feels (class 127)
    // (class 125) 0x00414550 verb 0x4b heard: of the live objects on the hand's side of the creature, within m_value1e8 and seeing
    // the creature, the one nearest the hand's x (under 150, else the hand's genus) is attended (Attend; m_value1dc0 at least the
    // brain's lobe 7 cell 1 output; lobe 7 cell (the hand's genus) state 0); its genus
    int Hear4b();
    // (class 126) 0x004147d0 verb 0x4c heard (what are you doing): its action's word (g_actionWords by m_value1a9c), 1 in 3 its
    // name first, for an action on an object 1 in 2 the carried object's word; said (and messages 7 to the creatures in sight)
    void Hear4c();
    // (class 138) ChemicallyActive vtable (0x004638e8) +0x00, 0x00411bc0 the locus of the creature's own organs: receptors (type 0)
    // in the senses (tissue 0 the grow-up senses, 1 0x15.., 2 0x1d.., 3 die, 4 0x22 + 2 * locus below 8, else 0x2a + locus) and
    // drives (5); emitters in m_value1928 (0), the senses (1, 2, 4: 2 + locus, 10 / 11 m_value1929 / 192a, 12 / 13), m_value44e4
    // (3), the drives (5); otherwise an error text (built, not shown) and s_invalidLocus
    virtual BYTE* GetLocusAddress(int type, BYTE tissue, BYTE locus);
    static BYTE s_invalidLocus;  // 0x00475500 what GetLocusAddress returns for a locus that does not exist
    // (class 120) 0x00413980 nothing while m_value352 / m_value354 / m_value44e4; the word heard again: strength + 60 (at
    // most 255; from 80 the pronunciation is improved, from 160 it is the word itself), another word: strength - 45 (at least
    // 0), and at 0 the new word replaces it (baby talk, strength 60); said when the strength changed, to the hand, or 1 in 6;
    // from the hand: the brain's lobe 2 cell id - 16 gets 30
    void LearnWord(const char* word, int id, Object* from);
    // 0x00413b40 the baby-talk pronunciation: the word up to its first vowel group and a consonant (or its first consonants
    // and a vowel), doubled when short; empty: Pronounce
    void BabyTalk(int id);
    // 0x00413cd0 the pronunciation is the word with the first sound change of g_soundChanges that applies
    void Pronounce(int id);
    // 0x00415480 the voice says the text (when sounds are on: g_app + 0xc4) and a speech bubble shows it
    void Say(const char* text);

    // overrides and helpers (class 121)
    virtual void Drop();                     // +0x40 0x004177f0 Object::Drop, Update(FALSE), the view redrawn
    virtual void Kill();                     // +0x4c 0x00418b30 Object::Kill, its messages dropped, deselected, its objects killed, Unregister
    // (class 122) +0x5c 0x004133d0 dropped by object: onto an object under it (flag 8: message 4) or the floor (FindFloorTop,
    // its plane, UpdateLimits, AddToUpdateList, the view's scroll velocity); event 5
    virtual void Slot5c(Object* object);
    // (class 122) +0x84 0x004134a0 the room's m_value568 != 0; in a type 1 room over a floor it may pass (permeability below
    // m_value1e4) *top is the floor - 1
    virtual BOOL FindFloorTop(int* top);
    virtual BOOL RefersTo(Object* object);   // +0x54 0x00418470 m_object440c / Skeleton's / m_object4410 / an attention slot
    virtual void Forget(Object* object);     // +0x58 0x00418bd0 Skeleton::Forget, the slots and objects holding it cleared
    virtual void UpdateLimits();             // +0x88 0x00418e40 Object::UpdateLimits, m_point258 / m_room260; a norn marks its room
    // (class 128) +0x98 0x004129a0 the part of the creature at the point: 0x7fffffff while m_value214 counts down; with the
    // pointer's m_value24c clear 0 / 2 for limbs 0 / 1, 2 for limb 2, else -1; with it set 11 / 10 for the left / right of
    // the bound (the middle quarter excluded)
    virtual int Slot98(int x, int y);
    // (class 128) +0x9c 0x00412b30 message 1: the centre of the body, else limb chain 0's point
    virtual void Slot9c(int* x, int* y, int message);
    // (class 128) +0xe8 0x00412c90 never from a vehicle (m_value2c 0x302); Object::CanSee, then overlapping bounds, else
    // the facing (m_bodyPlane 2: the other is not left of the head, 3: not right of it; the x's shifted by half the world)
    virtual BOOL CanSee(Object* other, int range);
    // (class 129) 0x00412830 the eyes (m_value351) open unless asleep / dead or RandomRange(0x22 - drive 6 / 8) is 0
    void Blink();
    // (class 129) 0x004128a0 a new expression (ChooseExpression) goes through the neutral face (0) first
    void UpdateExpression();
    // (class 129) 0x00412bb0 never itself; MapData::CanSee from the centre to the pointer's Slota0 / Slota4 or the
    // other's centre, with m_value1e4 / m_value1e8
    BOOL CanSeeObject(Object* other);
    // 0x00412e90 (this creature is not used) some creature of g_creatures other than the object is carried by it (the
    // object's m_flags bit 8 and the creature's m_value2c) or has a bound meeting the object's (IntersectRect)
    BOOL IsTouching(Object* object);
    // (class 130) +0xd8 0x00411f70 the tick: Object::UpdateSound, follow the pointer (m_value14 1), StepGait; alive: Blink,
    // MoveCarried, ++m_value1a94; dead: the three attached objects killed (m_object440c sent event 0 first); then the
    // attached objects follow the head (Slot78) on the head's plane (SetPlane)
    virtual void UpdateSound();
    // (class 131) 0x00416aa0 nothing while m_value44e4 or outside a room; m_value44dc (asleep) set to m_value218 above
    // tiredness 0xa0, cleared below 0x50; the room's heat, light, radiation and wind, the crowding of the visible creatures
    // of g_creatureList within m_value1e8, time and season; a set grow-up sense ages the creature (log, NotifyClients(2, 9),
    // Develop, or Die at stage 7); the die sense kills it
    void UpdateSenses();
    // (class 132) +0xdc 0x004123f0 the senses tick: the room under the head centre; alive: UpdateExpression, senses 2 (0xff) / 3
    // (m_value352 set), m_value1928 0, m_value1dc0 * 6 / 7 (unsigned), UpdateSenses; in a room of type 2 (m_value14 not 3,
    // m_value354 0) a bubble SimpleObject ('bubs' backing, plane of the head) becomes m_object4414 (event 1); out of such a
    // room (or dead) m_object4414 is killed
    virtual void Slotdc();
    // (class 134) 0x004176d0 the genome of the life stage (m_value218, sex m_value44d9): the brain set up when newborn, the
    // skeleton, the biochemistry, the brain's loci, the stimulus genes; the voice by genus (and sex for norns)
    void Develop();
    // (class 135) 0x00411850 genes 2.0 the stimuli (index 0 .. 45, then significance, input, intensity, flags and four
    // chemical / amount pairs), 2.3 the poses (15 characters of '?!X0123456789', others 'X'), 2.4 the gaits (up to 8 pose
    // numbers as 3 digits, a 0 ends, then 'R'), 2.5 the instincts (new CInstinct while fewer than 20 objects)
    void ExpressGenes(CGenome* genome);
    // (class 139) 0x004180a0 the genome (and, with m_value44e0, the genome of that moniker: gender 1, stage 0) written to the
    // archive as new CGenome objects, each deleted after
    void WriteGenomes(CArchive& ar);
    // (class 241) 0x00417d10 the genome read back from an exported creature's archive: a new file id (moniker m_value218 and
    // the register's) when another creature has the moniker, saved, expressed and deleted; with m_value44e0 the second genome the
    // same (a new id when any creature has it); then placed (0x1324, 0x31c), selected, the menu rebuilt, SaveImported, and a norn
    // scores Increment3
    void ReadGenomes(CArchive& ar);
    // once-a-tick work SFCDoc's tick helpers run on the creatures whose m_value1f5 bit 0 is set (declared only)
    // 0x004126c0 (UpdateCreatures1: every second creature) unless instincts are being processed (m_value44d4): nothing while
    // m_value44e4; on odd ticks (m_value4428) the decision cell of the action (lobe 6, m_value1a9c) gets m_value1a9d * 2, the
    // brain ticks (Update; FALSE: unconscious) and, still alive, counts m_value32f8; a change of consciousness is SetUnconscious,
    // and a conscious creature runs Step416810; then the biochemistry ticks (Update(m_value4428)). Then m_value4428 counts on
    // (not while m_value44e4)
    void Step4126c0();
    // 0x004179a0 a change of m_value354: knocked out, the creature first wakes (SetAsleep(FALSE) when m_value352), takes its
    // bound, gets a 'star' SimpleObject (m_object4410, event 1) over the head frame's centre, lets go (m_carried 0, its
    // macros released) and takes pose 0x3a (Slotc8); coming to, the stars are killed
    void SetUnconscious(BOOL unconscious);
    // 0x00417810 a change of m_value352: falling asleep, a knocked-out creature first comes to (SetUnconscious(FALSE)) and gets
    // a 'zzzz' SimpleObject (m_object440c) at its corner above the head (event 2 for genus 2, else 1); waking, it is sent
    // event 0 and killed
    void SetAsleep(BOOL asleep);
    // 0x00410db0 (the "name" macro command) the register's name and vocabulary entry 16 (strength 255) become name; the game
    // log and the creature menu are updated; for the macros' target the clients hear (2, 7) and the eye view retargets
    void SetName(const char* name);
    // 0x00410e80 the register read from a record (ParseRecord); its name becomes vocabulary entry 16 (strength 255), the
    // creature menu is rebuilt; for the macros' target also the game log, the clients (2, 7), the eye view and the title
    void SetRecord(const char* record);
    // (class 244) 0x00416810 (Step4126c0) unless instincts are processed (m_value44d4), knocked out, m_value1f5 bit 1 or an
    // instinct pending (m_value1a9e not negative): the eight instinct pairs of m_senses[0x22 ..] (level, delay) count down or
    // compete (level above a random 0 .. 255); the strongest, awake and conscious and new, becomes m_value1a9e and fires its
    // script (event 0x40 + it; fired: done). Then the most active lobe 6 cell among the actions g_actionKinds allows (hands
    // empty / carrying); a change of action resets the old cell, wakes, PerformAction, 1 in 6 says what it does (Hear4c, when a
    // random 0 .. 255 beats drive 16) or how it feels (Hear08), and the new cell's output gains 10
    void Step416810();
    // 0x00412dd0 how near the object's point (its Slot9c) is: 0 when it cannot see this creature (CanSee within m_value1e8 * 4),
    // 2 when it is within 0x36 (x by WorldDeltaX, y) of limb chain 3's or 4's point (the hands), else 1
    int GetProximity(Object* object);
    // 0x00412620 (SubPhase44e400) the bacteria affect the biochemistry; Step416fc0 while awake and free (no m_value44e4,
    // m_value354, m_value2c or instinct work m_value44d4); then the threat (m_value1f4) from drive 11 by genus: 1 the drive,
    // 2 half of it + 0x80, 3 half of it
    void Step412620();
    // 0x00418ca0 the music's mood from the drives (0 when dead): 1 - (the weighted drives - their least) / their range
    float GetMusicMood();
    // 0x00418d20 the music's threat: the mean m_value1f4 (/ 255) of the live objects that can see the creature and have one
    float GetMusicThreat();
    // 0x00412770 (UpdateCreatures2) the instincts: with m_value44d4 set, the first of m_objects (a CInstinct) is processed
    // against the brain; when done (Process 1) it is deleted, the others move up and g_instinctsProcessed counts it; the
    // last one clears m_value44d4, otherwise a creature past birth (m_lifeStage) counts m_value44d4 down. No instincts
    // left: m_value44d4 cleared
    void Step412770();
    // (class 245) 0x00416fc0 (Step412620) what to approach: the drives weighted (g_driveApproachWeights / 256; the strength
    // scale a quarter of a weight above it, from 10), each known slot (1 .. 39 with an x) scored by its associations; the best
    // (above 0): a place the head can see (g_map->CanSee) is forgotten; an object not carried gains lobe 2
    // output; a place gets the best of 12 approach ways (g_approachTable rows by the situation) instructed
    void Step416fc0();
    // 0x00415e30 (TickPhase44e310) nothing while dead or unconscious: the object carried (gone: m_carried 0) gives lobe 5 cell
    // 13 (its m_value34 set: 255) and, held within 0x80 of m_carryX, cell 12 (255 - 2 * distance); a bump (m_value344, cleared)
    // stimulates 7 unless something holds the creature; in the update list, falling at least m_value1f8 * (100 - the
    // y rebound factor, room type 2 only) / 100 stimulates 0x26 by |velocity.y| (at most 255); a landing (m_value348, cleared)
    // stimulates 0x27 by m_value34c - m_value1f8 (0 .. 255) and clears m_value34c; then the drives go to lobe 1's outputs
    void Step415e30();
    // (class 247) 0x00416010 (TickPhase44e340, then Step415a20 and Step415d00) nothing while m_value44e4. Unless asleep and
    // unconscious: AttendDropped; each attended slot (1 .. 39): a gone object is forgotten (handle 0), a seen one that moved
    // stimulates (5 nearer / 6 further, by half its sideways move, at most 255) or, moving more up or down, gets lobe 2 output
    // (a sixth of the move); its place noted (Slota0 / Slota4). The live objects of g_objects it can see are noticed
    // (Stimulate 8 by Notice) into an empty genus slot, or over another unnoticed one not carried (lobe 7 state cleared);
    // the attended ones coming into sight are noticed again (a third) and those out of sight unmarked (m_value10). Outside a
    // vehicle (m_value14 not 3) the lifts on either side (FindLiftDistance) stimulate genus 10 (0x24 nearer, 0x25 further:
    // (300 - distance)^2 * speed / 90000, speed in three quarters of Slota8). Then a creature carried sets lobe 5 cells 15 /
    // 17 parent / 18 child / 16 sibling / 19 same kind other sex; the edge faced (m_bodyPlane 2 right / 3 left) within 0x80
    // without a wall (or floor slope above 200) sets cell 3 to (0x7f - distance) * 2; m_value2c sets cell 4 to 0x7f
    void Step416010();
    // (class 246) 0x00415a20 (Step416010 / ForgetObject) nothing while dead or unconscious; m_pendingDelay counts down; the
    // slot (1 .. 39 holding an object) whose attention cell (lobe 7 state, unsigned) beats slot 0's and the others becomes the
    // attended object (m_carried) when it changes: m_carryPlane 0, MoveCarried, ClearBrainStates, lobe 5 output of the slot's
    // m_value04 (32 or below, value m_value05 signed), lobe 2 output + 30, PerformAction(0), lobe 6 cells' m_value0e by
    // g_actionKinds (0 allowed); a pending instruction for its genus (delay left) gives lobe 3 output (verb, strength) and is
    // done; else a hardly known word (strength below 160) 1 in 5 gets lobe 2 + 30 and the question "<entry 76> dat? / dis?"
    // (1 in 2). Every slot's m_value04 ends 0xff
    void Step415a20();
    // 0x00415d00 nothing while m_value44e4; each attention slot but 0 holding an object that is found and out of sight
    // (GetProximity 0) is emptied (handle 0, m_value10 0, lobe 7 state 0; genus 1 first raises m_value1dc0 to the attention
    // threshold, lobe 7 cell 1, unsigned)
    void Step415d00();
    // 0x004166f0 (Step416010) the object last let go by the hand (g_object4805b8), when not already in its genus' attention
    // slot, is attended (Attend) if the creature can see it (CanSee, any range)
    void AttendDropped();
    // (class 139) 0x004182c0 counts[0 .. 13] the gene counts of 14 gene types, counts[14] the sum of the 2.6 genes' second value
    void CountGenes(int* counts);
    // (class 133) 0x00417b60 nothing when dead already; ReleaseAttachments, event 0x48, dead (m_value44e4 0xff), eyes shut; the
    // register: dead (m_state 1), the time (m_time48), the 256 chemical concentrations, then the game log (exceptions reported);
    // the creature menu and bar; the macros' target: the eye view closed (its position saved), NotifyClients(2, 8)
    void Die();
    // 0x00418190 the next life stage (below 7): logged (exceptions reported), NotifyClients(2, 9), then Develop (Die at 7)
    void AgeUp();
    // 0x00415980 (menu 0x80ea) 0xff into nine fixed associations and chemical 0x2d (column 10) of every attention slot
    void SetInstantGoal();
    // 0x00410fd0 the decision lobe's (6) cell of the current action (m_value1a9c, signed) set to 0 (the "touc" macro
    // command when Slotf4 gives -1)
    void ClearDecision();
    // 0x00410f80 the gait of the strongest gait drive (m_senses[0x32 + n]) among the gaits that are set (the first on a tie,
    // gait 0 when every drive is 0), played with SetGait
    void ChooseGait();
    BYTE GetChemical72();                    // 0x00418e30 m_biochemistry->m_chemicals[72].concentration
    // (class 248) 0x004184c0 (FUN_00426d50, the kit's creature information) appended to text, '|' separated: the register's
    // name, its m_value04 (%u), the sex (1 male, else 2), the age h:mm (m_value1a94 / 36000, / 600 % 60), pregnancy (male:
    // string 0xef30 "N/A", none: 0xef2f "No", else the stage 1 .. 8 by chemical 108 above (stage - 1) * 32; none: the minutes'
    // digits again), chemical 72 and '%', health (dead: 0xef2d "Dead"; else 0xef2c "Healthy", 0x8d "Starving" when chemical 72
    // is below 25, 0xef2b "Sick" when one of chemicals 248 .. 255 / 234 .. 239 is above 50), g_map->RoomIndexAt(m_x, m_y),
    // m_x, m_y; the length of text returned
    int AppendStatus(char* text);
    // (class 133) 0x00417ca0 the three attached objects killed (m_object440c sent event 0 first), DropAll, m_value44d4 0,
    // ReleaseMacrosOf
    void ReleaseAttachments();
    // (class 136) +0x8c 0x00417f10 exported: the live objects referring to it (m_value2c) get Slot5c(this); dropped by the
    // hand (m_value14 1: PickUp), off the update list, unselected (the macros' target), its rooms cleared, ReleaseAttachments; the
    // register exported (m_state 2) and logged (exceptions reported); a norn counts in the score (counter 4)
    virtual void Slot8c();
    // 0x00410ff0 every live object of g_objects held by this creature (its m_value2c) is told to drop (message 5, no delay);
    // a NULL entry ends the walk; none dropped: stimulus 0 at 255 from itself
    void DropAll();
    virtual int Slotf4(BOOL low);            // +0xf4 0x00411530 Skeleton::Slotf4 when the carried object is within 55
    BOOL IsNorn();                           // 0x00418c30 genus 1 (or the doc's +0x1e0 set)
    BOOL IsUnborn();                         // 0x00418c70 m_value44d4 and m_objectCount set, life stage 0
    // 0x00413e20 (menu 0x8009; Ghidra splits off the tail at 0x00413f00 / 0x00414041) the '|' separated object names of the
    // document fill vocabulary entries 0 .. 85 (at most 24 characters each, strength 255); entry 16 gets a random name (15
    // for m_value44d9 1, else 2; strength 255); a newborn ages to stage 1 (logged, NotifyClients(2, 9), Develop); then
    // m_value44d4 8 and "WAIT FOR INSTINCTS!" is said
    void LearnAllWords();
    // 0x00418270 kit 3 opened when it is not (OpenKit), then, if it is open now, m_value218 sent to it (NotifyKit(3, 1, 4))
    void SendToKit();
    // (class 137) 0x004110d0 the fields at first: no brain / biochemistry / attachments, classifier (4, 0, 0, 0), m_flags | 2,
    // no pending instruction, the stimulus templates, the senses (2 0xff, 6 / 0x1f / 0x20 0x7f, 11 the room type 1 sense), the
    // drives and the associations cleared, then Register; hatched (1 from the hatch, 0 from the default constructor) is unused
    void Init(BOOL hatched);
    void Register();                         // (class 137) 0x00410d10 appended to g_creatures
    // (class 143) 0x004116d0 the register of a hatched creature: name (string 0x18fc), moniker m_value218, mother / father
    // (m_value21c / m_text224, m_value220 / m_text228), "The birthplace", alive, sex by m_value44d9 (1 M else F), the genus
    // (1 .. 3), then saved to the game log as born (the doc's +0x1f0)
    void InitRegister();
    // (class 143) 0x00413730 the starting vocabulary: each entry of the groups 0 .. 15, 16 .. 55, 56 .. 72, 73 .. 76, 78 .. 81
    // gets a random one of the genus' 4 baby words of its column (0 .. 4), then entry 16 (the creature itself) column 5
    void InitVocabulary();
    void Unregister();                       // 0x00410d30 out of g_creatures and g_creatureList, the creature menu rebuilt
    void AttachToPointer();                  // 0x00413390 picked up by the hand: off the update list, m_value14 1, plane 9999
    void FollowPointerPosition();            // 0x00413560 the view's pointer mode cleared (message 5 to itself), moved to the hand

    ChemicallyActive* LociBase() { return static_cast<ChemicallyActive*>(this); }
    // 0x00415d90 when the object's genus slot holds it: for genus 1 m_value1dc0 raised to the attention threshold (lobe 7
    // cell 1, unsigned), the slot emptied (place -1, -1, handle 0), lobe 7 state and lobe 2 output of the genus cleared,
    // then Step415a20
    void ForgetObject(class Object* object);
    // 0x004159d0 every state of the decision lobe (6, 16 cells), lobe 5 (32 cells) and lobe 2 (40 cells) set to 0, in that order
    void ClearBrainStates();
    // 0x004167d0 the object's genus slot noticed: the first time (m_value11 0) it is marked and 180 returned, else 80
    int Notice(class Object* object);
    // 0x004153b0 vocabulary entry `word` said in the creature's own pronunciation (SayTimed), then message 6 (param1 the word,
    // delay the speech's duration) to the creatures in sight (PostToCreaturesInSight)
    void SayWord(int word);
    // 0x00416e40 (the "mate" macro command) the object carried (m_carried, by handle; forgotten when gone) is of the same family
    // and genus and species 2 (event 0): it conceives (Conceive) with this creature's moniker (m_value44dc) and its m_senses[0x1f] /
    // [0x20], and m_value44dc is cleared
    void Mate();
    // 0x00415500 (Step415a20 / Step416810) the creature does action `action` (the decision): with an object carried (by
    // handle; forgotten when gone) and a vehicle (m_value2c, a CompoundObject other than it) with a creature-usable
    // function of message 2, a positive action sends the vehicle message 2; m_value1a9c = action, m_value1a9e = 0xff; the
    // carried object's script (its classifier unless a creature, event action + 0x10) fired by the creature, else its own
    // (event action + 0x20); neither: the brain's decision lobe (6) cell `action` set to 0
    void PerformAction(int action);
    // 0x00416f40 with a moniker of its own (m_value44dc), a father (dadId) and no conception yet (m_value44e0), a random 0..255 below
    // m_senses[0x1e] makes m_value44e0 = CGenome::Breed(m_value44dc, dadId, m_senses[0x1f], m_senses[0x20], dadScale, dadAge)
    void Conceive(DWORD dadId, UINT dadScale, UINT dadAge);
};
VALIDATE_OFFSET(Creature, m_register, 0x1934);
VALIDATE_OFFSET(Creature, m_slots, 0x1aa0);
VALIDATE_OFFSET(Creature, m_entries, 0x1dc4);
VALIDATE_OFFSET(Creature, m_associations, 0x30a0);
VALIDATE_OFFSET(Creature, m_stimuli, 0x3b40);
VALIDATE_OFFSET(Creature, m_voice, 0x41b8);
VALIDATE_OFFSET(Creature, m_brain, 0x4420);
VALIDATE_OFFSET(Creature, m_objects, 0x4480);
VALIDATE_OFFSET(Creature, m_lifeStage, 0x44d8);
VALIDATE_OFFSET(Creature, m_bacterium, 0x44e8);
VALIDATE_SIZE(Creature, 0x44f4);

extern const signed char g_actionWords[16];   // 0x00470fc0 the vocabulary entry of each action (m_value1a9c), -1 none
extern const BYTE g_actionTakesObject[16];    // 0x00470fd0 the action names an object
extern const char g_soundChanges[18][2][4];  // 0x00470f30 Pronounce's sound changes (spelling, what is said)
extern CObArray g_creatures;  // 0x00480560 the creatures (Creature objects; PointerTool and Vehicle walk it)
extern CObArray g_creatureList;  // 0x00480548 a second list of the creatures (Unregister removes from it too)
void __cdecl UpdateCreatureMenu();  // 0x0042e870 the creature menu rebuilt (declared only)
class MainFrame {  // the main window (g_mainFrame); its members as the creature calls them
public:
    void UpdateCreatureBar();  // 0x0044eb40 the creature status bar of the macros' target (declared only)
    BOOL CanOpenKit(int kit);  // 0x0042e3a0 the kit can be shown (open, or fewer than MaxKits kits open) (declared only)
    void UpdateTitle();        // 0x0042eef0 "Creatures 2 - <the macro target's name>" (src/main_frame.h)
    BYTE m_unknown000[0x20];
    HWND m_hWnd;               // +0x20 the frame window
    BYTE m_unknown024[0x39c - 0x24];
    LPDISPATCH m_kit3Dispatch; // +0x39c kit 3's driver (CMainFrame::m_kits[3].m_driver.m_lpDispatch), NULL when closed
    BYTE m_unknown3a0[0xf24 - 0x3a0];
    int m_openKits;            // +0xf24 the kits open now
};
extern MainFrame* g_mainFrame;  // 0x00481e08
class EyeView : public CObject {  // the creature's eye view window (g_eyeView)
public:
    virtual ~EyeView();
    void SavePosition();  // 0x0041ec10 saves 'EyePosn' and destroys the window (declared only)
    void Retarget();      // 0x0041e9c0 UpdateTitle, m_tracking 0 (src/eye_view.h; declared here for the creature)
};
extern EyeView* g_eyeView;  // 0x00481e20 open while the macros' target is viewed
// the document (g_doc): class SFCDoc in src/sfc_doc.h

// IMPLEMENT_SERIAL's extraction operator of Creature (class 140, 0x0040e920)
CArchive& __stdcall operator>>(CArchive& ar, Creature*& pOb);
