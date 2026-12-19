// World geometry helpers for Creatures2.exe: wrapping-aware point, rectangle and distance maths for a world that
// wraps round horizontally. Declarations and per-function notes: src/world_geometry.h.
// The globals g_defaultEntityField10 / g_defaultEntityField14 are data (0x004805a4 / 0x0048050c), not defined here.
#include <windows.h>
#include <stdlib.h>
#include "world_geometry.h"



// Wraps an x position back into the world after a move of less than one world width.
// 0x0041fcc0
void __cdecl WrapX(int* x)
{
    int value = *x;
    if (g_defaultEntityField10 <= value) {
        *x = value - g_defaultEntityField10;
        return;
    }
    if (value < 0) {
        *x = value + g_defaultEntityField10;
    }
    return;
}

// TRUE when the point lies inside the rectangle, which may wrap past the world's right edge.
// 0x0041fce0
BOOL __cdecl PtInWorldRect(RECT* rect, POINT* point)
{
    if (rect->right < g_defaultEntityField10) {
        return PtInRect(rect, *point);
    }
    if (point->y < rect->top || rect->bottom <= point->y ||
        (rect->right - g_defaultEntityField10 <= point->x && point->x < rect->left)) {
        return FALSE;
    }
    return TRUE;
}

// TRUE when two rectangles overlap; either may wrap past the world's right edge.
// 0x0041fd40
BOOL __cdecl WorldRectsOverlap(RECT* a, RECT* b)
{
    int iVar1;
    int iVar2;

    if (a->bottom <= b->top) {
        return 0;
    }
    if (b->bottom <= a->top) {
        return 0;
    }
    iVar1 = a->right;
    if (iVar1 < g_defaultEntityField10) {
        if (b->right < g_defaultEntityField10) {
            if (b->right <= a->left) {
                return 0;
            }
            iVar2 = b->left;
            goto joined;
        }
        if (g_defaultEntityField10 <= iVar1) goto bothCheck;
    }
    else {
bothCheck:
        if (g_defaultEntityField10 <= b->right) {
            return 1;
        }
        if (g_defaultEntityField10 <= iVar1) {
            if (b->left < iVar1 - g_defaultEntityField10) {
                return 1;
            }
            if (a->left < b->right) {
                return 1;
            }
            return 0;
        }
    }
    if (a->left < b->right - g_defaultEntityField10) {
        return 1;
    }
    iVar2 = b->left;
joined:
    if (iVar2 < iVar1) {
        return 1;
    }
    return 0;
}

// Clips a to b (both may wrap); FALSE when they do not overlap.
// ORIGINAL BUG: when only b wraps, the clipped left / right are written into b, not a (top / bottom still go to
// a). The one caller (sfc_doc.cpp, the creature snapshot) reads only a, so when the main view spans the world's
// seam and the creature does not, its rectangle is not clipped horizontally to the view.
// 0x0041fdc0
BOOL __cdecl IntersectWorldRect(RECT* a, RECT* b)
{
    int iVar1;
    int iVar2;

    if (a->bottom <= b->top) {
        return 0;
    }
    if (b->bottom <= a->top) {
        return 0;
    }
    iVar1 = a->right;
    if (iVar1 < g_defaultEntityField10) {
        if (g_defaultEntityField10 <= b->right) {
            if (g_defaultEntityField10 <= iVar1) goto LAB_0041fe29;
            goto LAB_0041fe73;
        }
        if (b->right <= a->left) {
            return 0;
        }
        iVar2 = b->left;
        if (iVar1 <= iVar2) {
            return 0;
        }
        if (a->left < iVar2) {
LAB_0041fe13:
            a->left = iVar2;
        }
    }
    else {
LAB_0041fe29:
        if (b->right < g_defaultEntityField10) {
            if (g_defaultEntityField10 <= iVar1) {
                iVar1 = iVar1 - g_defaultEntityField10;
                if ((iVar1 <= b->left) && (b->right <= a->left)) {
                    return 0;
                }
                if (a->left < b->right) {
                    a->right = b->right;
                    if (a->left < b->left) {
                        a->left = b->left;
                    }
                }
                else {
                    a->left = b->left;
                    if (b->right < iVar1) {
                        iVar1 = b->right;
                    }
                    a->right = iVar1;
                }
                goto LAB_0041fea3;
            }
LAB_0041fe73:
            iVar2 = b->right - g_defaultEntityField10;
            if ((iVar2 <= a->left) && (iVar1 <= b->left)) {
                return 0;
            }
            if (b->left < iVar1) {
                b->right = iVar1;
                if (b->left < a->left) {
                    b->left = a->left;
                }
            }
            else {
                b->left = a->left;
                iVar1 = a->right;
                if (iVar2 <= a->right) {
                    iVar1 = iVar2;
                }
                b->right = iVar1;
            }
            goto LAB_0041fea3;
        }
        iVar2 = b->left;
        if (a->left < iVar2) goto LAB_0041fe13;
    }
    if (b->right < iVar1) {
        a->right = b->right;
    }
LAB_0041fea3:
    if (a->top < b->top) {
        a->top = b->top;
    }
    if (b->bottom < a->bottom) {
        a->bottom = b->bottom;
    }
    return 1;
}

// The bounding rectangle of a and b, either of which may wrap.
// 0x0041fed0
RECT __cdecl UnionWorldRect(RECT* a, RECT* b)
{
    RECT result;
    int left, right, top, bottom;
    int iVar1, iVar2;

    left = a->left;
    right = a->right;
    top = a->top;
    if (b->top < a->top) {
        top = b->top;
    }
    bottom = a->bottom;
    if (a->bottom < b->bottom) {
        bottom = b->bottom;
    }
    iVar1 = a->right;
    if (iVar1 < g_defaultEntityField10) {
        iVar2 = b->right;
        if (g_defaultEntityField10 <= iVar2) {
            if (g_defaultEntityField10 <= iVar1) goto LAB_0041ff28;
            goto LAB_0041ff60;
        }
    } else {
LAB_0041ff28:
        iVar2 = b->right;
        if (iVar2 < g_defaultEntityField10) {
            if (g_defaultEntityField10 <= iVar1) {
                if (a->left < b->right) {
                    if (b->left < left) {
                        left = b->left;
                    }
                } else {
                    iVar1 = g_defaultEntityField10 + b->right;
                    if (right < iVar1) {
                        right = iVar1;
                    }
                }
                goto LAB_0041ff80;
            }
LAB_0041ff60:
            iVar2 = b->left;
            if (iVar2 < iVar1) {
                right = b->right;
                if (iVar2 < left) {
                    left = iVar2;
                }
            } else {
                right = g_defaultEntityField10 + iVar1;
                left = iVar2;
                if (g_defaultEntityField10 + iVar1 <= b->right) {
                    right = b->right;
                }
            }
            goto LAB_0041ff80;
        }
    }
    if (b->left < left) {
        left = b->left;
    }
    if (right < iVar2) {
        right = iVar2;
    }
LAB_0041ff80:
    result.left = left;
    result.top = top;
    result.right = right;
    result.bottom = bottom;
    return result;
}

// Grows a rectangle by 32 pixels on every side (e.g. a margin round something being redrawn), wrapping a
// negative left edge and clamping top and bottom to the world.
// 0x0041ffb0
void __cdecl InflateWorldRect(RECT* rect)
{
    rect->left -= 32;
    rect->top -= 32;
    rect->right += 32;
    rect->bottom += 32;
    if (rect->left < 0) {
        rect->left += g_defaultEntityField10;
        rect->right += g_defaultEntityField10;
    }
    if (rect->top < 0)
        rect->top = 0;
    if (rect->bottom > g_defaultEntityField14)
        rect->bottom = g_defaultEntityField14;
}

// Rotates a rectangle's x coordinates by half a world, which moves the wrap-round seam to the world's middle so
// that rectangles near the seam can be compared with plain arithmetic. Callers apply it to both rectangles.
// LOGIC NOTE: left and right are moved independently, so a rectangle straddling x = width / 2 ends up with
// right < left. The callers only use it when the things compared are more than half a world apart, i.e. near the seam.
// 0x00420020
void __cdecl WrapRect(RECT* rect)
{
    int half = g_defaultEntityField10 / 2;
    if (half <= rect->left) {
        half = -half;
    }
    rect->left = rect->left + half;
    int right = rect->right;
    int half2 = g_defaultEntityField10 / 2;
    if (right < half2) {
        rect->right = right + half2;
        return;
    }
    rect->right = right - half2;
    return;
}

// The horizontal distance x1 - x2 (its absolute value when `absolute`), measured after rotating both positions by
// half a world as WrapRect does, so that points either side of the seam (x = 0) come out close.
// ORIGINAL BUG: the rotation is applied unconditionally, which moves the seam to the middle of the world instead
// of removing it. Two points either side of x = width / 2 (4176 in an 8352-wide world) come out almost a world
// apart (e.g. 4170 and 4180 give 8342), so reach, carry and lift-distance checks fail there.
// 0x00420060
int __cdecl WorldDeltaX(int x1, int x2, BOOL absolute)
{
    int half = g_defaultEntityField10 / 2;
    int offset1 = half;
    if (half <= x1) {
        offset1 = -half;
    }
    unsigned int a = x1 + offset1;
    int offset2 = half;
    if (half <= x2) {
        offset2 = -half;
    }
    unsigned int b = x2 + offset2;
    if (absolute != 0) {
        a = a - b;              // branch-free absolute value: (d ^ sign) - sign
        b = (int)a >> 31;
        a = a ^ b;
    }
    return a - b;
}

// Where the segment (x1, y1) - (x2, y2) crosses one side of rect: side 0 left / 1 right give a y, 2 top /
// 3 bottom give an x; -1 when the crossing lies outside that side.
// LOGIC NOTE: divides by dx (sides 0, 1) or dy (sides 2, 3) without a zero check; the only caller,
// CRoom::FindExit, picks a side only when the matching delta is non-zero.
// 0x004200a0
int __cdecl IntersectEdge(int side, int x1, int y1, int x2, int y2, RECT rect)
{
    int dx = x2 - x1;
    int dy = y2 - y1;
    int base = 0;
    int offset;
    switch (side) {
    case 0:
        base = y1;
        offset = (rect.left - x1) * dy / dx;
        break;
    case 1:
        base = y1;
        offset = (rect.right - x1 - 1) * dy / dx;
        break;
    case 2:
        base = x1;
        offset = (rect.top - y1) * dx / dy;
        break;
    case 3:
        base = x1;
        offset = (rect.bottom - y1 - 1) * dx / dy;
        break;
    default:  // ORIGINAL QUIRK: an unknown side yields `side` itself as the answer (never used)
        base = 0;
        offset = side;
        break;
    }
    int result = base + offset;
    if (side == 0 || side == 1) {
        if (result < rect.top || result >= rect.bottom) {
            return -1;
        }
    } else if (result < rect.left || result >= rect.right) {
        return -1;
    }
    return result;
}
