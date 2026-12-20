// CFavouritePlace: the members of a bookmarked camera position (see favourite_place.h): construction and
// saving / loading as part of the world.
//
// Related files: favourite_place.h, sfc_doc.cpp (keeps six of them and fills the toolbar list).
//
// Technical notes: Creatures2.exe class CFavouritePlace. Class declaration: src/favourite_place.h.
// Expanded from IMPLEMENT_SERIAL(CFavouritePlace, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0041efc0 scalar deleting destructor, 0x0041ef40 dynamic
// initializer (AFX_CLASSINIT -> AfxClassInit).
#include <windows.h>
#include "favourite_place.h"

// RE_CLASS(CFavouritePlace)
// RE_HOOK(CreateObject, 0x0041eec0)
// RE_HOOK(GetRuntimeClass, 0x0041ef20)
// RE_HOOK(CFavouritePlace, 0x0041ef50)
// RE_HOOK(~CFavouritePlace, 0x0041efe0)
// RE_HOOK(Serialize, 0x0041f030)

// MFC run-time class plumbing: tells MFC that a CFavouritePlace is a kind of CObject.
static CRuntimeClass* __stdcall CFavouritePlace_GetBaseClass()  // 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CFavouritePlace::classCFavouritePlace = {
    "CFavouritePlace", sizeof(CFavouritePlace), 1, &CFavouritePlace::CreateObject, &CFavouritePlace_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CFavouritePlace(RUNTIME_CLASS(CFavouritePlace));

// MFC factory: makes an empty place for the loader to fill in.
// 0x0041eec0
CObject* __stdcall CFavouritePlace::CreateObject()
{
    return new CFavouritePlace;
}

// MFC run-time type information.
// 0x0041ef20
CRuntimeClass* CFavouritePlace::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CFavouritePlace::classCFavouritePlace;
}

// An unused place: no name, at (0, 0). An empty name marks the slot as free.
// 0x0041ef50
CFavouritePlace::CFavouritePlace()
{
    m_name = "";
    m_x = 0;
    m_y = 0;
}

// Nothing of its own to free (the compiler destroys the name).
// 0x0041efe0
CFavouritePlace::~CFavouritePlace()
{
}

// Saves or loads the place: the name, then x and y as 16-bit words.
// RECONSTRUCTION NOTE: the WORD writes and reads are MFC's inline CArchive operators expanded by hand; the
// compiler reused the first pointer (`cur`) for the second buffer check, and that shape is kept.
// 0x0041f030
void CFavouritePlace::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
    {
        CArchive& out = ar << m_name;
        WORD x = m_x;
        if (out.m_lpBufMax < out.m_lpBufCur + 2)
        {
            out.Flush();
        }
        *(WORD*)out.m_lpBufCur = x;
        BYTE* cur = out.m_lpBufCur;
        out.m_lpBufCur = cur + 2;
        WORD y = m_y;
        if (out.m_lpBufMax < cur + 4)
        {
            out.Flush();
        }
        *(WORD*)out.m_lpBufCur = y;
        out.m_lpBufCur = out.m_lpBufCur + 2;
        return;
    }

    CArchive& in = ar >> m_name;
    if (in.m_lpBufMax < in.m_lpBufCur + 2)
    {
        in.FillBuffer((UINT)(in.m_lpBufCur - in.m_lpBufMax) + 2);
    }
    m_x = *(WORD*)in.m_lpBufCur;
    BYTE* cur = in.m_lpBufCur;
    BYTE* next = cur + 2;
    in.m_lpBufCur = next;
    if (in.m_lpBufMax < cur + 4)
    {
        in.FillBuffer((UINT)(next - in.m_lpBufMax) + 2);
    }
    m_y = *(WORD*)in.m_lpBufCur;
    in.m_lpBufCur = in.m_lpBufCur + 2;
}
