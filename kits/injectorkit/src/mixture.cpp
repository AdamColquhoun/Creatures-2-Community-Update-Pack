// InjectorKit.exe chemical mixture (the same code as BreedersKit.exe's). It is linked into the program, but no other
// InjectorKit.exe source file refers to it. Class declaration: src/mixture.h.
// Expanded from IMPLEMENT_SERIAL(CMixture, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00404eb0 scalar deleting destructor, 0x00404f50 dynamic
// initializer of _init_CMixture (AFX_CLASSINIT -> AfxClassInit).
#include <windows.h>
#include "mixture.h"

// RE_CLASS(CMixture)
// RE_HOOK(CreateObject, 0x00404e20)
// RE_HOOK(~CMixture, 0x00404ed0)
// RE_HOOK(_GetBaseClass, 0x00404f20)
// RE_HOOK(GetRuntimeClass, 0x00404f30)
// RE_HOOK(Serialize, 0x00404f60)
// (not paired in InjectorKit.exe: AddChemical, ScienceKit.exe 0x00405f00)

const CRuntimeClass CMixture::classCMixture = {
    "CMixture", sizeof(CMixture), 1, &CMixture::CreateObject, &CMixture::_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CMixture(RUNTIME_CLASS(CMixture));

// Creates an empty mixture for MFC serialization (IMPLEMENT_SERIAL).
// 0x00404e20
CObject* __stdcall CMixture::CreateObject()
{
    return new CMixture;
}

// Nothing to do by hand: the strings free themselves.
// 0x00404ed0
CMixture::~CMixture()
{
}

// MFC runtime-class plumbing: the base class is CObject.
// 0x00404f20
CRuntimeClass* __stdcall CMixture::_GetBaseClass()
{
    return RUNTIME_CLASS(CObject);
}

// MFC runtime-class plumbing.
// 0x00404f30
CRuntimeClass* CMixture::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CMixture);
}

// Reads or writes the name, description and chemical / amount pairs.
// 0x00404f60
void CMixture::Serialize(CArchive& ar)
{
    if (ar.IsLoading()) {
        ar >> m_name;
        ar >> m_description;
        int count = 0;
        ar >> count;
        // FIXED (was ORIGINAL BUG): clamp count to [0, 16] and skip any excess entries to prevent buffer overrun.
        if (count < 0) {
            m_count = 0;
        } else {
            m_count = count > 16 ? 16 : count;
            for (int i = 0; i < m_count; i++) {
                ar >> m_chemicals[i];
                ar >> m_amounts[i];
            }
            for (int i = m_count; i < count; i++) {
                BYTE dummyChemical, dummyAmount;
                ar >> dummyChemical;
                ar >> dummyAmount;
            }
        }
    } else {
        int count = m_count;
        if (count < 0)
            count = 0;
        else if (count > 16)
            count = 16;
        ar << m_name;
        ar << m_description;
        ar << count;
        for (int i = 0; i < count; i++) {
            ar << m_chemicals[i];
            ar << m_amounts[i];
        }
    }
}
