// Lift: the members of the Lift class (see lift.h).
//
// How a lift works in the game: a CAOS script creates the lift (NEW: LIFT), then creates its call
// buttons (NEW: CBTN), which attach themselves to the most recently created lift (g_newLift). Each
// button registers its floor with the lift. When a creature or the player presses a button, the call
// is queued here; once the lift is idle it heads for the nearest call, stops when its bottom edge
// reaches that floor, and switches the button off. The lift's scripts supply the actual movement
// speed; this code decides where to go and when it has arrived.
//
// Related files: lift.h, vehicle.cpp (the base movement), call_button.cpp, room.cpp (GetFloorY),
// map_data.cpp (RoomAt), macro.cpp (NEW: LIFT, NEW: CBTN, CBRG, CBRX).
//
// Technical notes: Creatures2.exe class Lift. Expanded from IMPLEMENT_SERIAL(Lift, Vehicle,
// VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated, not reconstructed as source: the scalar
// deleting destructor 0x0043ff80 (it calls an out-of-line copy of ~Vehicle, 0x0043ffa0, for the implicit
// ~Lift) and the class's AFX_CLASSINIT.
#include <windows.h>
#include "lift.h"
#include "call_button.h"
#include "map_data.h"
#include "room.h"

// RE_CLASS(Lift)
// RE_HOOK(CreateObject, 0x00437860)
// RE_HOOK(GetRuntimeClass, 0x004378d0)
// RE_HOOK(Serialize, 0x00438fb0)
// RE_HOOK(Init, 0x0043ff10)
// RE_HOOK(Handle14, 0x004402f0)
// RE_HOOK(Handle18, 0x00440370)
// RE_HOOK(Handle1c, 0x004403e0)
// RE_HOOK(Drop, 0x00440090)
// RE_HOOK(Kill, 0x0043ffd0)
// RE_HOOK(UpdateSound, 0x004401c0)
// RE_HOOK(Slotdc, 0x004402c0)
// RE_HOOK(AddFloor, 0x00440110)
// RE_HOOK(IsAtFloor, 0x00440550)
// RE_HOOK(AddCall, 0x00440410)
// RE_HOOK(ServeCalls, 0x00440440)
// RE_HOOK(operator>>, 0x00437900)
// Also here, installed by hand (overloaded constructors; the validation tools cannot name them): Lift() 0x0043ff60,
// Lift(CGallery*) 0x0043ffb0

// The lift created (or loaded) most recently; new call buttons attach to it.
Lift* g_newLift;

// MFC run-time class plumbing: tells MFC that a Lift is a kind of Vehicle.
static CRuntimeClass* __stdcall Lift_GetBaseClass()  // folded with Vehicle::GetRuntimeClass (0x004378c0)
{
    return RUNTIME_CLASS(Vehicle);
}

const CRuntimeClass Lift::classLift = {
    "Lift", sizeof(Lift), 0x80000002, &Lift::CreateObject, &Lift_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Lift(RUNTIME_CLASS(Lift));

// Default constructor, used when a lift is loaded from a saved world.
// 0x0043ff60
Lift::Lift()
{
    Init();
}

// Constructor used by the CAOS command NEW: LIFT.
// 0x0043ffb0
Lift::Lift(CGallery* gallery) : Vehicle(gallery)
{
    Init();
}

// MFC factory: makes an empty lift for the loader to fill in.
// 0x00437860
CObject* __stdcall Lift::CreateObject()
{
    return new Lift;
}

// MFC run-time type information.
// 0x004378d0
CRuntimeClass* Lift::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Lift::classLift;
}

// Saves or loads the lift: the vehicle data, then the floor table and the queued calls (each call is a
// reference to its CallButton object), then m_value378.
// LOGIC NOTE: m_value378 is always written, but only read back when the saved schema (m_value1e0, set by
// Object::Serialize) is 2; older saves leave it at 0 from Init.
// 0x00438fb0
void Lift::Serialize(CArchive& ar)
{
    Vehicle::Serialize(ar);
    if (ar.IsStoring()) {
        ar << m_floorCount;
        ar << m_currentFloor;
        ar << m_callIndex;
        ar << m_wait;
        for (int i = 0; i < 8; i++) {
            ar << m_floorY[i];
            ar.WriteObject(m_calls[i]);
        }
        ar << m_value378;
        return;
    }
    ar >> m_floorCount;
    ar >> m_currentFloor;
    ar >> m_callIndex;
    ar >> m_wait;
    for (int i = 0; i < 8; i++) {
        ar >> m_floorY[i];
        operator>>(ar, m_calls[i]);
    }
    if (m_value1e0 == 2) {
        ar >> m_value378;
    }
}

// Shared constructor body: no floors, no calls, and this lift becomes g_newLift.
// LOGIC NOTE: because the default constructor runs Init too, loading a world also updates g_newLift, so
// after a load it points at the last lift read from the file.
// 0x0043ff10
void Lift::Init()
{
    g_newLift = this;
    m_flags &= ~0xc0;  // clear 0x40 (room walls stop it) and 0x80 (may be in the update list)
    m_floorCount = 0;
    m_currentFloor = 0;
    m_value378 = 0;
    m_callIndex = -1;
    m_wait = 0;
    for (int i = 0; i < 8; i++) {
        m_calls[i] = NULL;
        m_floorY[i] = -1;
    }
}

// Activate 1 (message 0): go to the next floor number up, if the lift is idle, not locked and not
// already at the last floor. Runs the activate-1 script (event 1), which is expected to set the speed.
// Otherwise the sender gets stimulus 0.
// m_vars[0] appears to be a script-controlled lock (object variable 0): while it is non-zero the lift
// ignores requests.
// LOGIC NOTE: unlike Vehicle::Handle14, there is no hotspot permission check: anything may send the lift
// up. "Up" means the next floor number, which is only physically up if the buttons registered their
// floors from the bottom upwards.
// 0x004402f0
void Lift::Handle14(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from == NULL) {
        return;
    }
    if (m_value34 == 0 && m_vars[0] == 0 && m_currentFloor < m_floorCount - 1) {
        m_value34 = 1;
        m_currentFloor++;
        SyncPosition();
        SendEvent(1, from, FALSE, m[3], m[4]);
        return;
    }
    ApplyStimulus(this, from, 0);
}

// Activate 2 (message 1): go to the previous floor number, under the same conditions as Handle14, and
// run the activate-2 script (event 2).
// ORIGINAL QUIRK: the state is set to 1, not 2 as Vehicle::Handle18 would set it. Nothing in the lift
// distinguishes 1 from 2 (only "non-zero" matters), so this has no visible effect.
// 0x00440370
void Lift::Handle18(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from == NULL) return;
    if (m_value34 == 0 && m_vars[0] == 0 && m_currentFloor > 0) {
        m_value34 = 1;
        m_currentFloor--;
        SyncPosition();
        SendEvent(2, from, FALSE, m[3], m[4]);
        return;
    }
    ApplyStimulus(this, from, 0);
}

// Deactivate (message 2): a lift ignores stop requests, so it cannot be halted between floors. A creature
// that tries is given stimulus 0; any other sender is ignored.
// 0x004403e0
void Lift::Handle1c(void* message)
{
    const DWORD handle = *static_cast<const DWORD*>(message);
    Object* creature = Object::FindByHandle(handle);
    if (creature != nullptr && HIBYTE(creature->m_classifier.m_ids) == 4) {
        ApplyStimulus(this, creature, 0);
    }
}

// When the lift is dropped (placed in the world), its bottom edge is lined up with the floor of the
// room at its centre, then the normal drop handling runs.
// 0x00440090
void Lift::Drop()
{
    RECT bound;
    GetBound(&bound);
    CRoom* room = g_map->RoomAt((bound.left + bound.right) / 2, (bound.top + bound.bottom) / 2);
    if (room != NULL) {
        Slot78(bound.left, room->GetRect()->bottom - (bound.bottom - bound.top));
    }
    Object::Drop();
}

// Kills the lift. First every live call button that belongs to it is told to forget it, so the buttons
// do not call a dead lift; then the ordinary Object::Kill runs.
// RECONSTRUCTION NOTE: this is g_objects.GetNextAssoc (MFC CMap iteration) inlined and written out step
// by step, because the original compiler expanded it in place. pos starts as BEFORE_START_POSITION
// ((Assoc*)-1) when the map is not empty, and each pass finds the next association by following the
// chain, then scanning the following hash buckets.
// ORIGINAL BUG: g_newLift is not cleared. If this was the last lift created, call buttons made afterwards
// still attach to it, and pressing them or registering their floor uses a dead (and, after the sweep
// in Object::DeleteKilled, deleted) lift.
// LOGIC NOTE: only the buttons' links to the lift are cleared here. The reverse case (a killed button
// still held in the lift's m_calls) is not handled anywhere: see the ORIGINAL BUG at UpdateSound.
// LOGIC NOTE: any object with classifier family 2, genus 2 is assumed to be a CallButton. A scripted
// object of another class with that classifier would have bytes at +0x24c read and possibly cleared.
// 0x0043ffd0
void Lift::Kill()
{
    typedef CObjectMap::CAssoc Assoc;
    Assoc* pos = (Assoc*)-(int)(g_objects.m_nCount != 0);  // -1 (BEFORE_START_POSITION) or NULL
    while (pos != NULL) {
        Object* object;
        do {
            Assoc* assoc = pos;
            UINT bucket;
            if (pos == (Assoc*)-1) {
                // First call: find the first non-empty hash bucket.
                bucket = 0;
                if (g_objects.m_nHashTableSize != 0) {
                    Assoc** slot = g_objects.m_pHashTable;
                    do {
                        assoc = *slot;
                        if (assoc != NULL) break;
                        bucket++;
                        slot++;
                    } while (bucket < g_objects.m_nHashTableSize);
                }
            }
            // Work out the following association: the next in this chain, else the next non-empty bucket.
            pos = assoc->pNext;
            if (pos == NULL) {
                bucket = assoc->nHashValue + 1;
                if (bucket < g_objects.m_nHashTableSize) {
                    Assoc** slot = g_objects.m_pHashTable + bucket;
                    do {
                        pos = *slot;
                        if (pos != NULL) break;
                        bucket++;
                        slot++;
                    } while (bucket < g_objects.m_nHashTableSize);
                }
            }
            object = assoc->value;
            if (object == NULL) goto done;
        } while (object->m_killed != 0 && pos != NULL);  // skip dead objects
        if (object->m_killed != 0) break;
        if (object->m_classifier.m_ids == 0x202 &&  // family 2, genus 2: a call button
            static_cast<CallButton*>(object)->m_lift == this) {
            static_cast<CallButton*>(object)->m_lift = NULL;
        }
    }
done:
    Object::Kill();
}

// The lift's per-tick update. While it is moving, it checks whether its bottom edge has reached the
// target floor. If so it is snapped exactly onto the floor, stopped (running the deactivate script), the
// call it was serving is cleared and the button's light switched off, and a one-tick wait is set before
// the next call is served (Slotdc). Then the normal vehicle movement runs.
// LOGIC NOTE: arrival is tested as y / step == target / step, where step is the vertical speed in whole
// pixels (at least 1). The lift moves about step pixels per tick, so it lands in the target's step-sized
// band on some tick even though it may never hit the exact pixel; Slot78 then snaps it into place.
// ORIGINAL BUG: m_calls[m_callIndex] may point to a call button that has since been killed. Lift::Kill
// clears buttons' links to the lift, but nothing clears the lift's links to a killed button, and the
// button can be deleted by the sweep (it does not count as referenced). Release is then called on freed
// memory when the lift arrives.
// 0x004401c0
void Lift::UpdateSound()
{
    if (m_value34 != 0) {
        RECT bound;
        GetBound(&bound);
        int y;
        if (m_value378 != 0) {
            y = Slota4() + m_area.bottom;  // the bottom of the carrying area
        } else {
            y = bound.bottom;              // the bottom of the lift's bounding box
        }
        int step = m_speedY >> 8;
        if (step == 0) {
            step = 1;
        }
        int target = m_floorY[m_currentFloor];
        if (y / step == target / step) {
            int newY;
            if (m_value378 != 0) {
                newY = (m_area.top - m_area.bottom) + target;
            } else {
                newY = (target - bound.bottom) + bound.top;  // the top that puts the bottom on the floor
            }
            Slot78(Slota0(), newY);
            Stop();
            if (m_callIndex != -1) {
                m_calls[m_callIndex]->Release();
                m_calls[m_callIndex] = NULL;
                m_callIndex = -1;
            }
            m_wait = 1;
        }
    }
    Vehicle::UpdateSound();
}

// Called once per tick for active objects (see the loop in sfc_doc.cpp). Counts down the pause after
// arriving at a floor; once that is over, an idle and unlocked lift looks for the next call.
// 0x004402c0
void Lift::Slotdc()
{
    const BYTE wait = m_wait;
    if (wait != 0) {
        m_wait = static_cast<BYTE>(wait - 1);
        return;
    }

    if (m_value34 == 0 && m_vars[0] == 0) {
        ServeCalls();
    }
}

// Registers a new floor: the floor level of the room containing (x, y), one pixel above the ground. If
// the lift itself is in that room, this becomes its current floor. Returns the new floor's number, which
// the call button keeps. Called by CallButton::SetFloor.
// LOGIC NOTE: when no room contains (x, y), the floor number is still used up but its y stays -1, so
// the lift can never arrive there.
// 0x00440110
int Lift::AddFloor(int x, int y)
{
    RECT bound;
    GetBound(&bound);
    CRoom* room = g_map->RoomAt(x, y);
    if (room != NULL) {
        // ORIGINAL BUG: no bound check on m_floorCount: a 9th floor writes m_floorY[8], which is m_floorCount itself
        // (the count becomes the floor's y; the 9th button is then given that y as its floor number, and the next
        // floor added is written that many ints past m_floorY, far outside the object).
        m_floorY[m_floorCount] = room->GetFloorY(x, y, NULL, NULL) - 1;
        if (room == g_map->RoomAt((bound.left + bound.right) / 2, (bound.top + bound.bottom) / 2)) {
            m_currentFloor = m_floorCount;
        }
    }
    return m_floorCount++;
}

// TRUE when the lift is standing still at the given floor. Used by a call button to ignore presses when
// the lift is already there.
// 0x00440550
BOOL Lift::IsAtFloor(int floor)
{
    if (m_value34 == 1 || m_value34 == 2 || m_currentFloor != floor) {
        return FALSE;
    }
    return TRUE;
}

// Queues a call from a button in the first free slot. If all eight slots are full the call is refused
// and the button's light is switched straight off again.
// LOGIC NOTE: the same button can be queued more than once only if it is pressed again while lit, which
// CallButton::Handle14 prevents.
// 0x00440410
void Lift::AddCall(CallButton* button)
{
    for (int i = 0; i < 8; i++) {
        if (m_calls[i] == NULL) {
            m_calls[i] = button;
            return;
        }
    }
    button->Release();
}

// Chooses the queued call whose floor is nearest the current floor (by floor number; the first found
// wins a tie) and starts the lift towards it. It sends the start message to itself through the Vehicle
// handlers, so the lift runs its activate-1 script to go to a higher floor number and its activate-2
// script otherwise.
// ORIGINAL BUG: only the first 4 of the 8 queue slots are examined, but AddCall fills all 8. A call that
// lands in slots 4-7 (when 4 or more calls are already waiting) is never served: its button stays lit
// for ever and ignores further presses (the queue, slot included, is also saved with the world).
// ORIGINAL QUIRK: a call for the floor the lift is already at (possible when two buttons share a floor,
// or a call is queued while the lift is moving) has distance 0; the lift is then "started" downwards
// (Vehicle::Handle18, event 2) and, already being at its floor, stops again on its next update.
// 0x00440440
void Lift::ServeCalls()
{
    m_callIndex = -1;
    int best = 999;
    for (int i = 0; i < 4; i++) {
        if (m_calls[i] != NULL) {
            int distance = abs((int)(UINT)m_calls[i]->m_floor - m_currentFloor);
            if (distance < best) {
                m_callIndex = i;
                best = distance;
            }
        }
    }
    if (m_callIndex != -1) {
        int from = m_currentFloor;
        m_currentFloor = (UINT)m_calls[m_callIndex]->m_floor;
        // Build a message from the lift to itself: [0] sender handle, [1] receiver handle, [2] message
        // number, [3] / [4] script parameters, [5] appears to be unused here.
        DWORD message[6];
        message[0] = m_handle;
        message[1] = m_handle;
        message[3] = 0;
        message[4] = 0;
        message[5] = 0;
        if (from < m_currentFloor) {
            message[2] = 0;
            Vehicle::Handle14(message);
            return;
        }
        message[2] = 1;
        Vehicle::Handle18(message);
    }
}

// Reads a Lift reference from an archive (part of IMPLEMENT_SERIAL); used when loading call buttons.
// 0x00437900 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, Lift*& pOb)
{
    pOb = (Lift*)ar.ReadObject(RUNTIME_CLASS(Lift));
    return ar;
}
