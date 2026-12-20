// NornVerter.exe's copy of the Creatures2.exe classifier: the family / genus / species / event number that names a kind
// of object or a script. Class declaration: src/classifier.h.
// Expanded from IMPLEMENT_SERIAL(CClassifier, CObject, VERSIONABLE_SCHEMA | 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: Creatures2.exe 0x0040e4d0 dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x0040d9e0 scalar deleting destructor (shared by several classes).
#include <windows.h>
#include "classifier.h"

// RE_CLASS(CClassifier)
// RE_HOOK(CreateObject, 0x00404900)
// RE_HOOK(GetRuntimeClass, 0x00404960)
// RE_HOOK(CClassifier, 0x00404990)
// RE_HOOK(CClassifier, 0x004049b0)
// RE_HOOK(CClassifier, 0x004049f0)
// RE_HOOK(CClassifier, 0x00404a20)
// RE_HOOK(Serialize, 0x00404a40)
// (not linked into NornVerter.exe: SetEvent, Creatures2.exe 0x0040e650)
// (not linked into NornVerter.exe: IsEqual, Creatures2.exe 0x0040e670)
// (not linked into NornVerter.exe: Match, Creatures2.exe 0x0040e6a0)
// RE_HOOK(Assign, 0x00404b00)

static CRuntimeClass* __stdcall CClassifier_GetBaseClass()  // Creatures2.exe 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CClassifier::classCClassifier = {
    "CClassifier", sizeof(CClassifier), 0x80000001, &CClassifier::CreateObject, &CClassifier_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CClassifier(RUNTIME_CLASS(CClassifier));

// MFC factory used when a classifier is read from an archive.
// 0x00404900
CObject* __stdcall CClassifier::CreateObject()
{
    return new CClassifier;
}

// Returns the CClassifier runtime class.
// 0x00404960
CRuntimeClass* CClassifier::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CClassifier::classCClassifier;
}

// All zero (matches anything as a pattern).
// 0x00404990
CClassifier::CClassifier()
{
    m_ids = 0;
    m_codes = 0;
}

// From its four parts.
// 0x004049b0
CClassifier::CClassifier(BYTE family, BYTE genus, int species, UINT event)
{
    m_ids = (WORD)((family << 8) | genus);
    m_codes = ((DWORD)species << 16) | (event & 0xffff);
}

// From the old one-DWORD form, family << 24 | genus << 16 | species << 8 | event (used by old script lists).
// 0x004049f0
CClassifier::CClassifier(UINT packed)
{
    m_ids = (WORD)(packed >> 16);
    m_codes = ((packed & 0xff00) << 8) | (packed & 0xff);
}

// Copy constructor.
// 0x00404a20
CClassifier::CClassifier(const CClassifier& other)
{
    m_ids = other.m_ids;
    m_codes = other.m_codes;
}

// Saves or loads the two packed fields (a WORD and a DWORD); m_unused6 is not saved.
// RECONSTRUCTION NOTE: CArchive's inline operator<< / >> written out, as the compiler expanded them.
// 0x00404a40
void CClassifier::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
    {
        WORD ids = m_ids;
        if (ar.m_lpBufCur + sizeof(WORD) > ar.m_lpBufMax)
            ar.Flush();
        *(WORD*)ar.m_lpBufCur = ids;
        ar.m_lpBufCur += sizeof(WORD);

        DWORD codes = m_codes;
        if (ar.m_lpBufCur + sizeof(DWORD) > ar.m_lpBufMax)
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = codes;
        ar.m_lpBufCur += sizeof(DWORD);
        return;
    }

    if (ar.m_lpBufCur + sizeof(WORD) > ar.m_lpBufMax)
        ar.FillBuffer(sizeof(WORD) - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_ids = *(WORD*)ar.m_lpBufCur;
    ar.m_lpBufCur += sizeof(WORD);

    if (ar.m_lpBufCur + sizeof(DWORD) > ar.m_lpBufMax)
        ar.FillBuffer(sizeof(DWORD) - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_codes = *(DWORD*)ar.m_lpBufCur;
    ar.m_lpBufCur += sizeof(DWORD);
}

// Copies another classifier.
// 0x00404b00
void CClassifier::Assign(const CClassifier& other)
{
    m_ids = other.m_ids;
    m_codes = other.m_codes;
}
