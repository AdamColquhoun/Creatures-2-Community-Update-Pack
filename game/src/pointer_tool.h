// PointerTool: the player's hand, the on-screen pointer through which the player acts in the world.
//
// The hand is a SimpleObject (a single sprite) that follows the mouse. It can pick up and carry objects,
// activate what is under its fingertip, and "speak": text the player types appears in a speech bubble
// beside the hand, and creatures that see it hear the words (this is how players teach words and give
// commands). There is only one hand; g_pointer points at it.
//
// Related files: pointer_tool.cpp (the members), simple_object.h / simple_object.cpp (the base class, and
// FireToolEvent / FindPickable), bubble.h (the speech bubble), file_path.cpp (keyboard typing),
// creature.cpp (hearing the hand's words), better_tool_bar.cpp (the speech toolbar).
//
// Technical notes: Creatures2.exe class PointerTool; the hand, a SimpleObject that follows the mouse, carries
// objects, activates what is under its tip and speaks through a Bubble. Members are in src/pointer_tool.cpp;
// the DECLARE_SERIAL members are written out.
#pragma once
#include "simple_object.h"
#include "bubble.h"

class Creature;
extern unsigned char* g_doc;   // 0x00481e04 the SFCDoc (its int at +0xe4: a pointer drop keeps flag 0x10 when set)
// 0x00481e10 the speech toolbar: its +0xe0 points to the pointer to its combo box (the said lines, newest first, at most 10)
extern unsigned char* g_speechBar;
// 0x004728a4 the permission presets (m_bytes220[0 .. 2]) SetPermissions copies: 5 x 3 bytes
extern const BYTE g_toolPermissions[5][3];
void __cdecl SetHelpTarget(Object* object, int a, BYTE b);  // 0x004207d0 (src/file_path.cpp: sets five globals of the help module)
void __cdecl ClearHelpTarget(Object* object);  // 0x00420800 (src/file_path.cpp: the help target back to g_pointer when it is object)

// The player's hand (see the file header).
class PointerTool : public SimpleObject {  // vtable 0x00464c4c, CRuntimeClass 0x004727c8, size 0x284
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x004374c0
    static const CRuntimeClass classPointerTool;      // 0x004727c8 (schema 0x80000002; its _GetBaseClass, 0x00437710,
                                                      // is folded with SimpleObject::GetRuntimeClass)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00437520

    int m_value24c;           // +0x24c  0 at first (stored with schema 2); meaning unknown
    int m_tipX;               // +0x250  the tip's offset from the part's position (2 at first)
    int m_tipY;               // +0x254
    Bubble* m_bubble;         // +0x258  the speech bubble while typing, NULL when none
    char m_text[0x25];        // +0x25c  the last thing said

    PointerTool();                                    // 0x0043d1b0 SimpleObject(), tip (2, 2), m_value24c 0, no bubble, g_pointer = this
    // A new hand at (160, 100), drawn in front of everything (plane 9999), attached to the mouse, and the
    // keyboard target for speech (at most 36 characters).
    // 0x0043d0b0 SimpleObject(gallery, 160, 100, 9999, 0, CClassifier(2, 1, 1, 0), 0xff, 0xff, 0xff, 0), AttachToPointer,
    // tip (2, 2), m_value24c 0, SetHelpTarget(this, 0x24, 0xef), no bubble, g_pointer = this, m_outlineB[0] = (0x15, 0x18)
    PointerTool(CGallery* gallery);
    // vtable +0x04 (scalar deleting 0x0043d190), body 0x0043d1f0: deletes m_part, g_pointer = NULL, then ~SimpleObject
    virtual ~PointerTool();
    // Saves or loads the hand with the world.
    // vtable +0x08, 0x004385a0 SimpleObject::Serialize, then the tip, m_bubble (WriteObject / operator>>), m_value24c (loaded
    // for schema 2 only) and m_text (0x25 bytes; 0x19 for an older schema); loading then re-attaches a carried tool,
    // SetHelpTarget(this, 0x24, 0xef) and BuildOutline(the gallery's m_size)
    virtual void Serialize(CArchive& ar);
    // Message handlers: pick up (0x20) and drop (0x24).
    // 0x0043d270 picked up by a non-creature sender (a creature gets ApplyStimulus(this, from, 0)): AttachToPointer, the
    // tool event 4 for it, SetPlane(0x80000000), and flag 0x10 cleared unless the document's int at +0xe4 is set
    virtual void Handle20(void* message);
    // 0x0043d2f0 dropped (a creature that does not hold it gets ApplyStimulus): m_value14 = 0, the tool event 5, flag 0x10
    // set, and every creature of g_creatures forgets it (Creature::ForgetObject)
    virtual void Handle24(void* message);
    virtual void Kill();                              // +0x4c 0x0043d260 Object::Kill, then g_pointer = NULL
    virtual void UpdateSound();                       // +0xd8 0x0043d550 FollowPointer when carried (m_value14 1), else the part's StepAnimationAndDirty
    // Speech: Return pressed (SayTyped), a key typed (TypeText), a line repeated from the speech toolbar (Say).
    // +0xe0 0x0043d370 the typed line is said: m_text = text, the typing bubble goes (Kill), MakeBubble(text, 10, 0, 0, 9999),
    // PostToCreaturesInSight(this, 6, 0, 0, 0), then the line moves to the top of the speech combo box (CB_FINDSTRINGEXACT /
    // CB_DELETESTRING, CB_INSERTSTRING at 0, CB_SETCURSEL 0; the 11th line is deleted)
    virtual void SayTyped(const char* text);
    // +0xe4 0x0043d470 the text being typed: no bubble yet: m_bubble = MakeBubble(text, 0, 1, 0, 9999); else SetText, and an
    // empty text kills it (m_bubble = NULL)
    virtual void TypeText(const char* text);
    virtual void Say(const char* text);               // +0xf8 0x0043d4d0 SayTyped without the combo box
    void SetPermissions(int preset, BYTE b3);         // 0x0043d080 m_bytes220[0 .. 2] = g_toolPermissions[preset], [3] = b3
    void PickUp(Object* from);                        // 0x0043d7e0 Handle20's pickup without the sender lookup
};
VALIDATE_OFFSET(PointerTool, m_value24c, 0x24c);
VALIDATE_OFFSET(PointerTool, m_bubble, 0x258);
VALIDATE_OFFSET(PointerTool, m_text, 0x25c);
VALIDATE_SIZE(PointerTool, 0x284);
