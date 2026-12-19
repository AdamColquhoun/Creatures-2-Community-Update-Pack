// NornVerter.exe's copy of the Creatures2.exe door: one connection between two rooms of the world, saved with the
// room it belongs to. Class declaration: src/door.h.
// Expanded from IMPLEMENT_SERIAL(CDoor, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x0040dea0 scalar deleting destructor, 0x0040dec0 destructor (resets the vtable to CObject's).
#include <windows.h>
#include "door.h"

// RE_CLASS(CDoor)
// RE_HOOK(CreateObject, 0x0040dd40)
// RE_HOOK(GetRuntimeClass, 0x0040dda0)
// RE_HOOK(CDoor, 0x0040de80)
// RE_HOOK(Serialize, 0x0040ded0)

static CRuntimeClass* __stdcall CDoor_GetBaseClass()  // Creatures2.exe 0x004492b0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CDoor::classCDoor = {  // schema: the original's (VERSIONABLE_SCHEMA | 1); was 1 (linking)
    "CDoor", sizeof(CDoor), 0x80000001, &CDoor::CreateObject, &CDoor_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDoor(RUNTIME_CLASS(CDoor));

// MFC factory used when a door is read from an archive.
// 0x0040dd40
CObject* __stdcall CDoor::CreateObject()
{
    return new CDoor;
}

// Returns the CDoor runtime class.
// 0x0040dda0
CRuntimeClass* CDoor::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDoor::classCDoor;
}

// No link (-1) and every flag bit set (0xff).
// 0x0040de80
CDoor::CDoor()
{
    m_link = -1;
    m_flags = 0xff;
}

// Saves or loads the flags byte, then the link as a DWORD.
// RECONSTRUCTION NOTE: CArchive's inline operator<< / >> written out, as the compiler expanded them.
// 0x0040ded0
void CDoor::Serialize(CArchive& ar)
{
    if (!(ar.m_nMode & CArchive::load))
    {
        BYTE flags = m_flags;
        if (ar.m_lpBufCur + sizeof(BYTE) > ar.m_lpBufMax)
        {
            ar.Flush();
        }
        *ar.m_lpBufCur = flags;
        ar.m_lpBufCur += sizeof(BYTE);

        DWORD link = (DWORD)m_link;
        if (ar.m_lpBufCur + sizeof(DWORD) > ar.m_lpBufMax)
        {
            ar.Flush();
        }
        *(DWORD*)ar.m_lpBufCur = link;
        ar.m_lpBufCur += sizeof(DWORD);
        return;
    }

    if (ar.m_lpBufCur + sizeof(BYTE) > ar.m_lpBufMax)
    {
        ar.FillBuffer(sizeof(BYTE) - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    }
    m_flags = *ar.m_lpBufCur;
    ar.m_lpBufCur += sizeof(BYTE);

    if (ar.m_lpBufCur + sizeof(DWORD) > ar.m_lpBufMax)
    {
        ar.FillBuffer(sizeof(DWORD) - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    }
    m_link = *(int*)ar.m_lpBufCur;
    ar.m_lpBufCur += sizeof(DWORD);
}
