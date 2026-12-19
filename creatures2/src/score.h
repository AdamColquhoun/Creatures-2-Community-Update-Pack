// Creatures2.exe score: a tally of events in the player's world, kept by the document (SFCDoc::m_score) and saved
// with the world. CAOS scripts raise the counters (the "live", "died", "hatc" and "negg" commands in
// src/macro.cpp) and read them back ("scor"); importing and exporting a norn also count (src/creature.cpp).
// Counter meanings, from those callers:
//   0 eggs hatched ("hatc")      1 new eggs ("negg")         2 deaths ("died")
//   3 norns imported            4 norns exported           5 a running total raised by "live" and imports and
//                                                            lowered by deaths and exports: it appears to be the
//                                                            number of norns alive (the code calls it the streak)
// A 28 byte saved object. The fifth counter (+0x14) and the fourth (+0x10) are saved as 16 bit values. Members are
// in src/score.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// The six event counters of a world.
class CScore : public CObject {  // vtable 0x00465b88, CRuntimeClass 0x004737d0
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0044b070
    static const CRuntimeClass classCScore;           // 0x004737d0 (its _GetBaseClass, 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0044b0e0

    int m_counters[6];   // +0x04, +0x08, +0x0c, +0x10, +0x14, +0x18 (the last one is the running streak)

    CScore();                                         // 0x0044b110, calls Reset
    void Reset();                                     // 0x0044b170 all six counters to 0
    int GetCounter(int index) const;                  // 0x0044b180
    void Increment0();                                // 0x0044b1f0 counter 0
    void Increment1();                                // 0x0044b200 counter 1
    void Increment2();                                // 0x0044b1a0 counter 2, the streak (counter 5) goes down by one while it is positive
    void Increment3();                                // 0x0044b1c0 counter 3, the streak goes up by one
    void Increment4();                                // 0x0044b1d0 counter 4, the streak goes down by one while it is positive
    void IncrementStreak();                           // 0x0044b190 counter 5
    virtual void Serialize(CArchive& ar);             // 0x0044b210, vtable +0x08
};
VALIDATE_SIZE(CScore, 0x1c);
VALIDATE_OFFSET(CScore, m_counters, 0x04);
