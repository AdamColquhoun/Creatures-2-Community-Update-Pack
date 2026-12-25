// NeuroscienceKit.exe: the creature's brain layout as the game reports it. A Creatures 2 brain is a 64 x 64 grid of
// neurons divided into rectangular lobes; this is the list of those lobes, from the
// "inst,dde: lobe,endm" reply (Creatures2.exe's macro "lobe": the lobe count, then twelve '|'-separated numbers per lobe:
// x, y, width, height, the cell-rule flags, the dendrite count and both dendrite types' source lobe / minimum / maximum).
// Both brain pages keep a table (CBrainActivityPage +0x4420, CBrainLayoutPage +0x314); the layout page's brain window
// (src/brain_layout_wnd.h) draws it. Names ours (no strings name them): Lobe (its reader 0x00405580 is a thiscall on one
// 0x30-byte record) and BrainLobes (0x00405600 / 0x00405640 / 0x00405720 are thiscalls on the 0xc04-byte table).
// Members are in src/lobe.cpp and src/brain_lobes.cpp.
#pragma once
#include <windows.h>
#include "mfc_app.h"  // CString
#include "layout_check.h"

static const int kMaxLobes = 64;  // the table's capacity (Read does not check it)

// One lobe: a rectangle of width x height neurons at (x, y) on the 64 x 64 brain grid.
struct Lobe {  // 0x30 bytes
    int m_x;              // +0x00 left column of the lobe on the brain grid
    int m_y;              // +0x04 top row
    int m_width;          // +0x08 columns
    int m_height;         // +0x0c rows
    int m_flags;          // +0x10 the cell rules' flags
    int m_dendriteCount;  // +0x14 dendrites per neuron
    int m_source0;        // +0x18 class 0 dendrites: the source lobe (a lobe number: GetLobeName)
    int m_min0;           // +0x1c class 0 dendrites: minimum
    int m_max0;           // +0x20 class 0 dendrites: maximum
    int m_source1;        // +0x24 class 1 dendrites: the source lobe
    int m_min1;           // +0x28 class 1 dendrites: minimum
    int m_max1;           // +0x2c class 1 dendrites: maximum

    // inline (both pages' constructors run it over their tables: the rectangle and the flags are cleared, the rest is not)
    Lobe()
    {
        m_x = 0;
        m_y = 0;
        m_width = 0;
        m_height = 0;
        m_flags = 0;
        m_dendriteCount = 0;
        m_source0 = 0;
        m_min0 = 0;
        m_max0 = 0;
        m_source1 = 0;
        m_min1 = 0;
        m_max1 = 0;
    }
    void Read(LPCSTR* cursor);  // the twelve numbers of one lobe from a reply cursor
};
VALIDATE_SIZE(Lobe, 0x30);
VALIDATE_OFFSET(Lobe, m_x, 0x00);
VALIDATE_OFFSET(Lobe, m_y, 0x04);
VALIDATE_OFFSET(Lobe, m_width, 0x08);
VALIDATE_OFFSET(Lobe, m_height, 0x0c);
VALIDATE_OFFSET(Lobe, m_flags, 0x10);
VALIDATE_OFFSET(Lobe, m_dendriteCount, 0x14);
VALIDATE_OFFSET(Lobe, m_source0, 0x18);
VALIDATE_OFFSET(Lobe, m_min0, 0x1c);
VALIDATE_OFFSET(Lobe, m_max0, 0x20);
VALIDATE_OFFSET(Lobe, m_source1, 0x24);
VALIDATE_OFFSET(Lobe, m_min1, 0x28);
VALIDATE_OFFSET(Lobe, m_max1, 0x2c);

// The brain's lobes (no constructor of its own: the count is set by Read).
struct BrainLobes {  // 0xc04 bytes
    Lobe m_lobes[kMaxLobes];  // +0x000
    int m_count;              // +0xc00 lobes read

    BrainLobes() : m_count(0) {}
    void Read(LPCSTR* cursor);                      // the count, then each lobe
    CString GetLobeName(int lobe) const;            // string 0xc8 + lobe for lobes 0..9, else "Mutant lobe"
    int HitTest(int x, int y, int* neuron) const;   // the lobe holding grid cell (x, y) and its neuron, -1: none
};
VALIDATE_SIZE(BrainLobes, 0xc04);
VALIDATE_OFFSET(BrainLobes, m_lobes, 0x000);
VALIDATE_OFFSET(BrainLobes, m_count, 0xc00);
