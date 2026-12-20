// Scenery: the members of the single-sprite decoration object (see scenery.h): creation, removal,
// saving / loading, and the position queries, which all ask the sprite.
//
// Related files: scenery.h, entity.h (the sprite), object.cpp (Object::Serialize keeps scenery handles).
//
// Technical notes: Creatures2.exe class Scenery. Class declaration: src/scenery.h.
// Expanded from IMPLEMENT_SERIAL(Scenery, Object, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL); the class record keeps its
// Ghidra name g_classScenery (Object::Serialize tests it). Compiler-generated, not reconstructed as source: the scalar
// deleting destructor 0x0043ad90.
#include <windows.h>
#include "scenery.h"

// RE_CLASS(Scenery)
// RE_HOOK(CreateObject, 0x00437390)
// RE_HOOK(GetRuntimeClass, 0x004373f0)
// RE_HOOK(~Scenery, 0x0043ae50)
// RE_HOOK(Serialize, 0x00438330)
// RE_HOOK(Init, 0x0043ac60)
// RE_HOOK(Slot68, 0x0043af00)
// RE_HOOK(Slot70, 0x0043aee0)
// RE_HOOK(Slot78, 0x0043af20)
// RE_HOOK(GetBound, 0x0043c3d0)
// RE_HOOK(Slot94, 0x0043c400)
// RE_HOOK(Slota0, 0x0043ad50)
// RE_HOOK(Slota4, 0x0043b410)
// RE_HOOK(Slota8, 0x0043ad60)
// RE_HOOK(Slotac, 0x0043b420)
// Also here, installed by hand (overloaded constructors; the validation tools cannot name them): Scenery() 0x0043ad00,
// Scenery(CGallery*, BYTE, int, int, DWORD) 0x0043adb0

// MFC run-time class plumbing: tells MFC that Scenery is a kind of Object.
static CRuntimeClass* __stdcall Scenery_GetBaseClass()  // 0x004377b0 (folded with Object::GetRuntimeClass)
{
    return RUNTIME_CLASS(Object);
}

const CRuntimeClass g_classScenery = {
    "Scenery", sizeof(Scenery), 0x80000002, &Scenery::CreateObject, &Scenery_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Scenery((CRuntimeClass*)&g_classScenery);

// MFC factory: makes an empty scenery object for the loader to fill in.
// 0x00437390
CObject* __stdcall Scenery::CreateObject()
{
    return new Scenery;
}

// MFC run-time type information.
// 0x004373f0
CRuntimeClass* Scenery::GetRuntimeClass() const
{
    return (CRuntimeClass*)&g_classScenery;
}

// An empty scenery object for the loader (the sprite is loaded later, in Serialize).
// 0x0043ad00
Scenery::Scenery()
{
    Init();
    UpdateLimits();
}

// New scenery: a sprite showing `frame` of the gallery at (x, y) on drawing plane `plane`.
// 0x0043adb0
Scenery::Scenery(CGallery* gallery, BYTE frame, int x, int y, DWORD plane)
    : Object(gallery)
{
    Init();
    m_part = new Entity(plane, x, y, m_gallery, frame);
    UpdateLimits();
}

// Deletes the sprite and takes this object out of the scenery table. The remaining entries' handles are
// renumbered afterwards by the object clean-up pass (object.cpp).
// 0x0043ae50
Scenery::~Scenery()
{
    if (m_part != NULL) delete m_part;
    m_part = NULL;
    for (int i = g_handleObjects.m_nSize - 1; i >= 0; i--) {
        if (g_handleObjects.m_pData[i] == this) g_handleObjects.RemoveAt(i, 1);
    }
}

// Saves or loads the object, then its sprite.
// 0x00438330
void Scenery::Serialize(CArchive& ar)
{
    Object::Serialize(ar);
    if (ar.IsLoading()) {
        ar >> m_part;
        return;
    }
    ar.WriteObject(m_part);
}

// Shared set-up: family 1 (scenery), flag 0x10, no sprite yet, and a handle that is the next free slot of
// the scenery table with the top bit set.
// 0x0043ac60
void Scenery::Init()
{
    m_classifier.Assign(CClassifier(1, 0, 0, 0));
    m_flags = 0x10;
    m_part = NULL;
    m_value1f5 = 0;  // no per-tick callback (Slotdc)
    m_handle = g_handleObjects.m_nSize | 0x80000000;
    g_handleObjects.SetAtGrow(g_handleObjects.m_nSize, this);
}

// Moves the sprite by an offset (when the world scrolls or wraps).
// LOGIC NOTE: this and the other slots below, except GetBound, assume the sprite exists.
// 0x0043af00
void Scenery::Slot68(int dx, int dy)
{
    m_part->MoveBy(dx, dy);
}

// Moves the sprite to (x, y) without redrawing.
// 0x0043aee0
void Scenery::Slot70(int x, int y)
{
    m_part->SetPosition(x, y);
}

// Moves the sprite to (x, y) and marks both the old and new places for redrawing.
// 0x0043af20
void Scenery::Slot78(int x, int y)
{
    RECT before;
    GetBound(&before);
    m_part->SetPosition(x, y);
    RECT after;
    GetBound(&after);
    RECT dirty = before;
    g_mainView->m_camera->AddDirtyRect(&dirty);
    dirty = after;
    g_mainView->m_camera->AddDirtyRect(&dirty);
}

// The rectangle the sprite covers (empty when there is no sprite).
// 0x0043c3d0
void Scenery::GetBound(RECT* rect)
{
    if (m_part == NULL) {
        SetRectEmpty(rect);
        return;
    }
    m_part->GetBound(rect);
}

// The drawing plane (lower values are drawn further back).
// 0x0043c400
int Scenery::Slot94()
{
    return m_part->m_field0c & 0xffff;
}

// The sprite's left edge.
// 0x0043ad50
int Scenery::Slota0()
{
    // m_part is the Entity* at this+0x218; m_field10 is the sprite's x at part+0x10
    return m_part->m_field10;
}

// The sprite's top edge.
// 0x0043b410
int Scenery::Slota4()
{
    return m_part->m_field14;
}

// The width of the frame being shown (an out-of-range frame number uses the last frame).
// 0x0043ad60
int Scenery::Slota8()
{
    CGallery* gallery = m_part->m_owner;
    int frame = m_part->m_flag8 < gallery->m_size ? m_part->m_flag8 : gallery->m_size - 1;
    return gallery->m_images[frame].m_dim10;
}

// The height of the frame being shown.
// 0x0043b420
int Scenery::Slotac()
{
    CGallery* gallery = m_part->m_owner;
    int frame = m_part->m_flag8 < gallery->m_size ? m_part->m_flag8 : gallery->m_size - 1;
    return gallery->m_images[frame].m_dim12;
}
