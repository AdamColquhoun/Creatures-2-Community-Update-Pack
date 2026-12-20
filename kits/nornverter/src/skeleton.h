// NornVerter.exe's copy of Skeleton from Creatures 2: the part of a creature that has a body. It is the Object that
// holds a creature's body and six limb chains, posed by 15-digit pose strings (a pose table and a gait table);
// Creature (src/creature.h) derives from it and adds the brain, chemistry and so on. NornVerter.exe links only the
// members that build, save, load and free a skeleton; Creatures2.exe's posing, movement and body-building members
// (skeleton.cpp of Creatures2: Layout, Physics, SetPose, Express, ...) do not exist here. Members are in
// src/skeleton.cpp; the DECLARE_SERIAL members are written out.
//
// NornVerter.exe layout (0x1988 bytes; Creatures2.exe 0x1930): the tables come first (Creatures2.exe keeps them last), a
// gait string is 99 bytes (Creatures2.exe 0x5c), the playing gait 0x20, the two saved places are 0x1c-byte records, the
// carry state sits at the end and there is no m_recordHandle. The field names are Creatures2.exe's (the m_valueXXX numbers
// are Creatures2.exe offsets); the comments give the NornVerter.exe offsets.
#pragma once
#include "object.h"
#include "body.h"
#include "limb.h"

class CRoom;

// a saved place of the skeleton (0x1c bytes): a point, its room and four values only the constructor touches
struct SkeletonPlace {
    enum { NO_COORDINATE = 0x7fffffff };  // the "nowhere" value the constructor presets
    POINT m_point;   // +0x00 (NO_COORDINATE, NO_COORDINATE) at first; saved as 8 bytes
    CRoom* m_room;   // +0x08 NULL at first; saved as an object
    int m_value0c;   // +0x0c 0 at first
    int m_value10;   // +0x10 NO_COORDINATE at first
    int m_value14;   // +0x14 NO_COORDINATE at first
    int m_value18;   // +0x18 NO_COORDINATE at first
    SkeletonPlace()  // inline (expanded in the Skeleton constructor)
    {
        m_point.x = NO_COORDINATE;
        m_point.y = NO_COORDINATE;
        m_room = NULL;
        m_value0c = 0;
        m_value10 = NO_COORDINATE;
        m_value14 = NO_COORDINATE;
        m_value18 = NO_COORDINATE;
    }
};
VALIDATE_SIZE(SkeletonPlace, 0x1c);

// A creature's posable body: a torso, six limb chains, the pose and gait tables, and what it carries.
class Skeleton : public Object {  // vtable 0x00416eec, CRuntimeClass 0x0041aca0, size 0x1988
public:
    enum {
        NUM_LIMB_CHAINS = 6,   // m_limbs: each the first limb of a chain (Limb::m_link)
        NUM_POSES = 256,       // the pose table (OLD_NUM_POSES saved by an Object of schema other than 2)
        OLD_NUM_POSES = 100,
        POSE_LENGTH = 16,      // 15 digits and the terminator
        NUM_GAITS = 16,        // the gait table (OLD_NUM_GAITS saved by an Object of schema other than 2)
        OLD_NUM_GAITS = 8,
        GAIT_LENGTH = 99,      // a gait: pose numbers, "R" repeats
        PLAYING_GAIT_LENGTH = 0x20,
        CURRENT_SCHEMA = 2     // Object::m_value1e0 of a skeleton saved in the current format
    };

    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040e830 new Skeleton
    static const CRuntimeClass classSkeleton;         // 0x0041aca0 (schema 0x80000002; its _GetBaseClass is folded with
                                                      // Object::GetRuntimeClass, 0x0040e890)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040e8a0

    DWORD m_value218;                        // +0x220 (the creature's moniker)
    DWORD m_value21c;                        // +0x224
    DWORD m_value220;                        // +0x228
    char m_poses[NUM_POSES][POSE_LENGTH];    // +0x22c the pose table; every entry the default pose at first
    char m_gaits[NUM_GAITS][GAIT_LENGTH];    // +0x122c the gait table; [0] the default gait at first, the others empty
    char m_pose[POSE_LENGTH];                // +0x185c the current pose
    BYTE m_value350;                         // +0x186c 0 at first (the face's expression)
    BYTE m_value351;                         // +0x186d 1 at first (its eyes)
    BYTE m_value352;                         // +0x186e 0 at first
    BYTE m_pad186f;
    CString m_text224;                       // +0x1870 "" at first
    CString m_text228;                       // +0x1874 "" at first
    Body* m_body;                            // +0x1878 owned
    Limb* m_limbs[NUM_LIMB_CHAINS];          // +0x187c owned, each the first of a chain
    BYTE m_bodyPlane;                        // +0x1894 2 at first
    BYTE m_value249;                         // +0x1895 1 at first (the leg standing)
    BYTE m_pad1896[2];
    int m_x;                                 // +0x1898 the position
    int m_y;                                 // +0x189c
    int m_value254;                          // +0x18a0 100 at first
    SkeletonPlace m_place258;                // +0x18a4 (Creatures2.exe m_point258 / m_room260; saved in the current format)
    SkeletonPlace m_place264;                // +0x18c0 (Creatures2.exe m_point264 / m_room26c; saved in the current format)
    char m_target[POSE_LENGTH];              // +0x18dc the pose it moves towards (the current pose after loading)
    char m_gait[PLAYING_GAIT_LENGTH];        // +0x18ec the gait playing (empty at first)
    char* m_gaitStep;                        // +0x190c the step reached in it (m_gait at first)
    int m_limbX[NUM_LIMB_CHAINS];            // +0x1910 not touched by any NornVerter.exe member
    int m_limbY[NUM_LIMB_CHAINS];            // +0x1928
    RECT m_rect;                             // +0x1940 empty at first
    RECT m_lastRect;                         // +0x1950 not touched by any NornVerter.exe member
    BYTE m_value344;                         // +0x1960 0 at first
    BYTE m_pad1961[3];
    int m_value348;                          // +0x1964 0 at first (saved in the current format)
    int m_value34c;                          // +0x1968 not touched by any NornVerter.exe member
    int m_value354;                          // +0x196c 0 at first
    DWORD m_carried;                         // +0x1970 the handle of the object carried (0: none)
    int m_carryX;                            // +0x1974 not touched by any NornVerter.exe member
    int m_carryY;                            // +0x1978
    int m_carryPlane;                        // +0x197c 0 at first
    BYTE m_value1928;                        // +0x1980 0 at first (saved in the current format)
    BYTE m_value1929;                        // +0x1981 0 at first
    BYTE m_value192a;                        // +0x1982 0 at first
    BYTE m_pad1983;
    int m_value270;                          // +0x1984 not set at first (saved in the current format)

    Skeleton();                                       // 0x0040e8d0 Object(), the members, Init
    // vtable +0x04 (scalar deleting 0x0040e9a0), body 0x0040e9c0: DeleteParts, then the strings and ~Object
    virtual ~Skeleton();
    // vtable +0x08, 0x0040ec10: Object::Serialize, then the fields. Storing always writes the current format (the whole
    // tables and the place fields); loading reads the short tables and no place fields unless the Object's schema is
    // CURRENT_SCHEMA, then the target becomes the current pose
    virtual void Serialize(CArchive& ar);
    // +0x0c AssertValid / +0x10 Dump: CObject's; +0x14 Kill: Object::Kill (0x0040ba40)
    void Init();                                      // 0x0040ea30 the defaults
    // 0x0040f510 each limb chain deleted from its end, the body deleted, the gallery released (ReleaseBacking)
    void DeleteParts();
};
VALIDATE_OFFSET(Skeleton, m_value218, 0x220);
VALIDATE_OFFSET(Skeleton, m_poses, 0x22c);
VALIDATE_OFFSET(Skeleton, m_gaits, 0x122c);
VALIDATE_OFFSET(Skeleton, m_pose, 0x185c);
VALIDATE_OFFSET(Skeleton, m_value350, 0x186c);
VALIDATE_OFFSET(Skeleton, m_text224, 0x1870);
VALIDATE_OFFSET(Skeleton, m_body, 0x1878);
VALIDATE_OFFSET(Skeleton, m_limbs, 0x187c);
VALIDATE_OFFSET(Skeleton, m_bodyPlane, 0x1894);
VALIDATE_OFFSET(Skeleton, m_x, 0x1898);
VALIDATE_OFFSET(Skeleton, m_value254, 0x18a0);
VALIDATE_OFFSET(Skeleton, m_place258, 0x18a4);
VALIDATE_OFFSET(Skeleton, m_place264, 0x18c0);
VALIDATE_OFFSET(Skeleton, m_target, 0x18dc);
VALIDATE_OFFSET(Skeleton, m_gait, 0x18ec);
VALIDATE_OFFSET(Skeleton, m_gaitStep, 0x190c);
VALIDATE_OFFSET(Skeleton, m_rect, 0x1940);
VALIDATE_OFFSET(Skeleton, m_value344, 0x1960);
VALIDATE_OFFSET(Skeleton, m_value348, 0x1964);
VALIDATE_OFFSET(Skeleton, m_value354, 0x196c);
VALIDATE_OFFSET(Skeleton, m_carried, 0x1970);
VALIDATE_OFFSET(Skeleton, m_carryPlane, 0x197c);
VALIDATE_OFFSET(Skeleton, m_value1928, 0x1980);
VALIDATE_OFFSET(Skeleton, m_value270, 0x1984);
VALIDATE_SIZE(Skeleton, 0x1988);
