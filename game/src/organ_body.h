// Creatures2.exe body organ (CBody).
//
// The first organ of every creature's biochemistry (CBiochemistry::m_organs[0]). It holds the receptor, emitter and
// reaction genes that come before the first organ gene in the genome, so it is the "whole body" organ rather than a
// specific one. It differs from COrgan only in that it never gets an organ type from the organ type table: Classify
// always sets type 0.
//
// No DECLARE_SERIAL of its own (GetRuntimeClass is COrgan's); its constructor is inline (CBiochemistry::ExpressGenes
// builds it with COrgan's constructor and the CBody vtables). Members are in src/organ_body.cpp.
#pragma once
#include "organ.h"

class CBody : public COrgan {  // vtables 0x004636c0 and 0x004636b8 (ChemicallyActive)
public:
    // the scalar deleting destructor 0x004066a0 and the destructor 0x004066c0 (a copy of ~COrgan) are compiler-generated
    virtual void Classify();  // 0x00406690, vtable +0x24
};
