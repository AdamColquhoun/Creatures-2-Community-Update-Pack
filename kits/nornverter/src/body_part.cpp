// NornVerter.exe's copy of the Creatures2.exe body part: the common base of a creature's body and its limbs. Only
// construction and serialization are linked. Class declaration: src/body_part.h.
// Expanded from IMPLEMENT_SERIAL(BodyPart, Entity, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// Creatures2.exe 0x0041d990 scalar deleting destructor, 0x00407880 destructor (expanded in the derived destructors).
#include <windows.h>
#include "body_part.h"

// RE_CLASS(BodyPart)
// RE_HOOK(CreateObject, 0x00407280)
// RE_HOOK(GetRuntimeClass, 0x00407450)
// RE_HOOK(BodyPart, 0x00407840)
// RE_HOOK(Serialize, 0x00407890)
// (not linked into NornVerter.exe: UpdateFrame, Creatures2.exe 0x0041da80)

static CRuntimeClass* __stdcall BodyPart_GetBaseClass()  // 0x004072e0
{
    return RUNTIME_CLASS(Entity);
}

const CRuntimeClass BodyPart::classBodyPart = {
    "BodyPart", sizeof(BodyPart), 1, &BodyPart::CreateObject, &BodyPart_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_BodyPart(RUNTIME_CLASS(BodyPart));

// MFC factory used when a body part is read from an archive.
// 0x00407280
CObject* __stdcall BodyPart::CreateObject()
{
    return new BodyPart;
}

// Returns the BodyPart runtime class.
// 0x00407450
CRuntimeClass* BodyPart::GetRuntimeClass() const
{
    return (CRuntimeClass*)&BodyPart::classBodyPart;
}

// Pose digit, frame and frame base all 0.
// 0x00407840
BodyPart::BodyPart()
{
    m_field24 = 0;
    m_field20 = 0;
    m_flag9 = 0;
}

// Saves or loads the Entity data, then the pose digit and the frame as two 32-bit values.
// RECONSTRUCTION NOTE: CArchive's inline operator<< / >> written out, as the compiler expanded them.
// 0x00407890
void BodyPart::Serialize(CArchive& ar)
{
    Entity::Serialize(ar);
    if ((~ar.m_nMode & 1) != 0) {
        int value = m_field20;
        if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
            ar.Flush();
        }
        *(int*)ar.m_lpBufCur = value;
        BYTE* cur = ar.m_lpBufCur;
        ar.m_lpBufCur = cur + 4;
        int value2 = m_field24;
        if (ar.m_lpBufMax < cur + 8) {
            ar.Flush();
        }
        *(int*)ar.m_lpBufCur = value2;
        ar.m_lpBufCur = ar.m_lpBufCur + 4;
        return;
    }
    if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
        ar.FillBuffer((UINT)((ar.m_lpBufCur - ar.m_lpBufMax) + 4));
    }
    m_field20 = *(int*)ar.m_lpBufCur;
    BYTE* cur = ar.m_lpBufCur;
    BYTE* next = cur + 4;
    ar.m_lpBufCur = next;
    if (ar.m_lpBufMax < cur + 8) {
        ar.FillBuffer((UINT)((next - ar.m_lpBufMax) + 4));
    }
    m_field24 = *(int*)ar.m_lpBufCur;
    ar.m_lpBufCur = ar.m_lpBufCur + 4;
}

