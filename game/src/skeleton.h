// Creatures2.exe skeleton: the part of a creature that has a body. It builds the creature's sprites from its genes,
// poses and animates them, walks, falls, bounces and carries things. Creature (src/creature.h) derives from it and
// adds the brain, chemistry and so on.
//
// The body is one Body (the torso) and six limb chains of Limb segments:
//   chain 0 the head (1 segment), 1 and 2 the legs (thigh, shin, foot), 3 and 4 the arms (upper, lower),
//   5 the tail (2 segments; absent when the genome has no tail gene).
// A pose is a 15-character string of digits, one per part:
//   [0] the direction the creature faces (Skeleton::m_bodyPlane; 2 and 3 are the two side views), [1] the head,
//   [2] the body's frame, [3..5] one leg, [6..8] the other, [9..10] one arm, [11..12] the other, [13..14] the tail.
// 'X' leaves a part as it is. In the direction digit '?' / '!' mean "face towards / away from the carried object"; in
// the head digit '?' means "look at it".
// Scripts select poses from a table of 256 (m_poses) and gaits (walking cycles, lists of pose numbers) from a table
// of 16 (m_gaits). The creature moves smoothly towards a target pose one digit step per tick (StepPose).
// Walking works by placing the body so that the standing foot stays put; when the other foot lands the legs swap
// (Layout, Physics).
//
// Related files: src/body.h, src/limb.h, src/body_part.h, src/object.h (the base), src/creature.h, src/gallery.h.
// Members are in src/skeleton.cpp (the small inline overrides at 0x00411470 .. 0x00411520 were emitted with Creature's
// code); the DECLARE_SERIAL members are written out.
#pragma once
#include "object.h"
#include "body.h"
#include "limb.h"

class CRoom;
class CGenome;

// A creature's posable body: a torso, six limb chains, the pose and gait tables, and what it carries.
class Skeleton : public Object {  // vtable 0x00466990, CRuntimeClass 0x004742b8, size 0x1930
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00452d40
    static const CRuntimeClass classSkeleton;         // 0x004742b8 (schema 0x80000002; its _GetBaseClass is folded with
                                                      // Object::GetRuntimeClass, 0x004377b0)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00452da0

    DWORD m_value218;          // +0x218 the constructor argument: the creature's moniker (its genome file id)
    DWORD m_value21c;          // +0x21c the mother's moniker (from gene 2/1; copied to the register by Creature::InitRegister)
    DWORD m_value220;          // +0x220 the father's moniker (from gene 2/1)
    CString m_text224;         // +0x224 the mother's name (Creature looks it up in the game log)
    CString m_text228;         // +0x228 the father's name
    Body* m_body;              // +0x22c owned
    Limb* m_limbs[6];          // +0x230 each the first of a chain (Limb::m_link), owned
    BYTE m_bodyPlane;          // +0x248 2 at first: the direction faced (pose digit 0); the row of g_limbPlaneOffsets the limbs' planes come from
    BYTE m_value249;           // +0x249 1 at first: the leg standing (chain 2, else chain 1)
    BYTE m_pad24a[2];
    int m_x;                   // +0x24c the position
    int m_y;                   // +0x250
    int m_value254;            // +0x254 100 at first: the body's plane (UniquePlane), the limbs' planes are relative to it
    POINT m_point258;          // +0x258 (version 2: read as 8 bytes) the last foot position Physics accepted (a bounce returns to it)
    CRoom* m_room260;          // +0x260 (version 2) its room
    POINT m_point264;          // +0x264 the position MoveTo keeps (version 2)
    CRoom* m_room26c;          // +0x26c its room (version 2)
    int m_value270;            // +0x270 (version 2) the most the stepping foot has risen above the standing point; a floor further below the
                               // foot than this is an edge to fall off (Physics)
    char m_pose[16];           // +0x274 the current pose (15 digits)
    char m_target[16];         // +0x284 the pose it moves towards (a digit a tick; 'X' and other non-digits: no target)
    char m_gait[0x5c];         // +0x294 the gait playing: 3-digit m_poses numbers, "R" repeats
    char* m_gaitStep;          // +0x2f0 the step reached in it
    int m_limbX[6];            // +0x2f4 each limb chain's point (4: where an object is carried)
    int m_limbY[6];            // +0x30c
    RECT m_rect;               // +0x324 the bounding rectangle
    RECT m_lastRect;           // +0x334 the one before the last move
    BYTE m_value344;           // +0x344 0 at first; set to 1 when the creature bounces off a wall (Physics)
    BYTE m_pad345[3];
    int m_value348;            // +0x348 (version 2) set to 1 when a vertical move is cut short by a floor or ceiling (Slot68)
    int m_value34c;            // +0x34c the speed of that landing (the impact), kept until something clears it
    BYTE m_value350;           // +0x350 the face's expression (Limb::SetFace)
    BYTE m_value351;           // +0x351 1 at first: its eyes
    BYTE m_value352;           // +0x352 (saved; not used in this file)
    BYTE m_pad353;
    int m_value354;            // +0x354 (saved; not used in this file)
    char m_poses[256][16];     // +0x358 the pose table (100 entries saved before version 2)
    char m_gaits[16][0x5c];    // +0x1358 the gait table (8 saved before version 2); [0] "013014015016R" at first
    DWORD m_carried;           // +0x1918 the handle of the object carried (0: none)
    int m_carryX;              // +0x191c where it is held
    int m_carryY;              // +0x1920
    int m_carryPlane;          // +0x1924
    BYTE m_value1928;          // +0x1928 (version 2) counts the digit steps StepPose takes (wraps at 256)
    BYTE m_value1929;          // +0x1929 (version 2) appears to be the floor's slope uphill in the direction faced (above 200: too steep, a wall)
    BYTE m_value192a;          // +0x192a (version 2) appears to be the slope downhill
    BYTE m_pad192b;
    BOOL m_recordHandle;       // +0x192c the destructor appends m_value218 to g_world's handle list (+0x22c)

    Skeleton();                                       // 0x00452dd0 Object(), Init
    // 0x00452e80 Object(), a new handle registered in g_objects (as CompoundObject(gallery)), Init, m_value218 = value
    explicit Skeleton(DWORD value);
    // vtable +0x04 (scalar deleting 0x00452e60), body 0x00453090: DeleteParts, the handle unregistered, m_value218
    // appended to the world's list when m_recordHandle, then ~Object
    virtual ~Skeleton();
    // vtable +0x08, 0x00453400 Object::Serialize, then the fields (loading: the pose and gait tables only 100 / 8 long and
    // the version-2 fields only at Object version 2; then the target is the pose and Update(FALSE))
    virtual void Serialize(CArchive& ar);
    virtual BOOL RefersTo(Object* object);            // +0x54 0x00456d80 the carried object, else Object::RefersTo
    virtual void Forget(Object* object);              // +0x58 0x00456dd0 Object::Forget, and the carried handle cleared
    virtual void GetBound(RECT* rect);                // +0x90 0x004114d0 m_rect
    virtual int Slot94();                             // +0x94 0x00411500 the body's plane (low word)
    virtual int Slota0();                             // +0xa0 0x00411510 m_rect.left
    virtual int Slota4();                             // +0xa4 0x00411520 m_rect.top
    virtual int Slota8();                             // +0xa8 0x00411470 the width
    virtual int Slotac();                             // +0xac 0x00411480 the height
    virtual CPoint GetPosition();                     // +0xf0 0x00411490 m_x (WrapX), m_y
    void Init();                                      // 0x004531f0 the defaults
    // overrides (class 113)
    virtual const char* Slotc0(const char* text, int a);  // +0xc0 0x00454a80 "[gait]": plays it; returns the text 2 after ']'
    virtual BOOL Slotc4(int a);                       // +0xc4 0x00454ad0 the gait is over
    virtual BOOL Slotc8(int pose, int a);             // +0xc8 0x00454af0 no gait; SetTarget(m_poses[pose])
    void LimbPlanes();                                // 0x00454430 each chain's planes from the body's (g_limbPlaneOffsets)
    void Update(BOOL planes);                         // 0x00454490 Layout, Physics, LimbPlanes when asked
    // 0x004544c0 the pose's digits ('X' keeps): 0 the body plane (then LimbPlanes), 2 the body's frame, the chains' limbs
    // from g_chainDigits; Update; the digits copied into m_pose
    void SetPose(const char* pose);
    BOOL SetTarget(const char* pose);                 // 0x004548a0 a new target (FALSE); the same: PoseReached
    BOOL PoseReached();                               // 0x00454920 every target digit reached
    void StepGait();                                  // 0x00454960 StepPose; a reached step moves the gait on
    void SetGait(const char* gait);                   // 0x00454a00 plays the gait from its first pose
    void DirtyRects();                                // 0x00454c50 m_lastRect and m_rect redrawn
    // 0x00454580 m_lastRect kept; the target's body digit ('?' / '!': towards / away from the carried object) jumps (a turn
    // through g_turnDigits), the head digit ('?': g_lookDigits) and the others move a step (m_value1928 counts the steps);
    // SetPose, DirtyRects
    void StepPose();
    // 0x00453cc0 every part's frame (UpdateFrame by the body plane, the head's SetFace); the body placed so that the standing
    // leg's foot is at (m_x, m_y); each chain's limbs from the body's joint, end to start; m_rect the union of the parts;
    // m_limbX / m_limbY the chains' ends
    void Layout();
    // overrides (class 114)
    // +0x68 0x00454d30 the move with bounce: TestMoveX (flags 2 at the position, 1 at the centre's height), TestMoveY (2), each
    // part moved by Slot6c; a cut move bounces (event 6; landing: Update, m_value348, m_value34c the impact) and a settled
    // landing stands on the floor below
    virtual void Slot68(int dx, int dy);
    // +0x6c 0x004550b0 the parts, the points and m_rect moved (WrapX); falling, a lift (classifier 3, 6) whose floor the move
    // crosses takes it instead (PostObjectMessage(lift, this, 4))
    virtual void Slot6c(int dx, int dy);
    virtual void Slot70(int x, int y);                // +0x70 0x00454cd0 moved there (room via g_map), Layout, UpdateLimits,
                                                      // Update(FALSE)
    virtual void Slot74(int dx, int dy);              // +0x74 0x00455490 m_lastRect kept, Slot68, DirtyRects
    virtual void Slot78(int x, int y);                // +0x78 0x00455410 m_lastRect kept, moved there, Update(FALSE), DirtyRects
    // +0xf4 (new) 0x00454b20 reaching for the carried object below the hips: carried by it already 1; else no gait and a
    // target pose from its offset (m_poses[row + column * 4], row by height, column by distance; low: digit 1 = '4'),
    // SetTarget's result; none in reach -1
    virtual int Slotf4(BOOL low);
    void MoveCarried();                               // 0x004554e0 the carried object follows (its Slot9c to the carry point)
    // 0x00453fc0 the stepping foot (not the standing one Layout uses): lands on the floor (FindWall), falls off an edge higher than m_value270 or bounces off a
    // wall back to m_point258 (TestMoveX, m_value1929 > 200: too steep); landed: the slope (m_value1929 / m_value192a), the
    // position and the 'step' sound, the legs swap, Layout
    void Physics();
    // 0x00456d00 each limb chain deleted from its end, the body deleted, the gallery released (ReleaseBacking)
    void DeleteParts();
    // 0x00455530 limb 4's point; the plane Slot94() + g_carryPlaneOffsets[m_bodyPlane]
    void GetCarryPoint(int* x, int* y, int* plane);
    void GetLimb0Point(int* x, int* y, int* plane);   // 0x00455570 limb 0's point, the plane Slot94()
    // 0x004558f0 a random plane 1000 .. 3000 (RandomRange(2001) + 1000) no other creature of g_creatures is at or up to 8 above
    int UniquePlane();
    // 0x00455970 the creature's body from its genome and age: genus (genes 2/1), the parts' genus and breed (2/2 by region,
    // g_regionParts), the tint (2/6) and the colour swap / rotation (2/7) make a colour table; every part's S16 frames recoloured
    // into one S16 file named by the genome, which becomes the gallery; a new plane, the body and the 13 limbs (12 without a
    // tail gene) from their ATT joints; SetPose, LimbPlanes
    void Express(CGenome* genome, int age);
};
// 0x004555a0 the body data file of a part: name 'A' + part, '0' + the genus slot (genus + (sex - 1) * 4, then the other sex's),
// '0' + age, 'a' + breed (older ages and breeds down to 0 tried first ... last); the first FindDataFile(MakeFilePath(name, ext,
// dir), quiet) finds; 0 when none
unsigned int __cdecl FindBodyFile(int part, int genus, int sex, int age, int breed, const char* ext, int dir);
// 0x004556a0 the body's joints from its ATT file (10 frames of 6 x / y pairs) into g_bodyJoints; none: all 0
BYTE* __cdecl LoadBodyJoints(int part, int genus, int sex, int age, int breed);
// 0x004557e0 a limb's joints from its ATT file (10 frames of 4 numbers) into g_limbJoints
BYTE* __cdecl LoadLimbJoints(int part, int genus, int sex, int age, int breed);
extern const int g_regionParts[5][6];   // 0x004743c0 the parts each appearance gene region covers (-1 ends a row)
// 0x00474438 the frames of each part's S16 file (120 for part 0, the head: 10 per expression and eyes; 10 the others)
extern const BYTE g_partImages[14];
extern int g_tintCurves[3][256];        // 0x004805e0 the tint channels' curves (Express)
extern BYTE g_limbJoints[4][10];                   // 0x004811e0
extern BYTE g_bodyJoints[2][6][10];                // 0x00481208
extern const int g_chainLimbs[6];                  // 0x004742f8 the limbs a chain's pose digits cover (1, 3, 3, 2, 2, 2)
extern const int g_chainDigits[6];                 // 0x00474310 its first pose digit (1, 3, 6, 9, 11, 13)
extern const char g_lookDigits[40];                 // 0x00474328 the head digit looking at the carried object
extern const char g_turnDigits[24][4];              // 0x00474350 a turning body's body and head digits
extern const int g_carryPlaneOffsets[5];             // 0x004743b0 per body plane row: the carried object's plane offset
extern const signed char g_limbPlaneOffsets[5][6];  // 0x004742e0 per body plane row: the limbs' planes from the body's
VALIDATE_OFFSET(Skeleton, m_value218, 0x218);
VALIDATE_OFFSET(Skeleton, m_body, 0x22c);
VALIDATE_OFFSET(Skeleton, m_bodyPlane, 0x248);
VALIDATE_OFFSET(Skeleton, m_x, 0x24c);
VALIDATE_OFFSET(Skeleton, m_pose, 0x274);
VALIDATE_OFFSET(Skeleton, m_gaitStep, 0x2f0);
VALIDATE_OFFSET(Skeleton, m_rect, 0x324);
VALIDATE_OFFSET(Skeleton, m_value348, 0x348);
VALIDATE_OFFSET(Skeleton, m_value354, 0x354);
VALIDATE_OFFSET(Skeleton, m_poses, 0x358);
VALIDATE_OFFSET(Skeleton, m_gaits, 0x1358);
VALIDATE_OFFSET(Skeleton, m_carried, 0x1918);
VALIDATE_OFFSET(Skeleton, m_recordHandle, 0x192c);
VALIDATE_SIZE(Skeleton, 0x1930);
