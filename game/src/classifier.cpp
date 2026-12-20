// Creatures2.exe: the classifier that names a kind of object or one of its scripts (family, genus, species, event).
// Construction, saving and loading, and the comparisons the script lookup uses. Class declaration: src/classifier.h.
//
// Technical notes: expanded from IMPLEMENT_SERIAL(CClassifier, CObject, VERSIONABLE_SCHEMA | 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040e4d0 dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x00445240 scalar deleting destructor (shared by several classes).
#include <windows.h>
#include "classifier.h"

// RE_CLASS(CClassifier)
// RE_HOOK(CreateObject, 0x0040e450)
// RE_HOOK(GetRuntimeClass, 0x0040e4b0)
// RE_HOOK(CClassifier, 0x0040e4e0)
// RE_HOOK(CClassifier, 0x0040e500)
// RE_HOOK(CClassifier, 0x0040e540)
// RE_HOOK(CClassifier, 0x0040e570)
// RE_HOOK(Serialize, 0x0040e590)
// RE_HOOK(SetEvent, 0x0040e650)
// RE_HOOK(IsEqual, 0x0040e670)
// RE_HOOK(Match, 0x0040e6a0)
// RE_HOOK(Assign, 0x0040e750)

static CRuntimeClass* __stdcall CClassifier_GetBaseClass()  // 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CClassifier::classCClassifier = {
    "CClassifier", sizeof(CClassifier), 0x80000001, &CClassifier::CreateObject, &CClassifier_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CClassifier(RUNTIME_CLASS(CClassifier));

// MFC's factory for loading a classifier from a file.
// 0x0040e450
CObject* __stdcall CClassifier::CreateObject()
{
    return new CClassifier;
}

// MFC run-time type information.
// 0x0040e4b0
CRuntimeClass* CClassifier::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CClassifier::classCClassifier;
}

// An empty classifier: all fields 0 (as a pattern, it matches anything).
// 0x0040e4e0
CClassifier::CClassifier()
{
    m_ids = 0;
    m_codes = 0;
}

// Builds a classifier from separate numbers. Only the low 16 bits of event are kept.
// LOGIC NOTE: species is shifted into the top 16 bits without a mask, so it is kept whole up to 0xffff.
// 0x0040e500
CClassifier::CClassifier(BYTE family, BYTE genus, int species, UINT event)
{
    m_ids = (WORD)((family << 8) | genus);
    m_codes = ((DWORD)species << 16) | (event & 0xffff);
}

// Builds a classifier from one packed number, one byte per field: family << 24 | genus << 16 | species << 8 | event
// (the form the macro language uses).
// 0x0040e540
CClassifier::CClassifier(UINT packed)
{
    m_ids = (WORD)(packed >> 16);
    m_codes = ((packed & 0xff00) << 8) | (packed & 0xff);
}

// Copy constructor.
// 0x0040e570
CClassifier::CClassifier(const CClassifier& other)
{
    m_ids = other.m_ids;
    m_codes = other.m_codes;
}

// Saves or loads the classifier: the WORD of family and genus, then the DWORD of species and event (6 bytes in all).
// RECONSTRUCTION NOTE: the original inlines MFC's CArchive << and >> operators, so they are written out on the buffer.
// 0x0040e590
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

// Replaces the event number, keeping family, genus and species (to name another script of the same object).
// 0x0040e650
void CClassifier::SetEvent(UINT event)
{
    m_codes = (m_codes & 0xffff0000) | (event & 0xffff);
}

// True when all four fields are exactly equal (no wildcards).
// 0x0040e670
BOOL CClassifier::IsEqual(const CClassifier& other) const
{
    if (m_ids == other.m_ids && m_codes == other.m_codes) {
        return TRUE;
    }
    return FALSE;
}

// Wildcard comparison: true when every field whose flag is set either equals the pattern's field or is 0 in the
// pattern. Fields whose flag is clear are ignored.
// 0x0040e6a0
BOOL CClassifier::Match(const CClassifier& pattern, BOOL family, BOOL genus, BOOL species, BOOL event) const
{
    UINT result = 1;
    if (family != 0) {
        BYTE patternFamily = (BYTE)(pattern.m_ids >> 8);
        if ((BYTE)(m_ids >> 8) == patternFamily || patternFamily == 0) {
            result = 1;
        } else {
            result = 0;
        }
    }
    if (genus != 0) {
        UINT genusMatch;
        BYTE patternGenus = (BYTE)pattern.m_ids;
        if ((BYTE)m_ids == patternGenus || patternGenus == 0) {
            genusMatch = 1;
        } else {
            genusMatch = 0;
        }
        result = result & genusMatch;
    }
    if (species != 0) {
        UINT speciesMatch;
        WORD patternSpecies = (WORD)(pattern.m_codes >> 16);
        if ((WORD)(m_codes >> 16) == patternSpecies || patternSpecies == 0) {
            speciesMatch = 1;
        } else {
            speciesMatch = 0;
        }
        result = result & speciesMatch;
    }
    WORD patternEvent = (WORD)pattern.m_codes;
    if (event == 0 || (WORD)m_codes == patternEvent || patternEvent == 0) {
        return result;
    }
    return 0;
}

// Copies another classifier into this one.
// 0x0040e750
void CClassifier::Assign(const CClassifier& other)
{
    m_ids = other.m_ids;
    m_codes = other.m_codes;
}
