// NornVerter.exe's copy of the Creatures2.exe creature (a Norn, Grendel or Ettin): a Skeleton that is also the
// ChemicallyActive organ 1 of its loci, with its register entry, vocabulary, attention / decision tables, stimuli, voice,
// brain, biochemistry and bacterium. NornVerter.exe links only the members that build, save, load and free a creature
// (and its loci); Creatures2.exe's behaviour members (creature.cpp of Creatures2: about 110) do not exist here. Members
// are in src/creature.cpp. The layout (0x426c bytes; Creatures2.exe 0x44f4) is what the constructor 0x00406cd0, Init
// 0x00406ad0, the destructor 0x00406e10, Serialize 0x00405a30 and GetLocusAddress 0x00406f00 show.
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
#include "instinct.h"
#include "simple_object.h"

class CBiochemistry;
class Creature;

// +0x2dc8 (40 of them; 0x00407190 constructs one)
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
    CreatureSlot14();  // (class 142) 0x00407190 the values above
};
// +0x1af4 a word of the creature's vocabulary (86 of them; 0x00405800 constructs one: both strings empty, strength 0)
struct CreatureEntry38 {
    char m_word[0x19];    // +0x00 the word as taught
    char m_spoken[0x1b];  // +0x19 the creature's own pronunciation of it
    int m_strength;       // +0x34 how well it is known (0 .. 255)
    CreatureEntry38();    // (class 142) 0x00405800 both strings empty, strength 0
};
// a stimulus the creature can feel (0x14 bytes in NornVerter.exe; Creatures2.exe's has a 0x14-byte StimulusSource in front:
// 0x24). The creature's 46 are copies of the start-up templates g_stimulusTemplates.
struct Stimulus {
    DWORD m_source;           // +0x00 (Creatures2.exe: the source object's handle)
    Creature* m_creature;     // +0x04
    BYTE m_significance;      // +0x08 saved
    BYTE m_input;             // +0x09 saved
    BYTE m_intensity;         // +0x0a saved
    BYTE m_flags;             // +0x0b saved
    enum { NUM_PAIRS = 4 };  // (chemical, amount) pairs
    BYTE m_chemicals[NUM_PAIRS];  // +0x0c saved interleaved with the amounts
    BYTE m_amounts[NUM_PAIRS];    // +0x10

    Stimulus() {}
    // 0x00408c60 (src/stimulus.cpp) the start-up templates (the 46 dynamic initializers 0x00404c80 ..): the source, the
    // creature, the bytes; the chemicals and amounts come in pairs
    Stimulus(DWORD source, Creature* creature, BYTE significance, BYTE input, BYTE intensity, BYTE flags, BYTE chemical0,
             BYTE amount0, BYTE chemical1, BYTE amount1, BYTE chemical2, BYTE amount2, BYTE chemical3, BYTE amount3);
    Stimulus& operator=(const Stimulus& other);  // 0x00408cd0 (nothing for itself)
};
VALIDATE_SIZE(Stimulus, 0x14);
// The start-up stimulus table every new creature copies.
// 0x0041a3f0 the stimulus templates the creature copies (globals 0x0041afa0 .. 0x0041b3d8 filled at start-up)
extern Stimulus* g_stimulusTemplates[46];  // src/stimulus.cpp
extern const BYTE g_roomTypeSenses[4];  // 0x00416c90 sense 11 by the type of the room under the head
// Creatures2.exe 0x0045c000 tells the automation clients (the open kits) of an event (src/kits.cpp): kind, event, value, extra packed into one DWORD
void __cdecl NotifyClients(UINT kind, UINT event, BYTE value, BYTE extra);
// Creatures2.exe 0x0045c120 (src/kits.cpp) the event and its data to one open kit
bool __cdecl NotifyKit(int kit, UINT kind, UINT event, BYTE value, BYTE extra, DWORD data);
// Creatures2.exe 0x0045bd50 (src/kits.cpp) opens kit `kit`, or (file non-NULL) launches file from the main directory
BOOL __cdecl OpenKit(LPCSTR file, int unused, int kit);

class Creature : public Skeleton, public ChemicallyActive {  // vtable 0x004165c8 (and 0x004165c4 for ChemicallyActive),
                                                            // CRuntimeClass 0x0041a3d0, size 0x426c
public:
    enum {
        NUM_WORDS = 86,             // the vocabulary
        NUM_SLOTS = 40,             // the attention slots
        NUM_ASSOCIATED_CHEMICALS = 17,
        NUM_STIMULI = 46,           // OLD_NUM_STIMULI saved by an Object of schema other than Skeleton::CURRENT_SCHEMA
        OLD_NUM_STIMULI = 36,
        NUM_SENSES = 0x42,
        NUM_DRIVES = 17,
        MAX_OBJECTS = 20,
        NO_PENDING_OBJECT = -1
    };
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();  // 0x00404bc0 new Creature
    static const CRuntimeClass classCreature;  // 0x0041a3d0 (schema 0x80000002; its _GetBaseClass is folded with Skeleton's GetRuntimeClass)
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x00404c20
    // 0x00406cd0 the bases and members (the vocabulary, the slots, the voice, the bacterium), the vtables, Init(FALSE)
    Creature();
    // vtable +0x04 (scalar deleting 0x00406da0), body 0x00406e10: the brain, the biochemistry and the first m_objectCount
    // objects deleted; then the members (the bacterium, the voice, the register) and ~Skeleton. Unlike Creatures2.exe no
    // Unregister (NornVerter.exe keeps no creature list)
    virtual ~Creature();
    // vtable +0x08, 0x00405a30 Skeleton::Serialize, then: the vocabulary (word, spoken, strength; loading copies them as
    // saved: no word-list translation), the slots' m_value08 / m_value0c, the stimuli (loading OLD_NUM_STIMULI of them unless
    // the schema is current), the brain and biochemistry (loading: the brain gets the biochemistry, its loci resolved), the
    // fields, the senses and drives (loading: current schema only), the instincts, the associations, the three objects,
    // m_value4418 / 441c (loading: current schema only), m_value1dc0; then the voice and the register
    virtual void Serialize(CArchive& ar);
    // +0x0c AssertValid / +0x10 Dump: CObject's; +0x14 Kill: Object::Kill (0x0040ba40)

    // +0x1988 the ChemicallyActive base (organ 1 of the loci)
    CCreatureRegister m_register;          // +0x198c
    int m_value1a94;                       // +0x1aec 0 at first
    BYTE m_bytes1a98[4];                   // +0x1af0 0 at first
    CreatureEntry38 m_entries[NUM_WORDS];  // +0x1af4 the vocabulary
    BYTE m_value1a9c;                      // +0x2dc4 0 at first
    BYTE m_value1a9d;                      // +0x2dc5 0 at first
    BYTE m_value1a9e;                      // +0x2dc6 0xff at first
    BYTE m_pad2dc7;
    CreatureSlot14 m_slots[NUM_SLOTS];     // +0x2dc8
    int m_pendingObject;                   // +0x30e8 NO_PENDING_OBJECT at first
    int m_pendingVerb;                     // +0x30ec
    BYTE m_pendingStrength;                // +0x30f0
    BYTE m_pendingDelay;                   // +0x30f1
    BYTE m_pad30f2[2];
    int m_associations[NUM_SLOTS][NUM_ASSOCIATED_CHEMICALS];  // +0x30f4 0 at first
    Stimulus m_stimuli[NUM_STIMULI];       // +0x3b94 copies of the templates at first
    Voice m_voice;                         // +0x3f2c
    SimpleObject* m_object440c;            // +0x4180 0 at first (saved as an object)
    SimpleObject* m_object4410;            // +0x4184 0 at first
    SimpleObject* m_object4414;            // +0x4188 0 at first
    int m_value4418;                       // +0x418c 0 at first
    int m_value441c;                       // +0x4190 0 at first
    CBrain* m_brain;                       // +0x4194 organ 0 of the loci (deleted with the creature)
    CBiochemistry* m_biochemistry;         // +0x4198 (deleted with the creature)
    int m_value4428;                       // +0x419c 0 at first
    BYTE m_senses[NUM_SENSES];             // +0x41a0 the sense inputs (2 0xff, 6 / 0x1f / 0x20 0x7f, 11 the room type 1 sense)
    BYTE m_drives[NUM_DRIVES];             // +0x41e2 the drive levels
    BYTE m_value447f;                      // +0x41f3
    CInstinct* m_objects[MAX_OBJECTS];     // +0x41f4 the instincts: the first m_objectCount are deleted with the creature
    int m_objectCount;                     // +0x4244 0 at first
    int m_value44d4;                       // +0x4248 0 at first
    int m_value1dc0;                       // +0x424c not set at first (saved last)
    BYTE m_lifeStage;                      // +0x4250 0 (newborn) .. 7
    BYTE m_value44d9;                      // +0x4251 (the sex)
    BYTE m_pad4252[2];
    int m_value44dc;                       // +0x4254 0 at first
    int m_value44e0;                       // +0x4258 0 at first
    BYTE m_value44e4;                      // +0x425c 0 at first (dead)
    BYTE m_pad425d[3];
    CBacterium m_bacterium;                // +0x4260

    static BYTE s_invalidLocus;            // 0x0041af98 what GetLocusAddress returns for a locus that does not exist

    // ChemicallyActive vtable (0x004165c4) +0x00, 0x00406f00 the locus of the creature's own organ: receptors (type 0) read
    // the senses (tissues 0 .. 4) and drives (5), emitters write the senses, m_value1928 / 1929 / 192a, m_value44e4 and the
    // drives; anything else is s_invalidLocus (unlike Creatures2.exe no error text is formatted)
    virtual BYTE* GetLocusAddress(int type, BYTE tissue, BYTE locus);
    // 0x00406ad0 the fields at first: no brain / biochemistry / objects, classifier (4, 0, 0, 0), m_flags | 2, no pending
    // instruction, the stimulus templates, the senses, the drives and the associations cleared; hatched is unused. Unlike
    // Creatures2.exe no Register and m_value1dc0 is left alone
    void Init(BOOL hatched);
    // 0x00410b20 / 0x00410b70 (src/creature_words.cpp; NornVerter.exe's converter module) the word / the pronunciation of
    // vocabulary entry index (strcpy: neither is range or length checked)
    void SetWord(int index, CString word);
    void SetSpokenWord(int index, CString spoken);
};
VALIDATE_OFFSET(Creature, m_register, 0x198c);
VALIDATE_OFFSET(Creature, m_value1a94, 0x1aec);
VALIDATE_OFFSET(Creature, m_entries, 0x1af4);
VALIDATE_OFFSET(Creature, m_value1a9c, 0x2dc4);
VALIDATE_OFFSET(Creature, m_slots, 0x2dc8);
VALIDATE_OFFSET(Creature, m_pendingObject, 0x30e8);
VALIDATE_OFFSET(Creature, m_associations, 0x30f4);
VALIDATE_OFFSET(Creature, m_stimuli, 0x3b94);
VALIDATE_OFFSET(Creature, m_voice, 0x3f2c);
VALIDATE_OFFSET(Creature, m_object440c, 0x4180);
VALIDATE_OFFSET(Creature, m_value4418, 0x418c);
VALIDATE_OFFSET(Creature, m_brain, 0x4194);
VALIDATE_OFFSET(Creature, m_value4428, 0x419c);
VALIDATE_OFFSET(Creature, m_senses, 0x41a0);
VALIDATE_OFFSET(Creature, m_drives, 0x41e2);
VALIDATE_OFFSET(Creature, m_objects, 0x41f4);
VALIDATE_OFFSET(Creature, m_objectCount, 0x4244);
VALIDATE_OFFSET(Creature, m_value1dc0, 0x424c);
VALIDATE_OFFSET(Creature, m_lifeStage, 0x4250);
VALIDATE_OFFSET(Creature, m_value44dc, 0x4254);
VALIDATE_OFFSET(Creature, m_value44e4, 0x425c);
VALIDATE_OFFSET(Creature, m_bacterium, 0x4260);
VALIDATE_SIZE(Creature, 0x426c);

extern CObArray g_creatures;  // Creatures2.exe 0x00480560 the creatures (Creature objects; PointerTool and Vehicle walk it)
extern CObArray g_creatureList;  // Creatures2.exe 0x00480548 a second list of the creatures (Unregister removes from it too)
void __cdecl UpdateCreatureMenu();  // Creatures2.exe 0x0042e870 the creature menu rebuilt (declared only)
// RECONSTRUCTION NOTE: stand-ins for Creatures2.exe classes as the creature code calls them (declared only here).
class MainFrame {  // the main window (g_mainFrame); its members as the creature calls them
public:
    void UpdateCreatureBar();  // Creatures2.exe 0x0044eb40 the creature status bar of the macros' target (declared only)
    BOOL CanOpenKit(int kit);  // Creatures2.exe 0x0042e3a0 the kit can be shown (open, or fewer than MaxKits kits open) (declared only)
    void UpdateTitle();        // Creatures2.exe 0x0042eef0 "Creatures 2 - <the macro target's name>" (src/main_frame.h)
    BYTE m_unknown000[0x20];
    HWND m_hWnd;               // +0x20 the frame window
    BYTE m_unknown024[0x39c - 0x24];
    LPDISPATCH m_kit3Dispatch; // +0x39c kit 3's driver (CMainFrame::m_kits[3].m_driver.m_lpDispatch), NULL when closed
    BYTE m_unknown3a0[0xf24 - 0x3a0];
    int m_openKits;            // +0xf24 the kits open now
};
extern MainFrame* g_mainFrame;  // Creatures2.exe 0x00481e08
class EyeView : public CObject {  // the creature's eye view window (g_eyeView)
public:
    virtual ~EyeView();
    void SavePosition();  // Creatures2.exe 0x0041ec10 saves 'EyePosn' and destroys the window (declared only)
    void Retarget();      // Creatures2.exe 0x0041e9c0 UpdateTitle, m_tracking 0 (src/eye_view.h; declared here for the creature)
};
extern EyeView* g_eyeView;  // Creatures2.exe 0x00481e20 open while the macros' target is viewed
// the document (g_doc): class SFCDoc in src/sfc_doc.h

// Loads a Creature pointer from an archive.
// 0x00404c50 IMPLEMENT_SERIAL's extraction operator of Creature: ReadObject(RUNTIME_CLASS(Creature))
CArchive& __stdcall operator>>(CArchive& ar, Creature*& pOb);
