// Object: the base class of every object in the world (Scenery, SimpleObject, CompoundObject, Creature, ...):
// anything that is not background. It holds the classifier, the registry handle, the 100 script variables, the
// movement limits and velocity, the object's sound and the link to whatever carries it. 0x218 bytes. Members are
// in src/object.cpp; the DECLARE_SERIAL members are written out. Virtual functions whose purpose is not known yet
// are named after their vtable offset (Slot68 is the function at vtable +0x68, and so on).
// This header also declares the pieces of other modules the objects use: the game view and its camera
// (ViewCamera, MainView), the object registry, the macro (script) entry points and the object message queue.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "persistent_object.h"
#include "classifier.h"
#include "gallery.h"
#include "sound_manager.h"
#include "world_geometry.h"
#include "render_target.h"

class CRoom;
class Bubble;

extern SoundManager* g_objectSounds;  // 0x00481e24 the sound manager the objects play their sounds on

// The main game view (an SFCView, not reconstructed) and its camera: only the fields the Object members read.
// The camera decides which part of the world is on screen, scrolls it and redraws the parts that changed.
class Object;
struct MacroTarget;
class CGallery;
// the drawing surfaces of a camera's window (the render system; 0x24 bytes; its members are not reconstructed yet)
struct ViewCamera {
    BOOL m_ready;   // +0x00 0 while OnNewDocument builds a new world, then 1
    BOOL m_smooth;  // +0x04 smooth scrolling (registry "SmoothScrolling")
    int m_scrollMode;  // +0x08 the last ScrollTo mode (1: centred on the point)
    RECT m_view;    // +0x0c the part of the world the window shows (world coordinates)
    int m_width;    // +0x1c the window width
    int m_height;   // +0x20 the window height
    RECT m_dirty;   // +0x24 emptied by the constructor
    BOOL m_showMap; // +0x34 the rooms and floors drawn (0x80e3)
    BOOL m_moved;   // +0x38 set when the view scrolled
    CWnd* m_owner;  // +0x3c the window it draws into (the constructor's first argument)
    int m_value40;  // +0x40 .. +0x58 the scrolling momentum (StopMomentum clears them)
    int m_value44;  // +0x44
    int m_value48;  // +0x48
    int m_value4c;  // +0x4c
    int m_value50;  // +0x50
    int m_value54;  // +0x54
    MacroTarget* m_followed;  // +0x58 the target FollowTarget follows (NULL without one)
    DWORD m_tag;    // +0x5c the constructor's last argument
    int m_value60;  // +0x60
    CGallery* m_backing;  // +0x64 released by the destructor
    RenderTarget* m_value68;  // +0x68 the drawing surfaces (SetWindows; non-NULL: the view's OnInitialUpdate leaves them alone)
    POINT ScreenToWorld(const POINT* screen);  // 0x0041a0b0 m_view's top left added (x wrapped round the world)
    void ScrollBy(int dx, int dy);  // 0x0041a0e0 nothing when both are 0; ScrollClamped, then the view's scroll ranges
    int ScrollX(int dx);            // 0x0041a110 ScrollClamped(dx, 0): the step taken
    int ScrollY(int dy);            // 0x0041a130 ScrollClamped(0, dy)
    // 0x0041a150 the view moved by *dx / *dy: left wrapped round the world, top kept within it; the steps taken written back
    // (dx with the wrap's world width); when it moved, the live objects of state 1 / 2 get Slot68(dx, dy) and m_moved is set
    void ScrollClamped(int* dx, int* dy);
    void JumpTo(int left, int top);  // 0x0041aa20 the view placed at left (wrapped) / top (within the world), m_moved, scroll ranges
    void StopMomentum();            // 0x0041a2d0 m_value40 .. m_value54 and m_followed cleared
    // 0x0041a2f0 whether the macro target's position (Skeleton m_x / m_y) is inside the view less a sixth of its width on
    // each side and a quarter of its height at the top (when not at the world's top) and bottom (when above its bottom);
    // FALSE without a target
    BOOL Track();
    // 0x0041a4c0 no target: m_followed NULL; the target's m_x / m_y inside the world: ScrollTo (mode 0) the view half its width
    // left of it and 5/8 of its height above it (x wrapped)
    void CentreOnTarget();
    void JumpToTarget();            // 0x0041a580 the same, through JumpTo
    void CentreOn(Object* object);  // 0x0041a640 no object: m_followed NULL; JumpTo the view centred on its Slota0 / Slota4 (inside the world)
    // 0x0041a700 no target: m_followed NULL; m_followed = the target; nothing when it is carried (g_object4805b0) or its
    // m_value14 is 1, or (no smooth scrolling) Track; the step to it (x to the view centre, y to 5/8 down, the shorter way
    // round): no smooth scrolling ScrollBy it, else m_value50 / m_value54 accelerate by 3 towards it (beyond a quarter of the
    // width / a sixth of the height, up to 24 + 3), ScrollBy a third of them, then they decay by 1
    void FollowTarget();
    // 0x0041a8c0 a step of the ScrollTo glide: FALSE without smooth scrolling or a mode, or when m_value40 / m_value44 (the
    // distance left) are 0 (the mode then cleared); per axis the speed m_value50 / m_value54 takes the rest within 2,
    // accelerates by 2 while braking still fits (m_value48 / m_value4c travelled so far), else brakes by 2 down to 4;
    // ScrollBy the speeds, travelled += speed, left -= speed; TRUE
    BOOL Glide();
    void Update();                  // 0x0041abe0 the world drawn (throws CRenderException)
    void OnPaletteChanged(CWnd* focus);  // 0x0041a030 empty (folded with the in-image CWnd::DoDataExchange copy)
    BOOL OnQueryNewPalette();            // 0x0041ec80 TRUE (folded with CEyeView::OnQueryNewPalette)
    // 0x00419d40 owner, the view left / top / width / height, smooth scrolling, tag; m_ready 0, m_dirty empty, momentum,
    // m_followed, m_backing, m_value68 and m_showMap 0
    ViewCamera(CWnd* owner, int left, int top, int width, int height, int smooth, DWORD tag);
    ~ViewCamera();                  // 0x00419dc0 m_backing released (ReleaseBacking), FreeSurfaces, m_ready 0
    void FreeSurfaces();            // 0x00419ea0 m_value68 deleted
    // 0x00419df0 GetWindowRect(window) (unused); m_value68 = a new RenderTarget, Create(palette window); a CMemoryException is
    // reported (FALSE); FALSE: ThrowLastError; the result
    BOOL SetWindows(HWND window, HWND palette);
    BOOL WriteRect(CFile* file, RECT* rect);  // 0x00419ed0 m_value68->WriteRect(file, rect)
    void Draw(CDC* dc);             // 0x00419ef0 m_ready and m_moved 1, Update (a CRenderException closes the main frame)
    // 0x00419f60 cx and cy non-zero: the view resized (moved up when it would pass the world's bottom), m_moved 1; with
    // surfaces: Resize (FALSE: ThrowLastError) then Update (a CRenderException closes the main frame)
    void Resize(UINT type, int cx, int cy);
    RECT WorldToScreen(const RECT* world);  // 0x0041a040 the rect relative to the view (x the shorter way round the world)
    void AddDirtyRect(RECT* rect);  // 0x0041aab0 queues a world rectangle for redrawing (merged into an overlapping one)
    // 0x0041a3b0 mode 1 centres the view on left / top; no smooth scrolling (mode 0): JumpTo; the shorter way round the
    // world; mode 0 and more than a view away: momentum stopped and JumpTo, else the glide target m_value40 / m_value44
    void ScrollTo(int left, int top, int mode);
};
struct MainView {
    BYTE m_unknown00[0x20];
    HWND m_hWnd;           // +0x20 the view's window (a CWnd)
    BYTE m_unknown24[0xec - 0x24];
    ViewCamera* m_camera;  // +0xec
    DWORD m_valuef0;       // +0xf0 the pointer's interaction mode (bits 0 .. 2; non-zero: SimpleObject::ActivateUnderPointer)
    void GetPointerPosition(int* x, int* y);  // 0x004519c0 (declared only)
    CPoint GetScrollVelocity();               // 0x00451f10 (declared only)
    void Redraw();                            // 0x004527d0 a full redraw (+0x68 = 2, the camera, the window) (declared only)
    void SetRedrawMode(BOOL on);              // 0x00452540 when +0x68 is set: +0x68 = on != 0, the camera, +0x6c = 0 (declared only)
    BOOL OnQueryNewPalette();                 // 0x00451a40 (declared only)
    void OnPaletteChanged(CWnd* pFocusWnd);   // 0x00451a20 (declared only)
    BOOL GetToolTip(char* text);              // 0x004529a0 the tip of what is under the pointer (declared only)
};
extern MainView* g_mainView;  // 0x00481e1c
extern RECT g_dirtyRects[640];  // 0x00477188 the world rectangles to redraw (right and bottom exclusive)
extern int g_dirtyRectCount;    // 0x00479990
extern int g_renderReady;          // 0x00471568 (1) the render system is up
extern DWORD g_flashColours[7];    // 0x0047156c the colour of each screen flash (by flashes left)
extern DdSurface* g_backSurface;   // 0x00480000 the surface the cursor sprite is drawn on
extern int g_entityViewIndex[640]; // 0x00476788 ViewCamera::Update's entities in view (g_entities indices)
extern int g_entityViewPlane[640]; // 0x00475d88 and their planes

class Object;
// 0x00422720 (the macro module, not reconstructed yet): runs the script of the classifier (else the genus / family
// wildcard scripts) for owner; a running macro of owner is reused unless forceNew. param1 / param2 become _P1_ / _P2_.
BOOL __cdecl FireScript(Object* owner, Object* from, CClassifier script, BOOL forceNew, int param1, int param2);
// The object registry hashes the handles without MFC's shift (an explicit HashKey specialization of the game)
template <> inline UINT AFXAPI HashKey<DWORD>(DWORD key) { return key; }
typedef CMap<DWORD, DWORD, Object*, Object*> CObjectMap;  // vtable 0x00465518; out of line (library code):
    // constructor 0x00442370, Lookup 0x004423a0, operator[] 0x004423f0, destructor 0x004424d0, Serialize 0x00442560
extern CObjectMap g_objects;        // 0x0047ff58 the objects by handle (the handles without the high bit)
extern CObArray g_handleObjects;    // 0x00480530 the objects whose handle has the high bit: handle = index | 0x80000000
extern UINT g_killCount;            // 0x0047ff80 DeleteKilled deletes when it is above 299 (unsigned; or when forced)
extern BYTE g_handlesDirty;         // 0x0047ff84 g_handleObjects holds killed objects: DeleteKilled renumbers it
extern CObArray g_updateList;       // 0x00480578 the objects AddToUpdateList registered (index in m_updateIndex)
extern Object* g_object4805b8;      // 0x004805b8 an object Forget clears
extern Object* g_object480030;      // 0x00480030 an object ForgetAll clears
extern Object* g_object4805b0;      // 0x004805b0 an object Kill clears
extern Object* g_pointer;           // 0x004805b4 the pointer (the hand)
extern CPoint g_invalidPoint;       // 0x0047ff78 the "no point" value of the outline point arrays
class ObjectList {                  // the list at 0x00481e2c (declared only)
public:
    void Remove(Object* object, BOOL notify);  // 0x0041e1e0
};
extern ObjectList* g_list481e2c;    // 0x00481e2c
// Declared only (the macro and message modules): Kill calls them with the dying object
void __cdecl ReleaseMacrosOf(Object* object);     // 0x004226e0 releases the macros that run on the object
void __cdecl ForgetInMacros(Object* object);      // 0x0042d6d0 every macro forgets the object
// 0x00431150 the queued stimuli (src/stimulus_queue.cpp): those sent to the object dropped, those from it made
// anonymous (m_hidden 1, m_x / m_y -1)
void __cdecl CancelMessagesFor(Object* object);
void __cdecl SaveScripts(CArchive& ar, CClassifier classifier);  // 0x004230e0 the scripts of the classifier's family / genus / species (src/macro_scripts.cpp)
void __cdecl LoadScripts(CArchive& ar, BOOL oldFormat);          // 0x004232b0 (src/macro_scripts.cpp)
CArchive& __stdcall operator>>(CArchive& ar, Object*& pOb);      // 0x00437370 ReadObject(RUNTIME_CLASS(Object))
extern const CRuntimeClass g_classScenery;  // 0x00472798 Scenery's CRuntimeClass (Scenery is not reconstructed yet)
extern DWORD g_nextHandle;                  // 0x004728a0 the next handle Serialize hands out (1 .. 0x7fffffff)
class CImportException {};                  // thrown by pointer (new CImportException) for an unknown schema
// The object message queue (src/message_queue.cpp): immediate messages go to a ring of 40, delayed ones to a list of 40
// entries that are free while m_due is 0. A full ring or list drops the message.
// 0x00430970 nothing for a NULL to; delay 0: into the ring unless it is full; else into the first free delayed entry,
// due at g_tick + delay (unless all 40 are in use)
void __cdecl PostObjectMessage(Object* from, Object* to, int message, int param1, int param2, int delay);
// a queued object message (0x18 bytes, src/object_message.cpp)
struct ObjectMessage {
    DWORD m_from;     // +0x00 the handle of the sender
    DWORD m_to;       // +0x04 the handle of the object it goes to
    int m_message;    // +0x08 Object::Dispatch's event (0 -> vtable +0x14, 1 -> +0x18, ...)
    int m_param1;     // +0x0c
    int m_param2;     // +0x10
    DWORD m_due;      // +0x14 the tick a delayed message is due; 0: a free entry of the delayed list
    ObjectMessage& operator=(const ObjectMessage& other);  // 0x00430940 (nothing for itself)
};
extern ObjectMessage g_messageRing[40];      // 0x0047fa08 the immediate messages (m_due cleared by 0x004308f0)
extern ObjectMessage* g_messageHead;         // 0x00472190 where the next one is written (0x0047fa08 at first)
extern ObjectMessage* g_messageTail;         // 0x00472194 the next one read (0x0047fa08 at first); == head: empty
extern ObjectMessage g_delayedMessages[40];  // 0x0047f648 the delayed messages (m_due cleared by 0x00430920)
extern int g_delayedCount;                   // 0x0047fdd0 the entries of g_delayedMessages in use
// 0x00430a70 the next message: the ring first; when it is empty, the first delayed entry due by g_tick (freed); NULL
ObjectMessage* __cdecl NextObjectMessage();
// 0x00430b20 the queued messages from or to the object dropped (the ring is closed up towards its head)
void __cdecl ForgetObjectMessages(Object* object);
void __cdecl ApplyStimulus(Object* source, Object* creature, int stimulus);  // 0x004311f0 (creatures only, stimulus < 46)
// 0x00430c10 PostObjectMessage(from, creature, ...) to every creature of g_creatures other than from that can see it
// (Creature::CanSeeObject)
void __cdecl PostToCreaturesInSight(Object* from, int message, int param1, int param2, int delay);
// 0x00430c80 PostObjectMessage(from, creature, ...) to every creature of g_creatures other than from whose CanSee(from, -1)
// holds
void __cdecl PostToCreaturesInView(Object* from, int message, int param1, int param2, int delay);
// 0x00430cf0 PostObjectMessage(from, creature, ...) to every creature of g_creatures other than from that carries it
// (from's m_flags bit 8 and the creature's m_value2c is from) or whose GetBound meets from's
void __cdecl PostToCreaturesTouching(Object* from, int message, int param1, int param2, int delay);

// The base of every world object. Derived classes override the virtual "Slot" functions to give it a picture,
// a position and behaviour; Object itself supplies the registry, the physics limits, sound and script dispatch.
class Object : public PersistentObject {  // vtable 0x00464948, CRuntimeClass 0x00472780
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x004372f0
    static const CRuntimeClass classObject;           // 0x00472780 (schema 0x80000002; its _GetBaseClass, 0x0044b0d0,
                                                      // returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x004377b0

    CClassifier m_classifier;  // +0x04  (its destructor is inline: the vptr goes back to CObject's)
    DWORD m_handle;            // +0x10  key in g_objects, or index | 0x80000000 in g_handleObjects (Init leaves it alone)
    BYTE m_value14;            // +0x14  carry state: 0 free, 1 held by the pointer, 2 floating, 3 on a compound object, 4 held by m_value2c
    int m_flags;               // +0x18  bit 0x80: the object may be in g_updateList; bit 0x40: room walls stop it (see object.cpp for the rest)
    int m_value1c;             // +0x1c  the left limit of TestMoveX when there is no room
    int m_value20;             // +0x20  the top limit of TestMoveY
    int m_value24;             // +0x24  the right limit of TestMoveX (the world width at first)
    int m_value28;             // +0x28  the bottom limit of TestMoveY (the world width at first, not the height)
    Object* m_value2c;         // +0x2c  an object this one refers to (Forget clears it with m_value14)
    Object* m_value30;         // +0x30  an object this one refers to
    BYTE m_value34;            // +0x34
    int m_sound;               // +0x38  handle of the playing sound, -1 when none
    int m_value3c;             // +0x3c  id of the sound UpdateSound keeps playing (0: none; StartSound sets it)
    int m_value40;             // +0x40  its loop flag (non-zero: CancelSound keeps m_value3c)
    int m_vars[100];           // +0x44  zero at first
    CGallery* m_gallery;       // +0x1d4  released by the destructor (ReleaseBacking)
    int m_value1d8;            // +0x1d8  the script timer interval in ticks (0: off; event 9 fires each time it runs out)
    int m_value1dc;            // +0x1dc  the script timer countdown
    int m_value1e0;            // +0x1e0  the schema of the file the object was loaded from (Serialize)
    BYTE m_value1e4;           // +0x1e4  0x7f at first; walls of a lower permeability stop the object
    int m_value1e8;            // +0x1e8  500 at first
    CRoom* m_value1ec;         // +0x1ec  the room the object is in (UpdateLimits)
    int m_updateIndex;         // +0x1f0  index in g_updateList, -1 (at first) when not in it
    BYTE m_value1f4;           // +0x1f4
    BYTE m_value1f5;           // +0x1f5  1 at first
    int m_value1f8;            // +0x1f8  10 at first (Slotbc returns it)
    POINT m_velocity;          // +0x1fc
    int m_value204;            // +0x204  40 at first: the percentage of speed lost in a bounce
    int m_value208;            // +0x208  20 at first: the friction percentage (GetFriction, GetReboundFactors)
    int m_value20c;            // +0x20c  4 at first; the side of the last bounce (0 left, 1 right, 2 top, 3 bottom), passed to event 6
    BYTE m_killed;             // +0x210  set: the object is dead and waits for the sweep (FindObject skips it)
    int m_value214;            // +0x214  ticks left of a refused drop (5); SimpleObject::Slot98 counts it down

    Object();                    // 0x00439870
    Object(CGallery* gallery);   // 0x00439980
    virtual ~Object();           // vtable +0x04 (scalar deleting destructor 0x00439960), 0x004399e0
    // vtable +0x08, 0x00437a90: m_value1e0 = the schema. Storing: the classifier, then the fields (m_value3c only when
    // m_value40 is set, else 0), the objects by WriteObject, then SaveScripts(ar, m_classifier). Loading (schema 2 only,
    // else throw new CImportException): a non-Scenery object gets a fresh handle when its saved handle is 0 or taken
    // (g_nextHandle, skipping used ones, wrapping 0x80000000 to 1) and is entered in g_objects; m_value40 = m_value3c != 0,
    // m_sound = -1; a saved m_updateIndex >= 0 re-registers it (AddToUpdateList); then LoadScripts(ar, m_value1e0 != 2)
    virtual void Serialize(CArchive& ar);
    // +0x0c AssertValid / +0x10 Dump: CObject's empty release-build functions (0x00407210 / 0x00401140)

    // +0x14 .. +0x3c: the eleven message handlers. Object's default, 0x00439be0 (the same code for all eleven; Handle14 is
    // its reconstruction): the message starts with the sender's handle; a sender creature gets stimulus 0 from this object
    virtual void Handle14(void* message);
    virtual void Handle18(void* message);
    virtual void Handle1c(void* message);
    virtual void Handle20(void* message);
    virtual void Handle24(void* message);
    virtual void Handle28(void* message);
    virtual void Handle2c(void* message);
    virtual void Handle30(void* message);
    virtual void Handle34(void* message);
    virtual void Handle38(void* message);
    virtual void Handle3c(void* message);
    // +0x40 0x00439a50: no room at GetPosition, or a room with m_value568 0 while the int at g_app +0xc8 is 0: m_value214 = 5,
    // g_object480030 = this, g_pointer->PlaySound('lcxe', 0); else flag 0x20 -> m_value14 = 2, UpdateLimits,
    // PostObjectMessage(this, this, 8, 0, 0, 0), Slot5c(0) when that int is 0, g_object4805b0 = NULL
    virtual void Drop();
    virtual void Bump();                     // +0x44 0x00439c50 UpdateLimits, then SendEvent(7, this, 0, 0, 0) (the bump script)
    virtual void Impact();                   // +0x48 0x00439c70 SendEvent(8, this, 0, 0, 0) (the impact script)
    // +0x4c 0x00440ee0 (live objects only): g_object4805b0 cleared when it is this, out of g_list481e2c, limits 0, 0,
    // 2 * world width, 2 * world width, Slot78(width, width) when there is a main view, RemoveFromUpdateList, m_value1f5 = 0,
    // the macros let go of it (ReleaseMacrosOf, ForgetInMacros), ForgetAll, CancelMessagesFor, then m_killed = 1,
    // g_handlesDirty = 1 for a high-bit handle, ++g_killCount
    virtual void Kill();
    // +0x50 0x00440de0 TRUE when no live object (this one included) RefersTo this one and no macro of
    // g_macros[0 .. g_macroCount) refers to it (Macro::RefersTo)
    virtual BOOL IsUnreferenced();
    virtual BOOL RefersTo(Object* object);   // +0x54 0x00440ec0 m_value2c or m_value30 is the object
    virtual void Forget(Object* object);     // +0x58 0x00440f90 clears the references to an object that goes away
    virtual void Slot5c(Object* object) {}   // 0x00401140 (shared empty function); SimpleObject's takes the object it acts for
    virtual void AddToUpdateList();          // +0x60 0x0043a7e0 (live objects with flag 0x80 and m_value14 0 or 3 only)
    virtual void RemoveFromUpdateList();     // +0x64 0x0043a830 (renumbers the objects after it)
    virtual void Slot68(int a, int b);       // 0x004398d0 empty (the same code serves +0x70 / +0x74 / +0x78)
    virtual void Slot6c(int a, int b);       // 0x004398e0 Slot68(a, b)
    virtual void Slot70(int, int) {}         // 0x004398d0
    virtual void Slot74(int, int) {}         // 0x004398d0 (UpdateSound calls it with m_velocity when that is not zero)
    virtual void Slot78(int, int) {}         // 0x004398d0
    // +0x7c 0x0043a8a0 / +0x80 0x0043aab0: whether a horizontal / vertical move of *delta from (x, y) leaves the area:
    // 1 when it crosses the room's wall (room edge, GetEdge / GetFloorY when flags & 2) or the object's own limits and
    // nothing stops it; when the wall stops it (permeability below m_value1e4, or m_value14 == 3) *delta is cut to the
    // distance and 0 is returned (0 also when the move stays inside)
    virtual int TestMoveX(int* delta, int x, int y, int flags, BOOL* wall);
    virtual int TestMoveY(int* delta, int x, int y, int flags, BOOL* floor);
    // *top = the floor below the object (or below a carrying creature, m_value2c of family 4) minus the bound's height when it
    // should stand on it; returns the room's m_value568 != 0 (0 when there is no room)
    virtual BOOL FindFloorTop(int* top);     // +0x84 0x0043c7d0
    // +0x88 0x0043a430 the move limits m_value1c .. m_value28 and the room m_value1ec, by m_value14 (flag 0x20 makes it 2;
    // g_object4805b0: 0, 0, width, width): 0 the room rect (the world when the bound is empty or flag 0x40 is clear),
    // 1 / 2 0, 0, 0x7fff, 0x7fff and no room, 3 the carrier's GetCompoundBound, 4 the carrier's limits (3 / 4: its room);
    // entering a type 2 room (from another type) adds GetRebound to the velocity
    virtual void UpdateLimits();
    virtual void Slot8c();                   // 0x00441140 m_value2c = 0, m_value14 = 0
    virtual void GetBound(RECT* rect);       // 0x00439e20 the bounding rectangle (Object: empty)
    virtual int Slot94();                    // 0x00439900 returns 0 (the same code serves +0xa0 .. +0xac)
    virtual int Slot98(int a, int b);        // 0x0043a3f0 returns 0
    virtual void Slot9c(int* x, int* y, int c);  // 0x00439910 empty (SimpleObject's: the frame centre)
    virtual int Slota0() { return 0; }       // 0x00439900 the x of the sound source (GetSoundLevels)
    virtual int Slota4() { return 0; }       // 0x00439900 the y of the sound source (GetSoundLevels)
    virtual int Slota8() { return 0; }       // 0x00439900
    virtual int Slotac() { return 0; }       // 0x00439900
    virtual CPoint GetVelocity();            // 0x004113c0
    virtual void AddVelocity(int dx, int dy, BOOL limit);  // 0x004113e0 limit: no change when a component would grow further in its direction (the same code serves +0xb8)
    virtual void AddVelocityB8(int dx, int dy, BOOL limit)  // 0x004113e0 (the same code as AddVelocity)
    {
        if (limit) {
            BOOL freeX = !((m_velocity.x < 0 && dx < 0) || (m_velocity.x > 0 && dx > 0));
            BOOL freeY = !((m_velocity.y < 0 && dy < 0) || (m_velocity.y > 0 && dy > 0));
            if (!(freeX & freeY))
                return;
        }
        m_velocity.x += dx;
        m_velocity.y += dy;
    }
    virtual int Slotbc();                    // 0x00411460 returns m_value1f8
    virtual const char* Slotc0(const char* text, int a);  // 0x0043a770 the text after the first ']' and one more character
    virtual BOOL Slotc4(int) { return TRUE; }  // 0x00421d60 (shared with CMacroHolder::ReturnTrue)
    virtual BOOL Slotc8(int a, int b);       // 0x0043a790 returns TRUE
    virtual BOOL Slotcc(int a);              // 0x0043a7a0 returns FALSE
    virtual const char* Slotd0(const char* text, int a);  // 0x0043a7b0 Slotc0(text, a)
    virtual void Slotd4(int a, int b);       // 0x0043a7d0 empty
    virtual void UpdateSound();              // +0xd8 0x0043a2c0 keeps the m_value3c sound playing (levels follow the camera), then Slot74(m_velocity)
    virtual void Slotdc() {}                 // 0x00407210 (shared empty function)
    // +0xe0 / +0xe4 0x00401140 (shared empty function): the pointer tool's speech (finished / being typed text)
    virtual void SayTyped(const char* text) {}
    virtual void TypeText(const char* text) {}
    // +0xe8 0x00441150 FALSE for itself or an object with flag 0x10; else MapData::CanSee between the centres (the
    // pointer's: Slota0 / Slota4) with this object's permeability m_value1e4 and the range (-1: m_value1e8)
    virtual BOOL CanSee(Object* other, int range);
    virtual BOOL Overlaps(Object* other);    // +0xec 0x00441230 the bounding rectangles overlap (world wrap aware)
    virtual CPoint GetPosition();            // 0x00439920 GetCentre with the x wrapped (WrapX)

    void Init();                 // 0x00439610 the field defaults (both constructors)
    CClassifier GetClassifier();  // 0x00411830 a copy of m_classifier (src/object.cpp; the binary has it among creature.obj's functions)
    // 0x0043a620 a new Bubble saying the text by this object (left: Slota0 in the left half of the camera view); NULL when out of memory
    Bubble* MakeBubble(const char* text, BYTE duration, BOOL typing, int a, int plane);
    CPoint GetCentre();          // 0x00439e30 the centre of GetBound
    int GetGenusIndex();         // 0x0043a400 family 2: genus, 3: genus + 25, 4: genus + 35, other families: 0
    void StopSound(int fade);    // 0x004410d0
    void CancelSound();          // 0x00441110
    void GetSoundLevels(int* attenuation, int* pan);  // 0x0043a090 from the source position relative to the camera view
    int GetAudibility();         // 0x0043a1d0 1: GetBound overlaps the view, 2: the view grown by half its size, 0: neither
    void PlaySound(unsigned int id, int mode);  // 0x00440fd0 SoundManager::PlayOrQueue at the levels (when audible)
    void StartSound(unsigned int id, int loop);  // 0x00441020 plays the sound as the object's own (m_sound, m_value3c, m_value40)
    // 0x0043a6f0 runs the object's script for the event: FireScript(this, from, m_classifier with the event, ...)
    BOOL SendEvent(UINT event, Object* from, BOOL forceNew, int param1, int param2);  // FireScript's result
    // 0x00439c80 the live object other than this one with flags & mask == value and the highest Slot94 whose bound
    // (GetCompoundBound when value has flag 8, else GetBound) contains this object's hot spot (PtInWorldRect): the
    // pointer's tip (part +0x218 -> +0x10 / +0x14 plus +0x250 / +0x254), else the middle of its bound's bottom edge
    Object* FindObjectUnder(DWORD mask, DWORD value);
    CPoint GetFriction();               // 0x00439e80 minus the velocity scaled by m_value208 percent (at most 100), a non-zero component at least 1
    CPoint GetRebound();                // 0x00439f70 minus the velocity scaled by GetReboundFactors (percent, at most 100), a non-zero component at least 1
    void GetReboundFactors(int* x, int* y);  // 0x0043a060 x = m_value208 * 4 / 3, y = m_value208 * 2
    void GetCarryPoint(int* x, int* y, int* plane);  // 0x00455530 a Creature member (declared only): where it carries an object
    int GetCompoundPlane();             // 0x0043f830 (defined in src/vehicle.cpp, its source): the plane for an object on it
    void GetCompoundBound(RECT* rect);  // 0x0043f7c0 (defined in src/vehicle.cpp): a vehicle's carrying area at part 0

    // 0x00439b10 the handler of message->m_message: 0 .. 2 Handle14 .. Handle1c, 3 Handle28, 4 Handle20, 5 Handle24, 6 Handle2c,
    // 7 Handle30, 8 Bump, 9 Impact, 10 .. 12 Handle34 .. Handle3c, else HandleScriptMessage
    void Dispatch(ObjectMessage* message);
    // 0x00439c10 m_message cut to 16 bits; a known sender: SendEvent(m_message, sender, TRUE, m_param1, m_param2)
    void HandleScriptMessage(ObjectMessage* message);
    static Object* __cdecl FindByHandle(DWORD handle);  // 0x00439800 NULL when unknown or killed
    static void __cdecl DeleteKilled(BOOL force);       // 0x004396e0 deletes the killed objects (above 299 kills or forced)
    static void __cdecl ForgetAll(Object* object);      // 0x00438280 every other live object forgets the object
};
VALIDATE_OFFSET(Object, m_classifier, 0x04);
VALIDATE_OFFSET(Object, m_sound, 0x38);
VALIDATE_OFFSET(Object, m_gallery, 0x1d4);
VALIDATE_OFFSET(Object, m_velocity, 0x1fc);
VALIDATE_OFFSET(Object, m_killed, 0x210);
VALIDATE_SIZE(Object, 0x218);
