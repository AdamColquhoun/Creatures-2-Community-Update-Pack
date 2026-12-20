// NornVerter.exe's copy of the Creatures2.exe lift call button: a SimpleObject that calls its lift to its floor. Members are in
// src/call_button.cpp; the DECLARE_SERIAL members are written out. Its fields lie 8 bytes later than in Creatures2.exe
// (0x254 bytes there); NornVerter.exe has only the default constructor and the destructor of it.
#pragma once
#include "simple_object.h"
#include "lift.h"

class CallButton : public SimpleObject {  // vtable 0x00416b38, CRuntimeClass 0x0041a990, size 0x25c
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040a330 new CallButton
    static const CRuntimeClass classCallButton;       // 0x0041a990 (schema 0x80000002; its _GetBaseClass, 0x0040a250,
                                                      // is folded with SimpleObject::GetRuntimeClass)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040a390

    Lift* m_lift;             // +0x254  the lift it calls
    BYTE m_floor;             // +0x258  its floor on the lift

    CallButton();                                     // 0x0040b590 SimpleObject() only
    virtual ~CallButton();                            // vtable +0x04 (scalar deleting 0x0040b5b0), 0x0040b5d0 empty
    virtual void Serialize(CArchive& ar);             // vtable +0x08, 0x0040b070 empty (folded)
};
VALIDATE_OFFSET(CallButton, m_lift, 0x254);
VALIDATE_OFFSET(CallButton, m_floor, 0x258);
VALIDATE_SIZE(CallButton, 0x25c);
