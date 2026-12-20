// Launcher.exe: the byte-splitting helpers behind the World Switcher's password scrambling. EncodePassword /
// DecodePassword (src/password_codec.cpp, 0x004019b0 / 0x00401ac0) use them to turn a string into twice as many
// characters and back: SplitByte keeps the even bits (0x55) of a byte in a second byte and its odd bits (0xaa) in the
// first, padding each with random bits; JoinByte puts the two halves back together.
// Neither is an XOR: ((v ^ m) & 0x55) ^ v, as the code computes it, is (v & 0xaa) | (m & 0x55).
// RECONSTRUCTION NOTE: earlier recorded as TransformMaskPair / XorMaskByte (src/bit_utils.cpp); the names are ours.
#include <windows.h>
#include <stdlib.h>

// RE_HOOK(SplitByte, 0x00401bb0)
// RE_HOOK(JoinByte, 0x00401c00)

static const BYTE kEvenBits = 0x55;  // bits 0, 2, 4, 6

// Splits one password byte into two scrambled bytes.
// 0x00401bb0: *evenHalf = the even bits of *value plus random odd bits; *value keeps its odd bits plus random even bits.
// The first rand() pads *evenHalf, the second *value; *value is read again after *evenHalf is written.
void __cdecl SplitByte(BYTE* value, BYTE* evenHalf)
{
    BYTE oddNoise = (BYTE)(rand() % 256);
    BYTE evenNoise = (BYTE)(rand() % 256);
    *evenHalf = (BYTE)((*value & kEvenBits) | (oddNoise & ~kEvenBits));
    *value = (BYTE)((*value & ~kEvenBits) | (evenNoise & kEvenBits));
}

// Rebuilds a password byte from its two scrambled halves.
// 0x00401c00: *value keeps its odd bits and takes the even bits of evenHalf
void __cdecl JoinByte(BYTE* value, BYTE evenHalf)
{
    *value = (BYTE)((*value & ~kEvenBits) | (evenHalf & kEvenBits));
}
