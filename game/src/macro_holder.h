// Macro holder for Creatures2.exe: a small MFC object (0x38 bytes) that owns one Macro and lets code outside the
// game (a kit applet or the DDE link) run a line of CAOS macro text, or ask for a dump of a creature's brain cells.
// It is created by name through MFC's DECLARE_DYNCREATE. Calls go through a table of five handler pairs (ten code
// pointers) picked by m_param. Members are in src/macro_holder.cpp; the DECLARE_DYNCREATE members are written out.
// Related: src/macro.h (the interpreter).
#pragma once
#include "mfc_app.h"
#include "macro.h"
#include "layout_check.h"

// The request handed to HandleMessage. Only the text pointer is read here; the two words before it are unknown.
struct MacroMessage {  // a command message (only the text pointer is used here)
    DWORD m_pad0[2];
    char* m_text;      // +0x08  // macro source in, or the output buffer for the format handlers
};
VALIDATE_OFFSET(MacroMessage, m_text, 0x08);

// Stand-in type for the object at MacroTarget::m_body; it appears to be the creature's brain (CBrain).
class MacroTargetBody {  // the object a macro target points at (m_body, +0x4420)
public:
    // 0x00409d10 (CBrain::DumpCells, brain.cpp): writes the macro slots' cell text into out and returns its length
    // including the terminating zero, so never 0 (declared only)
    int Format(char* out, int mode, int arg);
};

// Owns one Macro and runs outside requests on it through the handler table.
class CMacroHolder : public CObject {  // vtable 0x0046416c, CRuntimeClass 0x00464150
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();          // 0x00421ac0
    static const CRuntimeClass classCMacroHolder;      // 0x00464150 (schema 0xffff; its _GetBaseClass, 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00421b20

    DWORD m_field04;      // +0x04  not set by the constructor  // purpose unknown
    Macro* m_macro;       // +0x08  owned
    DWORD m_param;        // +0x0c  the constructor argument  // which handler of each set is used (0 .. 4)
    void* m_handlers[10]; // +0x10  five handler pairs: code addresses of the static members below

    explicit CMacroHolder(DWORD param);                // 0x00421b30
    virtual ~CMacroHolder();                           // vtable +0x04 (scalar deleting 0x00421bf0), body 0x00421c10

    // the two handler sets: m_handlers[m_param] takes a message, m_handlers[5 + m_param] a text buffer
    int HandleMessage(const MacroMessage* msg);        // 0x00421c60
    int HandleText(char* text);                        // 0x00421c80

    // handlers: thiscall on the holder with one stack argument (written as __fastcall with an unused edx)
    static int __fastcall RunMessage(CMacroHolder* self, int, const MacroMessage* msg);  // 0x00421ca0
    static int __fastcall FormatToMessage(CMacroHolder* self, int, const MacroMessage* msg);  // 0x00421d20
    static int __fastcall ReturnTrue(CMacroHolder* self, int, void* arg);                 // 0x00421d60
    static int __fastcall RestartMacro(CMacroHolder* self, int, void* arg);               // 0x00421d70
    static int __fastcall RunText(CMacroHolder* self, int, char* text);                   // 0x00421d80
    static int __fastcall FormatToText(CMacroHolder* self, int, char* text);              // 0x00421e00
};
VALIDATE_SIZE(CMacroHolder, 0x38);
VALIDATE_OFFSET(CMacroHolder, m_field04, 0x04);
VALIDATE_OFFSET(CMacroHolder, m_macro, 0x08);
VALIDATE_OFFSET(CMacroHolder, m_param, 0x0c);
VALIDATE_OFFSET(CMacroHolder, m_handlers, 0x10);
