// PointerTool: the members of the player's hand (see pointer_tool.h): creation, saving / loading, being
// picked up and dropped, following the mouse each tick, and speaking typed text to the creatures.
//
// Related files: pointer_tool.h, simple_object.cpp (FireToolEvent, FindPickable, AttachToPointer,
// FollowPointer), file_path.cpp (HandleTypedKey calls TypeText / SayTyped), sfc_doc.cpp (OnSpeak calls Say),
// bubble.h, creature.cpp (message 6).
//
// Technical notes: Creatures2.exe class PointerTool. Class declaration: src/pointer_tool.h.
// Expanded from IMPLEMENT_SERIAL(PointerTool, SimpleObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated,
// not reconstructed as source: the scalar deleting destructor 0x0043d190 and the class's AFX_CLASSINIT 0x00437530.
// FireToolEvent / FindPickable, pointer tool members in the original, are reconstructed as SimpleObject members
// (src/simple_object.cpp: SimpleObject::ActivateUnderPointer calls them on the object it runs for).
#include <windows.h>
#include "pointer_tool.h"
#include "creature.h"

// RE_CLASS(PointerTool)
// RE_HOOK(CreateObject, 0x004374c0)
// RE_HOOK(GetRuntimeClass, 0x00437520)
// RE_HOOK(~PointerTool, 0x0043d1f0)
// RE_HOOK(Kill, 0x0043d260)
// RE_HOOK(UpdateSound, 0x0043d550)
// RE_HOOK(Handle20, 0x0043d270)
// RE_HOOK(Handle24, 0x0043d2f0)
// RE_HOOK(PickUp, 0x0043d7e0)
// RE_HOOK(SetPermissions, 0x0043d080)
// RE_HOOK(Serialize, 0x004385a0)
// RE_HOOK(SayTyped, 0x0043d370)
// RE_HOOK(TypeText, 0x0043d470)
// RE_HOOK(Say, 0x0043d4d0)
// Also here, installed by hand (overloaded constructors; the validation tools cannot name them): PointerTool() 0x0043d1b0,
// PointerTool(CGallery*) 0x0043d0b0

// Five presets for m_bytes220[0..2] (see SetPermissions).
// RECONSTRUCTION NOTE: "permissions" is a guess at the meaning; the bytes are SimpleObject's per-state
// values (m_bytes220, read through Slot98).
const BYTE g_toolPermissions[5][3] = {{0xff, 0xff, 0xff}, {0x00, 0xff, 0xff}, {0x00, 0x00, 0xff}, {0x00, 0x02, 0xff}, {0x00, 0x01, 0x02}};

// MFC run-time class plumbing: tells MFC that a PointerTool is a kind of SimpleObject.
static CRuntimeClass* __stdcall PointerTool_GetBaseClass()  // 0x00437710 (folded with SimpleObject::GetRuntimeClass)
{
    return RUNTIME_CLASS(SimpleObject);
}

const CRuntimeClass PointerTool::classPointerTool = {
    "PointerTool", sizeof(PointerTool), 0x80000002, &PointerTool::CreateObject, &PointerTool_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_PointerTool(RUNTIME_CLASS(PointerTool));

// MFC factory: makes an empty hand for the loader to fill in.
// 0x004374c0
CObject* __stdcall PointerTool::CreateObject()
{
    return new PointerTool;
}

// MFC run-time type information.
// 0x00437520
CRuntimeClass* PointerTool::GetRuntimeClass() const
{
    return RUNTIME_CLASS(PointerTool);
}

// An empty hand for the loader. It becomes the hand at once (g_pointer); Serialize does the rest.
// LOGIC NOTE: m_text is left uninitialised here; loading fills it.
// 0x0043d1b0
PointerTool::PointerTool()
{
    m_tipX = 2;
    m_tipY = 2;
    m_value24c = 0;
    m_bubble = NULL;
    g_pointer = this;
}

// A new hand: placed at (160, 100) on the top plane, attached to the mouse, fingertip 2 pixels in from the
// sprite's corner, and made the keyboard target for speech (36 characters; 0xef: every key class except
// the general punctuation set, 0x10).
// 0x0043d0b0
PointerTool::PointerTool(CGallery* gallery)
    : SimpleObject(gallery, 160, 100, 9999, 0, CClassifier(2, 1, 1, 0), 0xff, 0xff, 0xff, 0)
{
    AttachToPointer();
    m_tipX = 2;
    m_tipY = 2;
    m_value24c = 0;
    SetHelpTarget(this, 0x24, 0xef);
    m_bubble = NULL;
    g_pointer = this;
    // Overrides the first point of the second outline (BuildOutline's array); meaning not established.
    m_outlineB.m_pData[0].x = 0x15;
    m_outlineB.m_pData[0].y = 0x18;
}

// Deletes the sprite; the hand is gone, so g_pointer is cleared.
// 0x0043d1f0
PointerTool::~PointerTool()
{
    if (m_part != NULL) delete m_part;
    m_part = NULL;
    g_pointer = NULL;
}

// Removes the hand from the world and clears g_pointer.
// 0x0043d260
void PointerTool::Kill()
{
    Object::Kill();
    g_pointer = NULL;
}

// The hand's tick: while held by the mouse (state 1) it follows the mouse; otherwise it just animates.
// RECONSTRUCTION NOTE: the name UpdateSound is the base slot's; here the slot is the whole tick.
// 0x0043d550
void PointerTool::UpdateSound()
{
    if (m_value14 == 1) {
        FollowPointer();
        return;
    }
    m_part->StepAnimationAndDirty();
}

// Pick-up message. A creature cannot take the hand: it gets a stimulus instead (ApplyStimulus).
// Anything else attaches the hand to the mouse again and runs the
// pick-up tool event (4).
// 0x0043d270
void PointerTool::Handle20(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from == NULL)
        return;
    if (HIBYTE(from->m_classifier.m_ids) == 4) {
        ApplyStimulus(this, from, 0);
        return;
    }
    AttachToPointer();
    FireToolEvent(from, 4);
    SetPlane(0x80000000);  // a special plane value (meaning not established); PickUp uses the same
    // Flag 0x10 is cleared unless the document's setting at +0xe4 says to keep it (see sfc_doc.h m_valuee4).
    if (*reinterpret_cast<int*>(g_doc + 0xe4) == 0)
        m_flags &= ~0x10;
}

// Drop message. A creature that is not carrying the hand gets a stimulus. Otherwise the hand is let go
// (state 0), the drop tool event (5) runs, flag 0x10 is set, and every creature forgets the hand as an
// object of attention.
// 0x0043d2f0
void PointerTool::Handle24(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from != NULL) {
        if (HIBYTE(from->m_classifier.m_ids) == 4 && from->m_value2c != this) {
            ApplyStimulus(this, from, 0);
            return;
        }
        m_value14 = 0;
        FireToolEvent(from, 5);
        m_flags |= 0x10;
        for (int i = 0; i < g_creatures.m_nSize; i++) {
            reinterpret_cast<Creature*>(g_creatures.m_pData[i])->ForgetObject(this);
        }
    }
}

// Handle20's pick-up without looking the sender up or refusing creatures.
// 0x0043d7e0
void PointerTool::PickUp(Object* from)
{
    SimpleObject::AttachToPointer();
    SimpleObject::FireToolEvent(from, 4);
    SetPlane(0x80000000);
    if (*reinterpret_cast<int*>(g_doc + 0xe4) == 0)
        m_flags &= ~0x10;
}

// Copies preset `preset` (0..4) of g_toolPermissions into m_bytes220[0..2] and sets [3] to b3.
// LOGIC NOTE: preset is not range-checked.
// 0x0043d080
void PointerTool::SetPermissions(int preset, BYTE b3)
{
    for (int i = 0; i < 3; i++)
        m_bytes220[i] = g_toolPermissions[preset][i];
    m_bytes220[3] = b3;
}

// Saves or loads the hand: the fingertip offset, the typing bubble, m_value24c and the last line said
// (only 0x19 bytes of it in schema 1 worlds). After loading the hand is re-attached to the mouse if it
// was held, made the keyboard target again, and its outline rebuilt.
// 0x004385a0
void PointerTool::Serialize(CArchive& ar)
{
    SimpleObject::Serialize(ar);
    if (ar.IsStoring()) {
        ar << m_tipX;
        ar << m_tipY;
        ar.WriteObject(m_bubble);
        ar << m_value24c;
        for (int i = 0; i < 0x25; i++)
            ar << (BYTE)m_text[i];
        return;
    }
    ar >> m_tipX;
    ar >> m_tipY;
    operator>>(ar, m_bubble);
    if (m_value1e0 == 2)
        ar >> m_value24c;
    int count = m_value1e0 == 2 ? 0x25 : 0x19;
    for (int i = 0; i < count; i++)
        ar >> (BYTE&)m_text[i];
    if (m_value14 == 1)
        AttachToPointer();
    SetHelpTarget(this, 0x24, 0xef);
    BuildOutline(m_gallery->m_size);
}

// Return pressed: the typed line is said. It is remembered (m_text), the typing bubble is replaced by an
// ordinary bubble (duration 10), creatures in earshot are told (message 6: words heard, which they read
// from m_text), and the line goes to the top of the speech toolbar's history (at most 10 lines).
// RECONSTRUCTION NOTE: the first loops are the compiler's inline strcpy. The line fits m_text: typing is
// limited to 36 characters.
// 0x0043d370
void PointerTool::SayTyped(const char* text)
{
    UINT remaining = 0xffffffff;
    const char* scan = text;
    do {
        if (remaining == 0) {
            break;
        }
        remaining--;
    } while (*scan++ != '\0');
    UINT length = ~remaining;
    const char* src = text;
    char* dst = m_text;
    for (UINT words = length >> 2; words != 0; words--) {
        *reinterpret_cast<DWORD*>(dst) = *reinterpret_cast<const DWORD*>(src);
        src += 4;
        dst += 4;
    }
    for (UINT bytes = length & 3; bytes != 0; bytes--) {
        *dst++ = *src++;
    }
    if (m_bubble != NULL) {
        m_bubble->Kill();
    }
    MakeBubble(text, 10, FALSE, 0, 9999);
    m_bubble = NULL;
    PostToCreaturesInSight(this, 6, 0, 0, 0);
    // The speech toolbar's first combo box (CBetterToolBar::m_combos[0]).
    HWND combo = (**reinterpret_cast<CWnd***>(g_speechBar + 0xe0))->m_hWnd;
    int index = (int)SendMessageA(combo, CB_FINDSTRINGEXACT, 0, (LPARAM)text);
    if (index != CB_ERR) {
        SendMessageA(combo, CB_DELETESTRING, index, 0);
    }
    SendMessageA(combo, CB_INSERTSTRING, 0, (LPARAM)text);
    SendMessageA(combo, CB_SETCURSEL, 0, 0);
    if (SendMessageA(combo, CB_GETCOUNT, 0, 0) > 10) {
        SendMessageA(combo, CB_DELETESTRING, SendMessageA(combo, CB_GETCOUNT, 0, 0) - 1, 0);
    }
}

// A key was typed: shows the text so far in a typing bubble (no time limit), creating the bubble if needed;
// when the text is empty the bubble is removed.
// ORIGINAL QUIRK: HandleTypedKey calls this after every key, even one that changes nothing. With no text
// typed and no bubble (for example Backspace pressed on an empty line), an empty typing bubble appears; the
// next such key removes it again.
// 0x0043d470
void PointerTool::TypeText(const char* text)
{
    if (m_bubble == NULL) {
        m_bubble = MakeBubble(text, 0, TRUE, 0, 9999);
        return;
    }
    m_bubble->SetText(text);
    if (*text == '\0') {
        m_bubble->Kill();
        m_bubble = NULL;
    }
}

// Says a line picked from the speech toolbar's history: like SayTyped, without updating the history.
// LOGIC NOTE: the copy into m_text (37 bytes) is unchecked. It is safe only because the history list is a
// drop-down list (not editable) that holds lines typed through the 36-character limit, or loaded from a save.
// 0x0043d4d0
void PointerTool::Say(const char* text)
{
    unsigned int remaining = 0xffffffff;
    const char* scan = text;
    char c;
    do {
        if (remaining == 0) {
            break;
        }
        remaining = remaining - 1;
        c = *scan;
        scan = scan + 1;
    } while (c != '\0');
    unsigned int length = ~remaining;

    const char* src = scan - length;
    char* dst = m_text;
    for (unsigned int words = length >> 2; words != 0; words = words - 1) {
        *reinterpret_cast<DWORD*>(dst) = *reinterpret_cast<const DWORD*>(src);
        src = src + 4;
        dst = dst + 4;
    }
    for (unsigned int bytes = length & 3; bytes != 0; bytes = bytes - 1) {
        *dst = *src;
        src = src + 1;
        dst = dst + 1;
    }

    if (m_bubble != NULL) {
        m_bubble->Kill();
    }
    MakeBubble(text, 10, FALSE, 0, 9999);
    m_bubble = NULL;
    PostToCreaturesInSight(this, 6, 0, 0, 0);
}
