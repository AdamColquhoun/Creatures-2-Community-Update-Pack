// CDoor: the members of the room-connection class (see door.h). There is little here beyond MFC
// plumbing: construction with "unset" values and saving / loading as part of the world map.
//
// Related files: door.h, room.cpp (creates doors and keeps them in per-side lists).
//
// Technical notes: Creatures2.exe class CDoor. Class declaration: src/door.h.
// Expanded from IMPLEMENT_SERIAL(CDoor, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x004493d0 scalar deleting destructor, 0x004493f0 destructor (resets the vtable to CObject's).
#include <windows.h>
#include "door.h"

// RE_CLASS(CDoor)
// RE_HOOK(CreateObject, 0x00449230)
// RE_HOOK(GetRuntimeClass, 0x00449290)
// RE_HOOK(CDoor, 0x004493b0)
// RE_HOOK(Serialize, 0x00449400)

// MFC run-time class plumbing: tells MFC that a CDoor is a kind of CObject.
static CRuntimeClass* __stdcall CDoor_GetBaseClass()  // 0x004492b0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CDoor::classCDoor = {  // schema: the original's (VERSIONABLE_SCHEMA | 1); was 1 (linking)
    "CDoor", sizeof(CDoor), 0x80000001, &CDoor::CreateObject, &CDoor_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDoor(RUNTIME_CLASS(CDoor));

// MFC factory: makes an empty door for the loader to fill in.
// 0x00449230
CObject* __stdcall CDoor::CreateObject()
{
    return new CDoor;
}

// MFC run-time type information.
// 0x00449290
CRuntimeClass* CDoor::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDoor::classCDoor;
}

// A new door has no neighbour (-1) and an unset permeability (0xff).
// 0x004493b0
CDoor::CDoor()
{
    m_link = -1;
    m_flags = 0xff;
}

// Saves or loads the door: the flags byte first, then the link number (5 bytes in all).
// RECONSTRUCTION NOTE: these are MFC's inline CArchive operator<< / operator>> for BYTE and DWORD, expanded
// by hand to match the original code. Note the order: flags before link, the reverse of the field order.
// 0x00449400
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
