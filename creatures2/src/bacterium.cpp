// Creatures2.exe bacterium (CBacterium): the disease strains of the world, how they infect a creature, poison it
// and spread. Class declaration (with the meaning of each field): src/bacterium.h. Callers: the rooms
// (src/room.cpp, src/map_data.cpp) and the creature's update script command (src/macro.cpp).
// Expanded from IMPLEMENT_SERIAL(CBacterium, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00445240 scalar deleting destructor (shared by several classes), 0x00401150 a second scalar deleting destructor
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
// RE_HOOK(Copy, 0x00401170)
// RE_HOOK(Serialize, 0x004011c0)
// RE_HOOK(Infect, 0x00401360)
// RE_HOOK(Reproduce, 0x00401380)
// RE_HOOK(Affect, 0x00401490)
// RE_HOOK(Spread, 0x00401530)

static CRuntimeClass* __stdcall CBacterium_GetBaseClass()  // 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CBacterium::classCBacterium = {
    "CBacterium", sizeof(CBacterium), 1, &CBacterium::CreateObject, &CBacterium_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CBacterium(RUNTIME_CLASS(CBacterium));

// MFC factory: a fresh random strain for the loader.
// 0x00401030
CObject* __stdcall CBacterium::CreateObject()
{
    return new CBacterium;
}

// MFC run-time type information.
// 0x004010a0
CRuntimeClass* CBacterium::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CBacterium::classCBacterium;
}

// A new, dormant strain: not infecting, the default cure and activation levels, a random antigen (248 .. 255) and
// four random toxins (234 .. 239).
// 0x004010d0
CBacterium::CBacterium()
{
    m_value4 = 0;
    m_value6 = 0xb4;
    m_value7 = 0x50;
    m_value5 = (BYTE)(RandomRange(8) - 8);
    for (int i = 0; i < 4; i++) {
        m_values[i] = (BYTE)(RandomRange(6) - 22);
    }
}

// Makes this bacterium an exact copy of another (state, antigen, levels and toxins).
// 0x00401170
void CBacterium::Copy(const CBacterium& source)
{
    m_value4 = source.m_value4;
    m_value6 = source.m_value6;
    m_value7 = source.m_value7;
    m_value5 = source.m_value5;
    for (int i = 0; i < 4; i++) {
        m_values[i] = source.m_values[i];
    }
}

// Saves or loads the eight bytes in field order.
// RECONSTRUCTION NOTE: CArchive's inline byte operators are written out longhand (buffer check, copy, advance) so
// that the generated code matches the original; the first test is the inline IsLoading().
// 0x004011c0
void CBacterium::Serialize(CArchive& ar)
{
    if ((~ar.m_nMode & 1) == 0) {
        if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 1);
        }
        m_value4 = *ar.m_lpBufCur;
        ar.m_lpBufCur = ar.m_lpBufCur + 1;

        if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 1);
        }
        m_value5 = *ar.m_lpBufCur;
        ar.m_lpBufCur = ar.m_lpBufCur + 1;

        if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 1);
        }
        m_value6 = *ar.m_lpBufCur;
        ar.m_lpBufCur = ar.m_lpBufCur + 1;

        if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 1);
        }
        m_value7 = *ar.m_lpBufCur;
        ar.m_lpBufCur = ar.m_lpBufCur + 1;

        int i = 0;
        do {
            if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
                ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 1);
            }
            m_values[i] = *ar.m_lpBufCur;
            ar.m_lpBufCur = ar.m_lpBufCur + 1;
            i = i + 1;
        } while (i < 4);
        return;
    }

    BYTE value = m_value4;
    if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
        ar.Flush();
    }
    *ar.m_lpBufCur = value;
    ar.m_lpBufCur = ar.m_lpBufCur + 1;

    value = m_value5;
    if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
        ar.Flush();
    }
    *ar.m_lpBufCur = value;
    ar.m_lpBufCur = ar.m_lpBufCur + 1;

    value = m_value6;
    if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
        ar.Flush();
    }
    *ar.m_lpBufCur = value;
    ar.m_lpBufCur = ar.m_lpBufCur + 1;

    value = m_value7;
    if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
        ar.Flush();
    }
    *ar.m_lpBufCur = value;
    ar.m_lpBufCur = ar.m_lpBufCur + 1;

    int i = 0;
    do {
        value = m_values[i];
        if (ar.m_lpBufMax < ar.m_lpBufCur + 1) {
            ar.Flush();
        }
        *ar.m_lpBufCur = value;
        ar.m_lpBufCur = ar.m_lpBufCur + 1;
        i = i + 1;
    } while (i < 4);
}

// Passes this strain on to a creature unless that creature's infection is already active (an incubating one is
// replaced): its bacterium becomes a (possibly mutated) copy of this one and starts incubating.
// 0x00401360
void CBacterium::Infect(Creature* creature)
{
    if (creature->m_bacterium.m_value4 < 2) {
        Reproduce(&creature->m_bacterium);
    }
}

// Makes `child` a copy of this strain that starts incubating, with a chance of one mutation: 20% a new toxin in a
// random slot, 10% a new activation level, 10% a new cure level, 10% a new antigen.
// 0x00401380
void CBacterium::Reproduce(CBacterium* child)
{
    child->Copy(*this);

    int roll = RandomRange(101);
    if (roll > 80) {
        // Two generator steps merged by the compiler, then one shared r for slot and toxin.
        // RECONSTRUCTION NOTE: written out by hand to match the original; it is two inlined RandomRange calls whose
        // first result is lost.
        // LOGIC NOTE: because slot and toxin come from the same random number they are correlated (slot k gets a
        // toxin of about k * 1.5).
        // ORIGINAL QUIRK: the new toxin is chemical 0 .. 5 (0 meaning none), not the 234 .. 239 range the constructor
        // uses, so a mutated toxin slot usually holds an unrelated low chemical or nothing. It looks as if the
        // constructor's "- 22" offset was left out here.
        g_randomSeed = g_randomSeed * 0x19660d + 0x3c6ef35f;
        g_randomSeed = g_randomSeed * 0x19660d + 0x3c6ef35f;
        UINT r = g_randomSeed >> 17;
        child->m_values[(int)(r * 4) >> 15] = (BYTE)((int)(r * 6) >> 15);
        child->m_value4 = 1;
        return;
    }
    if (roll > 70) {
        BYTE value = (BYTE)(child->m_value7 + RandomRange(21) - 10);
        child->m_value7 = value;
        if (value > 0x82) {  // the activation level is capped at 130 (the byte may also have wrapped below 0)
            child->m_value7 = 0x82;
            child->m_value4 = 1;
            return;
        }
    } else if (roll > 60) {
        BYTE value = (BYTE)(child->m_value6 + RandomRange(21) - 10);
        child->m_value6 = value;
        if (value < 0x82) {  // the cure level is never below 130
            child->m_value6 = 0x82;
            child->m_value4 = 1;
            return;
        }
    } else if (roll > 50) {
        child->m_value5 = (BYTE)(RandomRange(8) - 8);
    }
    child->m_value4 = 1;
}

// One tick of the disease in a creature's chemistry. The antibody for the antigen is the chemical 8 below it. An
// incubating infection turns active while the antibody is below the activation level; once the antibody passes the
// cure level the infection ends. Otherwise the antigen rises by 80 and each toxin by 30 (each capped at 255).
// LOGIC NOTE: the antigen and toxins are added in the incubating state too, not only when active.
// 0x00401490
void CBacterium::Affect(CBiochemistry* biochemistry)
{
    if (m_value4 != 0) {
        int antigen = m_value5;
        BYTE antibody = biochemistry->m_chemicals[antigen - 8].concentration;
        if (m_value4 == 1 && antibody < m_value7) {
            m_value4 = 2;
        }
        if (m_value6 < antibody) {
            m_value4 = 0;
            return;
        }
        // ORIGINAL QUIRK: the antigen is always 248 .. 255 (constructor and mutation), so this test never fails.
        if (antigen != 0) {
            UINT level = biochemistry->m_chemicals[antigen].concentration + 0x50;
            if (level > 0xff) {
                level = 0xff;
            }
            biochemistry->m_chemicals[antigen].concentration = (BYTE)level;
        }
        for (int i = 0; i < 4; i++) {
            int toxin = m_values[i];
            if (toxin != 0) {
                UINT level = biochemistry->m_chemicals[toxin].concentration + 0x1e;
                if (level > 0xff) {
                    level = 0xff;
                }
                biochemistry->m_chemicals[toxin].concentration = (BYTE)level;
            }
        }
    }
}

// Called for an infected creature (`host`, whose bacterium this is). If the host can see another creature, the first
// such creature has a 1 in 5 chance of catching it. Otherwise there is a 1 in 11 chance that the strain is shed into
// the host's room, where it replaces the oldest of the room's 100 bacteria.
// 0x00401530
void CBacterium::Spread(Creature* host)
{
    if (m_value4 != 0) {
        int i = 0;
        if (0 < g_creatures.m_nSize) {
            do {
                Creature* other = reinterpret_cast<Creature*>(g_creatures.m_pData[i]);
                if (other != host && host->CanSee(other, -1) != 0) {
                    g_randomSeed = g_randomSeed * 0x19660d + 0x3c6ef35f;
                    // an inlined RandomRange(5) == 0: one chance in five
                    // LOGIC NOTE: either way the function returns here, so only the first visible creature is ever
                    // tried, and a host that can see anyone never sheds into the room.
                    if (((g_randomSeed >> 17) * 5 & 0xffff8000) == 0) {
                        Infect(other);
                        return;
                    }
                    return;
                }
                i++;
            } while (i < g_creatures.m_nSize);
        }
        int x, y, plane;
        host->GetLimb0Point(&x, &y, &plane);
        CRoom* room = g_map->RoomAt(x, y);
        g_randomSeed = g_randomSeed * 0x19660d + 0x3c6ef35f;
        if (((g_randomSeed >> 17) * 11 & 0xffff8000) == 0 && room != NULL) {  // an inlined RandomRange(11) == 0
            // shift the room's bacteria down one place, dropping the first; the new copy goes in the last slot
            int j = 0;
            do {
                CBacterium* source = &room->GetBacteria()[j + 1];
                room->GetBacteria()[j].Copy(*source);
                j++;
            } while (j < 99);
            Reproduce(&room->GetBacteria()[99]);
        }
    }
}
