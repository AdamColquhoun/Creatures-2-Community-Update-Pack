// Creatures2.exe Simple MAPI loader: the e-mail support behind the game's "send by mail" command (SFCDoc::OnSendMail,
// src/sfc_doc.cpp), which mails a creature as an attachment.
// At start-up it binds MAPISendMail / MAPILogon / MAPILogoff from MAPI32.DLL when win.ini [MAIL] MAPI is set, the
// usual sign that a mail client is installed. One global instance (0x004804f8), read directly by its users: sfc_doc.h
// names its fields as the separate globals g_mapiSendMail, g_mapiLogon, g_mapiLogoff and g_mapiLibrary.
// Members: src/mapi.cpp.
#pragma once
#include <windows.h>
#include "layout_check.h"
#ifdef CMAPI
#undef CMAPI  // MinGW apisetcconv.h defines it as a declaration specifier
#endif

// The three Simple MAPI entry points, all NULL when mail is unavailable.
class CMAPI {  // vtable 0x00466404 (one slot: the scalar deleting destructor 0x0044bc10), 0x14 bytes
public:
    FARPROC m_pfnSendMail;  // +0x04 MAPISendMail
    FARPROC m_pfnLogon;     // +0x08 MAPILogon
    FARPROC m_pfnLogoff;    // +0x0c MAPILogoff
    HMODULE m_hLibrary;     // +0x10 MAPI32.DLL, NULL when unavailable

    CMAPI();           // 0x0044bb60
    virtual ~CMAPI();  // 0x0044bc30
};
VALIDATE_SIZE(CMAPI, 0x14);
VALIDATE_OFFSET(CMAPI, m_hLibrary, 0x10);

extern CMAPI g_mapi;  // 0x004804f8 (dynamic initializer 0x0044be30 / atexit destructor 0x0044be60: compiler-generated)
