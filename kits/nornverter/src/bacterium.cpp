// NornVerter.exe's copy of the Creatures2.exe bacterium (a creature's disease); only the serialization plumbing and an
// empty constructor are linked. Class declaration: src/bacterium.h.
// Expanded from IMPLEMENT_SERIAL(CBacterium, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040d9e0 scalar deleting destructor (shared by several classes), 0x004010e0 a second scalar deleting destructor
// (CObject vtable).
#include <windows.h>
#include "bacterium.h"
#include "random.h"
#include "creature.h"
#include "biochemistry.h"
#include "map_data.h"
#include "room.h"

// RE_CLASS(CBacterium)
// RE_HOOK(CreateObject, 0x00401030)
// RE_HOOK(GetRuntimeClass, 0x004010a0)
// RE_HOOK(CBacterium, 0x004010d0)
// (not linked into NornVerter.exe: Copy, Creatures2.exe 0x00401170)
// (not linked into NornVerter.exe: Serialize, Creatures2.exe 0x004011c0)
// (not linked into NornVerter.exe: Infect, Creatures2.exe 0x00401360)
// (not linked into NornVerter.exe: Reproduce, Creatures2.exe 0x00401380)
// (not linked into NornVerter.exe: Affect, Creatures2.exe 0x00401490)
// (not linked into NornVerter.exe: Spread, Creatures2.exe 0x00401530)

static CRuntimeClass* __stdcall CBacterium_GetBaseClass()  // Creatures2.exe 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CBacterium::classCBacterium = {
    "CBacterium", sizeof(CBacterium), 1, &CBacterium::CreateObject, &CBacterium_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CBacterium(RUNTIME_CLASS(CBacterium));

// MFC factory used when a bacterium is read from an archive.
// 0x00401030
CObject* __stdcall CBacterium::CreateObject()
{
    return new CBacterium;
}

// Returns the CBacterium runtime class.
// 0x004010a0
CRuntimeClass* CBacterium::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CBacterium::classCBacterium;
}

// Empty constructor: every field is filled in when the bacterium is loaded.
// 0x004010d0
// NornVerter.exe: the constructor only stores the vtable (mov [ecx], 0x416468); unlike Creatures2.exe it does not
// randomize the bacterium, and the vtable's Serialize slot (0x40b070) is an empty `ret 4`.
CBacterium::CBacterium()
{
}

