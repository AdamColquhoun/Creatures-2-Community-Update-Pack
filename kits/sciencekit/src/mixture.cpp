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
    static const int kMaxChemicals = sizeof(m_chemicals) / sizeof(m_chemicals[0]);
    if (ar.IsLoading()) {
        ar >> m_name;
        ar >> m_description;
        int count = 0;
        ar >> count;
        if (count < 0)
            count = 0;
        // FIXED (was ORIGINAL BUG): clamp stored m_count to kMaxChemicals (16) and skip any excess pairs on load
        m_count = count < kMaxChemicals ? count : kMaxChemicals;
        for (int i = 0; i < count; i++) {
            BYTE chemical = 0;
            BYTE amount = 0;
            ar >> chemical;
            ar >> amount;
            if (i < kMaxChemicals) {
                m_chemicals[i] = chemical;
                m_amounts[i] = amount;
            }
        }
    } else {
        int count = m_count;
        if (count < 0)
            count = 0;
        else if (count > kMaxChemicals)
            count = kMaxChemicals;
        ar << m_name;
        ar << m_description;
        ar << count;
        for (int i = 0; i < count; i++) {
            ar << m_chemicals[i];
            ar << m_amounts[i];
        }
    }
}

// Adds one chemical and its amount to the end of the mixture.
// 0x00405f00 (ScienceKit.exe only; CSyringePage 0x0041118e builds its mixture with it)
void CMixture::AddChemical(BYTE chemical, BYTE amount)
{
    static const int kMaxChemicals = sizeof(m_chemicals) / sizeof(m_chemicals[0]);
    // FIXED (was ORIGINAL BUG): guard against adding more than 16 entries to m_chemicals / m_amounts
    if (m_count < 0 || m_count >= kMaxChemicals)
        return;
    m_chemicals[m_count] = chemical;
    m_amounts[m_count] = amount;
    m_count++;
}
