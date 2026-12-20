// NornVerter.exe's copy of the Creatures2.exe speech bubble: a SimpleObject next to the object that speaks. Members are in
// src/bubble.cpp; the DECLARE_SERIAL members are written out. Its fields lie 8 bytes later than in Creatures2.exe, and
// Creatures2.exe's last field (m_drawn, +0x284) does not exist: 0x28c bytes against Creatures2.exe's 0x288.
#pragma once
#include "simple_object.h"

class Bubble : public SimpleObject {  // vtable 0x00416b50, CRuntimeClass 0x0041a9a8, size 0x28c
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040a3c0 new Bubble
    static const CRuntimeClass classBubble;           // 0x0041a9a8 (schema 0x80000002; its _GetBaseClass, 0x0040a250,
                                                      // is folded with SimpleObject::GetRuntimeClass)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040a420

    BYTE m_duration;          // +0x254  ticks left
    char m_text[0x25];        // +0x255
    DWORD m_speaker;          // +0x27c  the speaking object's handle
    BYTE m_left;              // +0x280  the speaker is on the left half of the view
    BYTE m_typing;            // +0x281  the text is being typed
    int m_size;               // +0x284  the frame by the text's length
    int m_centred;            // +0x288  in the middle of the view instead of next to the speaker

    Bubble();                                         // 0x0040b610 SimpleObject(), Init
    virtual ~Bubble();                                // vtable +0x04 (scalar deleting 0x0040b630), 0x0040b650 empty
    virtual void Serialize(CArchive& ar);             // vtable +0x08, 0x0040b070 empty (folded)
    void Init();                                      // 0x0040b5e0 speaker, duration, side, size and centring 0
};
VALIDATE_OFFSET(Bubble, m_duration, 0x254);
VALIDATE_OFFSET(Bubble, m_speaker, 0x27c);
VALIDATE_OFFSET(Bubble, m_left, 0x280);
VALIDATE_OFFSET(Bubble, m_size, 0x284);
VALIDATE_OFFSET(Bubble, m_centred, 0x288);
VALIDATE_SIZE(Bubble, 0x28c);
