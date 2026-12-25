// Object message queue for Creatures2.exe. Objects send each other numbered messages (activate, deactivate,
// hit, pick up, ...) by handle. Messages with no delay go into a ring of 40 entries; delayed ones into a list of 40
// entries that become due at a given tick. When either is full the message is quietly dropped. The game loop takes
// them out one at a time with NextObjectMessage and delivers them (Object::Dispatch).
// Declarations: src/object.h. Free functions only. Related: src/object_message.cpp, the "mesg" macro command.
#include <windows.h>
#include "object.h"
#include "creature.h"
#include "sfc_view.h"

// RE_HOOK(PostObjectMessage, 0x00430970)
// RE_HOOK(NextObjectMessage, 0x00430a70)
// RE_HOOK(ForgetObjectMessages, 0x00430b20)
// RE_HOOK(PostToCreaturesInSight, 0x00430c10)
// RE_HOOK(PostToCreaturesInView, 0x00430c80)
// RE_HOOK(PostToCreaturesTouching, 0x00430cf0)

// Queues a message from one object to another. delay 0 goes into the ring (dropped when the ring is full); any
// other delay goes into the first free entry of the delayed list, due at g_tick + delay (dropped when all 40 are taken).
// Objects are stored by handle, so a message to an object that has gone simply finds nothing later.
// FIXED (was ORIGINAL BUG): check `from` as well as `to` for NULL so a missing sender (e.g. from "spas")
// does not crash on from->m_handle; also guard against negative delay or m_due wrapping to 0.
// 0x00430970
void __cdecl PostObjectMessage(Object* from, Object* to, int message, int param1, int param2, int delay)
{
    if (from == NULL || to == NULL) {
        return;
    }
    if (delay <= 0) {
        ObjectMessage* next = g_messageHead + 1;
        if (next >= g_messageRing + 40) {
            next = g_messageRing;
        }
        if (next != g_messageTail) {  // one slot is always left free so that head == tail means empty
            g_messageHead->m_from = from->m_handle;
            g_messageHead->m_to = to->m_handle;
            g_messageHead->m_message = message;
            g_messageHead->m_param1 = param1;
            g_messageHead->m_param2 = param2;
            g_messageHead = next;
        }
        return;
    }
    if (g_delayedCount == 40) {
        return;
    }
    int i;
    for (i = 0; i < 40; i++) {
        if (g_delayedMessages[i].m_due == 0) {
            break;
        }
    }
    if (i != 40) {
        ObjectMessage& entry = g_delayedMessages[i];
        entry.m_from = from->m_handle;
        entry.m_to = to->m_handle;
        entry.m_message = message;
        entry.m_param1 = param1;
        entry.m_param2 = param2;
        DWORD due = (DWORD)(g_tick + delay);
        if (due == 0) {
            due = 1;  // 0 marks a free entry
        }
        entry.m_due = due;
        g_delayedCount++;
    }
}

// Takes the next message to deliver: the oldest immediate one, else the first delayed one that is due. NULL when
// there is none.
// LOGIC NOTE: the pointer returned points into the queue itself; the entry can be reused by the next Post, so the
// caller must deliver it before posting anything new.
// 0x00430a70
ObjectMessage* __cdecl NextObjectMessage()
{
    if (g_messageHead != g_messageTail) {
        ObjectMessage* message = g_messageTail;
        g_messageTail++;
        if (g_messageTail >= g_messageRing + 40) {
            g_messageTail = g_messageRing;
        }
        return message;
    }
    // the delayed list: the first entry in use that is due (the scan stops after g_delayedCount entries in use)
    int remaining = g_delayedCount;
    for (int i = 0; i < 40 && remaining > 0; i++) {
        if (g_delayedMessages[i].m_due == 0) {
            continue;
        }
        remaining--;
        if (g_delayedMessages[i].m_due <= (DWORD)g_tick) {
            g_delayedMessages[i].m_due = 0;
            g_delayedCount--;
            return &g_delayedMessages[i];
        }
    }
    return NULL;
}

// Removes every queued message sent by or to `object` (called when the object is deleted). The ring is packed
// from the newest message back to the oldest, so the messages that stay keep their order and end next to the head.
// Handles are looked up again, so messages for objects already gone are kept (they compare as NULL).
// 0x00430b20
void __cdecl ForgetObjectMessages(Object* object)
{
    if (g_messageHead != g_messageTail) {
        ObjectMessage* dest = g_messageHead - 1;
        if (dest < g_messageRing) {
            dest = &g_messageRing[39];
        }
        bool more = true;
        ObjectMessage* src = dest;
        do {
            if (src == g_messageTail) {
                more = false;
            }
            Object* to = Object::FindByHandle(src->m_to);
            Object* from = Object::FindByHandle(src->m_from);
            if (to != object && from != object) {
                ObjectMessage* slot = dest;
                if (slot < g_messageRing) {
                    slot = &g_messageRing[39];
                }
                dest = slot - 1;
                *slot = *src;
            }
            src = src - 1;
            if (src < g_messageRing) {
                src = &g_messageRing[39];
            }
        } while (more);
        g_messageTail = dest + 1;
        if (g_messageTail >= g_messageRing + 40) {
            g_messageTail = g_messageRing;
        }
    }

    if (g_delayedCount > 0) {
        for (int i = 0; i < 40; i++) {
            ObjectMessage* message = &g_delayedMessages[i];
            if (message->m_due != 0) {
                Object* to = Object::FindByHandle(message->m_to);
                Object* from = Object::FindByHandle(message->m_from);
                if (to == object || from == object) {
                    message->m_due = 0;
                    g_delayedCount--;
                }
            }
        }
    }
}

// Sends a message to every creature, other than the sender, that can see the sender (Creature::CanSeeObject).
// 0x00430c10
void __cdecl PostToCreaturesInSight(Object* from, int message, int param1, int param2, int delay)
{
    for (int i = 0; i < g_creatures.GetSize(); i++) {
        Creature* creature = (Creature*)g_creatures.GetAt(i);
        if ((Object*)creature != from && creature->CanSeeObject(from)) {
            PostObjectMessage(from, creature, message, param1, param2, delay);
        }
    }
}

// Sends a message to every creature, other than the sender, for which Object::CanSee(sender) holds.
// 0x00430c80
void __cdecl PostToCreaturesInView(Object* from, int message, int param1, int param2, int delay)
{
    for (int i = 0; i < g_creatures.GetSize(); i++) {
        Object* creature = (Object*)g_creatures.GetAt(i);
        if (creature != from && creature->CanSee(from, -1)) {
            PostObjectMessage(from, creature, message, param1, param2, delay);
        }
    }
}

// Sends a message to every creature, other than the sender, that touches it (bounding boxes overlap). A creature
// being carried by the sender counts as touching when the sender's attribute bit 8 is set.
// 0x00430cf0
void __cdecl PostToCreaturesTouching(Object* from, int message, int param1, int param2, int delay)
{
    RECT bound;
    from->GetBound(&bound);
    for (int i = 0; i < g_creatures.GetSize(); i++) {
        Object* creature = (Object*)g_creatures.GetAt(i);
        if (creature == from) {
            continue;
        }
        if (!((from->m_flags & 8) && creature->m_value2c == from)) {  // bit 8 of the attributes; m_value2c: the object carrying this one
            RECT other;
            RECT overlap;
            creature->GetBound(&other);
            if (!IntersectRect(&overlap, &bound, &other)) {
                continue;
            }
        }
        PostObjectMessage(from, creature, message, param1, param2, delay);
    }
}
