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
    if (rect->right <= rect->left || rect->bottom <= rect->top) {
        return;
    }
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
    if (part == NULL || part->m_owner == NULL || part->m_owner->m_size <= 0) {
        return;
    }
    int i = 0;
    TextField* pf = &m_fields[0];
    // FIXED (was ORIGINAL QUIRK): initialise shade to 0 so it is never used uninitialised
    // for an unknown pixel format.
    WORD shade = 0;
    do {
        if (pf->used != 0) {
            if (pf->colour != pf->target) {
                // Split the target pixel into 8-bit channels, masking off bits from neighbouring channels.
                if (g_pixelFormat == 1) {
                    shade = Fade(i, (BYTE)((pf->target >> 7) & 0xf8), (BYTE)((pf->target >> 2) & 0xf8),
                                 (BYTE)((pf->target << 3) & 0xf8));
                } else if (g_pixelFormat == 2) {
                    shade = Fade(i, (BYTE)((pf->target >> 8) & 0xf8), (BYTE)((pf->target >> 3) & 0xfc),
                                 (BYTE)((pf->target << 3) & 0xf8));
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
                if (frame < 0) {
                    frame = 0;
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
                if (frame < 0) {
                    frame = 0;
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
// FIXED (was ORIGINAL BUG): range-check i against 0..9 in SetField, SetTextFromList, SetText, SetColour and Fade.
// 0x004416d0
void CompoundBubble::SetField(int i, int x, int y, int w)
{
    if (i < 0 || i >= 10) {
        return;
    }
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
    if (i < 0 || i >= 10) {
        return;
    }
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
// FIXED (was ORIGINAL BUG): preserve f.w on single-line text so later SetText calls keep the field's wrap width,
// and handle over-wide words (n == 0) by splitting at the maximum fitting character count instead of looping forever.
void CompoundBubble::SetText(int i, const char* text)
{
    if (i < 0 || i >= 10) {
        return;
    }
    TextField& f = m_fields[i];
    f.text = (text != NULL) ? text : "";
    Entity* part = m_parts[0].entity;
    if (part == NULL || part->m_owner == NULL || part->m_owner->m_size <= 0) {
        return;
    }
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
    if (frame < 0) {
        frame = 0;
    }
    ClearField(&gallery->m_images[frame], &area, (WORD)g_compoundBubblePaper);
    int width = gallery->m_images[frame].m_dim10 - f.x - g_compoundBubbleMargin;
    if (f.w < width) {
        width = f.w;
    }
    if (width < 0) {
        width = 0;
    }
    int pos = 0;
    int lines = 1;
    CString rest;
    if (width > 0 && f.text.GetLength() > 0) {
        do {
            rest = f.text.Mid(pos);
            int restLen = rest.GetLength();
            if (restLen == 0) {
                break;
            }
            int n = 1;
            while (n < restLen && (int)(TextWidth((const BYTE*)(const char*)rest.Left(n)) & 0xffff) <= width) {
                n++;
            }
            if (n < restLen || (restLen > 1 && (int)(TextWidth((const BYTE*)(const char*)rest) & 0xffff) > width)) {
                int maxFit = n - 1;
                n = maxFit;
                while (n != 0 && !iswspace((unsigned char)rest[n - 1])) {
                    n--;
                }
                if (n == 0) {
                    // Word wider than the field: split at maxFit (at least 1 character) so pos always advances.
                    int breakAt = (maxFit > 0) ? maxFit : 1;
                    f.text = f.text.Left(pos + breakAt) + '\n' + f.text.Mid(pos + breakAt);
                    lines++;
                    pos += breakAt + 1;
                    continue;
                }
                // FIXED (was ORIGINAL BUG): slice from pos + n (not n) and advance past the inserted '\n'.
                if (n == 1) {
                    f.text = f.text.Left(pos + 1) + '\n' + f.text.Mid(pos + 1);
                    lines++;
                    pos += 2;
                    continue;
                }
                f.text.SetAt(pos + n - 1, '\n');
                lines++;
            }
            pos += n;
        } while (pos < f.text.GetLength());
    }
    f.w = width;
    f.h = lines * 12;
}

// Sets field i's target colour, packed as a pixel for the screen's format (555 or 565). The field then
// fades towards it, one step per tick.
// 0x00441c60
void CompoundBubble::SetColour(int i, BYTE r, BYTE g, BYTE b)
{
    if (i < 0 || i >= 10) {
        return;
    }
    WORD pixel;
    if (g_pixelFormat == 1) {
        pixel = (WORD)((((r & 0xf8) << 5) | (g & 0xf8)) << 2);
    } else {
        pixel = (WORD)((((r & 0xf8) << 5) | (g & 0xfc)) << 3);
    }
    m_fields[i].target = pixel | (b >> 3);
}

// Moves field i's ink one step towards (r, g, b): 8 per channel per tick (4 for 6-bit green in 565).
// Returns the shadow pixel for the text: half way between the new ink and the paper.
// FIXED (was ORIGINAL BUG): decode and encode 555 and 565 using their respective bit layouts, mask channel bits
// cleanly, step 565 green by 4 (one 6-bit quantum), clamp blue by its own delta, and return 0 for unknown formats.
// 0x00441ea0
WORD CompoundBubble::Fade(int i, BYTE r, BYTE g, BYTE b)
{
    if (i < 0 || i >= 10) {
        return 0;
    }
    TextField& f = m_fields[i];
    int cr, cg, cb;
    int dr = 0, dg = 0, db = 0;
    int nr, ng, nb;

    if (g_pixelFormat == 1) {
        int tr = r & 0xf8;
        int tg = g & 0xf8;
        int tb = b & 0xf8;
        cr = (f.colour >> 7) & 0xf8;
        cg = (f.colour >> 2) & 0xf8;
        cb = (f.colour << 3) & 0xf8;
        if (tr > cr) dr = 8;
        else if (tr < cr) dr = -8;
        if (tg > cg) dg = 8;
        else if (tg < cg) dg = -8;
        if (tb > cb) db = 8;
        else if (tb < cb) db = -8;

        nr = cr + dr;
        ng = cg + dg;
        nb = cb + db;
        // FIXED (was ORIGINAL QUIRK): clamp each channel independently based on its own value.
        if (nr < 0) nr = 0; else if (nr > 0xf8) nr = 0xf8;
        if (ng < 0) ng = 0; else if (ng > 0xf8) ng = 0xf8;
        if (nb < 0) nb = 0; else if (nb > 0xf8) nb = 0xf8;

        f.colour = (WORD)(((((nr & 0xf8) << 5) | (ng & 0xf8)) << 2) | ((nb & 0xf8) >> 3));

        DWORD paper = g_compoundBubblePaper;
        int pr = (paper >> 7) & 0xf8;
        int pg = (paper >> 2) & 0xf8;
        int pb = (paper << 3) & 0xf8;
        int sr = ((pr + nr) / 2) & 0xf8;
        int sg = ((pg + ng) / 2) & 0xf8;
        int sb = ((pb + nb) / 2) & 0xf8;
        return (WORD)((((sr << 5) | sg) << 2) | (sb >> 3));
    }

    if (g_pixelFormat == 2) {
        int tr = r & 0xf8;
        int tg = g & 0xfc;
        int tb = b & 0xf8;
        cr = (f.colour >> 8) & 0xf8;
        cg = (f.colour >> 3) & 0xfc;
        cb = (f.colour << 3) & 0xf8;
        if (tr > cr) dr = 8;
        else if (tr < cr) dr = -8;
        if (tg > cg) dg = 4;
        else if (tg < cg) dg = -4;
        if (tb > cb) db = 8;
        else if (tb < cb) db = -8;

        nr = cr + dr;
        ng = cg + dg;
        nb = cb + db;
        if (nr < 0) nr = 0; else if (nr > 0xf8) nr = 0xf8;
        if (ng < 0) ng = 0; else if (ng > 0xfc) ng = 0xfc;
        if (nb < 0) nb = 0; else if (nb > 0xf8) nb = 0xf8;

        f.colour = (WORD)(((((nr & 0xf8) << 5) | (ng & 0xfc)) << 3) | ((nb & 0xf8) >> 3));

        DWORD paper = g_compoundBubblePaper;
        int pr = (paper >> 8) & 0xf8;
        int pg = (paper >> 3) & 0xfc;
        int pb = (paper << 3) & 0xf8;
        int sr = ((pr + nr) / 2) & 0xf8;
        int sg = ((pg + ng) / 2) & 0xfc;
        int sb = ((pb + nb) / 2) & 0xf8;
        return (WORD)((((sr << 5) | sg) << 3) | (sb >> 3));
    }

    // FIXED (was ORIGINAL QUIRK): return 0 instead of the raw red channel for an unknown pixel format.
    return 0;
}
