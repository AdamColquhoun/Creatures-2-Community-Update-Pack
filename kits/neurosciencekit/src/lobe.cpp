// NeuroscienceKit.exe: one lobe of the game's brain layout reply (position, size and dendrite settings).
// Declaration: src/brain_lobes.h. Name ours.
// The object file holds this one function (0x00405580..0x00405600); BrainLobes' object follows.
#include <windows.h>
#include "brain_lobes.h"
#include "macro_reply.h"

// RE_CLASS(Lobe)
// RE_HOOK(Read, 0x00405580)

// Reads one lobe's twelve numbers from the game's "lobe" reply, in the reply's order.
// 0x00405580
void Lobe::Read(LPCSTR* cursor)
{
    m_x = ReadReplyInt(cursor);
    m_y = ReadReplyInt(cursor);
    m_width = ReadReplyInt(cursor);
    m_height = ReadReplyInt(cursor);
    m_flags = ReadReplyInt(cursor);
    m_dendriteCount = ReadReplyInt(cursor);
    m_source0 = ReadReplyInt(cursor);
    m_min0 = ReadReplyInt(cursor);
    m_max0 = ReadReplyInt(cursor);
    m_source1 = ReadReplyInt(cursor);
    m_min1 = ReadReplyInt(cursor);
    m_max1 = ReadReplyInt(cursor);
}
