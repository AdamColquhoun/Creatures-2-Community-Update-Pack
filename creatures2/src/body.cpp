// Creatures2.exe body: a creature's torso sprite and its six limb joints. Class declaration and overview: src/body.h.
//
// Expanded from IMPLEMENT_SERIAL(Body, BodyPart, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x0041ce60 scalar deleting destructor, the inline default constructor.
#include <windows.h>
#include "body.h"

// RE_CLASS(Body)
// RE_HOOK(CreateObject, 0x0041ce00)
// RE_HOOK(GetRuntimeClass, 0x0041ce80)
// RE_HOOK(Body, 0x0041dd50)
// RE_HOOK(~Body, 0x0041dd90)
// RE_HOOK(Serialize, 0x0041ddf0)
// RE_HOOK(operator>>, 0x0041ceb0)

// MFC class record: Body derives from BodyPart.
static CRuntimeClass* __stdcall Body_GetBaseClass()  // 0x0041cdd0
{
    return RUNTIME_CLASS(BodyPart);
}

const CRuntimeClass Body::classBody = {
    "Body", sizeof(Body), 1, &Body::CreateObject, &Body_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Body(RUNTIME_CLASS(Body));

// MFC factory used when a saved world is loaded.
// 0x0041ce00
CObject* __stdcall Body::CreateObject()
{
    return new Body;
}

// MFC run-time type information.
// 0x0041ce80
CRuntimeClass* Body::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Body::classBody;
}

// Builds the torso for Skeleton::Express: the joint table from LoadBodyJoints, the creature's gallery, the torso's
// first frame in that gallery and its plane.
// 0x0041dd50
Body::Body(const BYTE* rows, CObject* owner, BYTE flag, DWORD field0c)
{
    // LOGIC NOTE: one copy of 120 bytes fills both m_rowsA and m_rowsB, which sit next to each other.
    memcpy(m_rowsA, rows, 120);
    m_owner = (CGallery*)owner;
    m_flag9 = flag;
    m_field0c = field0c;
}

// Takes the torso out of the global entity list.
// 0x0041dd90
Body::~Body()
{
    Unregister();
}

// Saves or loads the BodyPart data, then the joint table: for each joint and frame the x byte, then the y byte.
// RECONSTRUCTION NOTE: the loops walk m_rowsB and reach m_rowsA as rows[-6], as the original compiler laid them out.
// 0x0041ddf0
void Body::Serialize(CArchive& ar)
{
    BYTE (*rows)[10];
    int remaining;
    int i;

    BodyPart::Serialize(ar);
    if ((~ar.m_nMode & 1) != 0)  // storing (CArchive::IsStoring written out)
    {
        rows = m_rowsB;
        remaining = 6;
        do
        {
            i = 0;
            do
            {
                BYTE a = rows[-6][i];  // the matching row of m_rowsA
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

// Reads a Body pointer from an archive (part of IMPLEMENT_SERIAL).
// 0x0041ceb0 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, Body*& pOb)
{
    pOb = (Body*)ar.ReadObject(RUNTIME_CLASS(Body));
    return ar;
}
