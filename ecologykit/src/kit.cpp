// EcologyKit.exe: the kit's error-message exception, shared library code used by all the kit programs.
// Declarations: src/kit.h.
#include <windows.h>
#include "kit.h"
#include "mfc_app.h"

// RE_CLASS(CKitException)
// RE_HOOK(Show, 0x00408580)

// Shows the exception's text in a message box (the kits' standard way of reporting a failed game link).
// 0x00408580
void CKitException::Show()
{
    AfxMessageBox(message, MB_OK, 0);
}

