// Entity: one sprite in the world. A gallery of frames (from a sprite file), the frame shown, a position, a plane
// (drawing depth) and an optional frame animation. Objects own one (SimpleObject) or several (CompoundObject,
// creature limbs). Every entity registers itself in the global list g_entities on construction and removes itself
// when destroyed; the camera draws the entities in that list. Members are in src/entity.cpp; the DECLARE_SERIAL
// members are written out. Related: src/gallery.h, src/image.h.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "gallery.h"

extern CPtrArray g_entities;      // 0x00480590 all live entities (m_pData 0x00480594, m_nSize 0x00480598)
extern int g_defaultEntityField10;  // 0x004805a4 the world width; also the initial value of m_field10 (the name predates knowing that)
extern int g_defaultEntityField14;  // 0x0048050c the world height; also the initial value of m_field14

// A single sprite: what is drawn and where. 0x20 bytes.
class Entity : public CObject {  // vtable 0x00463cb8, CRuntimeClass 0x004715d0
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0041ccc0
    static const CRuntimeClass classEntity;           // 0x004715d0
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0041cd20

    CGallery* m_owner;      // +0x04  the gallery of the frames (written with WriteObject by Serialize)
    BYTE m_flag8;           // +0x08  the frame shown (an index into m_owner's frames, clamped to the last one)
    BYTE m_flag9;           // +0x09  the frame base the animation digits count from
    DWORD m_field0c;        // +0x0c  the plane (bit 31: never in view)
    int m_field10;          // +0x10  x (world, wrapped by WrapX)
    int m_field14;          // +0x14  y
    BYTE* m_buffer;         // +0x18  the animation text (99 bytes, NUL-terminated), freed by the destructor
    BYTE* m_bufferEnd;      // +0x1c  the animation cursor in m_buffer
    // 0x00412610 (emitted out of line in creature.obj) the plane's low word
    UINT GetPlane() { return m_field0c & 0xffff; }
    // (0x00417af0, emitted out of line in creature.obj; CPoint returned through the hidden pointer) the centre of the frame
    // shown: x + width / 2, y + height / 2
    CPoint GetFrameCentre()
    {
        CPoint centre;
        centre.x = m_owner->Image(m_flag8).m_dim10 / 2 + m_field10;
        centre.y = m_owner->Image(m_flag8).m_dim12 / 2 + m_field14;
        return centre;
    }

    Entity();                                         // 0x0041cf90
    Entity(DWORD plane, int x, int y, CGallery* gallery, BYTE frame);  // 0x0041d020 Register, then the fields (frame also the base)
    virtual ~Entity();                                // vtable +0x04 (scalar deleting 0x0041d000), body 0x0041d0a0
    virtual void Serialize(CArchive& ar);             // 0x0041d100, vtable +0x08
    void Register();                                  // 0x0041d4d0: adds this to g_entities
    void Unregister();                                // 0x0041d4f0: removes this from g_entities
    void SetPosition(int x, int y);                   // 0x0041d3b0 x wrapped by WrapX
    void MoveBy(int dx, int dy);                      // 0x0041d3e0 x wrapped by WrapX
    BOOL IsInView(RECT* view);                        // 0x0041d410 the frame overlaps the view (x relative to view->left, wrapped)
    void GetBound(RECT* rect);                        // 0x0041d520 x, y and the frame's size
    const char* SetAnimation(const char* text);       // 0x0041d590 "[digits]": copies them into m_buffer, returns the text 2 after ']'
    void StepAnimation();                             // 0x0041d5e0 next digit ('R' restarts): frame = base + digit
    void StepAnimationAndDirty();                     // 0x0041d610 the same with digits 0-9 / a-z, then the old and new bound are redrawn
    BOOL IsAnimationDone();                           // 0x0041d880 no text or at its end
    void SetFrameAndDirty(char frame);                // 0x0041d8a0 SetFrame, then the old and new bound are redrawn
    void SetFrame(char frame);                        // 0x0041d940 stops the animation; frame = base + frame
    void SetFrameBase(BYTE base);                     // 0x0041d960
    const char* LoadFrames(const char* text);         // 0x0041d6e0 locks the images of the frames "[digits]" names (base + digit), returns the text 2 after ']'
};
VALIDATE_SIZE(Entity, 0x20);
VALIDATE_OFFSET(Entity, m_owner, 0x04);
VALIDATE_OFFSET(Entity, m_flag8, 0x08);
VALIDATE_OFFSET(Entity, m_flag9, 0x09);
VALIDATE_OFFSET(Entity, m_field0c, 0x0c);
VALIDATE_OFFSET(Entity, m_field10, 0x10);
VALIDATE_OFFSET(Entity, m_field14, 0x14);
VALIDATE_OFFSET(Entity, m_buffer, 0x18);
VALIDATE_OFFSET(Entity, m_bufferEnd, 0x1c);
CArchive& __stdcall operator>>(CArchive& ar, Entity*& pOb);  // 0x0041cd50 ReadObject(RUNTIME_CLASS(Entity))
