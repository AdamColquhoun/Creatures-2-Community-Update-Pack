// ObservationKit.exe connection to the running Creatures 2 game (shared kit code, byte-identical to Hatchery.exe's): an MFC
// COleDispatchDriver for the game's automation server "SFC2.OLE", used to send CAOS macros
// (e.g. "dde: putv paus") and read back their text replies. Members are in src/game_link.cpp.
// Embedded in the owning window (CBaseSheet +0x94); constructed and destroyed inline there.
#pragma once
#include "mfc_min.h"
#include "layout_check.h"

// Talks to the game: one CAOS macro in, its text reply out.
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
