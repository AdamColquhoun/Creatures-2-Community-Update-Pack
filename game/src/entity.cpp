// Entity: one sprite on screen. Every visible thing in the world (an object's picture, each part of a compound
// object, each limb of a creature) is drawn by an Entity: a gallery of frames, the frame shown, a position, a plane
// (drawing depth) and an optional frame animation. Every Entity puts itself in the global list g_entities when it is
// built and takes itself out when it is destroyed; the camera (ViewCamera::Update) draws the entities of that list that
// are in view. Class declaration: src/entity.h. Related: src/gallery.h, src/image.cpp (the frames),
// src/simple_object.cpp and src/compound_object.cpp (the objects that own entities).
//
// Technical notes:
// Expanded from IMPLEMENT_SERIAL(Entity, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer 0x0041cd40 (AFX_CLASSINIT -> AfxClassInit),
// 0x0041d000 scalar deleting destructor.
// Animation strings: the ANIM script command passes text such as "[0123R]". Each character is a frame number
// relative to the frame base (m_flag9); 'R' jumps back to the start of the string.
// g_defaultEntityField10 / g_defaultEntityField14 are the world's width and height (an entity built without a
// position starts at that point, outside the world); every x is wrapped round the world's width.
#include <windows.h>
#include "entity.h"
#include "object.h"
#include "image.h"

// RE_CLASS(Entity)
// RE_HOOK(CreateObject, 0x0041ccc0)
// RE_HOOK(GetRuntimeClass, 0x0041cd20)
// RE_HOOK(Entity, 0x0041cf90)
// RE_HOOK(~Entity, 0x0041d0a0)
// RE_HOOK(Serialize, 0x0041d100)
// RE_HOOK(SetPosition, 0x0041d3b0)
// RE_HOOK(MoveBy, 0x0041d3e0)
// RE_HOOK(IsInView, 0x0041d410)
// RE_HOOK(GetBound, 0x0041d520)
// RE_HOOK(SetAnimation, 0x0041d590)
// RE_HOOK(StepAnimation, 0x0041d5e0)
// RE_HOOK(StepAnimationAndDirty, 0x0041d610)
// RE_HOOK(IsAnimationDone, 0x0041d880)
// RE_HOOK(SetFrameAndDirty, 0x0041d8a0)
// RE_HOOK(SetFrame, 0x0041d940)
// RE_HOOK(SetFrameBase, 0x0041d960)
// RE_HOOK(LoadFrames, 0x0041d6e0)
// Also here, installed by hand (an overloaded constructor and a free operator; the validation tools cannot name them):
// Entity::Entity(DWORD, int, int, CGallery*, BYTE) 0x0041d020, operator>>(CArchive&, Entity*&) 0x0041cd50
// RE_HOOK(Register, 0x0041d4d0)
// RE_HOOK(Unregister, 0x0041d4f0)

// MFC run-time class plumbing (what IMPLEMENT_SERIAL would generate): lets saved worlds recreate entities by class name.
static CRuntimeClass* __stdcall Entity_GetBaseClass()
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass Entity::classEntity = {
    "Entity", sizeof(Entity), 1, &Entity::CreateObject, &Entity_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Entity(RUNTIME_CLASS(Entity));

// Factory used by MFC when an Entity is read back from a saved world.
// 0x0041ccc0
CObject* __stdcall Entity::CreateObject()
{
    return new Entity;
}

// The MFC run-time class of Entity.
// 0x0041cd20
CRuntimeClass* Entity::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Entity::classEntity;
}

// Default constructor (used when loading): an empty sprite at the world-size corner, registered in g_entities.
// 0x0041cf90
Entity::Entity()
{
    Register();
    m_field0c = 0;
    m_field10 = g_defaultEntityField10;
    m_field14 = g_defaultEntityField14;
    m_owner = NULL;
    m_flag8 = 0;
    m_flag9 = 0;
    m_bufferEnd = NULL;
    m_buffer = NULL;
}

// Frees the animation text and takes the sprite out of g_entities, so it is no longer drawn.
// 0x0041d0a0
Entity::~Entity()
{
    operator delete(m_buffer);
    Unregister();
}

// Appends this sprite to the global list of entities the camera draws.
// 0x0041d4d0
void Entity::Register()
{
    g_entities.SetAtGrow(g_entities.m_nSize, this);
}

// Removes this sprite from the global list (linear search; nothing happens if it is not there).
// 0x0041d4f0
void Entity::Unregister()
{
    int index = 0;
    if (0 < g_entities.m_nSize) {
        void** p = g_entities.m_pData;
        while ((Entity*)*p != this) {
            index = index + 1;
            p = p + 1;
            if (g_entities.m_nSize <= index) {
                return;
            }
        }
        g_entities.RemoveAt(index, 1);
    }
}

// Reads an Entity pointer from a saved world (MFC creates the object or reuses one already read).
// 0x0041cd50
CArchive& __stdcall operator>>(CArchive& ar, Entity*& pOb)
{
    pOb = (Entity*)ar.ReadObject(RUNTIME_CLASS(Entity));
    return ar;
}

// Builds a sprite at (x, y) on a plane, showing frame `frame` of the gallery; that frame is also the animation base.
// 0x0041d020
Entity::Entity(DWORD plane, int x, int y, CGallery* gallery, BYTE frame)
{
    Register();
    m_field0c = plane;
    m_field10 = x;
    m_owner = gallery;
    m_field14 = y;
    m_flag8 = frame;
    m_flag9 = frame;
    m_bufferEnd = NULL;
    m_buffer = NULL;
}

// Saves or loads the sprite: the gallery, frame, base, plane, position, then the animation text if there is one.
// 0x0041d100
void Entity::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar.WriteObject(m_owner);
        ar << m_flag8;
        ar << m_flag9;
        ar << m_field0c;
        ar << m_field10;
        ar << m_field14;
        if (m_buffer == NULL) {
            ar << (BYTE)0;
            return;
        }
        ar << (BYTE)1;
        // the animation cursor is saved as an offset, then all 99 bytes of the buffer
        ar << (BYTE)(m_bufferEnd - m_buffer);
        for (int i = 0; i < 99; i++)
            ar << m_buffer[i];
        return;
    }
    ar >> m_owner;
    ar >> m_flag8;
    ar >> m_flag9;
    ar >> m_field0c;
    ar >> m_field10;
    ar >> m_field14;
    BYTE flag;
    ar >> flag;
    if (flag == 0) {
        m_bufferEnd = NULL;
        m_buffer = NULL;
        return;
    }
    BYTE offset;
    ar >> offset;
    if (offset >= 99) {
        offset = 0;
    }
    if (m_buffer != NULL) {
        operator delete(m_buffer);
    }
    m_buffer = (BYTE*)operator new(99);
    m_bufferEnd = m_buffer + offset;
    for (int i = 0; i < 99; i++)
        ar >> m_buffer[i];
    m_buffer[98] = 0;
}

// Places the sprite at a world position (x wrapped round the world).
// 0x0041d3b0
void Entity::SetPosition(int x, int y)
{
    WrapX(&x);
    m_field10 = x;
    m_field14 = y;
}

// Moves the sprite by an offset (x wrapped round the world).
// 0x0041d3e0
void Entity::MoveBy(int dx, int dy)
{
    m_field10 += dx;
    WrapX(&m_field10);
    m_field14 += dy;
}

// Whether any of the sprite overlaps the view rectangle; used by the camera to pick what to draw.
// 0x0041d410
BOOL Entity::IsInView(RECT* view)
{
    // plane bit 31: the sprite is hidden (never drawn)
    if ((m_field0c & 0x80000000) != 0) {
        return FALSE;
    }
    // the distance from the view's left edge, taken the short way round the wrapping world (the global is the world width)
    int dx = m_field10 - view->left;
    if (g_defaultEntityField10 / 2 < dx) {
        dx = dx - g_defaultEntityField10;
    } else if (dx < -(g_defaultEntityField10 / 2)) {
        dx = dx + g_defaultEntityField10;
    }
    // the frame index is clamped to the gallery's last image (the same as CGallery::Image)
    UINT frame = (UINT)m_flag8;
    UINT clamped;
    if ((int)frame < m_owner->m_size) {
        clamped = frame;
    } else {
        clamped = m_owner->m_size - 1;
    }
    if (dx <= view->right - view->left && (int)m_field14 <= view->bottom &&
        -1 < (int)((UINT)m_owner->m_images[clamped].m_dim10 + dx)) {
        if (m_owner->m_size <= (int)frame) {
            frame = m_owner->m_size - 1;
        }
        if (view->top <= (int)((UINT)m_owner->m_images[frame].m_dim12 + m_field14)) {
            return TRUE;
        }
    }
    return FALSE;
}

// The sprite's rectangle in the world: its position and the size of the frame shown.
// 0x0041d520
void Entity::GetBound(RECT* rect)
{
    rect->left = m_field10;
    rect->top = m_field14;

    int frame = m_flag8;
    int count = m_owner->m_size;
    if (count <= frame) {
        frame = count - 1;
    }
    rect->right = m_owner->m_images[frame].m_dim10 + m_field10;

    frame = m_flag8;
    count = m_owner->m_size;
    if (count <= frame) {
        frame = count - 1;
    }
    rect->bottom = m_owner->m_images[frame].m_dim12 + m_field14;
}

// Starts a frame animation from script text "[digits]": copies the characters between the brackets into the
// 99-byte buffer and rewinds the cursor. Returns the text after "] " (the closing bracket and one separator).
// 0x0041d590
const char* Entity::SetAnimation(const char* text)
{
    if (m_buffer == NULL) {
        m_buffer = (BYTE*)operator new(99);
    }
    m_bufferEnd = m_buffer;
    if (text == NULL || *text == '\0') {
        *m_buffer = 0;
        return text;
    }
    const char* p = text + 1;
    BYTE* limit = m_buffer + 98;
    // FIXED (was ORIGINAL BUG): clamp written animation length to 98 bytes (leaving room for NUL) and
    // stop scanning at '\0' if the closing ']' is missing.
    while (*p != '\0' && *p != ']') {
        if (m_bufferEnd < limit) {
            *m_bufferEnd = (BYTE)*p;
            m_bufferEnd++;
        }
        p++;
    }
    *m_bufferEnd = 0;
    m_bufferEnd = m_buffer;
    if (*p == ']') {
        return p[1] != '\0' ? p + 2 : p + 1;
    }
    return p;
}

// Advances the animation by one frame without redrawing: 'R' loops back to the start; digits 0-9 and
// letters a-z select frames 0-35 relative to m_flag9. Does nothing at the end of the string.
// 0x0041d5e0
void Entity::StepAnimation()
{
    if (m_buffer != NULL && *m_bufferEnd != 0) {
        if (*m_bufferEnd == 'R') {
            m_bufferEnd = m_buffer;
            if (*m_bufferEnd == 0 || *m_bufferEnd == 'R') {
                return;
            }
        }
        // FIXED (was ORIGINAL QUIRK): decode letters a-z (frames 10-35) as in StepAnimationAndDirty,
        // and guard against an empty or all-'R' animation string.
        char c = (char)*m_bufferEnd;
        if (c < 'a') {
            m_flag8 = (BYTE)(m_flag9 + c - '0');
        } else {
            m_flag8 = (BYTE)(m_flag9 + c - 'a' + 10);
        }
        m_bufferEnd++;
    }
}

// Advances the animation by one frame and queues the old and new rectangles for redrawing. Digits 0-9 and
// letters a-z (frames 10-35) are understood here. Called every tick by the objects' UpdateSound.
// 0x0041d610
void Entity::StepAnimationAndDirty()
{
    if (m_buffer != NULL && *m_bufferEnd != 0) {
        if (*m_bufferEnd == 'R') {
            m_bufferEnd = m_buffer;
            if (*m_bufferEnd == 0 || *m_bufferEnd == 'R') {
                return;
            }
        }
        RECT before;
        GetBound(&before);
        char c = (char)*m_bufferEnd;
        if (c < 'a') {
            c = (char)(m_flag9 + c - '0');
        } else {
            c = (char)(m_flag9 + c - 'a' + 10);
        }
        m_bufferEnd++;
        m_flag8 = (BYTE)c;
        RECT after;
        GetBound(&after);
        RECT dirty = UnionWorldRect(&before, &after);
        g_mainView->m_camera->AddDirtyRect(&dirty);
    }
}

// TRUE when there is no animation or it has reached the end of its string (scripts can wait on this).
// 0x0041d880
BOOL Entity::IsAnimationDone()
{
    if (m_buffer == NULL || *m_bufferEnd == 0) {
        return TRUE;
    }
    return FALSE;
}

// Shows a fixed frame (relative to the base) and queues the old and new rectangles for redrawing.
// 0x0041d8a0
void Entity::SetFrameAndDirty(char frame)
{
    RECT before;
    GetBound(&before);
    SetFrame(frame);
    RECT after;
    GetBound(&after);
    RECT dirty = UnionWorldRect(&before, &after);
    g_mainView->m_camera->AddDirtyRect(&dirty);
}

// Stops any animation (empties the string) and shows frame base + frame. No redraw.
// 0x0041d940
void Entity::SetFrame(char frame)
{
    m_bufferEnd = m_buffer;
    if (m_buffer != NULL) {
        *m_buffer = 0;
    }
    m_flag8 = m_flag9 + frame;
}

// Sets the frame base that later frame numbers and animation digits count from (the BASE script command).
// 0x0041d960
void Entity::SetFrameBase(BYTE base)
{
    m_flag9 = base;
}

// Image cache helpers from src/image.cpp used by LoadFrames.
extern DWORD g_imageStamp;               // 0x00482c8c (src/image.cpp)
void __fastcall FreeImageMemory();       // 0x0045a950 (src/image.cpp)

// Preloads the frames an animation string names, so they are in memory before they are shown.
// 0x0041d6e0
const char* Entity::LoadFrames(const char* text)
{
    // "[digits]": the image of every frame named (base + digit, clamped to the last frame) is locked in memory
    // (CImage::Lock inlined); returns the text 2 after ']'
    if (text == NULL || *text == '\0') {
        return text;
    }
    const char* p = text + 1;
    while (*p != '\0' && *p != ']') {
        // FIXED (was ORIGINAL QUIRK): skip 'R' (repeat marker) and decode letters a-z as frames 10-35,
        // matching StepAnimation / StepAnimationAndDirty.
        if (*p == 'R') {
            p++;
            continue;
        }
        int frameOffset = (*p < 'a') ? (*p - '0') : (*p - 'a' + 10);
        CImage* image = &m_owner->Image(frameOffset + m_flag9);
        if (image->m_dim10 != 0 && image->m_dim12 != 0 && image->m_field14 != 0) {
            // marks the image as recently used (the cache frees the least recently used first)
            image->m_field18 = ++g_imageStamp;
            // flags & 3 == 0: the pixels are not in memory yet, so read them from the gallery file
            if ((image->m_flags & 3) == 0) {
                CFile* file = OpenGalleryFile(image->m_gallery->m_tag);
                if (file == NULL) {
                    ThrowLastError();
                } else {
                    file->Seek(image->m_field14, CFile::begin);
                    int count = image->m_dim10 * image->m_dim12;
                    // keep the cache below 0x400000 (4 M) pixels of 16 bits each
                    while ((UINT)(g_imagePixels + count) > 0x400000) {
                        FreeImageMemory();
                    }
                    image->m_data = operator new(image->m_dim10 * image->m_dim12 * 2);
                    while (image->m_data == NULL) {
                        FreeImageMemory();
                        image->m_data = operator new(image->m_dim10 * image->m_dim12 * 2);
                    }
                    g_imagePixels += count;
                    g_imageCount++;
                    if (ReadPixels(&image->m_data, file, image->m_dim10, image->m_dim12)) {
                        image->m_flags |= 1;
                    } else {
                        ThrowLastError();
                    }
                }
            }
        }
        p++;
    }
    if (*p == ']') {
        return p[1] != '\0' ? p + 2 : p + 1;
    }
    return p;
}
