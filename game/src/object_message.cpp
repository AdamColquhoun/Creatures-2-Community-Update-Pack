// Queued object message for Creatures2.exe: the copy assignment of ObjectMessage. Objects in the world (toys,
// lifts, creatures, ...) send each other numbered messages (activate, deactivate, pick up, ...) through the queues in
// src/message_queue.cpp. Declaration: src/object.h.
// Compiler-generated, not reconstructed as source: 0x004308f0 / 0x00430920 the dynamic initializers of g_messageRing /
// g_delayedMessages (m_due of each entry cleared), 0x004308c0 that of a -1 pair at 0x0047fdc8 / 0x0047fdcc.
#include <windows.h>
#include "object.h"

// RE_CLASS(ObjectMessage)
// RE_HOOK(operator=, 0x00430940)

// Copies every field of a message (sender, receiver, message number, two parameters, due tick).
// 0x00430940
ObjectMessage& ObjectMessage::operator=(const ObjectMessage& other)
{
    if (this != &other) {
        m_from = other.m_from;
        m_to = other.m_to;
        m_message = other.m_message;
        m_param1 = other.m_param1;
        m_param2 = other.m_param2;
        m_due = other.m_due;
    }
    return *this;
}
