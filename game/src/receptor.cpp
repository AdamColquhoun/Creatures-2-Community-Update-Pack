// Creatures2.exe receptor (CReceptor): one chemical receptor gene of an organ. Class declaration: src/receptor.h;
// the receptor logic itself runs in COrgan::ProcessGenes (src/organ.cpp).
// Expanded from IMPLEMENT_SERIAL(CReceptor, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x00445240 scalar deleting destructor (shared by several classes), 0x0044b160 destructor (shared).
#include <windows.h>
#include "receptor.h"

// RE_CLASS(CReceptor)
// RE_HOOK(CreateObject, 0x00445190)
// RE_HOOK(GetRuntimeClass, 0x004451f0)
// RE_HOOK(CReceptor, 0x00445220)
// RE_HOOK(Serialize, 0x00445260)

static CRuntimeClass* __stdcall CReceptor_GetBaseClass()  // 0x00445210
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CReceptor::classCReceptor = {  // schema: the original's (VERSIONABLE_SCHEMA | 1); was 1 (linking)
    "CReceptor", sizeof(CReceptor), 0x80000001, &CReceptor::CreateObject, &CReceptor_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CReceptor(RUNTIME_CLASS(CReceptor));

// MFC factory: makes an empty receptor for the loader (CObArray::Serialize of an organ's receptor groups).
// 0x00445190
CObject* __stdcall CReceptor::CreateObject()
{
    return new CReceptor;
}

// MFC run-time type information.
// 0x004451f0
CRuntimeClass* CReceptor::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CReceptor::classCReceptor;
}

// Clears the chemical half of the settings and the locus pointer.
// ORIGINAL QUIRK: settings 0 .. 2 (the locus id) are left uninitialised. Harmless, because every caller fills all
// eight bytes straight away (from a gene or from a file).
// 0x00445220
CReceptor::CReceptor()
{
    m_settings[7] = 0;
    m_settings[5] = 0;
    m_settings[4] = 0;
    m_settings[3] = 0;
    m_settings[6] = 0;
    m_locusAddress = 0;
}

// Saves or loads the eight setting bytes. The locus pointer is not saved; the organ looks it up again after loading
// (COrgan::ResolveLoci).
// 0x00445260
void CReceptor::Serialize(CArchive& ar)
{
    if (!ar.IsStoring())
    {
        ar >> m_settings[0];
        ar >> m_settings[1];
        ar >> m_settings[2];
        ar >> m_settings[3];
        ar >> m_settings[4];
        ar >> m_settings[5];
        ar >> m_settings[6];
        ar >> m_settings[7];
        return;
    }
    ar << m_settings[0];
    ar << m_settings[1];
    ar << m_settings[2];
    ar << m_settings[3];
    ar << m_settings[4];
    ar << m_settings[5];
    ar << m_settings[6];
    ar << m_settings[7];
}
