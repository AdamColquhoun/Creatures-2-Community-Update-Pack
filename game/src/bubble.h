// Bubble: the speech bubble that appears when a creature, the hand or a blackboard says something.
//
// A bubble is a temporary SimpleObject (an object with a single sprite) that follows the object that is
// speaking, sitting beside it, or in the middle of the view. Its text is drawn straight into the
// sprite's pixels. A timed bubble disappears after a number of ticks; a bubble with no time limit stays
// up (the hand's typing bubble, which is updated as the player types).
//
// Related files: bubble.cpp (the members), simple_object.h (the base class), object.cpp (MakeBubble,
// which creates bubbles), pointer_tool.cpp (the hand's typing bubble), image.h (text drawing).
//
// Technical notes: Creatures2.exe class Bubble; a SimpleObject next to the object that speaks (or in the
// middle of the view), showing a line of text drawn into its sprite. Members are in src/bubble.cpp; the
// DECLARE_SERIAL members are written out.
#pragma once
#include "simple_object.h"
#include "image.h"

// the bubble colours (16-bit pixels; 0x00447ca0 sets them for the screen's pixel format)
extern DWORD g_bubblePaper;  // 0x0047fe48 the background
extern DWORD g_bubbleInk;    // 0x0047fe44 the text
extern DWORD g_bubbleShade;  // 0x0047fe40
extern const int g_bubbleLengths[3];  // 0x0046492c the longest text of each frame: 16, 26, 36

// A speech bubble that follows its speaker (see the file header).
class Bubble : public SimpleObject {  // vtable 0x00464e48, CRuntimeClass 0x004727f8, size 0x288
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00437600
    static const CRuntimeClass classBubble;           // 0x004727f8 (schema 0x80000002; its _GetBaseClass, 0x00437710,
                                                      // is folded with SimpleObject::GetRuntimeClass)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00437660

    BYTE m_duration;          // +0x24c  ticks left (0: stays, as while typing)
    char m_text[0x25];        // +0x24d
    DWORD m_speaker;          // +0x274  the speaking object's handle (0 when it went away)
    BYTE m_left;              // +0x278  the speaker is on the left half of the view: the bubble goes to its right
    BYTE m_typing;            // +0x279  the text is being typed
    int m_size;               // +0x27c  the frame by the text's length: 0 .. 2 (at most 16 / 26 / 36 characters)
    int m_centred;            // +0x280  in the middle of the view instead of next to the speaker
    int m_drawn;              // +0x284  the text has been drawn (the default constructor leaves it to the first tick)

    Bubble();                                         // 0x0043da30 SimpleObject(), Init, m_drawn = 0
    // Makes a bubble saying `text` beside `speaker`. The sprite is one of four 3-frame sets in the "syst" gallery
    // (speech or typing, to the left or right of the speaker); the frame then picks the size.
    // 0x0043da80 SimpleObject(AcquireBacking('tsys', (left + typing * 2 + 6) * 3, 3, 1), -99, -99, plane, 0x10,
    // CClassifier(2, 1, 2, 0), 0xff, 0xff, 0xff, 0), Init, the fields from the arguments (m_speaker the speaker's handle,
    // m_drawn 1), SendEvent(1, this, FALSE, 0, 0), SetText(text)
    Bubble(Object* speaker, BYTE duration, const char* text, BOOL typing, BOOL left, int centred, DWORD plane);
    virtual ~Bubble();                                // vtable +0x04 (scalar deleting 0x0043da60), body 0x0043db80 (empty)
    // Saves or loads the bubble with the world.
    // vtable +0x08, 0x00438830 SimpleObject::Serialize, then m_duration, m_speaker, m_text (0x25 bytes; 0x19 for an older
    // schema), m_left, m_typing, m_size, m_centred (the last four loaded for schema 2 only)
    virtual void Serialize(CArchive& ar);
    void Init();                                      // 0x0043da00 m_speaker, m_duration, m_left, m_size, m_centred = 0
    virtual void Forget(Object* object);              // +0x58 0x0043dfc0 Object::Forget; the speaker going away clears m_speaker
    // The bubble's per-tick update: keeps it beside its speaker and counts down its lifetime.
    // RECONSTRUCTION NOTE: the name UpdateSound is the base slot's; for a bubble the slot is its whole tick.
    // +0xd8 0x0043de30 the tick: Object::UpdateSound, the first draw (SetText(m_text)) when not drawn yet, the move to
    // GetAnchor (Slot78), and a timed bubble moves one plane back each tick (SetPlane(Slot94() - 1)) and is killed at 0
    virtual void UpdateSound();
    // Works out where the bubble should sit this tick.
    // 0x0043dec0 FALSE when the speaker is gone; centred: the middle of the view less half the bubble (Slota8 / Slotac);
    // else beside the speaker (left: right of its Slota0 by its Slota8, else left of it by the bubble's width), the
    // bubble's height above its Slota4
    BOOL GetAnchor(POINT* anchor);
    // Changes the text: picks the smallest bubble that fits it, then paints the text into the sprite.
    // 0x0043db90 m_size = the first frame whose length (g_bubbleLengths) takes the text (else 2), m_text = the text cut to
    // that length (_mbsnbcpy), the part shows that frame (SetFrame) and moves to GetAnchor (Slot78); the frame's image (when
    // Lock succeeds) gets 12 rows of length * 6 paper pixels from (8, 8) and the text drawn at y 8 (x centred: (length * 6 -
    // TextWidth) / 2 + 8, or 11 for a typing bubble on the speaker's right with frame 1 or 2); then the old and new bound
    // are redrawn
    void SetText(const char* text);
};
VALIDATE_OFFSET(Bubble, m_duration, 0x24c);
VALIDATE_OFFSET(Bubble, m_text, 0x24d);
VALIDATE_OFFSET(Bubble, m_speaker, 0x274);
VALIDATE_OFFSET(Bubble, m_size, 0x27c);
VALIDATE_SIZE(Bubble, 0x288);
CArchive& __stdcall operator>>(CArchive& ar, Bubble*& pOb);  // 0x00437690 ReadObject(RUNTIME_CLASS(Bubble)) 
