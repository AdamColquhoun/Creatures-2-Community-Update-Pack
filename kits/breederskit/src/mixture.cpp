// BreedersKit.exe chemical mixture (shared kit code, ported from ObservationKit.exe). Class declaration: src/mixture.h.
// Expanded from IMPLEMENT_SERIAL(CMixture, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00406020 scalar deleting destructor, 0x004060c0 dynamic
// initializer of _init_CMixture (AFX_CLASSINIT -> AfxClassInit).
#include <windows.h>
#include "mixture.h"

// RE_CLASS(CMixture)
// RE_HOOK(CreateObject, 0x00405f90)
// RE_HOOK(~CMixture, 0x00406040)
// RE_HOOK(_GetBaseClass, 0x00406090)
// RE_HOOK(GetRuntimeClass, 0x004060a0)
// RE_HOOK(Serialize, 0x004060d0)
// (not paired in BreedersKit.exe: AddChemical, ScienceKit.exe 0x00405f00)

const CRuntimeClass CMixture::classCMixture = {
    "CMixture", sizeof(CMixture), 1, &CMixture::CreateObject, &CMixture::_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CMixture(RUNTIME_CLASS(CMixture));

// Creates an empty mixture when an archive is read (IMPLEMENT_SERIAL).
// 0x00405f90
CObject* __stdcall CMixture::CreateObject()
{
    return new CMixture;
}

// Nothing to do: the strings clean themselves up.
// 0x00406040
CMixture::~CMixture()
{
}

// MFC runtime-class plumbing: the base class is CObject.
// 0x00406090
CRuntimeClass* __stdcall CMixture::_GetBaseClass()
{
    return RUNTIME_CLASS(CObject);
}

// MFC runtime-class plumbing.
// 0x004060a0
CRuntimeClass* CMixture::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CMixture);
}

// Loads or saves the name, description and chemical / amount pairs.
// 0x004060d0
void CMixture::Serialize(CArchive& ar)
{
    if (ar.IsLoading()) {
        ar >> m_name;
        ar >> m_description;
        int count = 0;
        ar >> count;
        if (count < 0) {
            count = 0;
        }
        // FIXED (was ORIGINAL BUG): bounds-check count against the 16-entry arrays while keeping the archive stream aligned
        m_count = count <= 16 ? count : 16;
        for (int i = 0; i < count; i++) {
            BYTE chemical = 0;
            BYTE amount = 0;
            ar >> chemical;
            ar >> amount;
            if (i < 16) {
                m_chemicals[i] = chemical;
                m_amounts[i] = amount;
            }
        }
    } else {
        int count = m_count;
        if (count < 0) {
            count = 0;
        } else if (count > 16) {
            count = 16;
        }
        ar << m_name;
        ar << m_description;
        ar << count;
        for (int i = 0; i < count; i++) {
            ar << m_chemicals[i];
            ar << m_amounts[i];
        }
    }
}

