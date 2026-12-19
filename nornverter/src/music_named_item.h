// Music named item (Creatures2.exe declaration): the base of the music objects that carry a name (a CString at +4).
// It has no constructor of its own in the executable (the derived constructors store the vtables inline). Members are
// in src/music_named_item.cpp of Creatures 2.
// Nothing in NornVerter's source includes this file: it is kept with the other Creatures 2 declarations for
// reference, and NornVerter.exe links none of its code (the addresses are Creatures2.exe's).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "persistent_object.h"

class MusicNamedItem : public PersistentObject {  // vtable Creatures2.exe 0x0046470c
public:
    CString m_name;  // +0x04

    MusicNamedItem() {}                                    // inline: no constructor of its own
    explicit MusicNamedItem(const char* name) : m_name(name) {}  // inline, expanded in MusicWave's constructor

    virtual ~MusicNamedItem();  // vtable +0x04 (scalar deleting Creatures2.exe 0x00432640), body Creatures2.exe 0x004325f0
};
VALIDATE_SIZE(MusicNamedItem, 0x08);
VALIDATE_OFFSET(MusicNamedItem, m_name, 0x04);
