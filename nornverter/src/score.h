// CScore (Creatures2.exe declaration): a tally of events in the player's world (eggs hatched, new eggs, deaths, norns
// imported and exported, and a running "streak"), kept by the document and saved with the world. A 28 byte saved
// object; the fifth counter (+0x14) and the fourth (+0x10) are saved as 16 bit values. Members are in src/score.cpp of
// Creatures 2; the DECLARE_SERIAL members are written out.
// NornVerter.exe links none of this code: the declaration is kept from the Creatures 2 source because the ported
// files include it (via src/sfc_doc.h), and the addresses are Creatures2.exe's.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// The six event counters of a world.
class CScore : public CObject {  // vtable Creatures2.exe 0x00465b88, CRuntimeClass Creatures2.exe 0x004737d0
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // Creatures2.exe 0x0044b070
    static const CRuntimeClass classCScore;           // Creatures2.exe 0x004737d0 (its _GetBaseClass, Creatures2.exe 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, Creatures2.exe 0x0044b0e0

    int m_counters[6];   // +0x04, +0x08, +0x0c, +0x10, +0x14, +0x18 (the last one is the running streak)

    CScore();                                         // Creatures2.exe 0x0044b110, calls Reset
    void Reset();                                     // Creatures2.exe 0x0044b170 all six counters to 0
    int GetCounter(int index) const;                  // Creatures2.exe 0x0044b180
    void Increment0();                                // Creatures2.exe 0x0044b1f0 counter 0
    void Increment1();                                // Creatures2.exe 0x0044b200 counter 1
    void Increment2();                                // Creatures2.exe 0x0044b1a0 counter 2, the streak (counter 5) goes down by one while it is positive
    void Increment3();                                // Creatures2.exe 0x0044b1c0 counter 3, the streak goes up by one
    void Increment4();                                // Creatures2.exe 0x0044b1d0 counter 4, the streak goes down by one while it is positive
    void IncrementStreak();                           // Creatures2.exe 0x0044b190 counter 5
    virtual void Serialize(CArchive& ar);             // Creatures2.exe 0x0044b210, vtable +0x08
};
VALIDATE_SIZE(CScore, 0x1c);
VALIDATE_OFFSET(CScore, m_counters, 0x04);
