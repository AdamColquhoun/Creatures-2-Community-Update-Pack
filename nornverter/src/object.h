// NornVerter.exe's cut-down copy of Object from Creatures 2: the base class of every world object (Scenery,
// SimpleObject, CompoundObject, Skeleton / Creature, ...). 0x220 bytes. Members are in src/object.cpp; the
// DECLARE_SERIAL members are written out. NornVerter.exe has an OLDER layout than Creatures2.exe (see the class
// comment). The declarations ahead of the class (camera, view, message queue, macro hooks) are Creatures2.exe module
// interfaces that other ported units still name; NornVerter.exe links none of them.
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

extern SoundManager* g_objectSounds;  // Creatures2.exe 0x00481e24 the sound manager the objects play their sounds on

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
    POINT ScreenToWorld(const POINT* screen);  // Creatures2.exe 0x0041a0b0 m_view's top left added (x wrapped round the world)
    void ScrollBy(int dx, int dy);  // Creatures2.exe 0x0041a0e0 nothing when both are 0; ScrollClamped, then the view's scroll ranges
    int ScrollX(int dx);            // Creatures2.exe 0x0041a110 ScrollClamped(dx, 0): the step taken
    int ScrollY(int dy);            // Creatures2.exe 0x0041a130 ScrollClamped(0, dy)
    // Creatures2.exe 0x0041a150 the view moved by *dx / *dy: left wrapped round the world, top kept within it; the steps taken written back
    // (dx with the wrap's world width); when it moved, the live objects of state 1 / 2 get Slot68(dx, dy) and m_moved is set
    void ScrollClamped(int* dx, int* dy);
    void JumpTo(int left, int top);  // Creatures2.exe 0x0041aa20 the view placed at left (wrapped) / top (within the world), m_moved, scroll ranges
    void StopMomentum();            // Creatures2.exe 0x0041a2d0 m_value40 .. m_value54 and m_followed cleared
    // Creatures2.exe 0x0041a2f0 whether the macro target's position (Skeleton m_x / m_y) is inside the view less a sixth of its width on
    // each side and a quarter of its height at the top (when not at the world's top) and bottom (when above its bottom);
    // FALSE without a target
    BOOL Track();
    // Creatures2.exe 0x0041a4c0 no target: m_followed NULL; the target's m_x / m_y inside the world: ScrollTo (mode 0) the view half its width
    // left of it and 5/8 of its height above it (x wrapped)
    void CentreOnTarget();
    void JumpToTarget();            // Creatures2.exe 0x0041a580 the same, through JumpTo
    void CentreOn(Object* object);  // Creatures2.exe 0x0041a640 no object: m_followed NULL; JumpTo the view centred on its Slota0 / Slota4 (inside the world)
    // Creatures2.exe 0x0041a700 no target: m_followed NULL; m_followed = the target; nothing when it is carried (g_object4805b0) or its
    // m_value14 is 1, or (no smooth scrolling) Track; the step to it (x to the view centre, y to 5/8 down, the shorter way
    // round): no smooth scrolling ScrollBy it, else m_value50 / m_value54 accelerate by 3 towards it (beyond a quarter of the
    // width / a sixth of the height, up to 24 + 3), ScrollBy a third of them, then they decay by 1
    void FollowTarget();
    // Creatures2.exe 0x0041a8c0 a step of the ScrollTo glide: FALSE without smooth scrolling or a mode, or when m_value40 / m_value44 (the
    // distance left) are 0 (the mode then cleared); per axis the speed m_value50 / m_value54 takes the rest within 2,
    // accelerates by 2 while braking still fits (m_value48 / m_value4c travelled so far), else brakes by 2 down to 4;
    // ScrollBy the speeds, travelled += speed, left -= speed; TRUE
    BOOL Glide();
    void Update();                  // Creatures2.exe 0x0041abe0 the world drawn (throws CRenderException)
    void OnPaletteChanged(CWnd* focus);  // Creatures2.exe 0x0041a030 empty (folded with the in-image CWnd::DoDataExchange copy)
    BOOL OnQueryNewPalette();            // Creatures2.exe 0x0041ec80 TRUE (folded with CEyeView::OnQueryNewPalette)
    // Creatures2.exe 0x00419d40 owner, the view left / top / width / height, smooth scrolling, tag; m_ready 0, m_dirty empty, momentum,
    // m_followed, m_backing, m_value68 and m_showMap 0
    ViewCamera(CWnd* owner, int left, int top, int width, int height, int smooth, DWORD tag);
    ~ViewCamera();                  // Creatures2.exe 0x00419dc0 m_backing released (ReleaseBacking), FreeSurfaces, m_ready 0
    void FreeSurfaces();            // Creatures2.exe 0x00419ea0 m_value68 deleted
    // Creatures2.exe 0x00419df0 GetWindowRect(window) (unused); m_value68 = a new RenderTarget, Create(palette window); a CMemoryException is
    // reported (FALSE); FALSE: ThrowLastError; the result
    BOOL SetWindows(HWND window, HWND palette);
    BOOL WriteRect(CFile* file, RECT* rect);  // Creatures2.exe 0x00419ed0 m_value68->WriteRect(file, rect)
    void Draw(CDC* dc);             // Creatures2.exe 0x00419ef0 m_ready and m_moved 1, Update (a CRenderException closes the main frame)
    // Creatures2.exe 0x00419f60 cx and cy non-zero: the view resized (moved up when it would pass the world's bottom), m_moved 1; with
    // surfaces: Resize (FALSE: ThrowLastError) then Update (a CRenderException closes the main frame)
    void Resize(UINT type, int cx, int cy);
    RECT WorldToScreen(const RECT* world);  // Creatures2.exe 0x0041a040 the rect relative to the view (x the shorter way round the world)
    void AddDirtyRect(RECT* rect);  // Creatures2.exe 0x0041aab0 queues a world rectangle for redrawing (merged into an overlapping one)
    // Creatures2.exe 0x0041a3b0 mode 1 centres the view on left / top; no smooth scrolling (mode 0): JumpTo; the shorter way round the
    // world; mode 0 and more than a view away: momentum stopped and JumpTo, else the glide target m_value40 / m_value44
    void ScrollTo(int left, int top, int mode);
};
struct MainView {
    BYTE m_unknown00[0x20];
    HWND m_hWnd;           // +0x20 the view's window (a CWnd)
    BYTE m_unknown24[0xec - 0x24];
    ViewCamera* m_camera;  // +0xec
    DWORD m_valuef0;       // +0xf0 the pointer's interaction mode (bits 0 .. 2; non-zero: SimpleObject::ActivateUnderPointer)
    void GetPointerPosition(int* x, int* y);  // Creatures2.exe 0x004519c0 (declared only)
    CPoint GetScrollVelocity();               // Creatures2.exe 0x00451f10 (declared only)
    void Redraw();                            // Creatures2.exe 0x004527d0 a full redraw (+0x68 = 2, the camera, the window) (declared only)
    void SetRedrawMode(BOOL on);              // Creatures2.exe 0x00452540 when +0x68 is set: +0x68 = on != 0, the camera, +0x6c = 0 (declared only)
    BOOL OnQueryNewPalette();                 // Creatures2.exe 0x00451a40 (declared only)
    void OnPaletteChanged(CWnd* pFocusWnd);   // Creatures2.exe 0x00451a20 (declared only)
    BOOL GetToolTip(char* text);              // Creatures2.exe 0x004529a0 the tip of what is under the pointer (declared only)
};
extern MainView* g_mainView;  // Creatures2.exe 0x00481e1c
extern RECT g_dirtyRects[640];  // Creatures2.exe 0x00477188 the world rectangles to redraw (right and bottom exclusive)
extern int g_dirtyRectCount;    // Creatures2.exe 0x00479990
extern int g_renderReady;          // Creatures2.exe 0x00471568 (1) the render system is up
extern DWORD g_flashColours[7];    // Creatures2.exe 0x0047156c the colour of each screen flash (by flashes left)
extern DdSurface* g_backSurface;   // Creatures2.exe 0x00480000 the surface the cursor sprite is drawn on
extern int g_entityViewIndex[640]; // Creatures2.exe 0x00476788 ViewCamera::Update's entities in view (g_entities indices)
extern int g_entityViewPlane[640]; // Creatures2.exe 0x00475d88 and their planes

class Object;
// Creatures2.exe 0x00422720 (the macro module, not reconstructed yet): runs the script of the classifier (else the genus / family
// wildcard scripts) for owner; a running macro of owner is reused unless forceNew. param1 / param2 become _P1_ / _P2_.
BOOL __cdecl FireScript(Object* owner, Object* from, CClassifier script, BOOL forceNew, int param1, int param2);
// The object registry hashes the handles without MFC's shift (an explicit HashKey specialization of the game)
template <> inline UINT AFXAPI HashKey<DWORD>(DWORD key) { return key; }
typedef CMap<DWORD, DWORD, Object*, Object*> CObjectMap;  // vtable 0x00416bf8; out of line (library code):
    // constructor 0x0040bd90, Lookup 0x0040bdc0, operator[] 0x0040be10, destructor 0x0040bef0, Serialize 0x0040bf80
extern CObjectMap g_objects;        // 0x0041f568 the objects by handle (the handles without the high bit)
extern CObArray g_handleObjects;    // Creatures2.exe 0x00480530 the objects whose handle has the high bit: handle = index | 0x80000000
extern UINT g_killCount;            // 0x0041f590 the objects killed so far (Kill counts them)
extern BYTE g_handlesDirty;         // 0x0041f594 set by Kill for an object with a high-bit handle
extern CObArray g_updateList;       // Creatures2.exe 0x00480578 the objects AddToUpdateList registered (index in m_updateIndex)
extern Object* g_object4805b8;      // Creatures2.exe 0x004805b8 an object Forget clears
extern Object* g_object480030;      // 0x0041f630 an object ForgetAll clears
extern Object* g_object4805b0;      // Creatures2.exe 0x004805b0 an object Kill clears
extern Object* g_pointer;           // Creatures2.exe 0x004805b4 the pointer (the hand)
extern CPoint g_invalidPoint;       // Creatures2.exe 0x0047ff78 the "no point" value of the outline point arrays
class ObjectList {                  // the list at Creatures2.exe 0x00481e2c (declared only)
public:
    void Remove(Object* object, BOOL notify);  // Creatures2.exe 0x0041e1e0
};
extern ObjectList* g_list481e2c;    // Creatures2.exe 0x00481e2c
// Declared only (the macro and message modules): Kill calls them with the dying object
void __cdecl ReleaseMacrosOf(Object* object);     // Creatures2.exe 0x004226e0 releases the macros that run on the object
void __cdecl ForgetInMacros(Object* object);      // Creatures2.exe 0x0042d6d0 every macro forgets the object
// Creatures2.exe 0x00431150 the queued stimuli (src/stimulus_queue.cpp): those sent to the object dropped, those from it made
// anonymous (m_hidden 1, m_x / m_y -1)
void __cdecl CancelMessagesFor(Object* object);
void __cdecl SaveScripts(CArchive& ar, CClassifier classifier);  // 0x00408780 the scripts of the classifier's family / genus / species (src/macro_scripts.cpp)
void __cdecl LoadScripts(CArchive& ar, BOOL oldFormat);          // 0x004088a0 (src/macro_scripts.cpp)
CArchive& __stdcall operator>>(CArchive& ar, Object*& pOb);      // 0x0040a140 ReadObject(RUNTIME_CLASS(Object))
extern const CRuntimeClass g_classScenery;  // 0x0041a948 Scenery's CRuntimeClass (Scenery is not reconstructed yet)
extern DWORD g_nextHandle;                  // 0x0041aa50 the next handle Serialize hands out (1 .. 0x7fffffff)
class CImportException {};                  // thrown by pointer (new CImportException) for an unknown schema
// The object message queue (src/message_queue.cpp): immediate messages go to a ring of 40, delayed ones to a list of 40
// entries that are free while m_due is 0. A full ring or list drops the message.
// Creatures2.exe 0x00430970 nothing for a NULL to; delay 0: into the ring unless it is full; else into the first free delayed entry,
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
    ObjectMessage& operator=(const ObjectMessage& other);  // Creatures2.exe 0x00430940 (nothing for itself)
};
extern ObjectMessage g_messageRing[40];      // Creatures2.exe 0x0047fa08 the immediate messages (m_due cleared by Creatures2.exe 0x004308f0)
extern ObjectMessage* g_messageHead;         // Creatures2.exe 0x00472190 where the next one is written (Creatures2.exe 0x0047fa08 at first)
extern ObjectMessage* g_messageTail;         // Creatures2.exe 0x00472194 the next one read (Creatures2.exe 0x0047fa08 at first); == head: empty
extern ObjectMessage g_delayedMessages[40];  // Creatures2.exe 0x0047f648 the delayed messages (m_due cleared by Creatures2.exe 0x00430920)
extern int g_delayedCount;                   // Creatures2.exe 0x0047fdd0 the entries of g_delayedMessages in use
// Creatures2.exe 0x00430a70 the next message: the ring first; when it is empty, the first delayed entry due by g_tick (freed); NULL
ObjectMessage* __cdecl NextObjectMessage();
// Creatures2.exe 0x00430b20 the queued messages from or to the object dropped (the ring is closed up towards its head)
void __cdecl ForgetObjectMessages(Object* object);
void __cdecl ApplyStimulus(Object* source, Object* creature, int stimulus);  // Creatures2.exe 0x004311f0 (creatures only, stimulus < 46)
// Creatures2.exe 0x00430c10 PostObjectMessage(from, creature, ...) to every creature of g_creatures other than from that can see it
// (Creature::CanSeeObject)
void __cdecl PostToCreaturesInSight(Object* from, int message, int param1, int param2, int delay);
// Creatures2.exe 0x00430c80 PostObjectMessage(from, creature, ...) to every creature of g_creatures other than from whose CanSee(from, -1)
// holds
void __cdecl PostToCreaturesInView(Object* from, int message, int param1, int param2, int delay);
// Creatures2.exe 0x00430cf0 PostObjectMessage(from, creature, ...) to every creature of g_creatures other than from that carries it
// (from's m_flags bit 8 and the creature's m_value2c is from) or whose GetBound meets from's
void __cdecl PostToCreaturesTouching(Object* from, int message, int param1, int param2, int delay);

// The base of every world object: classifier, handle, script variables, movement limits and the saved state shared
// by all objects. In Creatures 2 the derived classes also override many "Slot" virtuals; NornVerter.exe has none.
class Object : public PersistentObject {  // vtable 0x00416ac4, CRuntimeClass 0x0041a930, size 0x220
    // NornVerter.exe layout (older than Creatures2.exe's 0x218 bytes): the gallery sits at +0x04 (Creatures2.exe +0x1d4), two
    // dwords follow, the classifier is at +0x10 (Creatures2.exe +0x04), so every field from m_handle to m_vars lies 0x0c later
    // and every field after m_vars 0x08 later than in Creatures2.exe. The field names are Creatures2.exe's (other units use
    // them); the m_valueXXX numbers are Creatures2.exe offsets, the comments give the NornVerter.exe ones.
    // The virtual table has six slots: GetRuntimeClass, the destructor, Serialize, CObject's AssertValid / Dump and Kill;
    // none of Creatures2.exe's movement / message / sound virtuals exist in NornVerter.exe.
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040a0c0 new Object
    static const CRuntimeClass classObject;           // 0x0041a930 (schema 0x80000002; its _GetBaseClass, 0x00401090,
                                                      // returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040e890

    CGallery* m_gallery;       // +0x04  released by the destructor (ReleaseBacking); saved by Serialize
    DWORD m_unknown08;         // +0x08  not touched by any NornVerter.exe Object member
    DWORD m_unknown0c;         // +0x0c
    CClassifier m_classifier;  // +0x10  (its destructor is inline: the vptr goes back to CObject's)
    DWORD m_handle;            // +0x1c  key in g_objects, or index | 0x80000000 (Scenery) (Init leaves it alone)
    BYTE m_value14;            // +0x20
    int m_flags;               // +0x24  bit 0x80: set when an old-format (schema 1) object is loaded
    int m_value1c;             // +0x28  the move limits (saved as 16 bytes)
    int m_value20;             // +0x2c
    int m_value24;             // +0x30  (Init leaves m_value24 / m_value28 alone)
    int m_value28;             // +0x34
    Object* m_value2c;         // +0x38  an object this one refers to
    Object* m_value30;         // +0x3c  an object this one refers to
    BYTE m_value34;            // +0x40
    int m_sound;               // +0x44  not touched by any NornVerter.exe Object member (Creatures2.exe: the playing sound)
    int m_value3c;             // +0x48  the sound id (saved only when m_value40 is set)
    int m_value40;             // +0x4c  its loop flag (loading: m_value3c != 0)
    int m_vars[100];           // +0x50  zero at first (an old-format object saved 3)
    int m_value1d8;            // +0x1e0
    int m_value1dc;            // +0x1e4
    int m_value1e0;            // +0x1e8  the schema Serialize found
    BYTE m_value1e4;           // +0x1ec  0x7f at first
    int m_value1e8;            // +0x1f0  500 at first
    CRoom* m_value1ec;         // +0x1f4  the room the object is in
    int m_updateIndex;         // +0x1f8  -1 at first; loading turns a saved index into -1
    BYTE m_value1f4;           // +0x1fc
    BYTE m_value1f5;           // +0x1fd  1 at first, 0 once killed
    int m_value1f8;            // +0x200  10 at first
    POINT m_velocity;          // +0x204
    int m_value204;            // +0x20c  40 at first
    int m_value208;            // +0x210  20 at first
    int m_value20c;            // +0x214  4 at first
    BYTE m_killed;             // +0x218  set by Kill
    int m_value214;            // +0x21c

    Object();                  // 0x0040b140 the classifier constructed, then Init
    virtual ~Object();         // vtable +0x04 (scalar deleting destructor 0x0040b1a0), 0x0040b1c0 the gallery released
    // vtable +0x08, 0x0040a7f0: m_value1e0 = the schema. Storing: the classifier, the fields (m_value3c only when m_value40 is
    // set, else 0), the objects by WriteObject, then SaveScripts(ar, m_classifier). Loading schema 2: the classifier, the
    // handle (a non-Scenery object gets a fresh one when it is 0 or taken) and the fields; any other schema (the old
    // format): a packed classifier, a fresh handle, the flags as a byte and only 3 m_vars. A non-Scenery object is entered in
    // g_objects. m_value40 = m_value3c != 0, a saved m_updateIndex >= 0 becomes -1; then LoadScripts(ar, schema != 2)
    virtual void Serialize(CArchive& ar);
    // +0x0c AssertValid / +0x10 Dump: CObject's empty release-build functions (0x00401120 / 0x00401100)
    // +0x14 0x0040ba40 (live objects only): m_value1f5 = 0, m_killed = 1, g_handlesDirty = 1 for a high-bit handle, ++g_killCount
    virtual void Kill();

    void Init();               // 0x0040b080 the field defaults (the constructor)
};
VALIDATE_OFFSET(Object, m_gallery, 0x04);
VALIDATE_OFFSET(Object, m_classifier, 0x10);
VALIDATE_OFFSET(Object, m_handle, 0x1c);
VALIDATE_OFFSET(Object, m_value14, 0x20);
VALIDATE_OFFSET(Object, m_flags, 0x24);
VALIDATE_OFFSET(Object, m_value1c, 0x28);
VALIDATE_OFFSET(Object, m_value2c, 0x38);
VALIDATE_OFFSET(Object, m_value34, 0x40);
VALIDATE_OFFSET(Object, m_sound, 0x44);
VALIDATE_OFFSET(Object, m_value3c, 0x48);
VALIDATE_OFFSET(Object, m_vars, 0x50);
VALIDATE_OFFSET(Object, m_value1d8, 0x1e0);
VALIDATE_OFFSET(Object, m_value1e0, 0x1e8);
VALIDATE_OFFSET(Object, m_value1e4, 0x1ec);
VALIDATE_OFFSET(Object, m_value1ec, 0x1f4);
VALIDATE_OFFSET(Object, m_updateIndex, 0x1f8);
VALIDATE_OFFSET(Object, m_value1f4, 0x1fc);
VALIDATE_OFFSET(Object, m_value1f8, 0x200);
VALIDATE_OFFSET(Object, m_velocity, 0x204);
VALIDATE_OFFSET(Object, m_value20c, 0x214);
VALIDATE_OFFSET(Object, m_killed, 0x218);
VALIDATE_OFFSET(Object, m_value214, 0x21c);
VALIDATE_SIZE(Object, 0x220);
