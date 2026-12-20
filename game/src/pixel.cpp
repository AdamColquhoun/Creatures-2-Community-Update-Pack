// Creatures 2 16-bit pixel conversion.
//
// Two helpers that pack a 24-bit colour into one 16-bit screen pixel, for the two high-colour layouts a display card
// may use: 5-5-5 (5 bits per channel) and 5-6-5 (6 bits of green). The game picks the right one from the display
// mode (see src/display_mode.cpp); the blackboard uses them to colour its text and paper.
//
// The input is an 0x00bbggrr colour; the result has red in the low bits. Declarations are in src/image.h.
#include <windows.h>
#include "image.h"

// RE_HOOK(ToPixel555, 0x004395b0)
// RE_HOOK(ToPixel565, 0x004395e0)

// Packs a colour as 5-5-5: the top 5 bits of each byte, red in bits 0-4, green in 5-9, blue in 10-14.
// 0x004395b0
WORD __cdecl ToPixel555(DWORD rgb)
{
    return (WORD)((((rgb >> 3 & 0x1f0000) | (rgb & 0xf800)) >> 3 | (rgb & 0xf8)) >> 3);
}

// Packs a colour as 5-6-5: red in bits 0-4, the top 6 bits of green in 5-10, blue in 11-15.
// 0x004395e0
WORD __cdecl ToPixel565(DWORD rgb)
{
    return (WORD)((((rgb >> 3 & 0x1f0000) | (rgb & 0xfc00)) >> 2 | (rgb & 0xf8)) >> 3);
}
