// ScienceKit.exe chemical mixture (shared kit code, as in ObservationKit.exe; AddChemical is ScienceKit's own): the
// syringe page's set of chemicals to inject. Class declaration: src/mixture.h.
// Expanded from IMPLEMENT_SERIAL(CMixture, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00405ce0 scalar deleting destructor, 0x00405d80 dynamic
// initializer of _init_CMixture (AFX_CLASSINIT -> AfxClassInit).
#include <windows.h>
#include "mixture.h"

// RE_CLASS(CMixture)
// RE_HOOK(CreateObject, 0x00405c50)
// RE_HOOK(~CMixture, 0x00405d00)
// RE_HOOK(_GetBaseClass, 0x00405d50)
// RE_HOOK(GetRuntimeClass, 0x00405d60)
// RE_HOOK(Serialize, 0x00405d90)
// RE_HOOK(AddChemical, 0x00405f00)

const CRuntimeClass CMixture::classCMixture = {
    "CMixture", sizeof(CMixture), 1, &CMixture::CreateObject, &CMixture::_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CMixture(RUNTIME_CLASS(CMixture));

// Creates an empty mixture when an archive is read (IMPLEMENT_SERIAL).
// 0x00405c50
CObject* __stdcall CMixture::CreateObject()
{
    return new CMixture;
}

// Nothing to do: the strings clean themselves up.
// 0x00405d00
CMixture::~CMixture()
{
}

// MFC runtime-class plumbing: the base class is CObject.
// 0x00405d50
CRuntimeClass* __stdcall CMixture::_GetBaseClass()
{
    return RUNTIME_CLASS(CObject);
}

// MFC runtime-class plumbing.
// 0x00405d60
CRuntimeClass* CMixture::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CMixture);
}

// Loads or saves the name, description and chemical / amount pairs.
// 0x00405d90
void CMixture::Serialize(CArchive& ar)
{
    if (ar.IsLoading()) {
        ar >> m_name;
        ar >> m_description;
        ar >> m_count;
        // ORIGINAL BUG: the count read from the file is not checked: more than 16 overruns m_chemicals / m_amounts
        for (int i = 0; i < m_count; i++) {
            ar >> m_chemicals[i];
            ar >> m_amounts[i];
        }
    } else {
        ar << m_name;
        ar << m_description;
        ar << m_count;
        for (int i = 0; i < m_count; i++) {
            ar << m_chemicals[i];
            ar << m_amounts[i];
        }
    }
}

// Adds one chemical and its amount to the end of the mixture.
// 0x00405f00 (ScienceKit.exe only; CSyringePage 0x0041118e builds its mixture with it)
void CMixture::AddChemical(BYTE chemical, BYTE amount)
{
    // ORIGINAL BUG: no check against the 16 entries the arrays hold. CSyringePage::LoadMixtures adds every pair on a
    // line of the mixtures file, so a line with more than 16 chemicals writes past m_chemicals / m_amounts.
    m_chemicals[m_count] = chemical;
    m_amounts[m_count] = amount;
    m_count++;
}
