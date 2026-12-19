// BreedersKit.exe: CKitException, the error type every kit throws (the same small library as in the other kits).
// Declaration: src/kit.h.
#include <windows.h>
#include "kit.h"
#include "mfc_app.h"

// RE_CLASS(CKitException)
// RE_HOOK(Show, 0x00409650)

// Shows the exception's text to the player in a plain OK message box.
// 0x00409650
void CKitException::Show()
{
    AfxMessageBox(message, MB_OK, 0);
}

