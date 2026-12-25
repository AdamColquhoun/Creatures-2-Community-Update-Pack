// Creatures2.exe voice: a creature's spoken syllables. Class declaration and overview (including the syllable
// groups): src/voice.h.
//
// Expanded from IMPLEMENT_SERIAL(Voice, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x0045c760 scalar deleting destructor, 0x00411590 destructor (shared).
#include <windows.h>
#include "voice.h"

// RE_CLASS(Voice)
// RE_HOOK(CreateObject, 0x0045c630)
// RE_HOOK(GetRuntimeClass, 0x0045c690)
// RE_HOOK(Voice, 0x0045c6c0)
// RE_HOOK(Serialize, 0x0045cc10)
// RE_HOOK(PickSyllable, 0x0045c780)
// RE_HOOK(GetSyllable, 0x0045c830)
// RE_HOOK(SetSentence, 0x0045c920)
// RE_HOOK(NextSound, 0x0045ca40)
// RE_HOOK(GetDuration, 0x0045cb40)
// RE_HOOK(LoadFile, 0x0045cb50)

// MFC class record: Voice names CObject as its base.
static CRuntimeClass* __stdcall Voice_GetBaseClass()  // 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass Voice::classVoice = {
    "Voice", sizeof(Voice), 1, &Voice::CreateObject, &Voice_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Voice(RUNTIME_CLASS(Voice));

// MFC factory used when a saved world is loaded.
// 0x0045c630
CObject* __stdcall Voice::CreateObject()
{
    return new Voice;
}

// MFC run-time type information.
// 0x0045c690
CRuntimeClass* Voice::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Voice::classVoice;
}

// An empty voice: no sentence, no allowed syllables, every sound silent with a length of 1 tick.
// 0x0045c6c0
Voice::Voice()
{
    m_name = "";
    m_field24c = 1;
    m_field250 = 0;

    DWORD* block = &m_block[0][0];
    for (int n = 0x51; n != 0; n--) {  // 0x51 = 81 = 3 x 27 masks
        *block++ = 0;
    }

    for (int i = 0; i < 32; i++) {
        m_a[i] = 0;
        m_b[i] = 1;
    }
}

// Saves or loads the three mask tables, then the 32 (sound, length) pairs. The current sentence is not saved.
// 0x0045cc10
void Voice::Serialize(CArchive& ar)
{
    int r;
    int k;
    int i;

    if (ar.IsStoring()) {
        r = 3;
        DWORD* block = &m_block[0][0];
        do {
            k = 27;
            do {
                if (ar.m_lpBufCur + sizeof(DWORD) > ar.m_lpBufMax) {
                    ar.Flush();
                }
                *(DWORD*)ar.m_lpBufCur = *block++;
                ar.m_lpBufCur += sizeof(DWORD);
                k--;
            } while (k != 0);
            r--;
        } while (r != 0);

        i = 0;
        do {
            if (ar.m_lpBufCur + sizeof(DWORD) > ar.m_lpBufMax) {
                ar.Flush();
            }
            *(DWORD*)ar.m_lpBufCur = m_a[i];
            ar.m_lpBufCur += sizeof(DWORD);

            if (ar.m_lpBufCur + sizeof(DWORD) > ar.m_lpBufMax) {
                ar.Flush();
            }
            *(DWORD*)ar.m_lpBufCur = m_b[i];
            ar.m_lpBufCur += sizeof(DWORD);
            i++;
        } while (i < 32);
        return;
    }

    r = 3;
    DWORD* block = &m_block[0][0];
    do {
        k = 27;
        do {
            if (ar.m_lpBufCur + sizeof(DWORD) > ar.m_lpBufMax) {
                ar.FillBuffer(sizeof(DWORD) - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
            }
            *block++ = *(DWORD*)ar.m_lpBufCur;
            ar.m_lpBufCur += sizeof(DWORD);
            k--;
        } while (k != 0);
        r--;
    } while (r != 0);

    i = 0;
    do {
        if (ar.m_lpBufCur + sizeof(DWORD) > ar.m_lpBufMax) {
            ar.FillBuffer(sizeof(DWORD) - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        }
        m_a[i] = *(DWORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += sizeof(DWORD);
        if (i < 4) {
            m_a[i] = 0;  // LOGIC NOTE: the syllables for a word gap stay silent whatever the file says
        }

        if (ar.m_lpBufCur + sizeof(DWORD) > ar.m_lpBufMax) {
            ar.FillBuffer(sizeof(DWORD) - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        }
        m_b[i] = *(DWORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += sizeof(DWORD);
        i++;
    } while (i < 32);
}

// Picks the syllable for a letter and its two neighbours (each 0 .. 25 for 'a' .. 'z', 26 for a word gap): a syllable
// allowed by all three position masks, limited to the group for where the gap is (see voice.h). When several are
// allowed, the sum of the three letters chooses one, so the same letters always give the same sound. 32 when none.
// 0x0045c780
int Voice::PickSyllable(int first, int second, int third)
{
    if (first < 0 || first > 26 || second < 0 || second > 26 || third < 0 || third > 26) {
        return 32;
    }
    DWORD mask = m_block[2][third] & m_block[1][second] & m_block[0][first];
    if (second == 26) {
        mask &= 0xf;
    }
    if (first == 26) {
        mask &= 0x7f0;
    }
    if (third == 26) {
        mask &= 0x3f800;
    }
    if (first < 26 && second < 26 && third < 26) {
        mask &= 0xfffc0000;
    }
    if (mask == 0) {
        return 32;
    }
    int found[32];
    int count = 0;
    for (int bit = 0; bit < 32; bit++) {
        if (mask & 1) {
            found[count++] = bit;
        }
        mask >>= 1;
    }
    return found[(second + first + third) % count];
}

// Finds the sound and length of the syllable for three characters of the sentence (' ' and '.' count as a gap).
// When the masks allow no syllable, one is chosen from the right group by the letters' sum.
// LOGIC NOTE: any other character would index the mask tables out of range; SetSentence makes sure only 'a' .. 'z',
// ' ' and '.' reach here.
// 0x0045c830
void Voice::GetSyllable(char first, char second, char third, int* sound, int* delay)
{
    char letters[3];
    letters[0] = first;
    letters[1] = second;
    letters[2] = third;
    for (int i = 0; i < 3; i++) {
        if (letters[i] >= 'a' && letters[i] <= 'z') {
            letters[i] -= 'a';
        } else {
            letters[i] = 26;
        }
    }
    int syllable = PickSyllable(letters[0], letters[1], letters[2]);
    if (syllable >= 32 || syllable < 0) {
        if (letters[1] == 26) {
            syllable = (letters[2] + letters[0] + 26) % 4;
        } else if (letters[0] == 26) {
            syllable = (letters[1] + letters[2] + 26) % 7 + 4;
        } else if (letters[2] == 26) {
            // FIXED (was ORIGINAL BUG): the word-end group is 11 .. 17 (PickSyllable's mask 0x3f800), not 10 .. 16.
            syllable = (letters[1] + letters[0] + 26) % 7 + 11;
        } else {
            syllable = (letters[1] + letters[0] + letters[2]) % 14 + 18;
        }
    }
    if (sound != NULL) {
        *sound = m_a[syllable];
    }
    if (delay != NULL) {
        *delay = m_b[syllable];
    }
}

// Prepares a sentence to say: lower case, only letters and single spaces kept (no space at the start), with a '.' at
// each end as a word gap. Rewinds to the first letter. TRUE when at least one character is left between the dots.
// 0x0045c920
BOOL Voice::SetSentence(const char* text)
{
    if (text == NULL) {
        m_name = "..";
        m_field24c = 1;
        m_field250 = 0;
        return FALSE;
    }
    CString lower(text);
    lower.MakeLower();
    CString sentence(".");
    char last = '\0';
    for (int i = 0; i < lower.GetLength(); i++) {
        char c = lower[i];
        if (c == ' ') {
            if (last != '\0' && last != ' ') {
                sentence += c;
                last = c;
            }
        } else if (c >= 'a' && c <= 'z') {
            sentence += c;
            last = c;
        }
    }
    sentence += ".";
    m_name = sentence;
    m_field24c = 1;
    m_field250 = 0;
    return sentence.GetLength() > 2;
}

// Gives the next syllable that makes a sound, and in *delay the ticks from the start of the sentence to it. Each call
// moves on one letter, or two when the next three are all letters, so long words are spoken faster. FALSE at the end.
// 0x0045ca40
BOOL Voice::NextSound(int* sound, int* delay)
{
    if (sound == NULL || delay == NULL) {
        return FALSE;
    }
    *sound = 0;
    *delay = 0;
    if ((int)m_field24c < 1) {
        return FALSE;
    }
    while ((int)m_field24c < m_name.GetLength() - 1) {
        int pos = m_field24c;
        int length = 0;
        GetSyllable(m_name[pos - 1], m_name[pos], m_name[pos + 1], sound, &length);
        *delay = m_field250;
        m_field250 += length;
        m_field24c = pos + 1;
        if (pos + 1 < m_name.GetLength() - 1) {
            char a = m_name[pos];
            char b = m_name[pos + 1];
            char c = m_name[pos + 2];
            if (a >= 'a' && a <= 'z' && b >= 'a' && b <= 'z' && c >= 'a' && c <= 'z') {
                m_field24c = pos + 2;
            }
        }
        if (*sound != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

// The ticks taken by the syllables walked so far (the whole sentence once NextSound has returned FALSE).
// 0x0045cb40
int Voice::GetDuration()
{
    return m_field250;
}

// Loads a .vce voice file: 32 (sound, length) pairs, then the three tables of 27 masks.
// LOGIC NOTE: the CFile constructor throws if the file is missing, and a short file leaves the rest of the tables as
// they were; there are no checks.
// 0x0045cb50
void Voice::LoadFile(const char* path)
{
    if (path == NULL) {
        return;
    }
    CFile file(path, CFile::modeRead);
    for (int i = 0; i < 32; i++) {
        if (file.Read(&m_a[i], 4) != 4 || i < 4) {
            m_a[i] = 0;
        }
        if (file.Read(&m_b[i], 4) != 4) {
            m_b[i] = 1;
        }
    }
    for (int row = 0; row < 3; row++) {
        for (int k = 0; k < 27; k++) {
            if (file.Read(&m_block[row][k], 4) != 4) {
                m_block[row][k] = 0;
            }
        }
    }
}
