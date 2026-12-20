// Creatures2.exe body organ (CBody): the creature's first, general-purpose organ. Class declaration:
// src/organ_body.h; everything else it does is inherited from COrgan (src/organ.cpp).
#include <windows.h>
#include "organ_body.h"

// RE_CLASS(CBody)
// RE_HOOK(Classify, 0x00406690)

// The body is always organ type 0, whatever genes it holds; it never consults the organ type table.
// 0x00406690
void CBody::Classify()
{
    m_type = 0;
}
