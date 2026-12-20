// CompoundBubble: the members of the fading multi-line text panel (see compound_bubble.h): placing the
// text fields, word-wrapping their text, fading each field's colour a step per tick and redrawing it.
//
// Related files: compound_bubble.h, macro.cpp ("bbtx", "bbt2", "bbfd"), word_list.h (SetTextFromList),
// blackboard.cpp (FillPixels, shared), image.h (TextWidth, DrawText, the pixel formats).
//
// Technical notes: Creatures2.exe class CompoundBubble. Class declaration: src/compound_bubble.h.
// Expanded from IMPLEMENT_SERIAL(CompoundBubble, CompoundObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the scalar deleting destructor 0x00441370, the fields' array
// destructor callback 0x00441390 and the class's AFX_CLASSINIT.
#include <windows.h>
#include <wctype.h>
#include "compound_bubble.h"
#include "image.h"
#include "gallery.h"
#include "entity.h"

// RE_CLASS(CompoundBubble)
// RE_HOOK(CreateObject, 0x004379b0)
// RE_HOOK(GetRuntimeClass, 0x00437a20)
// RE_HOOK(~CompoundBubble, 0x00441420)
// RE_HOOK(Serialize, 0x004414b0)
// RE_HOOK(Kill, 0x004414a0)
// RE_HOOK(UpdateSound, 0x00441cd0)
// RE_HOOK(Init, 0x00441480)
// RE_HOOK(SetField, 0x004416d0)
// RE_HOOK(SetTextFromList, 0x00441730)
// RE_HOOK(SetText, 0x004417d0)
// RE_HOOK(SetColour, 0x00441c60)
// RE_HOOK(Fade, 0x00441ea0)
// Also here, installed by hand (overloaded or nested; the validation tools cannot name them): CompoundBubble() 0x004412c0,
// CompoundBubble(CGallery*, int) 0x004413a0, TextField::TextField() 0x00441330 and the static ClearField 0x00441ab0

// The panel's background pixel, and the pixels kept free at the right of the image when wrapping.
DWORD g_compoundBubblePaper;
int g_compoundBubbleMargin = 6;

static CRuntimeClass* __stdcall CompoundBubble_GetBaseClass()  // 0x00437a10 (folded with CompoundObject::GetRuntimeClass)
{
    return RUNTIME_CLASS(CompoundObject);
}

const CRuntimeClass CompoundBubble::classCompoundBubble = {
    "CompoundBubble", sizeof(CompoundBubble), 0x80000002, &CompoundBubble::CreateObject, &CompoundBubble_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CompoundBubble(RUNTIME_CLASS(CompoundBubble));

// An unused field. Both colours start as the paper colour, so the text is invisible until a fade starts.
// 0x00441330
CompoundBubble::TextField::TextField() : text("")
{
    x = 0;
    y = 0;
    w = 0;
    h = 0;
    used = FALSE;
    colour = (WORD)g_compoundBubblePaper;
    target = (WORD)g_compoundBubblePaper;
}

// Wipes a rectangle of an image to one colour (the old text's area, before new text is wrapped).
// 0x00441ab0 (a CImage helper with an inline Lock, emitted here): the image's rectangle gets the colour
// __thiscall (this prototype; the definition inherits it): the original passes the image in ECX and pops rect and
// colour (ret 8)
static void __thiscall ClearField(CImage* image, const RECT* rect, WORD colour);
static void ClearField(CImage* image, const RECT* rect, WORD colour)
{
    if (!image->Lock()) {
        return;
    }
    WORD pitch = image->m_dim10;
    WORD* row = static_cast<WORD*>(image->m_data) + rect->top * pitch + rect->left;
    UINT width = rect->right - rect->left;
    int rows = rect->bottom - rect->top;
    while (rows != 0) {
        for (UINT k = 0; k < width; k++) {
            row[k] = colour;
        }
        row += pitch;
        rows--;
    }
}

// An empty panel for the loader to fill in.
// 0x004412c0
CompoundBubble::CompoundBubble()
{
    Init();
}

// A new panel built by a script. `listBase` selects the resource word list used by SetTextFromList.
// 0x004413a0
CompoundBubble::CompoundBubble(CGallery* gallery, int listBase) : CompoundObject(gallery)
{
    Init();
    m_listBase = listBase;
}

// MFC factory: makes an empty panel for the loader to fill in.
// 0x004379b0
CObject* __stdcall CompoundBubble::CreateObject()
{
    return new CompoundBubble;
}

// MFC run-time type information.
// 0x00437a20
CRuntimeClass* CompoundBubble::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CompoundBubble::classCompoundBubble;
}

// Nothing of its own: the compiler destroys the fields' strings.
// 0x00441420
CompoundBubble::~CompoundBubble()
{
}

// Saves or loads every field (place, size, text, colours) and the word list number.
// 0x004414b0
void CompoundBubble::Serialize(CArchive& ar)
{
    CompoundObject::Serialize(ar);
    if (ar.IsLoading()) {
        for (int i = 0; i < 10; i++) {
            TextField& f = m_fields[i];
            ar.Read(&f.x, 8);
            ar.Read(&f.w, 8);
            ar >> f.text;
            ar >> f.used;
            ar >> f.colour;
            ar >> f.target;
        }
        ar >> m_listBase;
        return;
    }
    for (int i = 0; i < 10; i++) {
        TextField& f = m_fields[i];
        int place[2] = {f.x, f.y};
        ar.Write(place, 8);
        int size[2] = {f.w, f.h};
        ar.Write(size, 8);
        ar << f.text;
        ar << f.used;
        ar << f.colour;
        ar << f.target;
    }
    ar << m_listBase;
}

// Removes the panel from the world.
// 0x004414a0
void CompoundBubble::Kill()
{
    Object::Kill();
}

// The tick: for each field still fading, moves its ink colour one step towards the target, wipes the
// field, redraws its text in the new colour and marks that part of the screen for redrawing.
// 0x00441cd0
void CompoundBubble::UpdateSound()
{
    CompoundObject::UpdateSound();
    Entity* part = m_parts[0].entity;
    int i = 0;
    TextField* pf = &m_fields[0];
    WORD shade;
    // ORIGINAL QUIRK: with a pixel format other than 555 / 565, shade is used uninitialised (the screen is
    // always one of the two once the game is running).
    do {
        if (pf->used != 0) {
            if (pf->colour != pf->target) {
                // The target pixel split into 8-bit red, green and blue (the low bits carry some neighbouring
                // channel's bits, which Fade ignores when it packs the result).
                if (g_pixelFormat == 1) {
                    shade = Fade(i, (BYTE)(pf->target >> 7), (BYTE)(pf->target >> 2), (BYTE)(pf->target << 3));
                } else if (g_pixelFormat == 2) {
                    shade = Fade(i, (BYTE)(pf->target >> 8), (BYTE)(pf->target >> 3), (BYTE)(pf->target << 3));
                }
                RECT r;
                r.left = pf->x;
                r.top = pf->y;
                r.right = pf->w + r.left;
                r.bottom = pf->h + r.top;
                int frame = part->m_flag8;
                if (part->m_owner->m_size <= frame) {
                    frame = part->m_owner->m_size - 1;
                }
                CImage* image = &part->m_owner->m_images[frame];
                if (image->Lock() != 0) {
                    if (FillPixels(&image->m_data, &r, (WORD)g_compoundBubblePaper, image->m_dim10) == 0) {
                        ThrowLastError();
                    }
                }
                frame = part->m_flag8;
                if (part->m_owner->m_size <= frame) {
                    frame = part->m_owner->m_size - 1;
                }
                part->m_owner->m_images[frame].DrawText(r.left, r.top, (const BYTE*)(const char*)pf->text,
                                                        (WORD)g_compoundBubblePaper, pf->colour, shade);
                // The field's rectangle is relative to the image; the object's position turns it into world space.
                int dy = Slota4();
                int dx = Slota0();
                OffsetRect(&r, dx, dy);
                RECT dirty = r;
                g_mainView->m_camera->AddDirtyRect(&dirty);
            }
        }
        i = i + 1;
        pf = pf + 1;
        if (9 < i) {
            return;
        }
    } while (true);
}

// Shared set-up: the base class's, and no word list.
// 0x00441480
void CompoundBubble::Init()
{
    CompoundObject::Init();
    m_listBase = 0;
}

// Places field i at (x, y) on part 0's image with width w, and marks it in use. Its ink is reset to the
// paper colour, so its text fades in again from nothing.
// ORIGINAL BUG: i is not range-checked here, in SetText, SetTextFromList or SetColour, and the CAOS commands
// pass the script's number straight through: a field number outside 0..9 writes past the field array.
// 0x004416d0
void CompoundBubble::SetField(int i, int x, int y, int w)
{
    m_fields[i].x = x;
    m_fields[i].y = y;
    m_fields[i].w = w;
    m_fields[i].used = TRUE;
    m_fields[i].colour = (WORD)g_compoundBubblePaper;
}

// Sets field i's text to item `index` of the word list in string resource 0x80f5 + m_listBase (so the
// text can be translated with the rest of the game).
// 0x00441730
void CompoundBubble::SetTextFromList(int i, int index)
{
    WordList list(m_listBase + 0x80f5, FALSE);
    CString item;
    list.GetItem(index, item);
    SetText(i, (LPCSTR)item);
}

// Sets field i's text, wipes the area the old text used, and word-wraps the new text to the field's width
// (and never past the image's right edge less the margin) by turning spaces into line breaks. Each line
// is 12 pixels high.
// LOGIC NOTE: the text is not drawn here. It only appears while the field's colour is fading (UpdateSound),
// so a script sets the text and then the colour ("bbfd"). New text on a field whose fade has finished
// leaves the field blank.
// 0x004417d0
// ORIGINAL BUG: a one-line text leaves f.w at its own pixel width, and the next SetText on the field wraps to that.
// A word wider than the width makes the wrap back up to n == 0: '\n' goes to pos - 1 and pos does not move, so the
// loop never ends. Seen on real XP in session 41: bbt2 0 [Hello] then bbtx 0 0 hung the game.
void CompoundBubble::SetText(int i, const char* text)
{
    TextField& f = m_fields[i];
    f.text = text;
    Entity* part = m_parts[0].entity;
    RECT area;
    area.left = f.x;
    area.top = f.y;
    area.right = f.x + f.w;
    area.bottom = f.y + f.h;
    CGallery* gallery = part->m_owner;
    int frame = part->m_flag8;
    if (gallery->m_size <= frame) {
        frame = gallery->m_size - 1;
    }
    ClearField(&gallery->m_images[frame], &area, (WORD)g_compoundBubblePaper);
    frame = part->m_flag8;
    if (gallery->m_size <= frame) {
        frame = gallery->m_size - 1;
    }
    int width = gallery->m_images[frame].m_dim10 - f.x - g_compoundBubbleMargin;
    if (f.w < width) {
        width = f.w;
    }
    int pos = 0;
    int lines = 1;
    CString rest;
    do {
        rest = f.text.Mid(pos);
        int n = 1;
        while ((TextWidth((const BYTE*)(const char*)rest.Left(n)) & 0xffff) <= width && n < rest.GetLength()) {
            n++;
        }
        if (n < rest.GetLength()) {
            n--;
            while (n != 0 && !iswspace((short)rest[n - 1])) {
                n--;
            }
            // ORIGINAL BUG: the remainder should be Mid(pos + n); Mid(n) is Mid(1), from the start of the whole
            // text. When this branch runs on a later line (a space starts the line, e.g. after a double space)
            // the text is garbled: everything from its second character is repeated after the break.
            if (n == 1) {
                f.text = f.text.Left(pos + 1) + '\n' + f.text.Mid(n);
            } else {
                f.text.SetAt(pos + n - 1, '\n');
            }
            lines++;
        }
        pos += n;
    } while (pos < f.text.GetLength());
    f.w = width;
    if (lines == 1) {
        f.w = TextWidth((const BYTE*)(const char*)f.text) & 0xffff;
    }
    f.h = lines * 12;
}

// Sets field i's target colour, packed as a pixel for the screen's format (555 or 565). The field then
// fades towards it, one step per tick.
// 0x00441c60
void CompoundBubble::SetColour(int i, BYTE r, BYTE g, BYTE b)
{
    WORD pixel;
    if (g_pixelFormat == 1) {
        pixel = (WORD)((((r & 0xf8) << 5) | (g & 0xf8)) << 2);
    } else {
        pixel = (WORD)((((r & 0xf8) << 5) | (g & 0xfc)) << 3);
    }
    m_fields[i].target = pixel | (b >> 3);
}

// Moves field i's ink one step towards (r, g, b): 8 per channel per tick (green 1 at 565, whose green
// value here carries blue's top two bits in its low bits). Returns the shadow pixel for the text: half way between the
// new ink and the paper.
// ORIGINAL BUG: both pixel-format branches decode the current colour, and encode the new colour and the
// shadow, in the 565 layout. At 555 the ink and shadow come out in the wrong colours, and since the 565
// result almost never equals the 555 target (black is the exception), the field keeps "fading" and is redrawn every tick for ever.
// 0x00441ea0
WORD CompoundBubble::Fade(int i, BYTE r, BYTE g, BYTE b)
{
    TextField& f = m_fields[i];
    int cr, cg, cb;
    int dr, dg, db;
    int nr, ng, nb;
    bool blueLow;

    if (g_pixelFormat == 1) {
        dr = 0;
        dg = 0;
        db = 0;
        cg = (BYTE)(f.colour >> 3);
        cr = (BYTE)(f.colour >> 8);
        cb = (BYTE)((BYTE)f.colour << 3);
        if (0 < (int)(r - cr)) dr = 8;
        if ((int)(r - cr) < 0) dr = -8;
        if (0 < (int)(g - cg)) dg = 8;
        if ((int)(g - cg) < 0) dg = -8;
        if (0 < (int)(b - cb)) db = 8;
        if ((int)(b - cb) < 0) db = -8;
        if (dr < 1) {
            nr = ((cr + dr < 1) - 1) & (cr + dr);
        } else if (cr + dr < 0xff) {
            nr = (cr + dr) & 0xff;
        } else {
            nr = 0xff;
        }
        if (dg < 1) {
            ng = ((cg + dg < 1) - 1) & (cg + dg);
        } else {
            ng = cg + dg;
            if (0xfe < ng) {
                ng = 0xff;
            }
        }
        // ORIGINAL QUIRK: whether blue is clamped at 0 or at 0xff is decided by red's direction, not blue's.
        // Harmless: the values are multiples of 8, so a step never passes either end.
        blueLow = dr <= 0;
    } else {
        if (g_pixelFormat != 2) {
            return r;  // ORIGINAL QUIRK: an unknown pixel format returns the red value as the shadow pixel
        }
        dr = 0;
        db = 0;
        cg = (BYTE)(f.colour >> 3);
        cr = (BYTE)(f.colour >> 8);
        cb = (BYTE)((BYTE)f.colour << 3);
        if (0 < (int)(r - cr)) dr = 8;
        if ((int)(r - cr) < 0) dr = -8;
        dg = 0 < (int)(g - cg);
        if ((int)(g - cg) < 0) dg = -1;
        if (0 < (int)(b - cb)) db = 8;
        if ((int)(b - cb) < 0) db = -8;
        if (dr < 1) {
            nr = ((cr + dr < 1) - 1) & (cr + dr);
        } else if (cr + dr < 0xff) {
            nr = (cr + dr) & 0xff;
        } else {
            nr = 0xff;
        }
        if (dg < 1) {
            ng = ((cg + dg < 1) - 1) & (cg + dg);
        } else {
            ng = cg + dg;
            if (0xfe < ng) {
                ng = 0xff;
            }
        }
        blueLow = dr <= 0;
    }

    if (blueLow) {
        nb = ((db + cb < 1) - 1) & (db + cb);
    } else {
        nb = db + cb;
        if (0xfe < nb) {
            nb = 0xff;
        }
    }
    nr &= 0xff;
    ng &= 0xff;
    nb &= 0xff;

    f.colour = (WORD)(((((BYTE)nr & 0xf8) << 5) | ((BYTE)ng & 0xfc)) << 3 | (WORD)(BYTE)((BYTE)nb >> 3));

    DWORD paper = g_compoundBubblePaper;
    return (WORD)(((((((paper >> 8 & 0xff) + nr) / 2) & 0xf8) << 5) |
                   ((((paper >> 3 & 0xff) + ng) / 2) & 0xfc)) << 3) |
           (WORD)((int)(((BYTE)((BYTE)paper << 3) + nb) / 2) >> 3);
}
