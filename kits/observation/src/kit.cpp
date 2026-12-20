// ObservationKit.exe: CKitException, the error type every kit throws (the same small library as in the other kits,
// byte-identical to Hatchery.exe's). Declarations: src/kit.h.
#include <windows.h>
#include "kit.h"
#include "mfc_app.h"

// RE_CLASS(CKitException)
// RE_HOOK(Show, 0x004073c0)

// Shows the exception's text to the player in a plain OK message box.
// 0x004073c0
void CKitException::Show()
{
    AfxMessageBox(message, 0, 0);
}
