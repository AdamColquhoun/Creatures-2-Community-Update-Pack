// Macro holder for Creatures2.exe: runs outside macro requests (from kit applets or the DDE link) on a private
// Macro, and reports a creature's brain cells. Class declaration: src/macro_holder.h.
// Expanded from IMPLEMENT_DYNCREATE(CMacroHolder, CObject) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00421bf0 scalar deleting destructor, the exception frames.
#include <windows.h>
#include "macro_holder.h"

// RE_CLASS(CMacroHolder)
// RE_HOOK(CreateObject, 0x00421ac0)
// RE_HOOK(GetRuntimeClass, 0x00421b20)
// RE_HOOK(CMacroHolder, 0x00421b30)
// RE_HOOK(~CMacroHolder, 0x00421c10)
// RE_HOOK(HandleMessage, 0x00421c60)
// RE_HOOK(HandleText, 0x00421c80)
// RE_HOOK(RunMessage, 0x00421ca0)
// RE_HOOK(FormatToMessage, 0x00421d20)
// RE_HOOK(ReturnTrue, 0x00421d60)
// RE_HOOK(RestartMacro, 0x00421d70)
// RE_HOOK(RunText, 0x00421d80)
// RE_HOOK(FormatToText, 0x00421e00)

// MFC run-time class plumbing: the base class is CObject.
static CRuntimeClass* __stdcall CMacroHolder_GetBaseClass()  // 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CMacroHolder::classCMacroHolder = {
    "CMacroHolder", sizeof(CMacroHolder), 0xFFFF, &CMacroHolder::CreateObject, &CMacroHolder_GetBaseClass, NULL};
// No AFX_CLASSINIT: IMPLEMENT_DYNCREATE registers nothing, and the original has no initialiser for it (one was
// removed for linking).

// MFC's dynamic creation: a holder with handler set 0.
// 0x00421ac0
CObject* __stdcall CMacroHolder::CreateObject()
{
    return new CMacroHolder(0);
}

// MFC run-time type information for CMacroHolder.
// 0x00421b20
CRuntimeClass* CMacroHolder::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CMacroHolder::classCMacroHolder;
}

// Creates the holder's macro (deleted only through Release) and fills the handler table. Index m_param picks a
// message handler from slots 0 .. 4 and a text handler from slots 5 .. 9: 0 restarts the macro, 1 runs the text,
// 2 formats the brain dump, 3 and 4 do nothing.
// 0x00421b30
CMacroHolder::CMacroHolder(DWORD param)
{
    m_param = param;
    m_macro = new Macro(0);
    m_handlers[0] = (void*)&CMacroHolder::RestartMacro;
    m_handlers[1] = (void*)&CMacroHolder::RunMessage;
    m_handlers[2] = (void*)&CMacroHolder::FormatToMessage;
    m_handlers[3] = (void*)&CMacroHolder::ReturnTrue;
    m_handlers[4] = (void*)&CMacroHolder::ReturnTrue;
    m_handlers[5] = (void*)&CMacroHolder::RestartMacro;
    m_handlers[6] = (void*)&CMacroHolder::RunText;
    m_handlers[7] = (void*)&CMacroHolder::FormatToText;
    m_handlers[8] = (void*)&CMacroHolder::ReturnTrue;
    m_handlers[9] = (void*)&CMacroHolder::ReturnTrue;
}

// Releases the owned macro.
// 0x00421c10
CMacroHolder::~CMacroHolder()
{
    if (m_macro != NULL) {
        m_macro->Release();
    }
}

// m_handlers holds the message handlers, then as many text handlers
static const int kHandlerSetSize = 5;

// Handles a request message with the chosen handler, after pointing the macro at the currently selected creature
// (g_macroTarget).
// LOGIC NOTE: m_param is not range checked; a value of 5 or more would call into the text handlers or past the table.
// ORIGINAL QUIRK: m_macro is used here without a NULL check, so the NULL checks inside the handlers can never matter.
// 0x00421c60
int CMacroHolder::HandleMessage(const MacroMessage* msg)
{
    m_macro->m_target = g_macroTarget;
    typedef int (__fastcall *HandlerFn)(CMacroHolder*, int, const MacroMessage*);
    return ((HandlerFn)m_handlers[m_param])(this, 0, msg);
}

// As HandleMessage, but the request is a plain text buffer.
// 0x00421c80
int CMacroHolder::HandleText(char* text)
{
    m_macro->m_target = g_macroTarget;
    typedef int (__fastcall *TextHandler)(CMacroHolder*, int, char*);
    return ((TextHandler)m_handlers[kHandlerSetSize + m_param])(this, 0, text);
}

// Runs the macro text of the message once. Any exception shows a warning box and returns 0.
// 0x00421ca0
int __fastcall CMacroHolder::RunMessage(CMacroHolder* self, int, const MacroMessage* msg)
{
    if (self->m_macro != NULL) {
        try {
            self->m_macro->Run(msg->m_text);  // the output is written back over the same buffer
            return 1;
        } catch (...) {  // 0x00421cf4
            AfxMessageBox("An exception was encountered during an externally invoked Macro command.\n"
                          " You are advised to exit Creatures now and restart it.\n", MB_ICONEXCLAMATION, 0);
        }
    }
    return 0;
}

// Writes the brain dump of the macro's target into the message buffer, with the mode and argument taken from the
// macro's first two variables (var0, var1).
// 0x00421d20
int __fastcall CMacroHolder::FormatToMessage(CMacroHolder* self, int, const MacroMessage* msg)
{
    char* out = msg->m_text;
    if (self->m_macro == NULL) {
        return 0;
    }
    // No check that the target exists or is a creature.
    MacroTargetBody* body = self->m_macro->m_field20c->m_body;
    // ORIGINAL QUIRK: Format returns the text length including the zero, never 0, so this always reports success
    return body->Format(out, self->m_macro->m_slots[0], self->m_macro->m_slots[1]) != 0;
}

// A handler that does nothing and reports success.
// 0x00421d60
int __fastcall CMacroHolder::ReturnTrue(CMacroHolder* self, int, void* arg)
{
    return 1;
}

// Restarts the macro from the beginning of its script (no NULL check on m_macro).
// 0x00421d70
int __fastcall CMacroHolder::RestartMacro(CMacroHolder* self, int, void* arg)
{
    self->m_macro->Restart();
    return 1;
}

// Runs the macro text in text once; text also receives the output. Exceptions as RunMessage.
// 0x00421d80
int __fastcall CMacroHolder::RunText(CMacroHolder* self, int, char* text)
{
    if (self->m_macro != NULL) {
        try {
            self->m_macro->Run(text);
            return 1;
        } catch (...) {  // 0x00421dd3
            // ORIGINAL QUIRK: "during a externally" (RunMessage's copy of the text says "an")
            AfxMessageBox("An exception was encountered during a externally invoked Macro command.\n"
                          " You are advised to exit Creatures now and restart it.\n", MB_ICONEXCLAMATION, 0);
        }
    }
    return 0;
}

// As FormatToMessage, writing into a plain text buffer.
// 0x00421e00
int __fastcall CMacroHolder::FormatToText(CMacroHolder* self, int, char* text)
{
    if (self->m_macro == NULL) {
        return 0;
    }
    MacroTargetBody* body = self->m_macro->m_field20c->m_body;
    // ORIGINAL QUIRK: Format returns the text length including the zero, never 0, so this always reports success
    return body->Format(text, self->m_macro->m_slots[0], self->m_macro->m_slots[1]) != 0;
}
