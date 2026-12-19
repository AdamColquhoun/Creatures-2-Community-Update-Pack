// ToolState: the members of one kit's saved settings (see tool_state.h): construction and saving / loading
// as part of the world.
//
// Related files: tool_state.h, sfc_doc.cpp (saves the array of 20).
//
// Technical notes: Creatures2.exe class ToolState. Class declaration: src/tool_state.h.
// Expanded from IMPLEMENT_SERIAL(ToolState, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x00445240 scalar deleting destructor (shared).
#include <windows.h>
#include "tool_state.h"

// RE_CLASS(ToolState)
// RE_HOOK(CreateObject, 0x0045b5a0)
// RE_HOOK(GetRuntimeClass, 0x0045b600)
// RE_HOOK(ToolState, 0x0045b630)
// RE_HOOK(Serialize, 0x0045b650)

// MFC run-time class plumbing: tells MFC that a ToolState is a kind of CObject.
static CRuntimeClass* __stdcall ToolState_GetBaseClass()  // 0x0045b620
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass ToolState::classToolState = {  // schema: the original's (VERSIONABLE_SCHEMA | 1); was 1 (linking)
    "ToolState", sizeof(ToolState), 0x80000001, &ToolState::CreateObject, &ToolState_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_ToolState(RUNTIME_CLASS(ToolState));

// MFC factory: makes an empty ToolState for the loader to fill in.
// 0x0045b5a0
CObject* __stdcall ToolState::CreateObject()
{
    return new ToolState;
}

// MFC run-time type information.
// 0x0045b600
CRuntimeClass* ToolState::GetRuntimeClass() const
{
    return (CRuntimeClass*)&ToolState::classToolState;
}

// Both settings start at 0 (the kit locked, if it needs unlocking).
// 0x0045b630
ToolState::ToolState()
{
    m_value04 = 0;
    m_value08 = 0;
}

// Saves or loads the two values as DWORDs.
// RECONSTRUCTION NOTE: (~m_nMode & 1) is the inline CArchive::IsStoring(), and the reads and writes are MFC's
// inline operators expanded by hand, as the original compiler produced them.
// 0x0045b650
void ToolState::Serialize(CArchive& ar)
{
    if ((~ar.m_nMode & 1) != 0)
    {
        DWORD value = m_value04;
        if (ar.m_lpBufMax < ar.m_lpBufCur + 4)
        {
            ar.Flush();
        }
        *(DWORD*)ar.m_lpBufCur = value;
        ar.m_lpBufCur += 4;

        value = m_value08;
        if (ar.m_lpBufMax < ar.m_lpBufCur + 4)
        {
            ar.Flush();
        }
        *(DWORD*)ar.m_lpBufCur = value;
        ar.m_lpBufCur += 4;
        return;
    }

    if (ar.m_lpBufMax < ar.m_lpBufCur + 4)
    {
        ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 4);
    }
    m_value04 = *(DWORD*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    if (ar.m_lpBufMax < ar.m_lpBufCur + 4)
    {
        ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 4);
    }
    m_value08 = *(DWORD*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;
}
