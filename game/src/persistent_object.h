// Creatures2.exe base class of the objects that are saved to file (for example the game log, src/game_log.h).
// It adds nothing to MFC's CObject: it exists because the original has a separate intermediate class here.
// It is a CObject without DECLARE_DYNAMIC whose virtual table (0x0046324c: CObject's GetRuntimeClass and Serialize)
// is stored by the derived classes' constructors before their own. The class record of each derived class names
// CObject as its base.
// RECONSTRUCTION NOTE: the name PersistentObject is invented; the original's name for this class is not known.
#pragma once
#include "mfc_app.h"

// An empty layer between CObject and the saved game classes.
class PersistentObject : public CObject {  // vtable 0x0046324c
public:
};
