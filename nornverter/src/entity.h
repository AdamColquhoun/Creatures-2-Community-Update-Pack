// NornVerter.exe's copy of the Creatures2.exe entity: one animated sprite (a gallery, a frame, a plane and a position),
// the base of the body parts. In Creatures2.exe every entity registers itself in the global entity list on construction
// and removes itself when destroyed; NornVerter.exe keeps no list (see Register below). Members are in src/entity.cpp; the DECLARE_SERIAL members are
// written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "gallery.h"

extern CPtrArray g_entities;      // Creatures2.exe 0x00480590 all live entities (m_pData Creatures2.exe 0x00480594, m_nSize Creatures2.exe 0x00480598)
extern int g_defaultEntityField10;  // Creatures2.exe 0x004805a4 initial value of m_field10
extern int g_defaultEntityField14;  // Creatures2.exe 0x0048050c initial value of m_field14

class Entity : public CObject {  // vtable 0x0041660c, CRuntimeClass 0x0041a720
public:
    // the animation buffer's size: 0x20 bytes in NornVerter.exe (Creatures2.exe 99), saved in full by Serialize
    enum { ANIMATION_LENGTH = 0x20 };
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00407200
    static const CRuntimeClass classEntity;           // 0x0041a720
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x004072e0

    CGallery* m_owner;      // +0x04  the gallery of the frames (written with WriteObject by Serialize)
    BYTE m_flag8;           // +0x08  the frame shown (an index into m_owner's frames, clamped to the last one)
    BYTE m_flag9;           // +0x09  the frame base the animation digits count from
    DWORD m_field0c;        // +0x0c  the plane (bit 31: never in view)
    int m_field10;          // +0x10  x (world, wrapped by WrapX)
    int m_field14;          // +0x14  y
    BYTE* m_buffer;         // +0x18  the animation text (ANIMATION_LENGTH bytes, NUL-terminated), freed by the destructor
    BYTE* m_bufferEnd;      // +0x1c  the animation cursor in m_buffer
    // Creatures2.exe 0x00412610 (emitted out of line in creature.obj) the plane's low word
    UINT GetPlane() { return m_field0c & 0xffff; }
    // (Creatures2.exe 0x00417af0, emitted out of line in creature.obj; CPoint returned through the hidden pointer) the centre of the frame
    // shown: x + width / 2, y + height / 2
    CPoint GetFrameCentre()
    {
        CPoint centre;
        centre.x = m_owner->Image(m_flag8).m_dim10 / 2 + m_field10;
        centre.y = m_owner->Image(m_flag8).m_dim12 / 2 + m_field14;
        return centre;
    }

    // 0x004074b0 Register (empty in NornVerter.exe), the fields cleared; unlike Creatures2.exe the position (m_field10 /
    // m_field14) is left alone
    Entity();
    Entity(DWORD plane, int x, int y, CGallery* gallery, BYTE frame);  // Creatures2.exe 0x0041d020 Register, then the fields (frame also the base)
    virtual ~Entity();                                // vtable +0x04 (scalar deleting Creatures2.exe 0x0041d000), body 0x00407530
    // 0x00407590, vtable +0x08: the gallery, frame, frame base, plane, position and the animation (a flag, the cursor's
    // offset and the whole buffer)
    virtual void Serialize(CArchive& ar);
    // NornVerter.exe keeps no entity list: Register and Unregister are both the empty function 0x0040b990 (folded with
    // Lift::Kill); Creatures2.exe 0x0041d4d0 / 0x0041d4f0 add this to / remove it from g_entities
    void Register();    // 0x0040b990 (empty in NornVerter.exe: the constructor 0x004074da calls Lift::Kill's folded `ret`)
    void Unregister();  // 0x0040b990 (likewise: the destructor 0x00407569)
    void SetPosition(int x, int y);                   // Creatures2.exe 0x0041d3b0 x wrapped by WrapX
    void MoveBy(int dx, int dy);                      // Creatures2.exe 0x0041d3e0 x wrapped by WrapX
    BOOL IsInView(RECT* view);                        // Creatures2.exe 0x0041d410 the frame overlaps the view (x relative to view->left, wrapped)
    void GetBound(RECT* rect);                        // Creatures2.exe 0x0041d520 x, y and the frame's size
    const char* SetAnimation(const char* text);       // Creatures2.exe 0x0041d590 "[digits]": copies them into m_buffer, returns the text 2 after ']'
    void StepAnimation();                             // Creatures2.exe 0x0041d5e0 next digit ('R' restarts): frame = base + digit
    void StepAnimationAndDirty();                     // Creatures2.exe 0x0041d610 the same with digits 0-9 / a-z, then the old and new bound are redrawn
    BOOL IsAnimationDone();                           // Creatures2.exe 0x0041d880 no text or at its end
    void SetFrameAndDirty(char frame);                // Creatures2.exe 0x0041d8a0 SetFrame, then the old and new bound are redrawn
    void SetFrame(char frame);                        // Creatures2.exe 0x0041d940 stops the animation; frame = base + frame
    void SetFrameBase(BYTE base);                     // Creatures2.exe 0x0041d960
    const char* LoadFrames(const char* text);         // Creatures2.exe 0x0041d6e0 locks the images of the frames "[digits]" names (base + digit), returns the text 2 after ']'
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
CArchive& __stdcall operator>>(CArchive& ar, Entity*& pOb);  // Creatures2.exe 0x0041cd50 ReadObject(RUNTIME_CLASS(Entity))
