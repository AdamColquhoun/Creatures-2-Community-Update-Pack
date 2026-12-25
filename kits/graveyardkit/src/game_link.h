// GraveyardKit.exe: connection to the running Creatures 2 game (same code as Hatchery.exe and the
// other kits). An MFC COleDispatchDriver for the game's automation server "SFC2.OLE", used to send
// CAOS macros (e.g. "dde: putv paus") and read back their text replies. Members: src/game_link.cpp.
// Embedded in the owning window (CBaseSheet +0x94); constructed and destroyed inline there.
#pragma once
#include "mfc_min.h"
#include "layout_check.h"

// Thin wrapper over the game's OLE automation interface.
class GameLink : public COleDispatchDriver {
public:
    BSTR buffer;  // +0x08 0x2000-byte BSTR allocated by Connect, freed by Disconnect

    GameLink() : buffer(NULL) {}
    BOOL Macro(short type, LPCSTR macro, BSTR* reply);  // automation method, DISPID 10
    BOOL Connect();
    void Disconnect();
    LPCSTR SendMacro(LPCSTR macro);
    LPCSTR SendMacroOnce(LPCSTR macro);
};
VALIDATE_SIZE(GameLink, 0xc);
VALIDATE_OFFSET(GameLink, m_lpDispatch, 0x0);
VALIDATE_OFFSET(GameLink, m_bAutoRelease, 0x4);
VALIDATE_OFFSET(GameLink, buffer, 0x8);
