// ObservationKit.exe chemical mixture: a named set of chemicals and amounts, saved with MFC serialization. Shared
// with the Injector and Breeder's kits; nothing in this kit appears to use it beyond registering the class.
// Class declaration: src/mixture.h.
// Expanded from IMPLEMENT_SERIAL(CMixture, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00405e70 scalar deleting destructor, 0x00405f10 dynamic
// initializer of _init_CMixture (AFX_CLASSINIT -> AfxClassInit).
#include <windows.h>
#include "mixture.h"

// RE_CLASS(CMixture)
// RE_HOOK(CreateObject, 0x00405de0)
// RE_HOOK(~CMixture, 0x00405e90)
// RE_HOOK(_GetBaseClass, 0x00405ee0)
// RE_HOOK(GetRuntimeClass, 0x00405ef0)
// RE_HOOK(Serialize, 0x00405f20)

// RECONSTRUCTION NOTE: ScienceKit.exe's AddChemical (at 0x00405f00 there) has no counterpart in this kit.
const CRuntimeClass CMixture::classCMixture = {
    "CMixture", sizeof(CMixture), 1, &CMixture::CreateObject, &CMixture::_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CMixture(RUNTIME_CLASS(CMixture));

// Creates an empty mixture when an archive is read (IMPLEMENT_SERIAL).
// 0x00405de0
CObject* __stdcall CMixture::CreateObject()
{
    return new CMixture;
}

// Nothing to do: the strings clean themselves up.
// 0x00405e90
CMixture::~CMixture()
{
}

// MFC runtime-class plumbing: the base class is CObject.
// 0x00405ee0
CRuntimeClass* __stdcall CMixture::_GetBaseClass()
{
    return RUNTIME_CLASS(CObject);
}

// MFC runtime-class plumbing.
// 0x00405ef0
CRuntimeClass* CMixture::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CMixture);
}

// Loads or saves the name, description and chemical / amount pairs.
// 0x00405f20
void CMixture::Serialize(CArchive& ar)
{
    if (ar.IsLoading()) {
        ar >> m_name;
        ar >> m_description;
        ar >> m_count;
        // FIXED (was ORIGINAL BUG): bounds-check loaded count against array capacity (16) and drain any excess entries
        int fileCount = m_count;
        if (fileCount < 0)
            fileCount = 0;
        m_count = fileCount > 16 ? 16 : fileCount;
        for (int i = 0; i < fileCount; i++) {
            BYTE chem = 0;
            BYTE amt = 0;
            ar >> chem;
            ar >> amt;
            if (i < 16) {
                m_chemicals[i] = chem;
                m_amounts[i] = amt;
            }
        }
    } else {
        int count = m_count;
        if (count < 0)
            count = 0;
        if (count > 16)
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
