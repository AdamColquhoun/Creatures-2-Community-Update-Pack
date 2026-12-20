// GraveyardKit.exe: the kit's error-exception helper. Same library code as in the other kit
// programs. Declarations: src/kit.h.
#include <windows.h>
#include "kit.h"
#include "mfc_app.h"

// RE_CLASS(CKitException)
// RE_HOOK(Show, 0x00407ef0)

// Shows the exception's text in a plain message box (how every kit error reaches the player).
// 0x00407ef0
void CKitException::Show()
{
    AfxMessageBox(message, MB_OK, 0);
}
