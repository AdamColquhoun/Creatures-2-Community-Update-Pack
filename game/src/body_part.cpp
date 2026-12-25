// Creatures2.exe body part: the common base of a creature's body and limbs. Class declaration and overview:
// src/body_part.h.
//
// Expanded from IMPLEMENT_SERIAL(BodyPart, Entity, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x0041d990 scalar deleting destructor, 0x0041d9b0 destructor (expanded in the derived destructors).
#include <windows.h>
#include "body_part.h"

// RE_CLASS(BodyPart)
// RE_HOOK(CreateObject, 0x0041cd70)
// RE_HOOK(GetRuntimeClass, 0x0041cdd0)
// RE_HOOK(BodyPart, 0x0041d970)
// RE_HOOK(Serialize, 0x0041d9c0)
// RE_HOOK(UpdateFrame, 0x0041da80)

// MFC class record: BodyPart derives from Entity.
static CRuntimeClass* __stdcall BodyPart_GetBaseClass()  // 0x0041cd20
{
    return RUNTIME_CLASS(Entity);
}

const CRuntimeClass BodyPart::classBodyPart = {
    "BodyPart", sizeof(BodyPart), 1, &BodyPart::CreateObject, &BodyPart_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_BodyPart(RUNTIME_CLASS(BodyPart));

// MFC factory used when a saved world is loaded.
// 0x0041cd70
CObject* __stdcall BodyPart::CreateObject()
{
    return new BodyPart;
}

// MFC run-time type information.
// 0x0041cdd0
CRuntimeClass* BodyPart::GetRuntimeClass() const
{
    return (CRuntimeClass*)&BodyPart::classBodyPart;
}

// A new part starts at digit 0, frame 0, frame base 0.
// 0x0041d970
BodyPart::BodyPart()
{
    m_field24 = 0;
    m_field20 = 0;
    m_flag9 = 0;
}

// Saves or loads the Entity data, then the pose digit and the frame as two 32-bit values.
// 0x0041d9c0
void BodyPart::Serialize(CArchive& ar)
{
    Entity::Serialize(ar);
    if ((~ar.m_nMode & 1) != 0) {  // storing (CArchive::IsStoring written out)
        int value = m_field20;
        if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
            ar.Flush();
        }
        *(int*)ar.m_lpBufCur = value;
        BYTE* cur = ar.m_lpBufCur;
        ar.m_lpBufCur = cur + 4;
        int value2 = m_field24;
        // LOGIC NOTE: tests the old cursor + 8, which is the same as the new cursor + 4.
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
    if (m_field24 < 0) {
        m_field24 = 0;
    } else if (m_field24 > 9) {
        m_field24 = 9;
    }
}

// Works out which of the part's 10 sprite frames to show. Each part's sprite file holds 4 side views facing one way
// (frames 0-3), the same 4 facing the other way (4-7), and two more views (8 and 9; from their use they appear to be
// the creature seen from behind and from the front). mode is the creature's direction (the first pose digit).
// 0x0041da80
void BodyPart::UpdateFrame(int mode)
{
    if (mode == 1) {
        m_field24 = 8;
    }
    else if (mode == 2) {
        m_field24 = m_field20;      // facing one way: frame = digit
    }
    else if (mode == 3) {
        m_field24 = m_field20 + 4;  // facing the other way: the second set of four
    }
    else {
        m_field24 = 9;
    }
    // digits 4 and 5 ask for the two special views whatever the direction
    if (3 < m_field20) {
        m_field24 = 8;
        if (m_field20 == 5) {
            m_field24 = 9;
        }
    }
    if (m_field24 < 0) {
        m_field24 = 0;
    } else if (m_field24 > 9) {
        m_field24 = 9;
    }
    m_flag8 = m_flag9 + (char)m_field24;  // the frame shown = the part's first frame in the gallery + the offset
}
