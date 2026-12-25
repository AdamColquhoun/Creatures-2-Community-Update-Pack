// Blackboard: the members of the word-teaching machine (see blackboard.h). It loads words from the
// world's vocabulary list, paints the current word into its own sprite, tells creatures about the word
// so they can learn it, and lets the player type a new word.
//
// Related files: blackboard.h, macro.cpp (the CAOS commands "vocb", "vcb1", "word", "emit"),
// creature.cpp (LearnWord), file_path.cpp (HandleTypedKey, the keyboard typing), image.h (DrawText).
//
// Technical notes: Creatures2.exe class Blackboard. Class declaration: src/blackboard.h.
// Expanded from IMPLEMENT_SERIAL(Blackboard, CompoundObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated,
// not reconstructed as source: the scalar deleting destructor 0x004405f0 (the implicit ~Blackboard is ~CompoundObject),
// the class's AFX_CLASSINIT 0x004379a0, and 0x00440bb0 (an inline pixel-buffer allocation of CImage::Lock, which Draw
// inlines here; the source calls Lock).
#include <windows.h>
#include <string.h>
#include "blackboard.h"
#include "image.h"
#include "gallery.h"
#include "entity.h"
#include "pointer_tool.h"

// RE_CLASS(Blackboard)
// RE_HOOK(CreateObject, 0x00437920)
// RE_HOOK(GetRuntimeClass, 0x00437980)
// RE_HOOK(Serialize, 0x00439220)
// RE_HOOK(Init, 0x00440580)
// RE_HOOK(SetWords, 0x00440680)
// RE_HOOK(SetWord, 0x004407b0)
// RE_HOOK(Draw, 0x00440890)
// RE_HOOK(Speak, 0x00440c60)
// RE_HOOK(GetWordId, 0x00440cd0)
// RE_HOOK(SetEditing, 0x00440ce0)
// RE_HOOK(Slotdc, 0x00440dc0)
// RE_HOOK(SayTyped, 0x00440d40)
// RE_HOOK(TypeText, 0x00440d70)
// Also here, installed by hand (overloaded constructors; the validation tools cannot name them): Blackboard() 0x004405d0,
// Blackboard(CGallery*, DWORD, DWORD, DWORD, BYTE, BYTE) 0x00440620; and the pixel fill FillPixels 0x00440be0

static CRuntimeClass* __stdcall Blackboard_GetBaseClass()  // 0x00437a10 (folded with CompoundObject::GetRuntimeClass)
{
    return RUNTIME_CLASS(CompoundObject);
}

const CRuntimeClass Blackboard::classBlackboard = {
    "Blackboard", sizeof(Blackboard), 0x80000002, &Blackboard::CreateObject, &Blackboard_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Blackboard(RUNTIME_CLASS(Blackboard));

// Fills a rectangle of a 16-bit pixel buffer with one colour; used to wipe the blackboard's text field.
// 0x00440be0 (an inline helper of the image's pixel buffer, emitted here): the rectangle of a `pitch` pixels wide buffer
// gets the colour
BOOL FillPixels(void** pixels, const RECT* rect, WORD colour, int pitch)
{
    if (pixels == NULL || *pixels == NULL || rect == NULL || pitch <= 0) {
        return FALSE;
    }
    if (rect->right <= rect->left || rect->bottom <= rect->top) {
        return TRUE;
    }
    WORD* row = static_cast<WORD*>(*pixels) + rect->top * pitch + rect->left;
    UINT width = rect->right - rect->left;
    int rows = rect->bottom - rect->top;
    while (rows != 0) {
        for (UINT k = 0; k < width; k++) {
            row[k] = colour;
        }
        row += pitch;
        rows--;
    }
    return TRUE;
}

// An empty blackboard for the loader to fill in.
// 0x004405d0
Blackboard::Blackboard()
{
    Init();
}

// A new blackboard with its colours and the place on part 0's image where the word is drawn.
// 0x00440620
Blackboard::Blackboard(CGallery* gallery, DWORD paper, DWORD ink, DWORD shade, BYTE textX, BYTE textY)
    : CompoundObject(gallery)
{
    Init();
    m_paper = paper;
    m_ink = ink;
    m_shade = shade;
    m_textX = textX;
    m_textY = textY;
}

// MFC factory: makes an empty blackboard for the loader to fill in.
// 0x00437920
CObject* __stdcall Blackboard::CreateObject()
{
    return new Blackboard;
}

// MFC run-time type information.
// 0x00437980
CRuntimeClass* Blackboard::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Blackboard::classBlackboard;
}

// Saves or loads the blackboard: the three colours, the text position, then each word slot as its
// vocabulary id and its first 11 characters. Schema 2 stores the colours as DWORDs and 48 words;
// older (schema 1) worlds store the colours as bytes and only 16 words.
// 0x00439220
void Blackboard::Serialize(CArchive& ar)
{
    CompoundObject::Serialize(ar);
    if (ar.IsLoading()) {
        if (m_value1e0 == 2) {
            if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
                ar.FillBuffer((UINT)((ar.m_lpBufCur - ar.m_lpBufMax) + 4));
            }
            m_paper = *(DWORD*)ar.m_lpBufCur;
            ar.m_lpBufCur += 4;
            if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
                ar.FillBuffer((UINT)((ar.m_lpBufCur - ar.m_lpBufMax) + 4));
            }
            m_ink = *(DWORD*)ar.m_lpBufCur;
            ar.m_lpBufCur += 4;
            if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
                ar.FillBuffer((UINT)((ar.m_lpBufCur - ar.m_lpBufMax) + 4));
            }
            m_shade = *(DWORD*)ar.m_lpBufCur;
            ar.m_lpBufCur += 4;
        } else {
            if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
                ar.FillBuffer((UINT)((ar.m_lpBufCur - ar.m_lpBufMax) + 1));
            }
            BYTE paper = *ar.m_lpBufCur;
            ar.m_lpBufCur += 1;
            if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
                ar.FillBuffer((UINT)((ar.m_lpBufCur - ar.m_lpBufMax) + 1));
            }
            BYTE ink = *ar.m_lpBufCur;
            ar.m_lpBufCur += 1;
            if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
                ar.FillBuffer((UINT)((ar.m_lpBufCur - ar.m_lpBufMax) + 1));
            }
            BYTE shade = *ar.m_lpBufCur;
            ar.m_lpBufCur += 1;
            // ORIGINAL QUIRK: an old file's one-byte colour becomes a DWORD 0x000000nn, i.e. a shade of red only
            m_paper = paper;
            m_ink = ink;
            m_shade = shade;
        }
        if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
            ar.FillBuffer((UINT)((ar.m_lpBufCur - ar.m_lpBufMax) + 1));
        }
        m_textX = *ar.m_lpBufCur;
        ar.m_lpBufCur += 1;
        ar >> m_textY;
        int count = 0x30;
        if (m_value1e0 != 2) {
            count = 0x10;
        }
        int i = 0;
        if (count != 0) {
            do {
                ar >> m_wordIds[i];
                int k = 0;
                do {
                    ar >> (BYTE&)m_words[i][k];
                    k++;
                } while (k < 11);
                m_words[i][11] = '\0';
                // An inlined strlen: `left` ends at -(length + 2), so -13 means the saved text is exactly 11
                // characters. Such a word was probably cut short when saved, so it is fetched again in full
                // from the vocabulary list by its id.
                int left = -1;
                const char* p = m_words[i];
                char c;
                do {
                    if (left == 0) {
                        break;
                    }
                    left--;
                    c = *p++;
                } while (c != '\0');
                if (left == -13) {
                    SetWord(i, m_wordIds[i]);
                }
                i++;
            } while (i < count);
        }
        return;
    }
    // Storing (always schema 2: DWORD colours and all 48 words). Only 11 characters of each word are written.
    if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
        ar.Flush();
    }
    *(DWORD*)ar.m_lpBufCur = m_paper;
    ar.m_lpBufCur += 4;
    if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
        ar.Flush();
    }
    *(DWORD*)ar.m_lpBufCur = m_ink;
    ar.m_lpBufCur += 4;
    if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
        ar.Flush();
    }
    *(DWORD*)ar.m_lpBufCur = m_shade;
    ar.m_lpBufCur += 4;
    if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
        ar.Flush();
    }
    *ar.m_lpBufCur = m_textX;
    ar.m_lpBufCur += 1;
    if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
        ar.Flush();
    }
    *ar.m_lpBufCur = m_textY;
    ar.m_lpBufCur += 1;
    int i = 0;
    do {
        if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
            ar.Flush();
        }
        *(int*)ar.m_lpBufCur = m_wordIds[i];
        ar.m_lpBufCur += 4;
        int k = 0;
        do {
            if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
                ar.Flush();
            }
            *ar.m_lpBufCur = (BYTE)m_words[i][k];
            ar.m_lpBufCur += 1;
            k++;
        } while (k < 11);
        i++;
    } while (i < 48);
}

// Clears every word slot, the colours and the text position.
// 0x00440580
void Blackboard::Init()
{
    for (int i = 0; i < 48; i++) {
        m_words[i][0] = '\0';
        m_wordIds[i] = 0;
    }
    m_editing = 0;
    m_shade = 0;
    m_ink = 0;
    m_paper = 0;
    m_textY = 0;
    m_textX = 0;
}

// Copies `count` words from the vocabulary list, starting at word number `start`, into the slots from
// `first` onwards. The list is one string with the words separated by '|'.
// LOGIC NOTE: if the list runs out before `count` words, the last word copied is not terminated, so
// characters from the slot's previous word may still follow it.
// 0x00440680
void Blackboard::SetWords(int first, int start, int count)
{
    if (first < 0 || first >= 48 || count <= 0 || g_doc == NULL) {
        return;
    }
    if (start < 0) {
        start = 0;
    }
    const char* rawWords = *reinterpret_cast<const char**>(g_doc + 0x240);
    if (rawWords == NULL) {
        return;
    }
    CString words;
    words = rawWords;
    const char* text = (const char*)words;
    int length = words.GetLength();
    int bars = 0;
    int index = 0;
    int pos = 0;
    if (start != 0) {
        do {
            pos = index;
            if (length <= index) {
                break;
            }
            pos = index + 1;
            if (text[index] == '|') {
                bars++;
            }
            index = pos;
        } while (bars != start);
    }
    int n = 0;
    char* word = m_words[first];
    char* wordStart = word;
    char* p = word;
    do {
        if (n + first > 47 || length <= pos) {
            break;
        }
        // FIXED (was ORIGINAL BUG): when a word exceeds 24 characters, skip the remainder up to the next '|'
        // instead of spilling it into the next slot; also NUL-terminate the last word if the list ends without '|'.
        if (text[pos] == '|') {
            m_wordIds[n + first] = start + n;
            *p = '\0';
            n++;
            word = word + 25;
            wordStart = word;
            p = word;
            pos++;
        } else if ((int)(p - wordStart) >= 24) {
            while (pos < length && text[pos] != '|') {
                pos++;
            }
            m_wordIds[n + first] = start + n;
            *p = '\0';
            n++;
            word = word + 25;
            wordStart = word;
            p = word;
            if (pos < length && text[pos] == '|') {
                pos++;
            }
        } else {
            *p = text[pos];
            p++;
            pos++;
        }
    } while (n != count);
    if (n != count && n + first <= 47 && p != wordStart) {
        m_wordIds[n + first] = start + n;
        *p = '\0';
    }
}

// Puts word number `index` of the vocabulary list into one slot. If the list has fewer words, the id
// is still stored but the slot's text is left as it was.
// 0x004407b0
void Blackboard::SetWord(int slot, int index)
{
    if (slot < 0 || slot >= 48 || g_doc == NULL) {
        return;
    }
    const char* rawWords = *reinterpret_cast<const char**>(g_doc + 0x240);
    if (rawWords == NULL) {
        return;
    }
    CString words;
    words = rawWords;
    const char* text = (const char*)words;
    int bars = 0;
    m_wordIds[slot] = index;
    int length = words.GetLength();
    int done = 0;
    int pos = 0;
    int scan = 0;
    if (index > 0) {
        do {
            pos = scan;
            if (length <= scan) {
                break;
            }
            pos = scan + 1;
            if (text[scan] == '|') {
                bars = bars + 1;
            }
            scan = pos;
        } while (bars != index);
    }
    char* dest = m_words[slot];
    char* start = dest;
    do {
        if (length <= pos) {
            break;
        }
        if (text[pos] == '|' || 0x17 < (int)(dest - start)) {
            done = done + 1;
            *dest = '\0';
            // FIXED (was ORIGINAL QUIRK): removed dead `start = dest;` assignment at loop exit.
        } else {
            *dest = text[pos];
            dest = dest + 1;
        }
        pos = pos + 1;
    } while (done == 0);
    if (done == 0 && dest != start) {
        *dest = '\0';
    }
}

// Paints the blackboard's screen: wipes the 60 x 12 pixel text field to the paper colour and, if `text`
// is set, draws the current word in it (at most 10 characters; while typing, 9 and a '_' cursor).
// The drawing goes straight into the sprite's pixels, so it shows on the next redraw.
// 0x00440890
void Blackboard::Draw(BOOL text)
{
    Entity* part = m_parts[0].entity;
    if (part == NULL || part->m_owner == NULL || part->m_owner->m_size <= 0) {
        return;
    }
    // FIXED (was ORIGINAL QUIRK): initialise the three colours to 0 so they are never used uninitialised
    // if g_pixelFormat is neither 555 nor 565.
    WORD paper = 0, ink = 0, shade = 0;
    if (g_pixelFormat == 1) {
        paper = ToPixel555(m_paper);
        ink = ToPixel555(m_ink);
        shade = ToPixel555(m_shade);
    } else if (g_pixelFormat == 2) {
        paper = ToPixel565(m_paper);
        ink = ToPixel565(m_ink);
        shade = ToPixel565(m_shade);
    }
    RECT field;
    field.left = m_textX;
    field.top = m_textY;
    field.right = m_textX + 60;
    field.bottom = m_textY + 12;
    CGallery* gallery = part->m_owner;
    int frame = part->m_flag8;
    if (gallery->m_size <= frame) {
        frame = gallery->m_size - 1;
    }
    if (frame < 0) {
        frame = 0;
    }
    CImage* image = &gallery->m_images[frame];
    if (image->Lock()) {
        RECT clipped = field;
        if (clipped.left < 0) {
            clipped.left = 0;
        }
        if (clipped.top < 0) {
            clipped.top = 0;
        }
        if (clipped.right > (LONG)image->m_dim10) {
            clipped.right = (LONG)image->m_dim10;
        }
        if (clipped.bottom > (LONG)image->m_dim12) {
            clipped.bottom = (LONG)image->m_dim12;
        }
        if (!FillPixels(&image->m_data, &clipped, paper, image->m_dim10)) {
            ThrowLastError();
        }
    }
    if (text) {
        char word[32];
        // FIXED (was ORIGINAL BUG): range-check m_vars[0] against 0..47 and bound the copy to 24 characters.
        int slot = m_vars[0];
        if (slot >= 0 && slot < 48) {
            lstrcpynA(word, m_words[slot], 25);
        } else {
            word[0] = '\0';
        }
        if (!m_editing) {
            if (strlen(word) > 10) {
                word[10] = '\0';
            }
        } else {
            size_t len = strlen(word);
            if (len > 9) {
                len = 9;
            }
            word[len] = '_';
            word[len + 1] = '\0';
        }
        frame = part->m_flag8;
        if (gallery->m_size <= frame) {
            frame = gallery->m_size - 1;
        }
        if (frame < 0) {
            frame = 0;
        }
        gallery->m_images[frame].DrawText(m_textX, m_textY, (const BYTE*)word, paper, ink, shade);
    }
    Redraw();
}

// Teaches the current word, if any. Aloud: creatures in earshot are told (message 7) and a speech
// bubble shows the word (duration 0x14). Otherwise: only creatures looking at the blackboard are told.
// 0x00440c60
void Blackboard::Speak(BOOL aloud)
{
    int slot = m_vars[0];
    if (slot < 0 || slot >= 48) {
        return;
    }
    if (m_words[slot][0] != '\0') {
        if (aloud) {
            PostToCreaturesInSight(this, 7, 0, 0, 0);  // 7: a word to learn (see Creature's handler)
            MakeBubble(m_words[slot], 0x14, FALSE, 0, 9999);
            return;
        }
        PostToCreaturesInView(this, 7, 0, 0, 0);
    }
}

// The vocabulary id of the current word; a creature that learns the word uses it.
// 0x00440cd0
int Blackboard::GetWordId()
{
    // this+0x44  -> Object::m_vars[0] (int, the current word index)
    // this+0x7dc -> Blackboard::m_wordIds (int[48], 4-byte stride)
    // FIXED (was ORIGINAL BUG): range-check m_vars[0] against 0..47 before indexing m_wordIds.
    int slot = m_vars[0];
    if (slot < 0 || slot >= 48) {
        return 0;
    }
    return m_wordIds[slot];
}

// Starts or stops typing. Starting makes the blackboard the keyboard target and empties the current
// word; stopping hands the keyboard back to the pointer. Either way the screen is redrawn.
// 0x00440ce0
void Blackboard::SetEditing(BOOL editing)
{
    if (!editing) {
        ClearHelpTarget(this);
        m_editing = 0;
        Draw(TRUE);
        return;
    }
    SetHelpTarget(this, 0x18, 0xc1);  // at most 24 characters; letters, '-' and accented letters
    m_editing = 1;
    if (m_vars[0] >= 0 && m_vars[0] < 48) {
        m_words[m_vars[0]][0] = '\0';
    }
    Draw(TRUE);
}

// Called by the world update (objects with m_value1f5 bit 0): if the player scrolls the blackboard out of view while typing, typing stops.
// 0x00440dc0
void Blackboard::Slotdc()
{
    if (m_editing != 0) {
        if (Object::GetAudibility() == 0) {
            SetEditing(FALSE);
        }
    }
}

// Return was pressed: the typed text becomes the word and typing ends.
// 0x00440d40
void Blackboard::SayTyped(const char* text)
{
    this->TypeText(text);
    SetEditing(FALSE);
    // FIXED (was ORIGINAL QUIRK): removed redundant Draw(TRUE) since SetEditing(FALSE) already redraws.
}

// A key was typed: the current word becomes the text typed so far, and the screen is redrawn.
// 0x00440d70
void Blackboard::TypeText(const char* text)
{
    int slot = m_vars[0];
    if (slot >= 0 && slot < 48) {
        if (text != NULL) {
            strncpy(m_words[slot], text, 24);
            m_words[slot][24] = '\0';
        } else {
            m_words[slot][0] = '\0';
        }
    }
    Draw(TRUE);
}
