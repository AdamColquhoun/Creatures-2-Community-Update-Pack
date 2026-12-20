// NornVerter.exe's copy of the Creatures2.exe compound bubble: a CompoundObject whose part 0's image shows up to ten text fields.
// Members are in src/compound_bubble.cpp; the DECLARE_SERIAL members are written out. Its fields lie 8 bytes later than
// in Creatures2.exe (0x448 bytes there); NornVerter.exe has only the constructor, destructor and Kill of it.
#pragma once
#include "compound_object.h"

extern DWORD g_compoundBubblePaper;  // 0x0041f59c the fields' background pixel (its low word)

class CompoundBubble : public CompoundObject {  // vtable 0x00416be0, CRuntimeClass 0x0041aa38, size 0x450
public:
    struct TextField {           // 0x1c bytes
        int x;                   // +0x00 the field on part 0's image
        int y;                   // +0x04
        int w;                   // +0x08 its width
        int h;                   // +0x0c its height
        CString text;            // +0x10
        BOOL used;               // +0x14
        WORD colour;             // +0x18 the ink pixel drawn now
        WORD target;             // +0x1a the ink pixel it fades to
        TextField();             // 0x0040bad0 all 0, the text empty, both colours the paper
        // the destructor is implicit (0x0040bb30: the text's ~CString)
    };

    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040a710 new CompoundBubble
    static const CRuntimeClass classCompoundBubble;   // 0x0041aa38 (schema 0x80000002; its _GetBaseClass is folded with
                                                      // CompoundObject::GetRuntimeClass, 0x0040a770)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040a780

    TextField m_fields[10];      // +0x334
    int m_listBase;              // +0x44c

    CompoundBubble();                                 // 0x0040ba70 CompoundObject(), the fields constructed
    // vtable +0x04 (scalar deleting 0x0040bb10), 0x0040bb40 empty (the fields destroyed, then ~CompoundObject)
    virtual ~CompoundBubble();
    virtual void Serialize(CArchive& ar);             // vtable +0x08, 0x0040b070 empty (folded)
    virtual void Kill();                              // vtable +0x14, 0x0040bba0 CompoundObject::Kill (folded with PointerTool's)
};
VALIDATE_OFFSET(CompoundBubble, m_fields, 0x334);
VALIDATE_OFFSET(CompoundBubble, m_listBase, 0x44c);
VALIDATE_SIZE(CompoundBubble, 0x450);
