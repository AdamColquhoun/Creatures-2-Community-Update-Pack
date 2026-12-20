// Creatures2.exe Simple MAPI loader: finds the system's mail support for the game's "send by mail" command.
// Class declaration: src/mapi.h.
// Compiler-generated, not reconstructed as source: 0x0044bc10 scalar deleting destructor; 0x0044be30 / 0x0044be40 /
// 0x0044be50 / 0x0044be60 the g_mapi constructor call and atexit registration.
#include <windows.h>
#include "mapi.h"

// RE_CLASS(CMAPI)
// RE_HOOK(CMAPI, 0x0044bb60)
// RE_HOOK(~CMAPI, 0x0044bc30)

CMAPI g_mapi;  // constructed before WinMain runs, so MAPI is looked for at start-up

// Loads MAPI32.DLL and looks up the three functions, but only when win.ini says MAPI is installed and the DLL can
// be found on the search path. If any one function is missing the DLL is released again and all are left NULL,
// so users need only test m_hLibrary.
// 0x0044bb60
CMAPI::CMAPI()
{
    m_hLibrary = NULL;
    m_pfnSendMail = NULL;
    m_pfnLogon = NULL;
    m_pfnLogoff = NULL;

    if (GetProfileIntA("MAIL", "MAPI", 0) != 0)
    {
        if (SearchPathA(NULL, "MAPI32.DLL", NULL, 0, NULL, NULL) != 0)
        {
            m_hLibrary = LoadLibraryA("MAPI32.DLL");
            if (m_hLibrary != NULL)
            {
                m_pfnSendMail = GetProcAddress(m_hLibrary, "MAPISendMail");
                m_pfnLogon = GetProcAddress(m_hLibrary, "MAPILogon");
                m_pfnLogoff = GetProcAddress(m_hLibrary, "MAPILogoff");
                if (m_pfnSendMail == NULL || m_pfnLogon == NULL || m_pfnLogoff == NULL)
                {
                    FreeLibrary(m_hLibrary);
                    m_hLibrary = NULL;
                    m_pfnSendMail = NULL;
                    m_pfnLogon = NULL;
                    m_pfnLogoff = NULL;
                }
            }
        }
    }
}

// Releases MAPI32.DLL at program exit.
// 0x0044bc30
CMAPI::~CMAPI()
{
    if (m_hLibrary != NULL)
    {
        FreeLibrary(m_hLibrary);
    }
}
