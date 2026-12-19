// NornVerter.exe's copy of Voice (a creature's speech sounds) from Creatures 2. Class declaration and overview:
// src/voice.h. Expanded from IMPLEMENT_SERIAL(Voice, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// the scalar deleting destructor 0x00412bc0. The destructor 0x00406dc0 (shared) is written out below for linking.
#include <windows.h>
#include "voice.h"

// RE_CLASS(Voice)
// RE_HOOK(CreateObject, 0x00412a90)
// RE_HOOK(GetRuntimeClass, 0x00412af0)
// RE_HOOK(Voice, 0x00412b20)
// RE_HOOK(Serialize, 0x00412be0)
// (not linked into NornVerter.exe: PickSyllable, Creatures2.exe 0x0045c780)
// (not linked into NornVerter.exe: GetSyllable, Creatures2.exe 0x0045c830)
// (not linked into NornVerter.exe: SetSentence, Creatures2.exe 0x0045c920)
// (not linked into NornVerter.exe: NextSound, Creatures2.exe 0x0045ca40)
// (not linked into NornVerter.exe: GetDuration, Creatures2.exe 0x0045cb40)
// (not linked into NornVerter.exe: LoadFile, Creatures2.exe 0x0045cb50)

// MFC class record: Voice names CObject as its base.
static CRuntimeClass* __stdcall Voice_GetBaseClass()  // Creatures2.exe 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass Voice::classVoice = {
    "Voice", sizeof(Voice), 1, &Voice::CreateObject, &Voice_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Voice(RUNTIME_CLASS(Voice));

// MFC factory used when a saved creature is loaded.
// 0x00412a90
CObject* __stdcall Voice::CreateObject()
{
    return new Voice;
}

// MFC run-time type information.
// 0x00412af0
CRuntimeClass* Voice::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Voice::classVoice;
}

// An empty voice: no sentence, no allowed syllables, every sound silent with a length of 1 tick.
// 0x00412b20
Voice::Voice()
{
    m_name = "";
    m_field24c = 1;
    m_field250 = 0;

    DWORD* block = &m_block[0][0];
    for (int n = 0x51; n != 0; n--) { // 81 = 3 x 27 masks
        *block++ = 0;
    }

    for (int i = 0; i < 32; i++) {
        m_a[i] = 0;
        m_b[i] = 1;
    }
}

// Nothing of its own: m_name, then CObject, are destroyed. Compiler-generated in the original, where the body is shared
// with another class's identical one; written out for linking, as the header declares it.
// 0x00406dc0
Voice::~Voice()
{
}

// Saves or loads the three mask tables, then the 32 (sound, length) pairs. The current sentence is not saved.
// 0x00412be0
// the masks row by row, then each syllable's sound and delay; NornVerter.exe loads the sounds as saved (Creatures2.exe
// zeroes the first four)
void Voice::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        for (int position = 0; position < NUM_POSITIONS; position++) {
            for (int letter = 0; letter < NUM_LETTERS; letter++) {
                ar << m_block[position][letter];
            }
        }
        for (int i = 0; i < NUM_SYLLABLES; i++) {
            ar << m_a[i] << m_b[i];
        }
    } else {
        for (int position = 0; position < NUM_POSITIONS; position++) {
            for (int letter = 0; letter < NUM_LETTERS; letter++) {
                ar >> m_block[position][letter];
            }
        }
        for (int i = 0; i < NUM_SYLLABLES; i++) {
            ar >> m_a[i] >> m_b[i];
        }
    }
}
