// Vehicle: a scripted object that drives itself and carries passengers.
//
// This file holds the members of Vehicle (see vehicle.h): starting and stopping in response to the
// activate / deactivate messages, the per-tick movement with wall bumping, moving passengers along with
// the vehicle, and the CAOS GPAS / DPAS commands that ask creatures to get on and off. Lift (lift.cpp)
// derives from Vehicle.
//
// Related files: vehicle.h, lift.cpp, compound_object.cpp, macro.cpp (the CAOS commands NEW: VHCL,
// GPAS, DPAS / DPS2 and the velocity get / set), creature.cpp.
//
// Technical notes: Creatures2.exe class Vehicle. Expanded from IMPLEMENT_SERIAL(Vehicle, CompoundObject,
// VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated, not reconstructed as source: the scalar
// deleting destructor 0x0043f720 and the class's AFX_CLASSINIT 0x00437840.
#include <windows.h>
#include "vehicle.h"
#include "creature.h"
#include "world_geometry.h"

// RE_CLASS(Vehicle)
// RE_HOOK(CreateObject, 0x004377e0)
// RE_HOOK(GetRuntimeClass, 0x004378c0)
// RE_HOOK(~Vehicle, 0x0043f760)
// RE_HOOK(Serialize, 0x00438dc0)
// RE_HOOK(Init, 0x0043f6b0)
// RE_HOOK(Handle14, 0x0043fb50)
// RE_HOOK(Handle18, 0x0043fbe0)
// RE_HOOK(Handle1c, 0x0043fc70)
// RE_HOOK(Drop, 0x0043f770)
// RE_HOOK(Slot6c, 0x0043fd20)
// RE_HOOK(Slot70, 0x0043fdf0)
// RE_HOOK(UpdateSound, 0x0043f940)
// RE_HOOK(SyncPosition, 0x0043f790)
// RE_HOOK(Stop, 0x0043fce0)
// RE_HOOK(PickUpCreatures, 0x0043f870)
// RE_HOOK(DropCreatures, 0x0043f8f0)
// Also here, installed by hand (overloaded constructors; the validation tools cannot name them): Vehicle() 0x0043f700,
// Vehicle(CGallery*) 0x0043f740; and the two members the callers reach through an Object* (declared on Object):
// Object::GetCompoundBound 0x0043f7c0 and Object::GetCompoundPlane 0x0043f830

// MFC run-time class plumbing: tells MFC that a Vehicle is a kind of CompoundObject.
static CRuntimeClass* __stdcall Vehicle_GetBaseClass()  // 0x00437a10 (folded with CompoundObject::GetRuntimeClass)
{
    return RUNTIME_CLASS(CompoundObject);
}

const CRuntimeClass Vehicle::classVehicle = {
    "Vehicle", sizeof(Vehicle), 0x80000002, &Vehicle::CreateObject, &Vehicle_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Vehicle(RUNTIME_CLASS(Vehicle));

// Default constructor, used when a vehicle is loaded from a saved world.
// 0x0043f700
Vehicle::Vehicle()
{
    Init();
}

// Constructor used by the CAOS command that creates a new vehicle with the given sprite gallery.
// 0x0043f740
Vehicle::Vehicle(CGallery* gallery) : CompoundObject(gallery)
{
    Init();
}

// MFC factory: makes an empty vehicle for the loader to fill in.
// 0x004377e0
CObject* __stdcall Vehicle::CreateObject()
{
    return new Vehicle;
}

// MFC run-time type information.
// 0x004378c0
CRuntimeClass* Vehicle::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Vehicle::classVehicle;
}

// Nothing to free: the base classes clean up the parts.
// 0x0043f760
Vehicle::~Vehicle()
{
}

// Saves or loads the vehicle: the compound object first, then speed, fine position, carrying area and
// bump flags (24 + 16 bytes).
// RECONSTRUCTION NOTE: the int transfers are MFC's inline CArchive operator<< / operator>> expanded by hand,
// which is how the original compiler laid them out.
// 0x00438dc0
void Vehicle::Serialize(CArchive& ar)
{
    CompoundObject::Serialize(ar);
    if (ar.IsLoading()) {
        if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 4);
        }
        m_speedX = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 4);
        }
        m_speedY = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 4);
        }
        m_posX = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 4);
        }
        m_posY = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        ar.Read(&m_area, sizeof(RECT));

        if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 4);
        }
        m_bumps = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;
        return;
    }

    int value = m_speedX;
    if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
        ar.Flush();
    }
    *(int*)ar.m_lpBufCur = value;
    ar.m_lpBufCur += 4;

    value = m_speedY;
    if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
        ar.Flush();
    }
    *(int*)ar.m_lpBufCur = value;
    ar.m_lpBufCur += 4;

    value = m_posX;
    if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
        ar.Flush();
    }
    *(int*)ar.m_lpBufCur = value;
    ar.m_lpBufCur += 4;

    value = m_posY;
    if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
        ar.Flush();
    }
    *(int*)ar.m_lpBufCur = value;
    ar.m_lpBufCur += 4;

    ar.Write(&m_area, sizeof(RECT));

    value = m_bumps;
    if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
        ar.Flush();
    }
    *(int*)ar.m_lpBufCur = value;
    ar.m_lpBufCur += 4;
}

// Shared constructor body: a stationary vehicle with an empty carrying area.
// 0x0043f6b0
void Vehicle::Init()
{
    m_speedX = 0;
    m_speedY = 0;
    m_posX = 0;
    m_posY = 0;
    m_bumps = 0;
    m_area.left = 0;
    m_area.top = 0;
    m_area.right = 0;
    m_area.bottom = 0;
    m_flags |= 8;  // flag 8: this object carries others (see the carrier test in object.h)
}

// Activate 1 (message 0): start the vehicle in state 1 and run its activate-1 script (event 1).
// Anything that is not a creature may always start it. A creature may only do so if one of the six
// "functions" (clickable hotspots) is bound to message 0 and allows creatures (flag 1). A refused or
// pointless request (already in state 1) is answered with stimulus 0 to the sender.
// message[0] is the sender's handle; message[3] / message[4] are passed to the script as parameters.
// RECONSTRUCTION NOTE: the gotos follow the branch layout of the original code.
// 0x0043fb50
void Vehicle::Handle14(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from != NULL) {
        if (m_value34 != 1) {  // m_value34: 0 stopped, 1 / 2 started by activate 1 / 2
            if (HIBYTE(from->m_classifier.m_ids) != 4) {  // family 4 is creatures
                goto start;
            }
            int i = 0;
            do {
                if (m_functionHotspot[i] != -1) {
                    if (m_functionMessage[i] == 0) {
                        if ((m_functionFlags[i] & 1) != 0) {
                            goto start;
                        }
                    }
                }
                i++;
            } while (i < 6);
        }
        ApplyStimulus(this, from, 0);
    }
    return;

start:
    m_value34 = 1;
    SyncPosition();
    SendEvent(1, from, FALSE, m[3], m[4]);
}

// Activate 2 (message 1): the same as Handle14 but for state 2, message 1 and the activate-2 script (event 2).
// 0x0043fbe0
void Vehicle::Handle18(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from != NULL) {
        if (m_value34 != 2) {
            if (HIBYTE(from->m_classifier.m_ids) != 4) {
                goto start;
            }
            int i = 0;
            do {
                if (m_functionHotspot[i] != -1) {
                    if (m_functionMessage[i] == 1) {
                        if ((m_functionFlags[i] & 1) != 0) {
                            goto start;
                        }
                    }
                }
                i++;
            } while (i < 6);
        }
        ApplyStimulus(this, from, 0);
    }
    return;
start:
    m_value34 = 2;
    SyncPosition();
    SendEvent(2, from, FALSE, m[3], m[4]);
    return;
}

// Deactivate (message 2): stop a running vehicle. The permission test is the same as for starting,
// using message 2. Asking an already stopped vehicle to stop gives the sender stimulus 0.
// 0x0043fc70
void Vehicle::Handle1c(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from != NULL) {
        if (m_value34 != 0) {
            if (HIBYTE(from->m_classifier.m_ids) != 4) {
                Stop();
                return;
            }
            int i = 0;
            do {
                if (m_functionHotspot[i] != -1 && m_functionMessage[i] == 2 &&
                    (m_functionFlags[i] & 1) != 0) {
                    Stop();
                    return;
                }
                i++;
            } while (i < 6);
        }
        ApplyStimulus(this, from, 0);
    }
}

// Called when the vehicle is let go of (for example by the hand): re-anchor the fine position first,
// because the vehicle may have been moved without going through UpdateSound.
// 0x0043f770
void Vehicle::Drop()
{
    SyncPosition();
    Object::Drop();
}

// Moves the vehicle by (dx, dy) and moves every live passenger by the same amount, refreshing each
// passenger's movement limits (it may now be in a different room).
// 0x0043fd20
void Vehicle::Slot6c(int dx, int dy)
{
    CompoundObject::Slot6c(dx, dy);
    POSITION pos = g_objects.GetStartPosition();
    while (pos != NULL) {
        DWORD handle;
        Object* object;
        g_objects.GetNextAssoc(pos, handle, object);
        // ORIGINAL QUIRK: a NULL entry in the object map ends the whole walk, so passengers after it in the
        // map would be left behind. The map is not expected to hold NULL values, so this should never happen.
        if (object == NULL) break;
        if (object->m_killed) continue;
        if (object->m_value2c == this) {  // m_value2c: the vehicle this object rides on
            object->Slot6c(dx, dy);
            object->UpdateLimits();
        }
    }
}

// Places the vehicle at (x, y) and moves every live passenger by the same offset the vehicle moves,
// so passengers keep their place relative to it. Creatures are moved from their own position fields;
// other objects from their Slota0 / Slota4 position.
// 0x0043fdf0
void Vehicle::Slot70(int x, int y)
{
    int x0 = Slota0();  // the vehicle's position before the move
    int y0 = Slota4();
    POSITION pos = g_objects.GetStartPosition();
    while (pos != NULL) {
        DWORD handle;
        Object* object;
        g_objects.GetNextAssoc(pos, handle, object);
        if (object == NULL) break;
        // RECONSTRUCTION NOTE: this inner loop skipping dead objects is the shape the original compiled to;
        // it has the same effect as a plain 'continue' except at the very end of the map.
        while (object->m_killed && pos != NULL) {
            g_objects.GetNextAssoc(pos, handle, object);
            if (object == NULL) goto done;
        }
        if (object->m_killed) break;
        if (object->m_value2c == this) {
            if (HIBYTE(object->m_classifier.m_ids) == 4) {
                // A creature is moved from its stored m_x / m_y rather than through Slota0 / Slota4.
                Creature* creature = reinterpret_cast<Creature*>(object);
                object->Slot70(creature->m_x + (x - x0), creature->m_y + (y - y0));
            } else {
                int ox = object->Slota0();
                int oy = object->Slota4();
                object->Slot70(ox + (x - x0), oy + (y - y0));
            }
        }
    }
done:
    CompoundObject::Slot70(x, y);
}

// The vehicle's per-tick update (despite the inherited name, it does much more than sound).
// 1. Object::UpdateSound keeps any looping sound going.
// 2. The script timer: every m_value1d8 ticks the timer script (event 9) runs.
// 3. Standing still: the parts just animate.
//    Moving: the fine position advances by the velocity, and if that changes the whole-pixel position
//    the vehicle checks its room walls. Hitting a wall stops it and runs the collision script (event 6);
//    otherwise the parts move to the new position.
// 0x0043f940
void Vehicle::UpdateSound()
{
    Object::UpdateSound();
    if (m_value1d8 > 0 && --m_value1dc < 1) {  // m_value1d8: timer period; m_value1dc: ticks left
        SendEvent(9, this, FALSE, 0, 0);
        m_value1dc = m_value1d8;
    }
    if (m_speedX == 0 && m_speedY == 0) {
        int i = 0;
        if (0 < m_partCount) {
            do {
                if (m_parts[i].entity != NULL)
                    m_parts[i].entity->StepAnimationAndDirty();
                i++;
            } while (i < m_partCount);
            return;
        }
    } else {
        int i = 0;
        if (0 < m_partCount) {
            do {
                if (m_parts[i].entity != NULL)
                    m_parts[i].entity->StepAnimation();
                i++;
            } while (i < m_partCount);
        }
        // New whole-pixel position (>> 8 drops the 1/256 fraction).
        int y = (m_posY + m_speedY) >> 8;
        m_posY += m_speedY;
        int x = (m_posX + m_speedX) >> 8;
        m_posX += m_speedX;
        // LOGIC NOTE: only the pixel x is wrapped round the world; m_posX itself is left unwrapped and
        // is re-anchored by SyncPosition when the vehicle next starts or stops.
        WrapX(&x);
        int curX = Slota0();
        int curY = Slota4();
        if (curX != x || curY != y) {
            int oldBumps = m_bumps;
            m_bumps = 0;
            if (m_flags & 0x40) {  // flag 0x40: room walls stop this object
                if (x < m_value1c) {  // m_value1c .. m_value28: the left, top, right, bottom limits
                    m_bumps = 1;
                } else if (m_value24 < Slota8() + x) {  // Slota8 / Slotac: part 0's frame width / height
                    m_bumps |= 2;
                }
                if (y < m_value20) {
                    m_bumps |= 4;
                } else if (m_value28 < Slotac() + y) {
                    m_bumps |= 8;
                }
            }
            // ORIGINAL QUIRK: the vehicle only stops when it touches a side it was not already touching.
            // If a script restarts it while it still touches the same wall it last hit, and drives it on
            // into that wall, the bump set equals oldBumps and nothing stops it, so it can travel past
            // the limit.
            if (m_bumps != 0 && m_bumps != oldBumps) {
                m_speedY = 0;
                m_speedX = 0;
                SyncPosition();
                SendEvent(6, this, FALSE, 0, 0);  // event 6: the collision script
                return;
            }
        }
        if (curX != x || curY != y) {
            Slot74(x - curX, y - curY);  // move the parts (and so the passengers) by the difference
        }
    }
}

// Re-anchors the fine position to part 0's whole-pixel position. Called whenever the vehicle starts,
// stops or is dropped, so movement always begins from where the vehicle really is.
// 0x0043f790
void Vehicle::SyncPosition()
{
    m_posX = Slota0() << 8;
    m_posY = Slota4() << 8;
}

// Stops the vehicle. If it was in a started state it returns to state 0 and runs the deactivate
// script (event 0).
// 0x0043fce0
void Vehicle::Stop()
{
    m_speedY = 0;
    m_speedX = 0;
    SyncPosition();
    if (m_value34 != 0) {
        m_value34 = 0;
        SendEvent(0, this, FALSE, 0, 0);
        Redraw();
    }
}

// CAOS GPAS: every creature not already on board whose bounding box overlaps the carrying area is sent
// message 4 (pick up), which makes it climb aboard.
// 0x0043f870
void Vehicle::PickUpCreatures()
{
    RECT area;
    GetCompoundBound(&area);
    int i = 0;
    if (0 < g_creatures.GetSize()) {
        do {
            Object* creature = static_cast<Object*>(g_creatures.GetAt(i));
            RECT bound;
            creature->GetBound(&bound);
            if (creature->m_value2c != this && WorldRectsOverlap(&area, &bound)) {
                PostObjectMessage(this, creature, 4, 0, 0, 0);
            }
            i = i + 1;
        } while (i < g_creatures.GetSize());
    }
}

// CAOS DPAS (param 1) / DPS2 (param from the script): every creature on board is sent message 5 (drop),
// which makes it get off. param is passed through as the message's first parameter.
// 0x0043f8f0
void Vehicle::DropCreatures(int param)
{
    int i = 0;
    if (0 < g_creatures.GetSize()) {
        do {
            Object* creature = static_cast<Object*>(g_creatures.GetAt(i));
            if (creature->m_value2c == this)
                PostObjectMessage(this, creature, 5, param, 0, 0);
            i++;
        } while (i < g_creatures.GetSize());
    }
}

// Returns the vehicle's carrying area in world coordinates: m_area is stored relative to part 0, so it
// is shifted by part 0's position. Used to decide which creatures are inside the vehicle.
// LOGIC NOTE: this is declared on Object but only makes sense for a Vehicle; it casts 'this' without a
// check, so callers must only use it on vehicles.
// ORIGINAL BUG: m_parts[0].entity is used without a NULL test (UpdateSound does test it). Parts can be
// added at any index, so a vehicle whose part 0 slot was never filled crashes here.
// 0x0043f7c0 (a Vehicle member in this source; the callers reach it through an Object*, so it is declared on Object): the
// carrying area moved to part 0's position (no move without parts)
void Object::GetCompoundBound(RECT* rect)
{
    Vehicle* vehicle = static_cast<Vehicle*>(this);
    *rect = vehicle->m_area;
    int dx, dy;
    if (vehicle->m_partCount == 0) {
        dx = 0;
        dy = 0;
    } else {
        dx = vehicle->m_parts[0].entity->m_field10;  // part 0's world x
        dy = vehicle->m_parts[0].entity->m_field14;  // part 0's world y
    }
    rect->left += dx;
    rect->right += dx;
    rect->top += dy;
    rect->bottom += dy;
}

// Returns the drawing plane (depth) for a passenger, so it is drawn between the vehicle's first two parts:
// if part 1's plane is higher than part 0's the passenger gets part 0's plane + 5, otherwise part 0's - 5.
// ORIGINAL BUG: only m_partCount == 0 is checked. A vehicle with exactly one part (or one whose part 0
// slot is empty) still reads m_parts[1].entity / m_parts[0].entity, and a NULL entity crashes the game.
// ORIGINAL QUIRK: plane - 5 is not clamped, so a part 0 plane below 5 gives a negative result.
// 0x0043f830 (as GetCompoundBound): the plane for an object on this one, 5 in front of part 0 when part 1 is behind it
// (the planes' low words), else 5 behind; 0 without parts
int Object::GetCompoundPlane()
{
    CompoundObject* compound = static_cast<CompoundObject*>(this);
    if (compound->m_partCount == 0) {
        return 0;
    }
    UINT plane = compound->m_parts[0].entity->m_field0c & 0xffff;  // low word of m_field0c is the plane
    if (plane < (compound->m_parts[1].entity->m_field0c & 0xffff)) {
        return plane + 5;
    }
    return plane - 5;
}
