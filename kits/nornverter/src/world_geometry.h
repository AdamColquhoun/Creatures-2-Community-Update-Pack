// World geometry helpers (Creatures2.exe declaration): the world is g_defaultEntityField10 wide and wraps around
// horizontally (a RECT whose right edge is >= the width continues at x = 0). Free functions in Creatures2.exe 0x0041fcc0
// .. Creatures2.exe 0x004200a0 (src/world_geometry.cpp of Creatures 2).
// NornVerter.exe links none of this code: the declaration is kept from the Creatures 2 source because the ported
// files include it (via src/object.h, src/room.cpp and src/map_data.cpp), and the addresses are Creatures2.exe's.
#pragma once
#include <windows.h>

extern int g_defaultEntityField10;  // Creatures2.exe 0x004805a4: the world width
extern int g_defaultEntityField14;  // Creatures2.exe 0x0048050c: the world height

void __cdecl WrapX(int* x);         // Creatures2.exe 0x0041fcc0: brings *x into 0 .. width - 1 (one width at most)
// Point-in-rectangle test that understands wrapping.
// Creatures2.exe 0x0041fce0: PtInRect for a rect that may wrap (right >= width: the part past the width continues at x = 0)
BOOL __cdecl PtInWorldRect(RECT* rect, POINT* point);
// Overlap test that understands wrapping.
// Creatures2.exe 0x0041fd40: whether two (possibly wrapping) rects overlap
BOOL __cdecl WorldRectsOverlap(RECT* a, RECT* b);
// Clips one rectangle to another (wrapping aware).
// Creatures2.exe 0x0041fdc0: intersection of two (possibly wrapping) rects, FALSE when they do not overlap. The result is stored in
// a, except when only b wraps: then the horizontal extent goes to b (the vertical one still to a).
BOOL __cdecl IntersectWorldRect(RECT* a, RECT* b);
// Smallest rectangle covering both (wrapping aware).
// Creatures2.exe 0x0041fed0: bounding rect of two (possibly wrapping) rects
RECT __cdecl UnionWorldRect(RECT* a, RECT* b);
// Pads a rectangle by a 32-pixel margin and keeps it inside the world.
// Creatures2.exe 0x0041ffb0: grows the rect by 32 on every side, wraps a negative left edge, clamps top to 0 and bottom to the height
void __cdecl InflateWorldRect(RECT* rect);
void __cdecl WrapRect(RECT* rect);  // Creatures2.exe 0x00420020: shifts rect->left and rect->right by half the width (each towards
                                    // the other half: >= width / 2 -> minus, else plus)
// Creatures2.exe 0x00420060: x1 - x2 after shifting both by half the width (as WrapRect does), its absolute value when absolute != 0
int __cdecl WorldDeltaX(int x1, int x2, BOOL absolute);
// Where a line segment crosses one edge of a rectangle (used by CRoom::FindExit for lines of sight).
// Creatures2.exe 0x004200a0: where the segment (x1, y1) - (x2, y2) crosses the given side of rect (0 left, 1 right: the y; 2 top,
// 3 bottom: the x; right / bottom are rect.right - 1 / rect.bottom - 1), or -1 when the crossing is outside that side
int __cdecl IntersectEdge(int side, int x1, int y1, int x2, int y2, RECT rect);
