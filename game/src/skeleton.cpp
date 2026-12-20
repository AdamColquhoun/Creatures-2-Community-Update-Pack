// Creatures2.exe skeleton: a creature's posable, walking body. Class declaration and overview (the body parts, the
// pose string): src/skeleton.h.
//
// This file covers building the body from the genome (Express, with the recoloured S16 file it writes), posing and
// gaits (SetPose, StepPose, StepGait), laying the parts out (Layout), walking physics (Physics), moving and bouncing
// (Slot68, Slot6c) and carrying objects.
//
// Expanded from IMPLEMENT_SERIAL(Skeleton, Object, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated, not reconstructed as
// source: the scalar deleting destructor 0x00452e60 and the class's AFX_CLASSINIT 0x00452dc0.
#include <windows.h>
#include <string.h>
#include "skeleton.h"
#include "gallery.h"
#include "world_geometry.h"
#include "room.h"
#include "map_data.h"
#include "file_path.h"
#include "random.h"
#include "iostream_old.h"
#include "genome.h"
#include "image.h"

// RE_CLASS(Skeleton)
// RE_HOOK(CreateObject, 0x00452d40)
// RE_HOOK(GetRuntimeClass, 0x00452da0)
// RE_HOOK(Skeleton, 0x00452dd0)
// RE_HOOK(~Skeleton, 0x00453090)
// RE_HOOK(Init, 0x004531f0)
// RE_HOOK(DeleteParts, 0x00456d00)
// RE_HOOK(RefersTo, 0x00456d80)
// RE_HOOK(Forget, 0x00456dd0)
// RE_HOOK(GetBound, 0x004114d0)
// RE_HOOK(Slot94, 0x00411500)
// RE_HOOK(Slota0, 0x00411510)
// RE_HOOK(Slota4, 0x00411520)
// RE_HOOK(Slota8, 0x00411470)
// RE_HOOK(Slotac, 0x00411480)
// RE_HOOK(GetPosition, 0x00411490)
// RE_HOOK(GetCarryPoint, 0x00455530)
// RE_HOOK(GetLimb0Point, 0x00455570)
// RE_HOOK(Serialize, 0x00453400)
// RE_HOOK(LimbPlanes, 0x00454430)
// RE_HOOK(Update, 0x00454490)
// RE_HOOK(SetPose, 0x004544c0)
// RE_HOOK(SetTarget, 0x004548a0)
// RE_HOOK(PoseReached, 0x00454920)
// RE_HOOK(StepGait, 0x00454960)
// RE_HOOK(SetGait, 0x00454a00)
// RE_HOOK(Slotc0, 0x00454a80)
// RE_HOOK(Slotc4, 0x00454ad0)
// RE_HOOK(Slotc8, 0x00454af0)
// RE_HOOK(DirtyRects, 0x00454c50)
// RE_HOOK(Layout, 0x00453cc0)
// RE_HOOK(Slot70, 0x00454cd0)
// RE_HOOK(Slot74, 0x00455490)
// RE_HOOK(Slot78, 0x00455410)
// RE_HOOK(Slotf4, 0x00454b20)
// RE_HOOK(MoveCarried, 0x004554e0)
// RE_HOOK(StepPose, 0x00454580)
// RE_HOOK(Physics, 0x00453fc0)
// RE_HOOK(Slot68, 0x00454d30)
// RE_HOOK(Slot6c, 0x004550b0)
// RE_HOOK(FindBodyFile, 0x004555a0)
// RE_HOOK(LoadBodyJoints, 0x004556a0)
// RE_HOOK(LoadLimbJoints, 0x004557e0)
// RE_HOOK(UniquePlane, 0x004558f0)
// RE_HOOK(Express, 0x00455970)
// Also here, installed by hand (the overlay refuses the overloaded constructors): Skeleton() 0x00452dd0, Skeleton(DWORD)
// (that one at 0x00452e80; both defined below)

extern CObArray g_creatures;  // 0x00480560 (creature.h)
extern unsigned char* g_app;  // 0x00481e00 (file_path.h)
void __fastcall CheckCrashDetector(unsigned char* app);  // 0x004582d0 the app's crash detector check (an SFCApp member; declared only)
extern unsigned char* g_doc;  // 0x00481e04 the SFCDoc (its CArray<int, int> at +0x22c: handles of deleted skeletons)

// 0x004742f8 the limbs each chain's pose digits cover, 0x00474310 the chain's first digit
const int g_chainLimbs[6] = {1, 3, 3, 2, 2, 2};
const int g_chainDigits[6] = {1, 3, 6, 9, 11, 13};
// 0x00474328 the head digit looking at the carried object: 10 rows by height (8 pixel steps from the body), 4 columns by
// distance (32 pixel steps)
const char g_lookDigits[40] = {'3', '3', '3', '3', '3', '3', '3', '2', '3', '3', '2', '2', '3', '2', '2', '2', '2', '2', '2', '2',
                               '1', '2', '2', '2', '0', '1', '2', '2', '0', '1', '1', '2', '0', '0', '1', '1', '0', '0', '1', '1'};
// 0x00474350 a turning body digit's body and head digits: rows 0 / 2 / 4 by the body plane (2, 3, else), + 1 with the
// head down, 4 per row by the body digit
const char g_turnDigits[24][4] = {"25", "24", "21", "24", "05", "14", "21", "14", "35", "34", "34", "31",
                                  "05", "14", "14", "31", "05", "14", "21", "31", "05", "14", "21", "31"};
// 0x004742e0 per body plane row (m_bodyPlane): each limb chain's plane relative to the body's
const signed char g_limbPlaneOffsets[5][6] = {
    {3, -1, -1, -1, -1, 1}, {3, -1, -1, 1, 1, -1}, {2, -1, 1, -1, 2, 0}, {2, 1, -1, 2, -1, 0}, {1, 0, 0, 0, 3, 0}};
// 0x004743b0 per body plane row: the carried object's plane relative to the body's
const int g_carryPlaneOffsets[5] = {-1, 1, 1, -1, 0};

// MFC class record: Skeleton derives from Object. Schema 2, versionable (older saves are accepted).
static CRuntimeClass* __stdcall Skeleton_GetBaseClass()  // 0x004377b0 (folded with Object::GetRuntimeClass)
{
    return RUNTIME_CLASS(Object);
}

const CRuntimeClass Skeleton::classSkeleton = {
    "Skeleton", sizeof(Skeleton), 0x80000002, &Skeleton::CreateObject, &Skeleton_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Skeleton(RUNTIME_CLASS(Skeleton));

// MFC factory used when a saved world is loaded.
// 0x00452d40
CObject* __stdcall Skeleton::CreateObject()
{
    return new Skeleton;
}

// MFC run-time type information.
// 0x00452da0
CRuntimeClass* Skeleton::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Skeleton::classSkeleton;
}

// An empty skeleton for loading: defaults only, no handle (Serialize brings the saved one).
// 0x00452dd0
Skeleton::Skeleton()
{
    m_point258.x = 0;
    m_point258.y = 0;
    m_room260 = NULL;
    m_point264.x = 0;
    m_point264.y = 0;
    m_room26c = NULL;
    Init();
}

// A new creature body for the given moniker: takes the next free object handle (handles run 1 .. 0x7fffffff and wrap)
// and registers itself in g_objects, then the defaults. The body parts come later from Express.
// 0x00452e80
Skeleton::Skeleton(DWORD value)
{
    m_point258.x = 0;
    m_point258.y = 0;
    m_room260 = NULL;
    m_point264.x = 0;
    m_point264.y = 0;
    m_room26c = NULL;
    DWORD handle = g_nextHandle;
    Object* existing;
    while (g_objects.Lookup(handle, existing)) {
        handle++;
        if (handle == 0x80000000)
            handle = 1;
    }
    g_nextHandle = handle + 1;
    if (g_nextHandle == 0x80000000)
        g_nextHandle = 1;
    m_handle = handle;
    g_objects[handle] = this;
    Init();
    m_value218 = value;
}

// Deletes the body parts, gives up the object handle and, when asked to (m_recordHandle), adds the moniker to a list
// kept by the document (at +0x22c; from the name, the monikers of creatures that have gone).
// 0x00453090
Skeleton::~Skeleton()
{
    DeleteParts();
    if (m_handle != 0) {
        g_objects.RemoveKey(m_handle);
        m_handle = 0;
    }
    if (m_recordHandle) {
        reinterpret_cast<CArray<int, int>*>(g_doc + 0x22c)->Add(m_value218);
    }
}

// The defaults: no parts, standing pose "242212212011200" everywhere in the pose table, the walking gait
// "013014015016R" (poses 13 to 16, repeated) in gait 0, eyes value 1, the physics values of a creature.
// RECONSTRUCTION NOTE: the string copies are written out as the inline strlen / strcpy sequences the original compiler
// produced (DWORDs first, then the last 0 .. 3 bytes).
// 0x004531f0
void Skeleton::Init()
{
    const char* const kPose = "242212212011200";
    const char* const kGait = "013014015016R";
    const char* src;
    const char* scan;
    char* dst;
    UINT count;
    UINT n;
    int remaining;

    m_value1e4 = 0xe0;  // permeability: walls with a permeability below 0xe0 stop it (Object's default is 0x7f)
    m_value218 = 0;
    m_body = NULL;
    for (int i = 0; i < 6; i++) {
        m_limbs[i] = NULL;
    }
    m_lastRect.left = 0;
    m_bodyPlane = 2;
    m_x = 0;
    m_y = 0;
    m_lastRect.top = 0;
    m_value249 = 1;
    m_value254 = 100;
    m_value344 = 0;
    m_lastRect.right = 0;
    m_value348 = 0;
    m_rect.bottom = 0;
    m_lastRect.bottom = 0;
    m_rect.top = 0;
    m_rect.right = 0;
    m_rect.left = 0;

    // m_pose = kPose (inline strcpy)
    n = 0xffffffff;
    scan = kPose;
    do {
        if (n == 0) break;
        n--;
    } while (*scan++ != '\0');
    count = ~n;
    src = kPose;
    dst = m_pose;
    for (n = count >> 2; n != 0; n--) {
        *(DWORD*)dst = *(const DWORD*)src;
        src += 4;
        dst += 4;
    }
    for (n = count & 3; n != 0; n--) {
        *dst++ = *src++;
    }

    // m_target = kPose
    n = 0xffffffff;
    scan = kPose;
    do {
        if (n == 0) break;
        n--;
    } while (*scan++ != '\0');
    count = ~n;
    src = kPose;
    dst = m_target;
    for (n = count >> 2; n != 0; n--) {
        *(DWORD*)dst = *(const DWORD*)src;
        src += 4;
        dst += 4;
    }
    for (n = count & 3; n != 0; n--) {
        *dst++ = *src++;
    }

    // m_poses[0..255] = kPose
    char* pose = m_poses[0];
    remaining = 0x100;
    do {
        n = 0xffffffff;
        scan = kPose;
        do {
            if (n == 0) break;
            n--;
        } while (*scan++ != '\0');
        count = ~n;
        src = kPose;
        dst = pose;
        for (n = count >> 2; n != 0; n--) {
            *(DWORD*)dst = *(const DWORD*)src;
            src += 4;
            dst += 4;
        }
        remaining--;
        for (n = count & 3; n != 0; n--) {
            *dst++ = *src++;
        }
        pose += 0x10;
    } while (remaining != 0);

    m_gaitStep = m_gait;
    m_flags |= 0xc4;  // 0x80 may move under physics, 0x40 room walls stop it, 0x04 (see object.h)
    m_gait[0] = 0;
    m_carried = 0;
    m_carryPlane = 0;
    m_value350 = 0;
    m_value351 = 1;
    m_value352 = 0;
    m_value354 = 0;

    // m_gaits[0] = kGait
    n = 0xffffffff;
    scan = kGait;
    do {
        if (n == 0) break;
        n--;
    } while (*scan++ != '\0');
    count = ~n;
    src = kGait;
    dst = m_gaits[0];
    for (n = count >> 2; n != 0; n--) {
        *(DWORD*)dst = *(const DWORD*)src;
        src += 4;
        dst += 4;
    }
    char* gait = m_gaits[1];
    for (n = count & 3; n != 0; n--) {
        *dst++ = *src++;
    }

    remaining = 0xf;
    do {
        *gait = 0;
        gait += 0x5c;
        remaining--;
    } while (remaining != 0);

    m_value220 = 0;
    m_value21c = 0;
    m_value218 = 0;
    m_text224 = "";
    m_text228 = "";
    m_value1928 = 0;
    m_value34c = 0;
    m_value1f8 = 15;    // Object's default 10
    m_value204 = 0x46;  // 70: the percentage of speed lost in a bounce (CAOS "rest"; see Slot68)
    m_value208 = 10;    // Object's default 20
    m_value1929 = 0;
    m_value192a = 0;
    m_recordHandle = FALSE;
}

// Deletes every limb chain (each from its far end inwards), then the torso, then lets go of the creature's gallery.
// 0x00456d00
void Skeleton::DeleteParts()
{
    int count = 6;
    Limb** slot = m_limbs;
    for (;;) {
        Limb* last = *slot;
        while (last != NULL) {
            Limb* next = last->m_link;
            if (next == NULL) {
                *slot = NULL;
            } else {
                Limb* previous;
                do {
                    previous = last;
                    last = next;
                    next = last->m_link;
                } while (next != NULL);
                // ORIGINAL QUIRK: previous is always set by the loop above, so this test never succeeds.
                if (previous == NULL) {
                    *slot = NULL;
                } else {
                    previous->m_link = NULL;
                }
            }
            if (last != NULL) {
                delete last;
            }
            last = *slot;
        }
        slot++;
        count--;
        if (count == 0) {
            if (m_body != NULL) {
                delete m_body;
                m_body = NULL;
            }
            if (m_gallery != NULL) {
                ReleaseBacking(m_gallery);
                m_gallery = NULL;
            }
            return;
        }
    }
}

// TRUE when the skeleton refers to the object: it is the object being carried, or Object refers to it. A carried
// handle that no longer exists is cleared on the way.
// 0x00456d80
BOOL Skeleton::RefersTo(Object* object)
{
    Object* carried = NULL;
    if (m_carried != 0) {
        carried = Object::FindByHandle(m_carried);
        if (carried == NULL) {
            m_carried = 0;
        }
    }
    if (carried != object) {
        int result = Object::RefersTo(object);
        if (result == 0) {
            return FALSE;
        }
    }
    return TRUE;
}

// Forgets an object that is going away: Object's own references, and the carried object if it is that one.
// 0x00456dd0
void Skeleton::Forget(Object* object)
{
    Object::Forget(object);
    if (m_carried == object->m_handle) {
        m_carried = 0;
    }
}

// The area the whole body covers (worked out by Layout).
// 0x004114d0
void Skeleton::GetBound(RECT* rect)
{
    rect->left = m_rect.left;
    rect->top = m_rect.top;
    rect->right = m_rect.right;
    rect->bottom = m_rect.bottom;
}

// The creature's plane (drawing depth): the torso's.
// 0x00411500
int Skeleton::Slot94()
{
    return m_body->m_field0c & 0xffff;
}

// The left edge of the body's area.
// 0x00411510
int Skeleton::Slota0()
{
    return m_rect.left;
}

// The top edge of the body's area.
// 0x00411520
int Skeleton::Slota4()
{
    return m_rect.top;
}

// The width of the body's area.
// 0x00411470
int Skeleton::Slota8()
{
    return m_rect.right - m_rect.left;
}

// The height of the body's area.
// 0x00411480
int Skeleton::Slotac()
{
    return m_rect.bottom - m_rect.top;
}

// The creature's position: where the standing foot is, x wrapped round the world.
// 0x00411490
CPoint Skeleton::GetPosition()
{
    int x = m_x;
    WrapX(&x);
    CPoint result;
    result.x = x;
    result.y = m_y;
    return result;
}

// Where a carried object is held: the end of chain 4 (an arm), one plane in front of or behind the body depending on
// the direction faced.
// 0x00455530
void Skeleton::GetCarryPoint(int* x, int* y, int* plane)
{
    *x = m_limbX[4];
    *y = m_limbY[4];
    *plane = Slot94() + g_carryPlaneOffsets[m_bodyPlane];
}

// The end of chain 0 (the head) and the body's plane.
// 0x00455570
void Skeleton::GetLimb0Point(int* x, int* y, int* plane)
{
    *x = m_limbX[0];
    *y = m_limbY[0];
    *plane = Slot94();
}

// Saves or loads the skeleton after the Object data. Saves always use the current layout (256 poses, 16 gaits and
// the version-2 physics fields); saves from the older schema (Object's m_value1e0 not 2) have only 100 poses and 8
// gaits and lack the version-2 fields. After loading the creature is not mid-move (the target is the current pose)
// and is laid out again.
// LOGIC NOTE: the pose and gait strings are copied back with strcpy into fixed 16 and 0x5c byte slots without a
// length check; this relies on the save file being one the game wrote.
// 0x00453400
void Skeleton::Serialize(CArchive& ar)
{
    CString text;
    Object::Serialize(ar);
    int i;
    if (ar.IsLoading()) {
        ar >> m_value218;
        ar >> m_value21c;
        ar >> m_value220;
        ar >> m_text224;
        ar >> m_text228;
        ar >> m_body;
        for (i = 0; i < 6; i++) {
            ar >> m_limbs[i];
        }
        ar >> m_bodyPlane;
        ar >> m_value249;
        ar >> m_x;
        ar >> m_y;
        ar >> m_value254;
        ar >> text;
        strcpy(m_pose, text);
        ar >> m_value350;
        ar >> m_value351;
        ar >> m_value352;
        ar >> m_value354;
        int poses = m_value1e0 == 2 ? 256 : 100;
        for (i = 0; i < poses; i++) {
            ar >> text;
            strcpy(m_poses[i], text);
        }
        int gaits = m_value1e0 == 2 ? 16 : 8;
        for (i = 0; i < gaits; i++) {
            ar >> text;
            strcpy(m_gaits[i], text);
        }
        if (m_value1e0 == 2) {
            ar >> m_value348;
            ar >> m_value1928;
            ar >> m_value1929;
            ar >> m_value192a;
            ar.Read(&m_point258, 8);
            ar >> m_room260;
            ar.Read(&m_point264, 8);
            ar >> m_room26c;
            ar >> m_value270;
        }
        strcpy(m_target, m_pose);
        Update(FALSE);
    } else {
        ar << m_value218;
        ar << m_value21c;
        ar << m_value220;
        ar << m_text224;
        ar << m_text228;
        ar << m_body;
        for (i = 0; i < 6; i++) {
            ar << m_limbs[i];
        }
        ar << m_bodyPlane;
        ar << m_value249;
        ar << m_x;
        ar << m_y;
        ar << m_value254;
        ar << CString(m_pose);
        ar << m_value350;
        ar << m_value351;
        ar << m_value352;
        ar << m_value354;
        for (i = 0; i < 256; i++) {
            ar << CString(m_poses[i]);
        }
        for (i = 0; i < 16; i++) {
            ar << CString(m_gaits[i]);
        }
        ar << m_value348;
        ar << m_value1928;
        ar << m_value1929;
        ar << m_value192a;
        POINT point = m_point258;
        ar.Write(&point, 8);
        ar << m_room260;
        point = m_point264;
        ar.Write(&point, 8);
        ar << m_room26c;
        ar << m_value270;
    }
}

// Sets every limb segment's plane (drawing depth) from the torso's, so that the near limbs are drawn in front of the
// body and the far ones behind it. g_limbPlaneOffsets gives each chain's first segment's offset for the direction
// faced; each further segment is one more plane away in the same direction.
// 0x00454430
void Skeleton::LimbPlanes()
{
    int i = 0;
    Limb** slot = m_limbs;
    do {
        int step = 1;
        int offset = g_limbPlaneOffsets[m_bodyPlane][i];
        if (offset < 0) {
            step = -1;
        }
        for (Limb* limb = *slot; limb != NULL; limb = limb->m_link) {
            int plane = m_body->m_field0c + offset;
            offset = offset + step;
            limb->m_field0c = plane;
        }
        i = i + 1;
        slot = slot + 1;
    } while (i < 6);
}

// Lays the parts out, runs the walking physics and, when asked, recomputes the limbs' planes.
// 0x00454490
void Skeleton::Update(BOOL planes)
{
    Layout();
    Physics();
    if (planes != 0) {
        LimbPlanes();
    }
}

// Applies a pose string (see skeleton.h): the direction, the torso's digit and each chain's digits, skipping 'X'.
// The limbs' planes are only recomputed when the direction digit was given.
// 0x004544c0
void Skeleton::SetPose(const char* pose)
{
    char first = pose[0];
    if (first != 'X') {
        m_bodyPlane = (BYTE)(first - '0');
    }
    UINT planes = (UINT)(first != 'X');
    if (pose[2] != 'X') {
        m_body->m_field20 = pose[2] - '0';
    }
    int i = 0;
    do {
        Limb* limb = m_limbs[i];
        int k = 0;
        if (0 < g_chainLimbs[i]) {
            do {
                if (limb == NULL) {
                    break;
                }
                int digit = (int)pose[g_chainDigits[i] + k];
                if (digit != 'X') {
                    limb->m_field20 = digit - '0';
                }
                limb = limb->m_link;
                k++;
            } while (k < g_chainLimbs[i]);
        }
        i++;
        if (5 < i) {
            Update(planes);
            int j = 0;
            do {
                if (pose[j] != 'X') {
                    m_pose[j] = pose[j];
                }
                j++;
            } while (j < 15);
            return;
        }
    } while (true);
}

// Makes the pose the new target for StepPose. If it is already the target, returns whether it has been reached;
// otherwise returns FALSE.
// RECONSTRUCTION NOTE: the inline strcmp and strcpy are written out as the decompiler showed them, to keep the
// original's instruction order.
// 0x004548a0
BOOL Skeleton::SetTarget(const char* pose)
{
    char cVar1;
    unsigned char c;
    int iVar4;
    unsigned int uVar5;
    unsigned int uVar6;
    bool bVar9;
    const char* pSrc;
    char* pDst;
    const char* pcVar8;
    const unsigned char* pa = (const unsigned char*)m_target;
    const unsigned char* pb = (const unsigned char*)pose;

    do {
        c = pa[0];
        bVar9 = c < pb[0];
        if (c != pb[0]) {
        LAB_004548d8:
            iVar4 = (1 - (unsigned int)bVar9) - (unsigned int)(bVar9 != 0);
            goto LAB_004548dd;
        }
        if (c == 0) {
            break;
        }
        c = pa[1];
        bVar9 = c < pb[1];
        if (c != pb[1]) {
            goto LAB_004548d8;
        }
        pa = pa + 2;
        pb = pb + 2;
    } while (c != 0);
    iVar4 = 0;

LAB_004548dd:
    if (iVar4 == 0) {
        return PoseReached();
    }

    uVar5 = 0xffffffff;
    do {
        pcVar8 = pose;
        if (uVar5 == 0) {
            break;
        }
        uVar5 = uVar5 - 1;
        pcVar8 = pose + 1;
        cVar1 = *pose;
        pose = pcVar8;
    } while (cVar1 != '\0');

    uVar5 = ~uVar5;
    pSrc = pcVar8 - uVar5;
    pDst = m_target;
    for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
        *(DWORD*)pDst = *(const DWORD*)pSrc;
        pSrc = pSrc + 4;
        pDst = pDst + 4;
    }
    for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
        *pDst = *pSrc;
        pSrc = pSrc + 1;
        pDst = pDst + 1;
    }
    return 0;
}

// TRUE when every digit of the target pose (ignoring 'X', '?' and other non-digits) matches the current pose.
// 0x00454920
BOOL Skeleton::PoseReached()
{
    for (int i = 0; i < 15; i++) {
        if (m_target[i] >= '0' && m_target[i] <= '9' && m_target[i] != m_pose[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

// One tick of a gait: a step towards the target pose and, once it is reached, the next pose of the gait becomes the
// target. "R" at the next step goes back to the gait's first pose.
// LOGIC NOTE: the gait must be groups of three digits, optionally ending in "R". Any other length makes the 3-character
// step jump past the closing NUL.
// 0x00454960
void Skeleton::StepGait()
{
    StepPose();
    if (*m_gaitStep != '\0' && PoseReached() != 0) {
        m_gaitStep += 3;
        if (*m_gaitStep == 'R') {
            m_gaitStep = m_gait;
        }
        char* step = m_gaitStep;
        if (*step != '\0') {
            unsigned int remaining = 0xffffffff;
            // the three digits are the pose number, 000 .. 255
            const char* scan = m_poses[(step[2] - '0') + ((step[1] - '0') + (step[0] - '0') * 10) * 10];
            const char* next;
            char c;
            do {
                next = scan;
                if (remaining == 0) {
                    break;
                }
                remaining = remaining - 1;
                next = scan + 1;
                c = *scan;
                scan = next;
            } while (c != '\0');
            unsigned int length = ~remaining;
            const char* src = next - length;
            char* dst = m_target;
            for (unsigned int words = length >> 2; words != 0; words = words - 1) {
                *(DWORD*)dst = *(const DWORD*)src;
                src += 4;
                dst += 4;
            }
            for (length = length & 3; length != 0; length = length - 1) {
                *dst = *src;
                src++;
                dst++;
            }
        }
    }
}

// Starts a gait from its first pose.
// 0x00454a00
void Skeleton::SetGait(const char* gait)
{
    strcpy(m_gait, gait);
    m_gaitStep = m_gait;
    strcpy(m_target, m_poses[(m_gait[0] - '0') * 100 + (m_gait[1] - '0') * 10 + (m_gait[2] - '0')]);
}

// The script command that plays a gait given as "[...]" text: the characters up to ']' become the gait. Returns the
// text two characters after the ']'.
// ORIGINAL BUG: the copy into m_gait (0x5c bytes) has no length limit. A gait longer than 91 characters runs on into
// m_gaitStep, the very pointer the copy writes through, and a text with no ']' never stops.
// 0x00454a80
const char* Skeleton::Slotc0(const char* text, int a)
{
    m_gaitStep = m_gait;
    text++;
    while (*text != ']') {
        *m_gaitStep = *text;
        m_gaitStep++;
        text++;
    }
    *m_gaitStep = 0;
    m_gaitStep = m_gait;
    return text + 2;
}

// TRUE when no gait is playing (the script waits for this).
// 0x00454ad0
BOOL Skeleton::Slotc4(int a)
{
    return *m_gaitStep == 0;
}

// The script command that moves to one pose of the pose table: stops any gait and makes it the target.
// 0x00454af0
BOOL Skeleton::Slotc8(int pose, int a)
{
    m_gaitStep = m_gait;
    m_gait[0] = 0;
    return SetTarget(m_poses[pose]);
}

// Asks the main view to redraw where the body was and where it is now.
// 0x00454c50
void Skeleton::DirtyRects()
{
    RECT dirty = m_lastRect;
    g_mainView->m_camera->AddDirtyRect(&dirty);
    dirty = m_rect;
    g_mainView->m_camera->AddDirtyRect(&dirty);
}

// the frame size of a part's current frame (its gallery's image; frames past the last count as the last)
// RECONSTRUCTION NOTE: these two helpers are never called (the compiler warns that they are unused). Layout writes the
// same clamp out in full, as the original code did; they are not part of the original program.
static int FrameWidth(Entity* part)
{
    int frame = part->m_flag8;
    if (frame >= part->m_owner->m_size) {
        frame = part->m_owner->m_size - 1;
    }
    return part->m_owner->m_images[frame].m_dim10;
}

static int FrameHeight(Entity* part)
{
    int frame = part->m_flag8;
    if (frame >= part->m_owner->m_size) {
        frame = part->m_owner->m_size - 1;
    }
    return part->m_owner->m_images[frame].m_dim12;
}

// Places every part on screen for the current pose. Each part's frame is chosen first. The torso is placed so that the
// standing leg's foot ends exactly at (m_x, m_y): the leg's joint offsets are added up from the hip down and taken
// off. Each chain is then hung from its torso joint, segment by segment, and the bounding rectangle grows to cover
// every part. The end of each chain is remembered (m_limbX / m_limbY: the head, the feet, the hands, the tail tip).
// LOGIC NOTE: the head (m_limbs[0]) and the torso are used without NULL checks; Layout must not run before Express.
// 0x00453cc0
void Skeleton::Layout()
{
    m_body->UpdateFrame(m_bodyPlane);

    int count = 6;
    Limb** slot = m_limbs;
    do {
        for (Limb* limb = *slot; limb != NULL; limb = limb->m_link) {
            limb->UpdateFrame(m_bodyPlane);
        }
        slot++;
        count--;
    } while (count != 0);

    m_limbs[0]->SetFace(m_value350, m_value351);

    int leg = (m_value249 != 0) + 1;  // the standing leg: chain 2 when m_value249 is set, else chain 1
    int dx = 0;
    int dy = 0;
    for (Limb* limb = m_limbs[leg]; limb != NULL; limb = limb->m_link) {
        int frame = limb->m_field24;
        dx += limb->m_rows[2][frame] - limb->m_rows[0][frame];
        dy += limb->m_rows[3][frame] - limb->m_rows[1][frame];
    }

    int bodyFrame = m_body->m_field24;
    m_body->SetPosition(m_x - m_body->m_rowsA[leg][bodyFrame] - dx,
                        m_y - m_body->m_rowsB[leg][bodyFrame] - dy);

    m_rect.left = m_body->m_field10;
    int frame = m_body->m_flag8;
    if (m_body->m_owner->m_size <= frame) {
        frame = m_body->m_owner->m_size - 1;
    }
    m_rect.right = m_body->m_owner->m_images[frame].m_dim10 + m_body->m_field10;
    m_rect.top = m_body->m_field14;
    frame = m_body->m_flag8;
    if (m_body->m_owner->m_size <= frame) {
        frame = m_body->m_owner->m_size - 1;
    }
    m_rect.bottom = m_body->m_owner->m_images[frame].m_dim12 + m_body->m_field14;

    int i = 0;
    do {
        bodyFrame = m_body->m_field24;
        int x = m_body->m_rowsA[i][bodyFrame] + m_body->m_field10;
        int y = m_body->m_rowsB[i][bodyFrame] + m_body->m_field14;
        Limb* limb = m_limbs[i];
        if (limb != NULL) {
            do {
                int limbFrame = limb->m_field24;
                limb->SetPosition(x - limb->m_rows[0][limbFrame], y - limb->m_rows[1][limbFrame]);
                RECT bound;
                bound.left = limb->m_field10;
                x += limb->m_rows[2][limbFrame] - limb->m_rows[0][limbFrame];
                y += limb->m_rows[3][limbFrame] - limb->m_rows[1][limbFrame];
                int f = limb->m_flag8;
                if (limb->m_owner->m_size <= f) {
                    f = limb->m_owner->m_size - 1;
                }
                bound.right = limb->m_owner->m_images[f].m_dim10 + limb->m_field10;
                bound.top = limb->m_field14;
                f = limb->m_flag8;
                if (limb->m_owner->m_size <= f) {
                    f = limb->m_owner->m_size - 1;
                }
                bound.bottom = limb->m_owner->m_images[f].m_dim12 + limb->m_field14;
                m_rect = UnionWorldRect(&m_rect, &bound);
                limb = limb->m_link;
            } while (limb != NULL);
        }
        m_limbX[i] = x;
        m_limbY[i] = y;
        i++;
    } while (i < 6);
}

// Puts the creature at (x, y) (the standing foot's position), with no redraw.
// 0x00454cd0
void Skeleton::Slot70(int x, int y)
{
    m_x = x;
    m_y = y;
    m_point264.x = x;
    m_point264.y = y;
    m_room26c = g_map->RoomAt(m_point264.x, y);
    Layout();
    UpdateLimits();
    Update(FALSE);
}

// Moves the creature by (dx, dy) with collisions and bounces, then redraws.
// 0x00455490
void Skeleton::Slot74(int dx, int dy)
{
    m_lastRect = m_rect;
    Slot68(dx, dy);
    DirtyRects();
}

// Puts the creature at (x, y) and redraws.
// 0x00455410
void Skeleton::Slot78(int x, int y)
{
    m_lastRect = m_rect;
    m_y = y;
    m_x = x;
    m_point264.x = x;
    m_point264.y = y;
    m_room26c = g_map->RoomAt(m_point264.x, y);
    Update(FALSE);
    DirtyRects();
}

// Reaching for the object m_carried names, at (m_carryX, m_carryY): returns 1 when that object already refers to this
// creature (it is held), -1 when there is no object or it is more than 18 pixels below the standing point (out of
// reach), else 0 or 1 from SetTarget after
// choosing a reaching pose from the first 12 of the pose table: 4 rows by how far above the feet the object is
// (18 pixel steps) times 3 columns by how far away it is sideways. low forces the head digit to '4'.
// 0x00454b20
int Skeleton::Slotf4(BOOL low)
{
    if (m_carried != 0) {
        Object* carried = Object::FindByHandle(m_carried);
        if (carried == NULL) {
            m_carried = 0;
        } else if (m_carryY <= m_y + 18) {
            if (carried->m_value2c == this) {
                return 1;
            }
            int row = (m_y - m_carryY) / 18;
            int column = (m_carryX - m_x) / 18;
            if (column < 0) {
                column = -column;
            }
            if (column > 2) {
                column = 2;
            }
            if (row < 0) {
                row = 0;
            } else if (row > 3) {
                row = 3;
            }
            m_gaitStep = m_gait;
            m_gait[0] = 0;
            const char* pose = m_poses[row + column * 4];
            if (low == 0) {
                return SetTarget(pose) != 0;
            }

            char lowered[16];
            unsigned int count = 0xffffffff;
            const char* src = pose;
            const char* next;
            char c;
            do {
                next = src;
                if (count == 0) {
                    break;
                }
                count = count - 1;
                next = src + 1;
                c = *src;
                src = next;
            } while (c != 0);
            count = ~count;
            src = next - count;
            char* dst = lowered;
            for (unsigned int n = count >> 2; n != 0; n = n - 1) {
                *(DWORD*)dst = *(const DWORD*)src;
                src = src + 4;
                dst = dst + 4;
            }
            for (unsigned int n = count & 3; n != 0; n = n - 1) {
                *dst = *src;
                src = src + 1;
                dst = dst + 1;
            }
            lowered[1] = '4';
            return SetTarget(lowered) != 0;
        }
    }
    return -1;
}

// Makes the carried object follow the hand (its Slot9c moves it to the carry point).
// 0x004554e0
void Skeleton::MoveCarried()
{
    if (m_carried != 0) {
        Object* carried = Object::FindByHandle(m_carried);
        if (carried == NULL) {
            m_carried = 0;
            return;
        }
        carried->Slot9c(&m_carryX, &m_carryY, m_carryPlane);
    }
}

// One step of movement towards the target pose. A change of direction happens at once, through a turning pose
// (g_turnDigits) that sets the direction and head together; '?' / '!' face towards / away from the carried object.
// A head digit '?' looks at the carried object (g_lookDigits). Every other digit moves one step (one digit value)
// towards its target, so a pose is reached over several ticks.
// 0x00454580
void Skeleton::StepPose()
{
    char next[16] = "XXXXXXXXXXXXXXX";
    BOOL facing = FALSE;
    Object* carried = NULL;
    if (m_carried != 0) {
        carried = Object::FindByHandle(m_carried);
        if (carried == NULL) {
            m_carried = 0;
        }
    }
    m_lastRect = m_rect;
    char want[16];
    strcpy(want, m_target);
    if (want[0] == '?') {
        if (carried == NULL) {
            want[0] = 'X';
        } else {
            facing = TRUE;
            want[0] = (char)((WorldDeltaX(m_carryX, m_x, FALSE) < 0) + '2');
        }
    } else if (want[0] == '!') {
        if (carried == NULL) {
            want[0] = 'X';
        } else {
            want[0] = (char)((WorldDeltaX(m_carryX, m_x, FALSE) >= 0) + '2');
        }
    }
    if (want[0] != 'X' && want[0] != m_pose[0]) {
        int row = m_bodyPlane == 2 ? 0 : (m_bodyPlane == 3 ? 2 : 4);
        if (m_pose[1] >= '4') {
            row++;
            if (m_pose[1] == '4' && m_bodyPlane == 0) {
                want[0] = '2';
            }
        }
        // LOGIC NOTE: each row of g_turnDigits has entries for direction digits 0 .. 3 only. A target direction of '4'
        // would read the first entry of the next row, or (in the last row) one entry past the end of the table.
        const char* turn = g_turnDigits[want[0] - '0' + row * 4];
        want[0] = turn[0];
        want[1] = turn[1];
        if (facing) {
            if (want[0] == '1' && carried->Slot94() < Slot94()) {
                want[0] = '0';
            }
            if (want[1] == '4' && carried->Slot94() < Slot94()) {
                want[1] = '5';
            }
        }
    }
    if (want[1] == '?') {
        Object* target = NULL;
        if (m_carried != 0) {
            target = Object::FindByHandle(m_carried);
            if (target == NULL) {
                m_carried = 0;
            }
        }
        if (target == NULL) {
            want[1] = '1';
        } else {
            int distance = WorldDeltaX(m_carryX, m_x, TRUE);
            if (distance < 16) {
                want[1] = (char)((target->Slot94() < Slot94()) + '4');
            } else {
                int column = distance / 32;
                if (column >= 4) {
                    want[1] = '1';
                } else {
                    int row = (m_carryY - m_body->m_field14) / 8 + 5;
                    if (row < 0) {
                        row = 0;
                    } else if (row >= 10) {
                        row = 9;
                    }
                    want[1] = g_lookDigits[column + row * 4];
                }
            }
        }
    }
    next[0] = want[0];
    for (int i = 1; i < 15; i++) {
        if (want[i] == 'X') {
            continue;
        }
        if (want[i] > m_pose[i]) {
            next[i] = (char)(m_pose[i] + 1);
            m_value1928 = (BYTE)(m_value1928 + 1);
        } else if (want[i] < m_pose[i]) {
            next[i] = (char)(m_pose[i] - 1);
            m_value1928 = (BYTE)(m_value1928 + 1);
        }
    }
    // head digits 4 and 5 (the two special views) are jumped to at once, and left at once back to 1
    if (want[1] >= '4') {
        next[1] = want[1];
    } else if (m_pose[1] >= '4') {
        next[1] = '1';
    }
    SetPose(next);
    DirtyRects();
}

// Walking physics, run after every layout. It checks the foot that is stepping: if it has come down onto the floor
// the creature has taken a step, so the standing point moves there, a 'step' sound plays and the legs swap. A floor
// too far below means an edge, and the creature is pushed off it to fall. A foot that would go through a wall (or
// up too steep a slope) bounces the creature back to the last good position (event 6 to its scripts).
// LOGIC NOTE: Layout's leg is the standing one; here leg is the other one (chain 1 when m_value249 is set, else 2).
// 0x00453fc0
void Skeleton::Physics()
{
    int leg = 2 - (m_value249 != 0);
    int x = m_limbX[leg];
    int y = m_limbY[leg];
    CRoom* room = g_map->RoomAt(x, y);
    BOOL landed = FALSE;
    if (m_point264.y - y > m_value270) {
        m_value270 = m_point264.y - y;
    }
    if (y > m_point258.y) {
        int reboundX = m_value208;
        int reboundY = m_value208;
        if (m_value1ec != NULL && *m_value1ec->GetType() == 2) {
            GetReboundFactors(&reboundX, &reboundY);
        }
        if (m_updateIndex == -1 || m_velocity.y < (100 - reboundY) * m_value1f8 / 100) {
            if (m_value14 == 0) {  // m_value14 is the movement state (CAOS "movs"): 0 free, 3 in a vehicle
                int bodyY = m_body->m_field14;
                CRoom* below = g_map->RoomAt(x, bodyY);
                if (below != NULL) {
                    BYTE permeability;
                    BOOL found = m_value1e4;
                    int floor = below->FindWall(x, bodyY, 3, m_value1e4, &permeability, &found);
                    BOOL fall = FALSE;
                    if (floor == -1) {
                        fall = TRUE;
                    } else {
                        if (!found) {
                            floor = below->GetRect()->bottom;
                        }
                        landed = floor <= y;
                        if (landed) {
                            y = floor - 1;
                        } else if (m_value270 < floor - y) {
                            fall = TRUE;
                        }
                    }
                    if (fall) {
                        int push = 20;
                        if (m_bodyPlane == 3) {
                            push = -20;
                        }
                        AddVelocity(push, 0, TRUE);
                        AddToUpdateList();
                        landed = TRUE;
                    }
                }
            } else if (m_value14 == 3 && m_value28 <= y) {
                y = m_value28 - 1;
                landed = TRUE;
            }
            room = g_map->RoomAt(x, y);
        }
    }
    BOOL bounced = FALSE;
    if ((m_flags & 0x40) != 0 && (m_value14 == 0 || m_value14 == 3)) {
        int reboundX = m_value208;
        int reboundY = m_value208;
        if (m_value1ec != NULL && *m_value1ec->GetType() == 2) {
            GetReboundFactors(&reboundX, &reboundY);
        }
        if (m_updateIndex == -1 || m_velocity.y < (100 - reboundY) * m_value1f8 / 100) {
            int step = WorldDeltaX(x, m_point258.x, FALSE);
            int delta = step;
            BOOL wall;
            CPoint position = GetPosition();
            CPoint centre = GetCentre();
            int stopped = TestMoveX(&delta, position.x, centre.y, 1, &wall);
            if ((stopped == 0 && delta != step) || m_value1929 > 200) {
                m_value344 = 1;
                m_value20c = step >= 0;
                room = m_room260;
                x = m_point258.x;
                y = m_point258.y;
                bounced = TRUE;
                m_value1929 = 0;
                if (m_value14 != 3) {
                    int push = 10;
                    int weight = Slotbc();
                    if (m_value20c == 1) {
                        push = -10;
                    }
                    AddVelocity(push, -(weight * 3) / 2, TRUE);
                    AddToUpdateList();
                }
                SendEvent(6, this, FALSE, m_value20c, 0);
            } else {
                bounced = FALSE;
                if (stopped != 0) {
                    UpdateLimits();
                }
            }
            m_point258.x = x;
            m_point258.y = y;
            m_room260 = room;
        }
    }
    if (!landed) {
        return;
    }
    int slope = 0;
    if (m_room26c != NULL) {
        slope = m_room26c->GetFloorSlope(m_point264.x);
    }
    if (m_bodyPlane != 0 && m_bodyPlane != 1) {
        m_value1929 = 0;
        m_value192a = 0;
    }
    if (m_bodyPlane == 2) {
        if (slope > 0) {
            m_value1929 = (BYTE)slope;
        } else {
            m_value192a = (BYTE)-slope;
        }
    } else if (m_bodyPlane == 3) {
        if (slope > 0) {
            m_value192a = (BYTE)slope;
        } else {
            m_value1929 = (BYTE)-slope;
        }
    }
    if (!bounced) {
        m_x = x;
        m_y = y;
        UpdateLimits();
        PlaySound(0x70657473, 0);  // 'step'
    }
    m_point264.x = x;
    m_point264.y = y;
    m_room26c = room;
    m_value249 = 1 - m_value249;  // the stepping foot is now the standing one
    Layout();
}

// A physics move by (dx, dy): cut short at walls (tested at the feet and at the body's middle height) and floors.
// A cut move is a collision: event 6 to the creature's scripts with the side hit, and the speed is reversed.
// LOGIC NOTE: the new speed is rebound - v = -(100 - m_value204)% of v, so m_value204 is the percentage of speed lost,
// not kept (the same formula as SimpleObject). A landing slow enough comes to rest standing on the floor.
// 0x00454d30
void Skeleton::Slot68(int dx, int dy)
{
    int originalDx = dx;
    int originalDy = dy;
    RECT bound;
    GetBound(&bound);
    BOOL wall;
    BOOL wallLow = FALSE;   // the second TestMoveX gets its own out-parameter, zeroed first
    CPoint position = GetPosition();
    int blockedX = TestMoveX(&dx, position.x, position.y, 2, &wall);
    int x = GetPosition().x;
    int centreY = GetCentre().y;
    blockedX |= TestMoveX(&dx, x, centreY, 1, &wallLow);
    Slot6c(dx, 0);
    if (blockedX) {
        UpdateLimits();
    }
    position = GetPosition();
    int blockedY = TestMoveY(&dy, position.x, position.y, 2, &wall);
    Slot6c(0, dy);
    if (blockedY) {
        UpdateLimits();
    }
    BOOL bounceX = !blockedX && dx != originalDx;
    BOOL bounceY = !blockedY && dy != originalDy;
    if (bounceX) {
        m_value20c = m_velocity.x > 0 ? 1 : 0;
        SendEvent(6, this, FALSE, m_value20c, 0);
        int elasticity = m_value204;
        int vx = m_velocity.x;
        int rebound = elasticity * vx / 100;
        if (vx < 0 && rebound == 0 && elasticity != 0) rebound = -1;
        if (vx > 0 && rebound == 0 && elasticity != 0) rebound = 1;
        m_velocity.x = rebound - vx;
    }
    if (bounceY) {
        Update(FALSE);
        m_value20c = m_velocity.y > 0 ? 3 : 2;
        m_value348 = 1;
        if (m_value34c == 0) {
            m_value34c = m_velocity.y < 0 ? -m_velocity.y : m_velocity.y;
        }
        SendEvent(6, this, FALSE, m_value20c, m_value34c);
        int elasticity = m_value204;
        int vx = m_velocity.x;
        int friction = elasticity / 5 * vx / 100;
        int rebound = m_velocity.y * elasticity / 100;
        if (vx < 0 && friction == 0 && elasticity != 0) friction = -1;
        if (vx > 0 && friction == 0 && elasticity != 0) friction = 1;
        if (m_velocity.y < 0 && rebound == 0 && elasticity != 0) rebound = -1;
        if (m_velocity.y > 0 && rebound == 0 && elasticity != 0) rebound = 1;
        int vy = rebound - m_velocity.y;
        m_velocity.y = vy;
        if (m_flags & 0x80) {
            m_velocity.x = vx - friction;
            int rest = m_value1f8 - m_value1f8 * elasticity / 100;
            if (vy <= rest && -rest <= vy) {
                if (m_value20c == 3) {
                    RemoveFromUpdateList();
                    m_velocity.x = 0;
                    m_velocity.y = 0;
                }
                CRoom* room = g_map->RoomAt(m_x, m_y);
                if (room != NULL && m_value14 != 3) {
                    BOOL above;
                    m_y = room->GetFloorY(m_x, m_y, &above, NULL);
                    if (!above) {
                        m_y = room->GetRect()->bottom;
                    }
                    m_y--;
                }
            }
        }
    }
}

// Moves every part, the points and the bounding rectangle by (dx, dy), x wrapped round the world. While the creature
// is falling, a lift (classifier 3 6) whose bottom edge this move would cross, under the standing point, stops it
// instead: the lift is sent message 4 and the creature does not move.
// RECONSTRUCTION NOTE: the nested loops and gotos copy the original's control flow for the g_objects search.
// ORIGINAL QUIRK: killed objects are skipped, but a NULL entry in the object map ends the whole search (the move goes
// ahead) instead of being skipped. The map should never hold NULL, so this is harmless.
// 0x004550b0
void Skeleton::Slot6c(int dx, int dy)
{
    int reboundX = m_value208;
    int reboundY = m_value208;
    POSITION pos;
    Object* other;
    DWORD handle;
    RECT area;
    bool alive;

    if (m_value1ec != NULL && *m_value1ec->GetType() == 2) {
        GetReboundFactors(&reboundX, &reboundY);
    }
    if (m_updateIndex == -1 ||
        m_velocity.y < (100 - reboundY) * m_value1f8 / 100 ||
        m_value14 == 3) {
        goto move;
    } else {
        pos = g_objects.GetStartPosition();
        other = NULL;
        CClassifier lift(3, 6, 0, 0);
        do {
            do {
                do {
                    if (pos == NULL) {
                        goto move;
                    }
                    g_objects.GetNextAssoc(pos, handle, other);
                    for (;;) {
                        if (other == NULL) {
                            goto move;
                        }
                        alive = true;
                        if (other->m_killed == 0) {
                            goto checked;
                        }
                        if (pos == NULL) {
                            break;
                        }
                        g_objects.GetNextAssoc(pos, handle, other);
                    }
                    alive = other->m_killed == 0;
checked:
                    if (!alive) {
                        goto move;
                    }
                } while (other == this);
            } while (!other->GetClassifier().Match(lift, TRUE, TRUE, FALSE, FALSE));
            other->GetCompoundBound(&area);
        } while (m_x < area.left || area.right <= m_x ||
                 area.bottom < m_y || m_y + dy < area.bottom);
        PostObjectMessage(other, this, 4, 0, 0, 0);
        return;
    }

move:
    m_body->SetPosition(m_body->m_field10 + dx, m_body->m_field14 + dy);
    for (int i = 0; i < 6; i++) {
        for (Limb* limb = m_limbs[i]; limb != NULL; limb = limb->m_link) {
            limb->SetPosition(limb->m_field10 + dx, limb->m_field14 + dy);
        }
    }
    m_x += dx;
    m_y += dy;
    WrapX(&m_x);
    for (int i = 0; i < 6; i++) {
        m_limbX[i] += dx;
        WrapX(&m_limbX[i]);
        m_limbY[i] += dy;
    }
    int width = m_rect.right - m_rect.left;
    int left = m_rect.left + dx;
    m_rect.left = left;
    WrapX(&left);
    m_rect.left = left;
    m_rect.right = left + width;
    m_rect.top += dy;
    m_rect.bottom += dy;
    m_point264.x = m_x;
    m_point264.y = m_y;
    m_room26c = g_map->RoomAt(m_point264.x, m_y);
}

// 0x004811e0 the limb joints LoadLimbJoints read: rows of 10 frames (Limb::m_rows)
BYTE g_limbJoints[4][10];
// 0x00481208 the body joints LoadBodyJoints read: x rows then y rows, 6 joints of 10 frames (Body::m_rowsA / m_rowsB)
BYTE g_bodyJoints[2][6][10];

// Finds the best sprite or joint file for one body part: the creature's own sex first, then the other sex's; within
// each, the given breed and age first, then younger ages, then earlier breeds. Returns the four-character file tag
// (for example 'A' + part, '0' + slot, '0' + age, 'a' + breed), 0 when there is none.
// 0x004555a0
unsigned int __cdecl FindBodyFile(int part, int genus, int sex, int age, int breed, const char* ext, int dir)
{
    for (int pass = 0; pass < 2; pass++) {
        // the creature's own sex first, then the other's (genus slots 0 .. 3 and 4 .. 7)
        int slot = pass == 0 ? genus + (sex - 1) * 4 : genus - (sex - 1) * 4 + 4;
        for (int b = breed; b >= 0; b--) {
            for (int a = age; a >= 0; a--) {
                unsigned int name = (unsigned int)(part + 'A') | (unsigned int)(slot + '0') << 8 | (unsigned int)(a + '0') << 16 |
                                    (unsigned int)(b + 'a') << 24;
                if (FindDataFile(MakeFilePath(name, ext, dir), TRUE) != NULL) {
                    return name;
                }
            }
        }
    }
    return 0;
}

// Loads the torso's joint table from its .ATT text file: for each of the 10 frames, 6 joints as x y pairs. With no
// file every joint is (0, 0).
// 0x004556a0
BYTE* __cdecl LoadBodyJoints(int part, int genus, int sex, int age, int breed)
{
    unsigned int name = FindBodyFile(part, genus, sex, age, breed, "ATT", 4);
    if (name == 0) {
        for (int frame = 0; frame < 10; frame++) {
            for (int joint = 0; joint < 6; joint++) {
                g_bodyJoints[1][joint][frame] = 0;
                g_bodyJoints[0][joint][frame] = 0;
            }
        }
        return &g_bodyJoints[0][0][0];
    }
    ifstream file(MakeFilePath(name, "ATT", 4), ios::in, filebuf::openprot);
    for (int frame = 0; frame < 10; frame++) {
        for (int joint = 0; joint < 6; joint++) {
            // ORIGINAL QUIRK: a failed read keeps the value before (the arguments' slots are reused as the targets)
            file >> breed >> age;
            g_bodyJoints[0][joint][frame] = (BYTE)breed;
            g_bodyJoints[1][joint][frame] = (BYTE)age;
        }
    }
    return &g_bodyJoints[0][0][0];
}

// Loads a limb segment's joint table from its .ATT text file: for each of the 10 frames, the start x y and the end x y.
// 0x004557e0
BYTE* __cdecl LoadLimbJoints(int part, int genus, int sex, int age, int breed)
{
    // ORIGINAL QUIRK: unlike LoadBodyJoints no missing file (name 0) is handled: the file named 0 is opened
    unsigned int name = FindBodyFile(part, genus, sex, age, breed, "ATT", 4);
    ifstream file(MakeFilePath(name, "ATT", 4), ios::in, filebuf::openprot);
    for (int frame = 0; frame < 10; frame++) {
        // ORIGINAL QUIRK: a failed read keeps the value before (the arguments' slots are reused as the targets)
        file >> breed >> age >> sex >> genus;
        g_limbJoints[0][frame] = (BYTE)breed;
        g_limbJoints[1][frame] = (BYTE)age;
        g_limbJoints[2][frame] = (BYTE)sex;
        g_limbJoints[3][frame] = (BYTE)genus;
    }
    return &g_limbJoints[0][0];
}

// Picks a random plane (drawing depth) between 1000 and 3000 that leaves at least 9 planes clear of every other
// creature's body, so that the parts of different creatures never interleave.
// LOGIC NOTE: it retries until it succeeds; with a few hundred creatures there would be no free plane and it would
// loop for ever.
// RECONSTRUCTION NOTE: g_creatures.GetAt(i) is fetched twice, as in the original.
// 0x004558f0
int Skeleton::UniquePlane()
{
    for (;;) {
        int base = RandomRange(2001);
        int plane = base + 1000;
        int i;
        for (i = 0; i < g_creatures.GetSize(); i++) {
            Object* other = static_cast<Object*>(g_creatures.GetAt(i));
            if (other != this && other->Slot94() >= plane && static_cast<Object*>(g_creatures.GetAt(i))->Slot94() <= plane + 8) {
                break;
            }
        }
        if (i >= g_creatures.GetSize()) {
            return plane;
        }
    }
}

// 0x004743c0 the parts each appearance gene region covers: head, body, legs, arms, tail (-1 ends a row)
const int g_regionParts[5][6] = {{0, -1, -1, -1, -1, -1}, {1, -1, -1, -1, -1, -1}, {4, 3, 2, 7, 6, 5}, {9, 8, 11, 10, -1, -1},
                                 {13, 12, -1, -1, -1, -1}};
// 0x00474438 the frames of each part's S16 file
const BYTE g_partImages[14] = {120, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10};
// 0x004805e0 the tint channels' curves: 256 levels each, through 0x40 / 0x80 / 0xc0 moved by the tint
int g_tintCurves[3][256];

// Builds the creature's body from its genome at the given age (life stage). The genes choose each part's species and
// breed, and the colour (tint, swap and rotation). Every part's frames are recoloured and written into one new S16 file
// named after the genome, which becomes the creature's gallery; then the torso and the limb chains are made with their
// joints, and the current pose is applied.
// 0x00455970
void Skeleton::Express(CGenome* genome, int age)
{
    BYTE genus = 0;
    int tails = 0;
    int partBreed[14] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    int imageTotal = 0;
    CheckCrashDetector(g_app);
    CloseGalleryFiles();
    DeleteParts();
    genome->Rewind();
    while (genome->FindNextGene(2, 1, 8, 1, 5)) {  // gene 2/1 (genus): the species and the parents' monikers; the last wins
        genus = (BYTE)genome->ReadRange(0, 3);
        m_value21c = genome->ReadDword();
        m_value220 = genome->ReadDword();
    }
    BYTE gender = (BYTE)genome->m_gender;
    m_classifier.Assign(CClassifier(4, (BYTE)(genus + 1), gender, 0));
    int partGenus[14];
    for (int i = 0; i < 14; i++) {
        partGenus[i] = genus;
    }
    genome->Rewind();
    while (genome->FindNextGene(2, 2, 8, 1, 5)) {  // gene 2/2 (appearance): a body region's species and breed
        int region = genome->ReadRange(0, 4);
        int breed = genome->ReadRange(0, 25);
        int regionGenus = genome->ReadRange(0, 4);
        for (int k = 0; k < 6; k++) {
            int part = g_regionParts[region][k];
            if (part == -1) {
                break;
            }
            partBreed[part] = breed;
            partGenus[part] = regionGenus;
        }
        if (region == 4) {
            tails++;
        }
    }
    int partCount = tails != 0 ? 14 : 12;
    for (int i = 0; i < partCount; i++) {
        imageTotal += g_partImages[i];
    }
    // the S16 file: the format, the frame count, then each frame's offset, width and height, then the pixels
    WORD imageCount = 0;
    int pixelOffset = 0;
    // the frame header table (8 bytes a frame), first written as a placeholder and filled in once the pixels are known
    // LOGIC NOTE: the placeholder writes the table's uninitialised contents; it is overwritten at the end. If a part's
    // file has fewer frames than g_partImages expects, the unused tail of the table is never filled in.
    BYTE* table = (BYTE*)operator new(imageTotal * 8 + 100);
    DWORD is565 = g_pixelFormat == 2;  // the S16 format DWORD: 1 = 565 pixels, 0 = 555
    CFile file(MakeFilePath(genome->m_fileId, "S16", 2), CFile::modeCreate | CFile::modeWrite);
    CFile* stream = &file;
    file.Write(&is565, 4);
    file.Write(&imageCount, 2);
    file.Write(table, imageTotal * 8);
    // the tint: three channels averaged over the 2/6 genes, a swap and a rotation averaged over the 2/7 genes
    int tintSum[3] = {0, 0, 0};
    int tintCount[3] = {0, 0, 0};
    int swap = 0x80;
    int rotation = 0x80;
    genome->Rewind();
    while (genome->FindNextGene(2, 6, 8, 1, 5)) {
        int channel = genome->ReadRange(0, 2);
        tintSum[channel] += genome->ReadRange(0, 255);
        tintCount[channel]++;
    }
    genome->Rewind();
    if (genome->FindNextGene(2, 7, 8, 1, 5)) {
        do {
            swap = (int)(genome->ReadRange(0, 255) + (swap & 0xffff)) / 2;
            rotation = (int)(genome->ReadRange(0, 255) + (rotation & 0xffff)) / 2;
        } while (genome->FindNextGene(2, 7, 8, 1, 5));
    }
    int tint[3];
    for (int c = 0; c < 3; c++) {
        tint[c] = tintCount[c] > 0 ? (tintSum[c] / tintCount[c]) & 0xff : 0x80;
    }
    int curve[3][3];
    for (int c = 0; c < 3; c++) {
        int offset = tint[c] - 0x80;
        curve[c][0] = (offset * 20 >> 7) + 0x40;
        curve[c][1] = (offset * 32 >> 7) + 0x80;
        curve[c][2] = (offset * 20 >> 7) + 0xc0;
    }
    for (int c = 0; c < 3; c++) {
        int low = curve[c][0];
        int middle = curve[c][1];
        int high = curve[c][2];
        int step0 = 0;
        int step1 = 0;
        int step2 = 0;
        int step3 = 0;
        for (int i = 0; i < 64; i++) {
            g_tintCurves[c][i] = step0 >> 6;
            g_tintCurves[c][64 + i] = (step1 >> 6) + low;
            g_tintCurves[c][128 + i] = (step2 >> 6) + middle;
            g_tintCurves[c][192 + i] = (step3 >> 6) + high;
            step0 += low;
            step1 += middle - low;
            step2 += high - middle;
            step3 += 0xff - high;
        }
    }
    // ORIGINAL QUIRK: each "amount" + "keep" pair adds up to 0x7f, not 0x80, so every mix below (>> 7, i.e. / 128)
    // darkens the colour very slightly, by up to 1/128 per pass.
    int swapAmount = (WORD)swap >= 0x80 ? swap - 0x80 : 0x80 - swap;
    int swapKeep = 0x7f - swapAmount;
    int rotationAmount = (WORD)rotation >= 0x80 ? rotation - 0x80 : 0x80 - rotation;
    int rotationKeep = 0x7f - rotationAmount;
    unsigned int sa = swapAmount & 0xffff;
    unsigned int sk = swapKeep & 0xffff;
    unsigned int ra = rotationAmount & 0xffff;
    unsigned int rk = rotationKeep & 0xffff;
    // the colour table: every screen pixel through the curves, the swap and the rotation (555: also the upper half)
    WORD lut[0x10000];
    if (g_pixelFormat == 1) {
        WORD* out = lut;
        WORD* mirror = lut + 0x8000;
        for (int r = 0; r < 32; r++) {
            unsigned int red = (WORD)g_tintCurves[0][r * 8];
            for (int g = 0; g < 32; g++) {
                unsigned int green = (WORD)g_tintCurves[1][g * 8];
                for (int b = 0; b < 32; b++) {
                    unsigned int blue = (WORD)g_tintCurves[2][b * 8];
                    int red1, green1, blue1;
                    if ((WORD)swap < 0x80) {
                        red1 = (int)(sk * red + sa * blue) >> 7;
                        green1 = (int)(sk * green + sa * red) >> 7;
                        blue1 = (int)(sa * green + sk * blue) >> 7;
                    } else {
                        red1 = (int)(sk * red + sa * green) >> 7;
                        green1 = (int)(sk * green + sa * blue) >> 7;
                        blue1 = (int)(sa * red + sk * blue) >> 7;
                    }
                    unsigned int r16 = red1 & 0xffff;
                    unsigned int b16 = blue1 & 0xffff;
                    int red2 = (int)(rk * r16 + ra * b16) >> 7;
                    int blue2 = (int)(ra * r16 + rk * b16) >> 7;
                    WORD pixel = (WORD)(((red2 & 0xf8) << 5 | (green1 & 0xf8)) << 2 | ((BYTE)blue2 >> 3 & 0x1f));
                    *out = pixel != 0 ? pixel : 1;  // 0 is the transparent colour; a real colour that comes out as 0 becomes 1
                    *mirror++ = *out++;
                }
            }
        }
    } else {
        WORD* out = lut;
        for (int r = 0; r < 32; r++) {
            unsigned int red = (WORD)g_tintCurves[0][r * 8];
            for (int g = 0; g < 64; g++) {
                unsigned int green = (WORD)g_tintCurves[1][g * 4];
                for (int b = 0; b < 32; b++) {
                    unsigned int blue = (WORD)g_tintCurves[2][b * 8];
                    int red1, green1, blue1;
                    if ((WORD)swap < 0x80) {
                        red1 = (int)(sk * red + sa * blue) >> 7;
                        green1 = (int)(sk * green + sa * red) >> 7;
                        blue1 = (int)(sa * green + sk * blue) >> 7;
                    } else {
                        red1 = (int)(sk * red + sa * green) >> 7;
                        green1 = (int)(sk * green + sa * blue) >> 7;
                        blue1 = (int)(sa * red + sk * blue) >> 7;
                    }
                    unsigned int r16 = red1 & 0xffff;
                    unsigned int b16 = blue1 & 0xffff;
                    int red2 = (int)(rk * r16 + ra * b16) >> 7;
                    int blue2 = (int)(ra * r16 + rk * b16) >> 7;
                    WORD pixel = (WORD)(((red2 & 0xfff8) << 5 | (green1 & 0xfc)) << 3 | ((BYTE)blue2 >> 3 & 0x1f));
                    *out++ = pixel != 0 ? pixel : 1;
                }
            }
        }
    }
    lut[0] = 0;  // transparent stays transparent
    // every part's frames, recoloured, into the file
    int baseImage[14];
    BYTE* entry = table;
    for (int part = 0; part < partCount; part++) {
        // ORIGINAL BUG: when no sprite file exists for the part (FindBodyFile returns 0) AcquireBacking returns NULL, and
        // the loops below dereference it: a missing body part file crashes the game.
        CGallery* gallery = AcquireBacking(FindBodyFile(part, partGenus[part], gender, age, partBreed[part], "S16", 2), 0,
                                           g_partImages[part], 0);
        baseImage[part] = imageCount;
        for (int k = 0; k < gallery->m_size; k++) {
            gallery->m_images[k].Recolour(lut);
        }
        for (int k = 0; k < gallery->m_size; k++) {
            WORD width = gallery->Image(k).m_dim10;
            WORD height = gallery->Image(k).m_dim12;
            *(DWORD*)entry = imageTotal * 8 + pixelOffset + 6;  // the pixels' file offset: after the 6-byte header and the table
            *(WORD*)(entry + 4) = width;
            *(WORD*)(entry + 6) = height;
            entry += 8;
            CImage& image = gallery->Image(k);
            stream->Write(image.m_data, image.m_dim10 * image.m_dim12 * 2);
            imageCount++;
            pixelOffset += height * width * 2;
        }
        ReleaseBacking(gallery);
    }
    stream->Seek(0, CFile::begin);
    file.Write(&is565, 4);
    file.Write(&imageCount, 2);
    file.Write(table, imageTotal * 8);
    file.Close();
    operator delete(table);
    // the new file becomes the creature's gallery; its first frame is locked in memory
    m_gallery = AcquireBacking(genome->m_fileId, 0, imageTotal, 0);
    m_gallery->Image(0).Lock();
    m_value254 = UniquePlane();
    m_body = new Body(LoadBodyJoints(1, partGenus[1], gender, age, partBreed[1]), m_gallery, (BYTE)baseImage[1], m_value254);
    // the chains, each built from its far end: 0 head; 2 = parts 5-6-7 and 1 = parts 2-3-4 (the legs: thigh, shin, foot);
    // 3 = 8-9 and 4 = 10-11 (the arms); 5 = 12-13 (the tail, only with a tail gene)
    m_limbs[0] = new Limb(NULL, LoadLimbJoints(0, partGenus[0], gender, age, partBreed[0]), m_gallery, (BYTE)baseImage[0]);
    Limb* limb = new Limb(NULL, LoadLimbJoints(7, partGenus[7], gender, age, partBreed[7]), m_gallery, (BYTE)baseImage[7]);
    limb = new Limb(limb, LoadLimbJoints(6, partGenus[6], gender, age, partBreed[6]), m_gallery, (BYTE)baseImage[6]);
    m_limbs[2] = new Limb(limb, LoadLimbJoints(5, partGenus[5], gender, age, partBreed[5]), m_gallery, (BYTE)baseImage[5]);
    limb = new Limb(NULL, LoadLimbJoints(4, partGenus[4], gender, age, partBreed[4]), m_gallery, (BYTE)baseImage[4]);
    limb = new Limb(limb, LoadLimbJoints(3, partGenus[3], gender, age, partBreed[3]), m_gallery, (BYTE)baseImage[3]);
    m_limbs[1] = new Limb(limb, LoadLimbJoints(2, partGenus[2], gender, age, partBreed[2]), m_gallery, (BYTE)baseImage[2]);
    limb = new Limb(NULL, LoadLimbJoints(9, partGenus[9], gender, age, partBreed[9]), m_gallery, (BYTE)baseImage[9]);
    m_limbs[3] = new Limb(limb, LoadLimbJoints(8, partGenus[8], gender, age, partBreed[8]), m_gallery, (BYTE)baseImage[8]);
    limb = new Limb(NULL, LoadLimbJoints(11, partGenus[11], gender, age, partBreed[11]), m_gallery, (BYTE)baseImage[11]);
    m_limbs[4] = new Limb(limb, LoadLimbJoints(10, partGenus[10], gender, age, partBreed[10]), m_gallery, (BYTE)baseImage[10]);
    if (tails != 0) {
        limb = new Limb(NULL, LoadLimbJoints(13, partGenus[13], gender, age, partBreed[13]), m_gallery, (BYTE)baseImage[13]);
        m_limbs[5] = new Limb(limb, LoadLimbJoints(12, partGenus[12], gender, age, partBreed[12]), m_gallery, (BYTE)baseImage[12]);
    }
    m_value270 = 0;
    SetPose(m_pose);
    LimbPlanes();
}
