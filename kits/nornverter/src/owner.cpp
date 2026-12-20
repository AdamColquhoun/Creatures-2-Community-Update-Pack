// NornVerter.exe's copy of COwner from Creatures 2 (a saved record of six strings). Class declaration and overview:
// src/owner.h. Expanded from IMPLEMENT_SERIAL(COwner, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: Creatures2.exe 0x00444750 scalar deleting destructor, Creatures2.exe 0x004446a0 dynamic
// initializer (AFX_CLASSINIT -> AfxClassInit). Library code: 0x00413716 / 0x00413798 (vector constructor / destructor
// helpers used for the m_strings array).
#include <windows.h>
#include "owner.h"

// RE_CLASS(COwner)
// RE_HOOK(CreateObject, 0x0040d600)
// RE_HOOK(GetRuntimeClass, 0x0040d660)
// RE_HOOK(COwner, 0x0040d690)
// RE_HOOK(~COwner, 0x0040d750)
// RE_HOOK(Serialize, 0x0040d7d0)

// MFC class record: COwner names CObject as its base.
static CRuntimeClass* __stdcall COwner_GetBaseClass()  // Creatures2.exe 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass COwner::classCOwner = {
    "COwner", sizeof(COwner), 1, &COwner::CreateObject, &COwner_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_COwner(RUNTIME_CLASS(COwner));

// MFC factory used when a saved file is loaded.
// 0x0040d600
CObject* __stdcall COwner::CreateObject()
{
    return new COwner;
}

// MFC run-time type information.
// 0x0040d660
CRuntimeClass* COwner::GetRuntimeClass() const
{
    return (CRuntimeClass*)&COwner::classCOwner;
}

// A new record: every string empty except [1], which gets the current time.
// 0x0040d690
COwner::COwner()
{
    CTime now = CTime::GetCurrentTime();
    // ORIGINAL BUG: "%H:%S" is hours and seconds, not hours and minutes ("%H:%M"), so the stamp shows the wrong
    // time of day, for example "14:37" for 14:05:37. "%#x" is the long form of the date.
    m_strings[1] = now.Format("%H:%S, %#x");
}

// Empties the six strings (the CString destructors that follow would free them anyway).
// 0x0040d750
COwner::~COwner()
{
    for (int i = 0; i < 6; i++) {
        m_strings[i].Empty();
    }
}

// Saves or loads the six strings in order. m_unused4 is not saved, and nothing of the base class is.
// 0x0040d7d0
void COwner::Serialize(CArchive& ar)
{
    CString* pString = m_strings;
    int remaining = 6;
    if (!ar.IsStoring()) {
        do {
            ar >> *pString;
            pString++;
            remaining--;
        } while (remaining != 0);
        return;
    }
    do {
        ar << *pString;
        pString++;
        remaining--;
    } while (remaining != 0);
    return;
}
