// One entry of the kits toolbar (KitSlot) for Creatures2.exe: the constructor only. Declaration and field list:
// src/main_frame.h. The destructor (0x0042d9e0) and the copy assignment that LoadKits uses are compiler generated.
#include <windows.h>
#include <string.h>
#include "main_frame.h"

// RE_CLASS(KitSlot)
// RE_HOOK(KitSlot, 0x0045b550)

// Makes an empty, closed kit slot: no name or texts, and the kit's IDispatch released automatically when the slot goes.
// 0x0045b550
KitSlot::KitSlot()
{
    m_name[0] = '\0';
    m_text20[0] = '\0';
    m_description[0] = '\0';
    m_valuea4 = 0;
    memset(m_requirements, '\b', sizeof m_requirements);  // 8 backspace characters: no requirements string yet (LoadKits/ParseKitEntry fill it)
    m_flag = 0;
    m_driver.m_bAutoRelease = TRUE;  // the COleDispatchDriver releases the kit when the slot is destroyed
}
