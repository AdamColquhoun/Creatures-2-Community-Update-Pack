// Music named item: the common base of the music-system objects that carry a name (waves, variables, layers,
// tracks). The name is a CString at +4. It has no constructor of its own in the executable: the derived constructors
// store the vtables inline. Members are in src/music_named_item.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "persistent_object.h"

class MusicNamedItem : public PersistentObject {  // vtable 0x0046470c
public:
    CString m_name;  // +0x04

    MusicNamedItem() {}                                    // inline: no constructor of its own
    explicit MusicNamedItem(const char* name) : m_name(name) {}  // inline, expanded in MusicWave's constructor

    virtual ~MusicNamedItem();  // vtable +0x04 (scalar deleting 0x00432640), body 0x004325f0
};
VALIDATE_SIZE(MusicNamedItem, 0x08);
VALIDATE_OFFSET(MusicNamedItem, m_name, 0x04);
