// NornVerter.exe's copy of the Creatures2.exe entity (one animated sprite); NornVerter.exe links only construction,
// destruction and Serialize, which the converter needs to load and save a creature's body parts. Class declaration:
// src/entity.h.
// Expanded from IMPLEMENT_SERIAL(Entity, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer Creatures2.exe 0x0041cd40 (AFX_CLASSINIT -> AfxClassInit),
// Creatures2.exe 0x0041d000 scalar deleting destructor.
#include <windows.h>
#include "entity.h"
#include "object.h"
#include "image.h"

// RE_CLASS(Entity)
// RE_HOOK(CreateObject, 0x00407200)
// RE_HOOK(GetRuntimeClass, 0x004072e0)
// RE_HOOK(Entity, 0x004074b0)
// RE_HOOK(~Entity, 0x00407530)
// RE_HOOK(Serialize, 0x00407590)
// (not linked into NornVerter.exe: SetPosition, Creatures2.exe 0x0041d3b0)
// (not linked into NornVerter.exe: MoveBy, Creatures2.exe 0x0041d3e0)
// (not linked into NornVerter.exe: IsInView, Creatures2.exe 0x0041d410)
// (not linked into NornVerter.exe: GetBound, Creatures2.exe 0x0041d520)
// (not linked into NornVerter.exe: SetAnimation, Creatures2.exe 0x0041d590)
// (not linked into NornVerter.exe: StepAnimation, Creatures2.exe 0x0041d5e0)
// (not linked into NornVerter.exe: StepAnimationAndDirty, Creatures2.exe 0x0041d610)
// (not linked into NornVerter.exe: IsAnimationDone, Creatures2.exe 0x0041d880)
// (not linked into NornVerter.exe: SetFrameAndDirty, Creatures2.exe 0x0041d8a0)
// (not linked into NornVerter.exe: SetFrame, Creatures2.exe 0x0041d940)
// (not linked into NornVerter.exe: SetFrameBase, Creatures2.exe 0x0041d960)
// (not linked into NornVerter.exe: LoadFrames, Creatures2.exe 0x0041d6e0)
// Also in Creatures2.exe, without RE_HOOK lines (an overloaded constructor and a free operator):
// Entity::Entity(DWORD, int, int, CGallery*, BYTE) Creatures2.exe 0x0041d020, operator>>(CArchive&, Entity*&) Creatures2.exe 0x0041cd50
// (not linked into NornVerter.exe: Register, Creatures2.exe 0x0041d4d0)
// (not linked into NornVerter.exe: Unregister, Creatures2.exe 0x0041d4f0)

static CRuntimeClass* __stdcall Entity_GetBaseClass()
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass Entity::classEntity = {
    "Entity", sizeof(Entity), 1, &Entity::CreateObject, &Entity_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Entity(RUNTIME_CLASS(Entity));

extern DWORD g_imageStamp;               // Creatures2.exe 0x00482c8c (src/image.cpp)

// MFC factory used when an entity is read from an archive.
// 0x00407200
CObject* __stdcall Entity::CreateObject()
{
    return new Entity;
}

// Returns the Entity runtime class.
// 0x004072e0
CRuntimeClass* Entity::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Entity::classEntity;
}

// Starts with no gallery, frame 0, plane 0 and no animation; the position is left uninitialised (Serialize sets it).
// 0x004074b0
Entity::Entity()
{
    Register();
    m_field0c = 0;
    m_owner = NULL;
    m_flag8 = 0;
    m_flag9 = 0;
    m_bufferEnd = NULL;
    m_buffer = NULL;
}

// Frees the animation buffer.
// 0x00407530
Entity::~Entity()
{
    operator delete(m_buffer);
    Unregister();
}

// Saves or loads the sprite: gallery, frame, frame base, plane, position, then the animation (a present flag, the
// cursor's offset and the full buffer).
// 0x00407590
void Entity::Serialize(CArchive& ar)
{
    BYTE hasAnimation;
    BYTE cursor;
    int i;

    if (ar.IsStoring()) {
        ar.WriteObject(m_owner);
        ar << m_flag8 << m_flag9;
        ar << m_field0c << m_field10 << m_field14;
        if (m_buffer == NULL) {
            ar << (BYTE)FALSE;
            return;
        }
        ar << (BYTE)TRUE;
        ar << (BYTE)(m_bufferEnd - m_buffer);
        for (i = 0; i < ANIMATION_LENGTH; i++)
            ar << m_buffer[i];
        return;
    }
    ar >> m_owner;
    ar >> m_flag8 >> m_flag9;
    ar >> m_field0c >> m_field10 >> m_field14;
    ar >> hasAnimation;
    operator delete(m_buffer);
    m_buffer = NULL;
    m_bufferEnd = NULL;
    if (!hasAnimation) {
        return;
    }
    ar >> cursor;
    if (cursor >= ANIMATION_LENGTH)
        cursor = ANIMATION_LENGTH - 1;
    m_buffer = (BYTE*)operator new(ANIMATION_LENGTH);
    m_bufferEnd = m_buffer + cursor;
    for (i = 0; i < ANIMATION_LENGTH; i++)
        ar >> m_buffer[i];
}
