// NornVerter.exe's copy of the Creatures2.exe body: the creature's torso with its six limb joints. Only the
// serialization members are linked. Class declaration: src/body.h.
// Expanded from IMPLEMENT_SERIAL(Body, BodyPart, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// Creatures2.exe 0x0041ce60 scalar deleting destructor, the inline default constructor.
#include <windows.h>
#include "body.h"

// RE_CLASS(Body)
// RE_HOOK(CreateObject, 0x00407310)
// RE_HOOK(GetRuntimeClass, 0x00407390)
// (not linked into NornVerter.exe: Body, Creatures2.exe 0x0041dd50)
// RE_HOOK(~Body, 0x00407b00)
// RE_HOOK(Serialize, 0x00407b20)
// RE_HOOK(operator>>, 0x004073c0)

static CRuntimeClass* __stdcall Body_GetBaseClass()  // 0x00407450
{
    return RUNTIME_CLASS(BodyPart);
}

const CRuntimeClass Body::classBody = {
    "Body", sizeof(Body), 1, &Body::CreateObject, &Body_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Body(RUNTIME_CLASS(Body));

// MFC factory used when a body is read from an archive.
// 0x00407310
CObject* __stdcall Body::CreateObject()
{
    return new Body;
}

// Returns the Body runtime class.
// 0x00407390
CRuntimeClass* Body::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Body::classBody;
}

// Unregisters the torso (an empty call in NornVerter.exe).
// 0x00407b00
Body::~Body()
{
    Unregister();
}

// Saves or loads the BodyPart data, then the joint table: for each joint and frame the x byte, then the y byte.
// RECONSTRUCTION NOTE: the loops walk m_rowsB and reach m_rowsA as rows[-6], as the original compiler laid them out.
// 0x00407b20
void Body::Serialize(CArchive& ar)
{
    BYTE (*rows)[10];
    int remaining;
    int i;

    BodyPart::Serialize(ar);
    if ((~ar.m_nMode & 1) != 0)
    {
        rows = m_rowsB;
        remaining = 6;
        do
        {
            i = 0;
            do
            {
                BYTE a = rows[-6][i];
                if (ar.m_lpBufMax < ar.m_lpBufCur + 1)
                    ar.Flush();
                *ar.m_lpBufCur = a;
                ar.m_lpBufCur = ar.m_lpBufCur + 1;
                BYTE b = (*rows)[i];
                if (ar.m_lpBufMax < ar.m_lpBufCur + 1)
                    ar.Flush();
                *ar.m_lpBufCur = b;
                i = i + 1;
                ar.m_lpBufCur = ar.m_lpBufCur + 1;
            } while (i < 10);
            rows = rows + 1;
            remaining = remaining - 1;
        } while (remaining != 0);
        return;
    }
    rows = m_rowsB;
    remaining = 6;
    do
    {
        i = 0;
        do
        {
            if (ar.m_lpBufMax < ar.m_lpBufCur + 1)
                ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 1);
            rows[-6][i] = *ar.m_lpBufCur;
            ar.m_lpBufCur = ar.m_lpBufCur + 1;
            if (ar.m_lpBufMax < ar.m_lpBufCur + 1)
                ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 1);
            (*rows)[i] = *ar.m_lpBufCur;
            i = i + 1;
            ar.m_lpBufCur = ar.m_lpBufCur + 1;
        } while (i < 10);
        rows = rows + 1;
        remaining = remaining - 1;
    } while (remaining != 0);
}

// Loads a Body pointer from an archive (MFC's standard extraction operator).
// 0x004073c0 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, Body*& pOb)
{
    pOb = (Body*)ar.ReadObject(RUNTIME_CLASS(Body));
    return ar;
}
