// NornVerter.exe's cut-down copy of Object from Creatures 2, the base class of everything in the world that is not
// background (toys, food, lifts, vehicles, the hand and the creatures). It holds what every object shares: its
// classifier (family / genus / species), its handle in the object registry (g_objects), the script variables,
// movement limits and velocity. NornVerter.exe needs it because a creature is an Object: the converter loads and
// saves Creature objects. Class declaration and layout: src/object.h.
// Expanded from IMPLEMENT_SERIAL(Object, CObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated, not
// reconstructed as source: the dynamic initializers (AFX_CLASSINIT; g_objects' CMap constructor 0x0040a7c0 and its atexit
// registration 0x0040a7d0, called from 0x0040a7b0) and the scalar deleting destructor 0x0040b1a0. NornVerter.exe has
// none of the Creatures2.exe Object members other than the ones below (Creatures2.exe's object.cpp: 70 members).
// m_value14 is the carry state: 0 free, 1 held by the pointer, 2 floating (flag 0x20), 3 resting on a compound object
// (vehicle), 4 held by a creature or vehicle (the carrier in m_value2c).
// m_flags bits (as far as they are known from Creatures 2): 0x01 creatures may pick it up, 0x02 the hand may pick it
// up, 0x08 a surface other objects can rest on, 0x10 invisible to creatures, 0x20 floats, 0x40 room walls stop it, and
// bit 0x80 moves under physics.
#include <windows.h>
#include "object.h"
#include "room.h"

// RE_CLASS(Object)
// RE_HOOK(CreateObject, 0x0040a0c0)
// RE_HOOK(GetRuntimeClass, 0x0040e890)
// RE_HOOK(Serialize, 0x0040a7f0)
// RE_HOOK(Init, 0x0040b080)
// RE_HOOK(Object, 0x0040b140)
// RE_HOOK(~Object, 0x0040b1c0)
// RE_HOOK(Kill, 0x0040ba40)
// operator>>(CArchive&, Object*&) 0x0040a140 is a free function (no RE_HOOK; address_map names it)

static CRuntimeClass* __stdcall Object_GetBaseClass()  // 0x00401090 (shared)
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass Object::classObject = {
    "Object", sizeof(Object), 0x80000002, &Object::CreateObject, &Object_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Object(RUNTIME_CLASS(Object));

// Factory used by MFC when an Object is read from a saved file.
// 0x0040a0c0
CObject* __stdcall Object::CreateObject()
{
    return new Object;
}

// Reads an Object pointer from a saved file (MFC's typed extraction operator).
// 0x0040a140 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, Object*& pOb)
{
    pOb = (Object*)ar.ReadObject(RUNTIME_CLASS(Object));
    return ar;
}

// The MFC run-time class of Object.
// 0x0040e890
CRuntimeClass* Object::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Object::classObject;
}

// The next free handle of g_objects (g_nextHandle onwards, skipping used ones, wrapping 0x80000000 to 1); inline in Serialize
static DWORD NewHandle()
{
    Object* existing;
    while (g_objects.Lookup(g_nextHandle, existing)) {
        if (++g_nextHandle == 0x80000000)
            g_nextHandle = 1;
    }
    DWORD handle = g_nextHandle;
    if (++g_nextHandle == 0x80000000)
        g_nextHandle = 1;
    return handle;
}

// Saves or loads the shared object fields, then the object's scripts. Loading takes schema 2 (the current format) or
// the older format (packed classifier, no handle, three variables). A loaded object other than Scenery is entered in
// g_objects, with a fresh handle when its saved one is 0 or already taken; a saved update-list place is dropped (-1).
// 0x0040a7f0
void Object::Serialize(CArchive& ar)
{
    m_value1e0 = ar.GetObjectSchema();
    if (ar.IsStoring()) {
        m_classifier.Serialize(ar);
        ar << m_handle;
        ar << m_value14;
        ar << m_flags;
        ar.Write(&m_value1c, 0x10);
        ar << m_value2c;
        ar << m_value34;
        ar << m_gallery;
        ar << m_value1d8;
        ar << m_value1dc;
        ar << m_value30;
        ar << (m_value40 != 0 ? m_value3c : 0);
        for (int i = 0; i < 100; i++)
            ar << m_vars[i];
        ar << m_value1e4;
        ar << m_value1e8;
        ar << m_updateIndex;
        ar << m_value1f8;
        POINT velocity = m_velocity;
        ar.Write(&velocity, sizeof(velocity));
        ar << m_value204;
        ar << m_value208;
        ar << m_value1ec;
        ar << m_value20c;
        ar << m_value1f4;
        ar << m_value1f5;
        SaveScripts(ar, m_classifier);
        return;
    }

    if (m_value1e0 == 2) {
        m_classifier.Serialize(ar);
        ar >> m_handle;
    } else {  // the old format: the classifier packed into a DWORD, no handle
        DWORD packed;
        ar >> packed;
        m_classifier.Assign(CClassifier(packed));
    }
    if (!IsKindOf((const CRuntimeClass*)&g_classScenery)) {
        UINT hash;
        if (m_value1e0 != 2 || m_handle == 0 || g_objects.GetAssocAt(m_handle, hash) != NULL)
            m_handle = NewHandle();
        g_objects[m_handle] = this;
    }

    ar >> m_value14;
    if (m_value1e0 == 2) {
        ar >> m_flags;
    } else {
        BYTE flags;
        ar >> flags;
        m_flags = flags;
    }
    ar.Read(&m_value1c, 0x10);
    ar >> m_value2c >> m_value34 >> m_gallery >> m_value1d8 >> m_value1dc >> m_value30 >> m_value3c;
    if (m_value1e0 != 2)
        m_flags |= 0x80;
    m_value40 = m_value3c != 0;

    int count = m_value1e0 == 2 ? 100 : 3;
    for (int i = 0; i < count; i++)
        ar >> m_vars[i];

    if (m_value1e0 == 2) {
        ar >> m_value1e4;
        ar >> m_value1e8;
        ar >> m_updateIndex;
        if (m_updateIndex >= 0)
            m_updateIndex = -1;
        ar >> m_value1f8;
        ar.Read(&m_velocity, sizeof(m_velocity));
        ar >> m_value204;
        ar >> m_value208;
        ar >> m_value1ec;
        ar >> m_value20c;
        ar >> m_value1f4;
        ar >> m_value1f5;
    }
    LoadScripts(ar, m_value1e0 != 2);
}

// Sets every field to its starting value; shared by both constructors. The handle is left alone.
// 0x0040b080
void Object::Init()
{
    m_value14 = 0;
    m_flags = 0;
    m_value20 = 0;
    m_value1c = 0;
    m_value2c = NULL;
    m_value34 = 0;
    m_gallery = NULL;
    for (int i = 0; i < 100; i++)
        m_vars[i] = 0;
    m_value1d8 = 0;
    m_value1dc = 0;
    m_value3c = 0;
    m_value40 = 0;
    m_value30 = NULL;
    m_value1e0 = 0;
    m_velocity.x = 0;
    m_velocity.y = 0;
    m_value1ec = NULL;
    m_value1f4 = 0;
    m_killed = 0;
    m_value214 = 0;
    m_value1f5 = 1;
    // permeability: walls and doors below 0x7f stop the object
    m_value1e4 = 0x7f;
    // default sight range for CanSee
    m_value1e8 = 500;
    m_updateIndex = -1;
    m_value1f8 = 10;
    // percentage of speed lost in a bounce (Creatures 2's SimpleObject::Slot68)
    m_value204 = 40;
    // friction / rebound percentage (Creatures 2's GetFriction, GetRebound)
    m_value208 = 20;
    m_value20c = 4;
}

// Default constructor (used when loading): the field defaults, no gallery.
// 0x0040b140
Object::Object()
{
    Init();
}

// Releases the object's sprite gallery (Creatures2.exe also stops its sound here).
// 0x0040b1c0
Object::~Object()
{
    if (m_gallery != NULL) {
        ReleaseBacking(m_gallery);
        m_gallery = NULL;
    }
// Compiler-generated after the body, in this order:
//  - ~CClassifier(m_classifier): vptr = PTR_GetRuntimeClass_0046301c
//  - ~PersistentObject(): this->vfptr = PTR_GetRuntimeClass_0046301c
//  - epilogue: ExceptionList restored
}

// Marks the object dead (once): it stops updating, and the handle table is flagged for tidying when the handle is a
// high-bit one. NornVerter.exe has none of Creatures2.exe's script and message clean-up here.
// 0x0040ba40
void Object::Kill()
{
    if (m_killed)
        return;
    m_value1f5 = 0;
    m_killed = 1;
    if (m_handle & 0x80000000)
        g_handlesDirty = 1;
    g_killCount++;
}
