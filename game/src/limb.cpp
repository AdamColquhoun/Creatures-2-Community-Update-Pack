// Creatures2.exe limb: one segment of a creature's limb chain. Class declaration and overview: src/limb.h.
//
// Expanded from IMPLEMENT_SERIAL(Limb, BodyPart, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x0041cf20 scalar deleting destructor, the inline default constructor.
#include <windows.h>
#include <string.h>
#include "limb.h"

// RE_CLASS(Limb)
// RE_HOOK(CreateObject, 0x0041ced0)
// RE_HOOK(GetRuntimeClass, 0x0041cf40)
// RE_HOOK(Limb, 0x0041db10)
// RE_HOOK(~Limb, 0x0041db60)
// RE_HOOK(Serialize, 0x0041dbc0)
// RE_HOOK(operator>>, 0x0041cf70)
// RE_HOOK(SetFace, 0x0041dae0)

// MFC class record: Limb derives from BodyPart.
static CRuntimeClass* __stdcall Limb_GetBaseClass()  // 0x0041cdd0
{
    return RUNTIME_CLASS(BodyPart);
}

const CRuntimeClass Limb::classLimb = {
    "Limb", sizeof(Limb), 1, &Limb::CreateObject, &Limb_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Limb(RUNTIME_CLASS(Limb));

// MFC factory used when a saved world is loaded.
// 0x0041ced0
CObject* __stdcall Limb::CreateObject()
{
    return new Limb;
}

// MFC run-time type information.
// 0x0041cf40
CRuntimeClass* Limb::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Limb::classLimb;
}

// Builds a segment for Skeleton::Express: the next segment down the chain, the joint table from LoadLimbJoints, the
// creature's gallery and the segment's first frame in it. It starts at pose digit 1, facing as for direction 2.
// 0x0041db10
Limb::Limb(Limb* link, const BYTE* rows, CObject* owner, BYTE flag)
{
    m_link = link;
    if (rows != NULL) {
        memcpy(m_rows, rows, sizeof(m_rows));
    } else {
        memset(m_rows, 0, sizeof(m_rows));
    }
    m_flag9 = flag;
    m_owner = (CGallery*)owner;
    m_field20 = 1;
    UpdateFrame(2);
}

// Takes the segment out of the global entity list. The rest of the chain is deleted by Skeleton::DeleteParts.
// 0x0041db60
Limb::~Limb()
{
    Unregister();
}

// Saves or loads the BodyPart data, then the joint table frame by frame (start x, start y, end x, end y), then the
// next segment (which MFC saves or loads in turn, so a whole chain is stored from its first segment).
// 0x0041dbc0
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

// Reads a Limb pointer from an archive (part of IMPLEMENT_SERIAL).
// 0x0041cf70 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, Limb*& pOb)
{
    pOb = (Limb*)ar.ReadObject(RUNTIME_CLASS(Limb));
    return ar;
}

// Shows the head's frame for the creature's facial expression and eyes (Skeleton::Layout passes m_value350 /
// m_value351). The +10 and -eyes*10 put eyes value 1 in the first ten frames of each expression's block of 20.
// 0x0041dae0
void Limb::SetFace(char expression, char eyes)
{
    int expr = expression;
    if (expr < 0) {
        expr = 0;
    } else if (expr > 5) {
        expr = 5;
    }
    int eyeFlag = eyes != 0 ? 1 : 0;
    int frame = m_field24;
    if (frame < 0) {
        frame = 0;
    } else if (frame > 9) {
        frame = 9;
    }
    m_flag8 = (BYTE)(expr * 20 - eyeFlag * 10 + frame + m_flag9 + 10);
}
