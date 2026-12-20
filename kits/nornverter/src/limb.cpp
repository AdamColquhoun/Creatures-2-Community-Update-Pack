// NornVerter.exe's copy of the Creatures2.exe limb: one segment of a creature's limb chain (head, thigh, shin, foot,
// arm or tail piece). Only the serialization members are linked. Class declaration: src/limb.h.
// Expanded from IMPLEMENT_SERIAL(Limb, BodyPart, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// Creatures2.exe 0x0041cf20 scalar deleting destructor, the inline default constructor.
#include <windows.h>
#include "limb.h"

// RE_CLASS(Limb)
// RE_HOOK(CreateObject, 0x004073e0)
// RE_HOOK(GetRuntimeClass, 0x00407460)
// (not linked into NornVerter.exe: Limb, Creatures2.exe 0x0041db10)
// RE_HOOK(~Limb, 0x00407950)
// RE_HOOK(Serialize, 0x00407970)
// RE_HOOK(operator>>, 0x00407490)
// (not linked into NornVerter.exe: SetFace, Creatures2.exe 0x0041dae0)

static CRuntimeClass* __stdcall Limb_GetBaseClass()  // 0x00407450
{
    return RUNTIME_CLASS(BodyPart);
}

const CRuntimeClass Limb::classLimb = {
    "Limb", sizeof(Limb), 1, &Limb::CreateObject, &Limb_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Limb(RUNTIME_CLASS(Limb));

// MFC factory used when a limb is read from an archive.
// 0x004073e0
CObject* __stdcall Limb::CreateObject()
{
    return new Limb;
}

// Returns the Limb runtime class.
// 0x00407460
CRuntimeClass* Limb::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Limb::classLimb;
}

// Unregisters the segment (an empty call in NornVerter.exe). The rest of the chain is not deleted here.
// 0x00407950
Limb::~Limb()
{
    Unregister();
}

// Saves or loads the BodyPart data, then the joint table frame by frame (start x, start y, end x, end y), then the
// next segment (which MFC saves or loads in turn, so a whole chain is stored from its first segment).
// RECONSTRUCTION NOTE: the byte transfers are CArchive's inline operator<< / >> written out, as the compiler expanded them.
// 0x00407970
void Limb::Serialize(CArchive& ar)
{
    BodyPart::Serialize(ar);
    if (ar.IsStoring()) {
        for (int i = 0; i < 10; i++) {
            if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
                ar.Flush();
            }
            *ar.m_lpBufCur = m_rows[0][i];
            ar.m_lpBufCur += 1;
            if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
                ar.Flush();
            }
            *ar.m_lpBufCur = m_rows[1][i];
            ar.m_lpBufCur += 1;
            if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
                ar.Flush();
            }
            *ar.m_lpBufCur = m_rows[2][i];
            ar.m_lpBufCur += 1;
            if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
                ar.Flush();
            }
            *ar.m_lpBufCur = m_rows[3][i];
            ar.m_lpBufCur += 1;
        }
        ar.WriteObject(m_link);
        return;
    }
    for (int i = 0; i < 10; i++) {
        if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
            ar.FillBuffer((UINT)(1 - (ar.m_lpBufMax - ar.m_lpBufCur)));
        }
        m_rows[0][i] = *ar.m_lpBufCur;
        ar.m_lpBufCur += 1;
        if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
            ar.FillBuffer((UINT)(1 - (ar.m_lpBufMax - ar.m_lpBufCur)));
        }
        m_rows[1][i] = *ar.m_lpBufCur;
        ar.m_lpBufCur += 1;
        if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
            ar.FillBuffer((UINT)(1 - (ar.m_lpBufMax - ar.m_lpBufCur)));
        }
        m_rows[2][i] = *ar.m_lpBufCur;
        ar.m_lpBufCur += 1;
        if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
            ar.FillBuffer((UINT)(1 - (ar.m_lpBufMax - ar.m_lpBufCur)));
        }
        m_rows[3][i] = *ar.m_lpBufCur;
        ar.m_lpBufCur += 1;
    }
    ar >> m_link;
}

// Loads a Limb pointer from an archive (MFC's standard extraction operator).
// 0x00407490 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, Limb*& pOb)
{
    pOb = (Limb*)ar.ReadObject(RUNTIME_CLASS(Limb));
    return ar;
}

