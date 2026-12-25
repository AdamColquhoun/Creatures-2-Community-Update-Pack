// NornVerter.exe's copy of Skeleton (the posable body part of a creature) from Creatures 2. Class declaration and
// layout: src/skeleton.h. Expanded from IMPLEMENT_SERIAL(Skeleton, Object, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the scalar deleting destructor 0x0040e9a0 and the class's AFX_CLASSINIT.
// NornVerter.exe has none of Creatures2.exe's posing / movement / body-building Skeleton members (Creatures2.exe's
// skeleton.cpp: 46 members); its Init and Serialize are Creatures2.exe's logic on the older layout (src/skeleton.h).
#include <windows.h>
#include <string.h>
#include "skeleton.h"
#include "gallery.h"
#include "room.h"

// RE_CLASS(Skeleton)
// RE_HOOK(CreateObject, 0x0040e830)
// RE_HOOK(GetRuntimeClass, 0x0040e8a0)
// RE_HOOK(Skeleton, 0x0040e8d0)
// RE_HOOK(~Skeleton, 0x0040e9c0)
// RE_HOOK(Init, 0x0040ea30)
// RE_HOOK(Serialize, 0x0040ec10)
// RE_HOOK(DeleteParts, 0x0040f510)

static const char kDefaultPose[] = "242212212011200";  // 0x0041acb8
static const char kDefaultGait[] = "13141516R";        // 0x0041acfc (Creatures2.exe "013014015016R": 3-digit pose numbers)
static const BYTE kDefaultBodyPlane = 2;
static const int kDefaultValue254 = 100;
static const BYTE kInitialValue1e4 = 0xe0;             // Object::m_value1e4 of a skeleton
static const int kSkeletonFlags = 0xc4;                // added to Object::m_flags
static const int kInitialValue204 = 50;                // Object::m_value204 (Creatures2.exe 0x46)
static const int kInitialValue208 = 30;                // Object::m_value208 (Creatures2.exe 10)

// MFC class record: Skeleton derives from Object. Schema 2, versionable (older saves are accepted).
static CRuntimeClass* __stdcall Skeleton_GetBaseClass()  // 0x0040e890 (folded with Object::GetRuntimeClass)
{
    return RUNTIME_CLASS(Object);
}

const CRuntimeClass Skeleton::classSkeleton = {
    "Skeleton", sizeof(Skeleton), 0x80000002, &Skeleton::CreateObject, &Skeleton_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Skeleton(RUNTIME_CLASS(Skeleton));

// MFC factory used when a saved creature is loaded.
// 0x0040e830
CObject* __stdcall Skeleton::CreateObject()
{
    return new Skeleton;
}

// MFC run-time type information.
// 0x0040e8a0
CRuntimeClass* Skeleton::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Skeleton::classSkeleton;
}

// An empty skeleton for loading: the defaults of Init.
// 0x0040e8d0
Skeleton::Skeleton()
{
    Init();
}

// Deletes the body parts and releases the sprite gallery (NornVerter.exe has no m_recordHandle list).
// 0x0040e9c0
Skeleton::~Skeleton()
{
    DeleteParts();
}

// The defaults: no parts, standing pose "242212212011200" everywhere in the pose table, the walking gait
// "13141516R" (poses 13 to 16, repeated) in gait 0, eyes value 1, the physics values of a creature.
// RECONSTRUCTION NOTE: the string copies are written out as the inline strlen / strcpy sequences the original compiler
// produced (DWORDs first, then the last 0 .. 3 bytes).
// 0x0040ea30
void Skeleton::Init()
{
    int i;

    m_value1e4 = kInitialValue1e4;
    m_value218 = 0;
    m_body = NULL;
    for (i = 0; i < NUM_LIMB_CHAINS; i++)
        m_limbs[i] = NULL;
    m_bodyPlane = kDefaultBodyPlane;
    m_value249 = 1;
    m_x = 0;
    m_y = 0;
    m_value254 = kDefaultValue254;
    m_value344 = 0;
    m_value348 = 0;
    m_rect.left = 0;
    m_rect.top = 0;
    m_rect.right = 0;
    m_rect.bottom = 0;

    lstrcpynA(m_pose, kDefaultPose, sizeof(m_pose));
    lstrcpynA(m_target, kDefaultPose, sizeof(m_target));
    for (i = 0; i < NUM_POSES; i++)
        lstrcpynA(m_poses[i], kDefaultPose, sizeof(m_poses[i]));

    m_flags |= kSkeletonFlags;
    m_gaitStep = m_gait;
    m_gait[0] = '\0';
    m_carried = 0;
    m_carryPlane = 0;
    m_value350 = 0;
    m_value351 = 1;
    m_value352 = 0;
    m_value354 = 0;

    lstrcpynA(m_gaits[0], kDefaultGait, sizeof(m_gaits[0]));
    for (i = 1; i < NUM_GAITS; i++)
        m_gaits[i][0] = '\0';

    m_value220 = 0;
    m_value21c = 0;
    m_value218 = 0;
    m_text224 = "";
    m_text228 = "";
    m_value1928 = 0;
    m_value204 = kInitialValue204;
    m_value208 = kInitialValue208;
    m_value1929 = 0;
    m_value192a = 0;
}

// Saves or loads the skeleton after the Object data. Saves always use the current layout (256 poses, 16 gaits and
// the version-2 physics fields); saves from the older schema (Object's m_value1e0 not 2) have only 100 poses and 8
// gaits and lack the version-2 fields. After loading the creature is not mid-move (the target is the current pose).
// LOGIC NOTE: the pose and gait strings are copied back with strcpy into fixed POSE_LENGTH and GAIT_LENGTH slots
// without a length check; this relies on the file being one the game wrote (here: the built-in templates).
// 0x0040ec10
void Skeleton::Serialize(CArchive& ar)
{
    CString text;
    int i;

    Object::Serialize(ar);
    if (ar.IsLoading()) {
        ar >> m_value218 >> m_value21c >> m_value220;
        ar >> m_text224 >> m_text228;
        ar >> m_body;
        for (i = 0; i < NUM_LIMB_CHAINS; i++)
            ar >> m_limbs[i];
        ar >> m_bodyPlane >> m_value249;
        ar >> m_x >> m_y >> m_value254;
        ar >> text;
        strncpy(m_pose, text, sizeof(m_pose) - 1);
        m_pose[sizeof(m_pose) - 1] = '\0';
        ar >> m_value350 >> m_value351 >> m_value352;
        ar >> m_value354;

        BOOL current = m_value1e0 == CURRENT_SCHEMA;
        int poses = current ? NUM_POSES : OLD_NUM_POSES;
        for (i = 0; i < poses; i++) {
            ar >> text;
            strncpy(m_poses[i], text, sizeof(m_poses[i]) - 1);
            m_poses[i][sizeof(m_poses[i]) - 1] = '\0';
        }
        int gaits = current ? NUM_GAITS : OLD_NUM_GAITS;
        for (i = 0; i < gaits; i++) {
            ar >> text;
            strncpy(m_gaits[i], text, sizeof(m_gaits[i]) - 1);
            m_gaits[i][sizeof(m_gaits[i]) - 1] = '\0';
        }
        if (current) {
            ar >> m_value348;
            ar >> m_value1928 >> m_value1929 >> m_value192a;
            ar.Read(&m_place258.m_point, sizeof(POINT));
            ar >> m_place258.m_room;
            ar.Read(&m_place264.m_point, sizeof(POINT));
            ar >> m_place264.m_room;
            ar >> m_value270;
        }
        lstrcpynA(m_target, m_pose, sizeof(m_target));
        return;
    }

    ar << m_value218 << m_value21c << m_value220;
    ar << m_text224 << m_text228;
    ar << m_body;
    for (i = 0; i < NUM_LIMB_CHAINS; i++)
        ar << m_limbs[i];
    ar << m_bodyPlane << m_value249;
    ar << m_x << m_y << m_value254;
    ar << CString(m_pose);
    ar << m_value350 << m_value351 << m_value352;
    ar << m_value354;
    for (i = 0; i < NUM_POSES; i++)
        ar << CString(m_poses[i]);
    for (i = 0; i < NUM_GAITS; i++)
        ar << CString(m_gaits[i]);
    ar << m_value348;
    ar << m_value1928 << m_value1929 << m_value192a;
    POINT point = m_place258.m_point;
    ar.Write(&point, sizeof(POINT));
    ar << m_place258.m_room;
    point = m_place264.m_point;
    ar.Write(&point, sizeof(POINT));
    ar << m_place264.m_room;
    ar << m_value270;
}

// Frees the body, the six limb chains and the sprite gallery.
// 0x0040f510
void Skeleton::DeleteParts()
{
    for (int chain = 0; chain < NUM_LIMB_CHAINS; chain++) {
        // a chain is deleted from its end
        while (m_limbs[chain] != NULL) {
            Limb* previous = NULL;
            Limb* last = m_limbs[chain];
            while (last->m_link != NULL) {
                previous = last;
                last = last->m_link;
            }
            if (previous != NULL)
                previous->m_link = NULL;
            else
                m_limbs[chain] = NULL;
            delete last;
        }
    }
    delete m_body;
    m_body = NULL;
    if (m_gallery != NULL) {
        ReleaseBacking(m_gallery);
        m_gallery = NULL;
    }
}
