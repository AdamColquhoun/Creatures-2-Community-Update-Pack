// Hatchery.exe kit exception helper. Declarations: kit.h.
#include <windows.h>
#include "kit.h"
#include "mfc_app.h"

// RE_CLASS(CKitException)
// RE_HOOK(Show, 0x00404ec0)

// Shows the exception's message in a message box.
// 0x00404ec0
void CKitException::Show()
{
    AfxMessageBox(message, MB_OK, 0);
}
