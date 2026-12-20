// NornVerter.exe's copy of PointerTool, the player's hand from Creatures 2: a SimpleObject (one sprite) that follows
// the mouse, carries objects and speaks through a Bubble. NornVerter never shows a hand; the class is linked in with
// the Creatures 2 object code it ports, and only the constructor, destructor and Kill are present.
// Every field lies 8 bytes later than in Creatures2.exe (0x284 bytes there). Members are in src/pointer_tool.cpp; the
// DECLARE_SERIAL members are written out.
#pragma once
#include "simple_object.h"
#include "bubble.h"

extern unsigned char* g_doc;   // Creatures2.exe 0x00481e04 the SFCDoc (its int at +0xe4: a pointer drop keeps flag 0x10 when set)

// The player's hand (see the file header).
class PointerTool : public SimpleObject {  // vtable 0x00416b20, CRuntimeClass 0x0041a978, size 0x28c
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040a2a0 new PointerTool
    static const CRuntimeClass classPointerTool;      // 0x0041a978 (schema 0x80000002; its _GetBaseClass, 0x0040a250,
                                                      // is folded with SimpleObject::GetRuntimeClass)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040a300

    int m_value24c;           // +0x254  0 at first
    int m_tipX;               // +0x258  the tip's offset from the part's position (2 at first)
    int m_tipY;               // +0x25c
    Bubble* m_bubble;         // +0x260  the speech bubble, NULL at first
    char m_text[0x25];        // +0x264  the last thing said

    PointerTool();                                    // 0x0040b4c0 SimpleObject(), the tip (2, 2), no bubble
    virtual ~PointerTool();                           // vtable +0x04 (scalar deleting 0x0040b500), 0x0040b520 m_part deleted
    virtual void Serialize(CArchive& ar);             // vtable +0x08, 0x0040b070 empty (folded)
    virtual void Kill();                              // vtable +0x14, 0x0040bba0 SimpleObject::Kill (folded with CompoundBubble's)
};
VALIDATE_OFFSET(PointerTool, m_value24c, 0x254);
VALIDATE_OFFSET(PointerTool, m_tipX, 0x258);
VALIDATE_OFFSET(PointerTool, m_bubble, 0x260);
VALIDATE_OFFSET(PointerTool, m_text, 0x264);
VALIDATE_SIZE(PointerTool, 0x28c);
