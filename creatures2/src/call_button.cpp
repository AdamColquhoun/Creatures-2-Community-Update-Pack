// CallButton: the members of the lift call button (see call_button.h for what it does in the game).
//
// Related files: call_button.h, lift.cpp (AddFloor, AddCall, IsAtFloor, and the Release on arrival),
// simple_object.cpp, macro.cpp.
//
// Technical notes: Creatures2.exe class CallButton. Class declaration: src/call_button.h.
// Expanded from IMPLEMENT_SERIAL(CallButton, SimpleObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated,
// not reconstructed as source: the scalar deleting destructor 0x0043d850 and the class's AFX_CLASSINIT.
#include <windows.h>
#include "call_button.h"

// RE_CLASS(CallButton)
// RE_HOOK(CreateObject, 0x00437550)
// RE_HOOK(GetRuntimeClass, 0x004375b0)
// RE_HOOK(~CallButton, 0x0043d870)
// RE_HOOK(Serialize, 0x004387a0)
// RE_HOOK(Init, 0x0043d820)
// RE_HOOK(Handle14, 0x0043d960)
// RE_HOOK(Handle18, 0x0043d9d0)
// RE_HOOK(Drop, 0x0043d8e0)
// RE_HOOK(SetFloor, 0x0043d910)
// RE_HOOK(Release, 0x0043d9e0)
// RE_HOOK(operator>>, 0x004375e0)
// Also here, installed by hand (overloaded constructors; the validation tools cannot name them): CallButton() 0x0043d830,
// CallButton(CGallery*, int, int, DWORD) 0x0043d880

// MFC run-time class plumbing: tells MFC that a CallButton is a kind of SimpleObject.
static CRuntimeClass* __stdcall CallButton_GetBaseClass()  // 0x00437710 (folded with SimpleObject::GetRuntimeClass)
{
    return RUNTIME_CLASS(SimpleObject);
}

const CRuntimeClass CallButton::classCallButton = {
    "CallButton", sizeof(CallButton), 0x80000002, &CallButton::CreateObject, &CallButton_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CallButton(RUNTIME_CLASS(CallButton));

// MFC factory: makes an empty call button for the loader to fill in.
// 0x00437550
CObject* __stdcall CallButton::CreateObject()
{
    return new CallButton;
}

// MFC run-time type information.
// 0x004375b0
CRuntimeClass* CallButton::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CallButton);
}

// Default constructor, used when a button is loaded from a saved world.
// LOGIC NOTE: m_lift is left uninitialised here; it is always filled in by Serialize straight afterwards.
// 0x0043d830
CallButton::CallButton()
{
    Init();
}

// Constructor used by the CAOS command NEW: CBTN. The button gets classifier family 2, genus 2 (which
// Lift::Kill relies on to find it) and belongs to the most recently created lift.
// LOGIC NOTE: g_newLift is used as-is. If no lift has been created yet it is NULL (see the ORIGINAL BUG at
// SetFloor); if the last lift has been killed, it is stale (see the ORIGINAL BUG at Lift::Kill).
// 0x0043d880
CallButton::CallButton(CGallery* gallery, int x, int y, DWORD plane)
    : SimpleObject(gallery, x, y, plane, 4, CClassifier(2, 2, 0, 0), 0, 0xff, 0xff, 1)
{
    Init();
    m_lift = g_newLift;
}

// Nothing to free: the base classes clean up.
// 0x0043d870
CallButton::~CallButton()
{
}

// Saves or loads the button: the base object, then a reference to its lift (MFC saves the lift object
// once and refers back to it after that) and the floor number.
// 0x004387a0
void CallButton::Serialize(CArchive& ar)
{
    SimpleObject::Serialize(ar);
    if (ar.IsLoading()) {
        ar >> m_lift >> m_floor;
        return;
    }
    ar.WriteObject(m_lift);
    ar << m_floor;
}

// Shared constructor body: the floor is unknown (0xff) until the lift has registered it.
// 0x0043d820
void CallButton::Init()
{
    m_floor = 0xff;
}

// The button is pressed (activate 1). message[0] is the presser's handle.
// - Already lit (m_value34 non-zero, a call is waiting): the presser gets stimulus 0 and nothing else happens.
// - The lift is already standing at this floor: nothing happens.
// - Otherwise: SimpleObject::Handle14 lights the button (runs the activate script), and the call is queued
//   with the lift.
// ORIGINAL QUIRK: a button whose lift has been killed (m_lift NULL) still lights up, but no call is queued
// and nothing will ever switch it off; later presses only give stimulus 0.
// 0x0043d960
void CallButton::Handle14(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from == NULL)
        return;
    if (m_value34 != 0) {
        ApplyStimulus(this, from, 0);
        return;
    }
    if (m_lift != NULL && m_lift->IsAtFloor(m_floor))
        return;
    SimpleObject::Handle14(message);
    if (m_lift != NULL)
        m_lift->AddCall(this);
}

// Activate 2 does exactly the same as activate 1, so either kind of press calls the lift.
// 0x0043d9d0
void CallButton::Handle18(void* message)
{
    Handle14(message);
}

// Called when the button is placed in the world: registers its floor (once), then the normal drop.
// RECONSTRUCTION NOTE: Slota4 is called before Slota0, matching the original's call order.
// 0x0043d8e0
void CallButton::Drop()
{
    int y = Slota4();
    int x = Slota0();
    SetFloor(x, y);
    Object::Drop();
}

// Registers the button's floor with its lift, measured at (x, y); a negative coordinate means "use the
// button's own position". Only the first call has an effect: once m_floor is known it is kept.
// ORIGINAL BUG: m_lift is not checked for NULL (Handle14 does check it), so a button with no lift and no
// floor yet crashes the game here.
// LOGIC NOTE: the floor number returned by AddFloor is stored in a byte; 0xff doubles as "unknown".
// 0x0043d910
void CallButton::SetFloor(int x, int y)
{
    if (x < 0) x = Slota0();
    if (y < 0) y = Slota4();
    if (m_floor == 0xff) m_floor = (BYTE)m_lift->AddFloor(x, y);
}

// Called by the lift when it arrives at this floor (or refuses the call): clear the lit state and run
// the deactivate script (event 0), which switches the light off.
// 0x0043d9e0
void CallButton::Release()
{
    m_value34 = 0;
    SendEvent(0, this, FALSE, 0, 0);
}

// Reads a CallButton reference from an archive (part of IMPLEMENT_SERIAL); used when loading a lift's queue.
// 0x004375e0 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, CallButton*& pOb)
{
    pOb = (CallButton*)ar.ReadObject(RUNTIME_CLASS(CallButton));
    return ar;
}
