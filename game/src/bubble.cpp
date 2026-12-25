// Bubble: the members of the speech bubble (see bubble.h): creating it beside its speaker, saving and
// loading it, following the speaker each tick, and painting its text.
//
// Related files: bubble.h, object.cpp (MakeBubble), pointer_tool.cpp (the typing bubble), image.h
// (TextWidth, DrawText), world_geometry.h (UnionWorldRect for the redraw).
//
// Technical notes: Creatures2.exe class Bubble. Class declaration: src/bubble.h.
// Expanded from IMPLEMENT_SERIAL(Bubble, SimpleObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated,
// not reconstructed as source: the scalar deleting destructor 0x0043da60 and the class's AFX_CLASSINIT. The colour globals
// and the length table are defined with the bubble.
#include <windows.h>
#include <mbstring.h>
#include <string.h>
#include "bubble.h"
#include "world_geometry.h"

// RE_CLASS(Bubble)
// RE_HOOK(CreateObject, 0x00437600)
// RE_HOOK(GetRuntimeClass, 0x00437660)
// RE_HOOK(~Bubble, 0x0043db80)
// RE_HOOK(Serialize, 0x00438830)
// RE_HOOK(Init, 0x0043da00)
// RE_HOOK(Forget, 0x0043dfc0)
// RE_HOOK(UpdateSound, 0x0043de30)
// RE_HOOK(GetAnchor, 0x0043dec0)
// RE_HOOK(SetText, 0x0043db90)
// RE_HOOK(operator>>, 0x00437690)
// Also here, installed by hand (overloaded constructors; the validation tools cannot name them): Bubble() 0x0043da30,
// Bubble(Object*, BYTE, const char*, BOOL, BOOL, int, DWORD) 0x0043da80

// The bubble colours as screen pixels, and the longest text each of the three bubble sizes can hold.
DWORD g_bubblePaper;
DWORD g_bubbleInk;
DWORD g_bubbleShade;
const int g_bubbleLengths[3] = {16, 26, 36};

static CRuntimeClass* __stdcall Bubble_GetBaseClass()  // 0x00437710 (folded with SimpleObject::GetRuntimeClass)
{
    return RUNTIME_CLASS(SimpleObject);
}

const CRuntimeClass Bubble::classBubble = {
    "Bubble", sizeof(Bubble), 0x80000002, &Bubble::CreateObject, &Bubble_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Bubble(RUNTIME_CLASS(Bubble));

// MFC factory: makes an empty bubble for the loader to fill in.
// 0x00437600
CObject* __stdcall Bubble::CreateObject()
{
    return new Bubble;
}

// MFC run-time type information.
// 0x00437660
CRuntimeClass* Bubble::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Bubble::classBubble;
}

// An empty bubble for the loader. Its text is painted on its first tick (m_drawn 0), because the sprite's
// pixels are not saved with the world.
// 0x0043da30
Bubble::Bubble()
{
    Init();
    m_drawn = 0;
}

// A new bubble beside `speaker`. Placed off-screen (-99, -99) at first; SetText then sizes it and moves it
// into place. Event 1 runs the bubble's own creation script, if it has one.
// 0x0043da80
Bubble::Bubble(Object* speaker, BYTE duration, const char* text, BOOL typing, BOOL left, int centred, DWORD plane)
    // The value 0x74737973 is 'syst' (the system sprites) read as a little-endian DWORD; the classifier is family 2,
    // genus 1, species 2
    : SimpleObject(AcquireBacking(0x74737973, (left + typing * 2 + 6) * 3, 3, 1), -99, -99, plane, 0x10, CClassifier(2, 1, 2, 0),
                   0xff, 0xff, 0xff, 0)
{
    Init();
    m_drawn = 1;
    m_left = (BYTE)left;
    m_speaker = speaker->m_handle;
    m_centred = centred;
    m_typing = (BYTE)typing;
    m_duration = duration;
    SendEvent(1, this, FALSE, 0, 0);
    SetText(text);
}

// Nothing of its own to free.
// 0x0043db80
Bubble::~Bubble()
{
}

// Saves or loads the bubble. Older (schema 1) worlds held a shorter text (0x19 bytes) and none of the
// placement fields.
// 0x00438830
void Bubble::Serialize(CArchive& ar)
{
    SimpleObject::Serialize(ar);
    if (ar.IsStoring()) {
        ar << m_duration;
        ar << m_speaker;
        for (int i = 0; i < 0x25; i++)
            ar << (BYTE)m_text[i];
        ar << m_left;
        ar << m_typing;
        ar << m_size;
        ar << m_centred;
        return;
    }
    ar >> m_duration;
    ar >> m_speaker;
    int count = m_value1e0 == 2 ? 0x25 : 0x19;
    for (int i = 0; i < count; i++)
        ar >> (BYTE&)m_text[i];
    m_text[count - 1] = '\0';
    // FIXED (was ORIGINAL BUG): initialise m_typing (and in Init()) so schema 1 bubbles do not leave it uninitialised.
    if (m_value1e0 == 2) {
        ar >> m_left;
        ar >> m_typing;
        ar >> m_size >> m_centred;
    } else {
        m_typing = 0;
    }
}

// Resets the fields the constructors share.
// 0x0043da00
void Bubble::Init()
{
    m_speaker = 0;   // +0x274, DWORD (4-byte store)
    m_duration = 0;  // +0x24c, BYTE  (1-byte store)
    m_text[0] = '\0';
    m_left = 0;      // +0x278, BYTE  (1-byte store)
    m_typing = 0;    // +0x279, BYTE  (1-byte store)
    m_size = 0;      // +0x27c, int   (4-byte store)
    m_centred = 0;   // +0x280, int   (4-byte store)
}

// An object is going away: if it is the speaker, the bubble forgets it (and is no longer placed).
// 0x0043dfc0
void Bubble::Forget(Object* object)
{
    Object::Forget(object);
    if (m_speaker == object->m_handle) {
        m_speaker = 0;
    }
}

// The bubble's tick: paints the text if this bubble was just loaded, follows the speaker, and counts down
// a timed bubble, sinking it one plane each tick so newer bubbles appear to draw over older ones. When the
// count reaches 0 the bubble is removed. A bubble with duration 0 stays until something removes it.
// 0x0043de30
void Bubble::UpdateSound()
{
    Object::UpdateSound();
    if (m_drawn == 0) {
        SetText(m_text);
        m_drawn = 1;
    }
    POINT anchor;
    if (GetAnchor(&anchor)) {
        Slot78(anchor.x, anchor.y);
    }
    if (m_duration != 0) {
        SetPlane(Slot94() - 1);
        if (--m_duration == 0) {
            Kill();
        }
    }
}

// Where the bubble's top-left corner should be: in the middle of the view if centred, otherwise just above
// the speaker on the side away from the nearer edge of the screen. Returns FALSE when the speaker has gone,
// and the bubble then stays where it is.
// LOGIC NOTE: even a centred bubble needs its speaker to exist.
// 0x0043dec0
BOOL Bubble::GetAnchor(POINT* anchor)
{
    Object* speaker = Object::FindByHandle(m_speaker);
    if (speaker == NULL) {
        return FALSE;
    }
    if (m_centred != 0) {
        ViewCamera* camera = g_mainView->m_camera;
        int right = camera->m_view.right;
        int left = camera->m_view.left;
        int top = camera->m_view.top;
        int bottom = camera->m_view.bottom;
        int width = Slota8();
        anchor->x = (right + left) / 2 - width / 2;
        int height = Slotac();
        anchor->y = (bottom + top) / 2 - height / 2;
        return TRUE;
    }
    int x;
    if (m_left == 0) {
        int speakerX = speaker->Slota0();
        int width = Slota8();
        x = speakerX - width;
    } else {
        int speakerWidth = speaker->Slota8();
        int speakerX = speaker->Slota0();
        x = speakerWidth + speakerX;
    }
    anchor->x = x;
    int speakerY = speaker->Slota4();
    int height = Slotac();
    anchor->y = speakerY - height;
    return TRUE;
}

// Sets the bubble's text. Chooses the smallest of the three sizes that holds it (16, 26 or 36 characters;
// longer text is cut at 36), shows that frame, moves the bubble into place, wipes a 12-pixel-high strip
// starting at (8, 8) to the paper colour and draws the text in it. Finally both the old and new areas
// are marked for redrawing.
// RECONSTRUCTION NOTE: the loops on `n` are the compiler's inline strlen and strcpy, written out.
// 0x0043db90
void Bubble::SetText(const char* text)
{
    if (text == NULL) {
        text = "";
    }
    if (m_part == NULL) {
        return;
    }
    UINT n = 0xffffffff;
    const char* p = text;
    char c;
    do {
        if (n == 0) break;
        n = n - 1;
        c = *p;
        p = p + 1;
    } while (c != '\0');

    m_size = 0;
    do {
        if ((int)(~n - 1) <= g_bubbleLengths[m_size]) {
            break;
        }
        m_size = m_size + 1;
    } while (m_size < 3);
    if (m_size == 3) {
        m_size = 2;
    }

    n = 0xffffffff;
    p = text;
    do {
        if (n == 0) break;
        n = n - 1;
        c = *p;
        p = p + 1;
    } while (c != '\0');

    // ~n - 1 is the text's length. Text shorter than the bubble is copied whole; otherwise it is cut to fit.
    if (~n - 1 < (UINT)g_bubbleLengths[m_size]) {
        const char* src = text;
        n = 0xffffffff;
        do {
            p = src;
            if (n == 0) break;
            n = n - 1;
            p = src + 1;
            c = *src;
            src = p;
        } while (c != '\0');
        n = ~n;
        const char* s = p - n;
        char* d = m_text;
        for (UINT k = n >> 2; k != 0; k--) {
            *(DWORD*)d = *(const DWORD*)s;
            s += 4;
            d += 4;
        }
        for (UINT k = n & 3; k != 0; k--) {
            *d = *s;
            s++;
            d++;
        }
    } else {
        _mbsnbcpy(reinterpret_cast<unsigned char*>(m_text), reinterpret_cast<const unsigned char*>(text), g_bubbleLengths[m_size]);
        m_text[g_bubbleLengths[m_size]] = '\0';
    }

    RECT before;
    m_part->GetBound(&before);
    m_part->SetFrame((char)m_size);
    POINT anchor;
    if (GetAnchor(&anchor)) {
        Slot78(anchor.x, anchor.y);
    }
    RECT after;
    m_part->GetBound(&after);

    int length = g_bubbleLengths[m_size];
    UINT width = length * 6;
    UINT tw = TextWidth(reinterpret_cast<const BYTE*>(m_text));
    DWORD paper = g_bubblePaper;
    int x;
    // Centred in the strip (each character cell is 6 pixels wide), except a typing bubble on the speaker's
    // right in the two larger sizes, whose text starts at x 11 (presumably to clear the bubble's tail).
    if (m_size == 0 || m_typing != 1 || m_left == 0) {
        x = ((int)width - (int)(tw & 0xffff)) / 2 + 8;
    } else {
        x = 11;
    }

    CGallery* gallery = m_part->m_owner;
    UINT frame = m_part->m_flag8;
    if (gallery->m_size <= (int)frame) {
        frame = gallery->m_size - 1;
    }
    CImage* image = &gallery->m_images[frame];
    if (image->Lock()) {
        WORD pitch = image->m_dim10;
        int rows = 12;
        // (pitch + 1) * 16 bytes is pixel (8, 8) of a 16-bit image. Two pixels are written per DWORD.
        DWORD* row = (DWORD*)(static_cast<BYTE*>(image->m_data) + (pitch + 1) * 0x10);
        do {
            if (width != 0) {
                WORD pw = (WORD)paper;
                DWORD* q = row;
                for (UINT k = width >> 1; k != 0; k--) {
                    *q = ((DWORD)pw << 16) | pw;
                    q++;
                }
                for (UINT k = width & 1; k != 0; k--) {
                    *(WORD*)q = pw;
                    q = (DWORD*)((BYTE*)q + 2);
                }
                row = row + length * 3;
            }
            row = (DWORD*)((BYTE*)row + ((UINT)pitch + length * -6) * 2);
            rows = rows - 1;
        } while (rows != 0);
    }

    // LOGIC NOTE: the text is drawn even when Lock failed and the strip was not wiped.
    gallery = m_part->m_owner;
    frame = m_part->m_flag8;
    if (gallery->m_size <= (int)frame) {
        frame = gallery->m_size - 1;
    }
    gallery->m_images[frame].DrawText(x, 8, reinterpret_cast<const BYTE*>(m_text), (WORD)g_bubblePaper, (WORD)g_bubbleInk, (WORD)g_bubbleShade);

    RECT dirty = UnionWorldRect(&before, &after);
    g_mainView->m_camera->AddDirtyRect(&dirty);
}

// Loads a bubble pointer from a saved world (MFC's typed extraction operator).
// 0x00437690 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, Bubble*& pOb)
{
    pOb = (Bubble*)ar.ReadObject(RUNTIME_CLASS(Bubble));
    return ar;
}
