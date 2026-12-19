// PersistentObject, shared with Creatures 2: the base class of the saved game objects. A CObject without
// DECLARE_DYNAMIC whose virtual table (Creatures2.exe 0x0046324c: CObject's GetRuntimeClass and Serialize) is stored by
// the derived classes' constructors before their own. The class record of each derived class names CObject as its base.
// RECONSTRUCTION NOTE: the name PersistentObject is invented; the original's name for this class is not known.
#pragma once
#include "mfc_app.h"

// An empty layer between CObject and the saved game classes.
class PersistentObject : public CObject {  // vtable Creatures2.exe 0x0046324c
public:
};
