// ChroniclesKit.exe "Kit" helpers shared by several classes: showing a CKitException to the user.
// Shared library code, byte-identical to Hatchery.exe. Declarations: src/kit.h.
#include <windows.h>
#include "kit.h"
#include "mfc_app.h"

// RE_CLASS(CKitException)
// RE_HOOK(Show, 0x004068c0)

// Shows the exception's message in a standard message box.
// 0x004068c0
void CKitException::Show()
{
    AfxMessageBox(message, 0, 0);
}
