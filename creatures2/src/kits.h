// Kit module for Creatures2.exe (only the part reconstructed here). The kits are separate applet programs (OLE
// automation servers such as the Owner's Kit or Health Kit) listed on the kits toolbar and the Tools menu. This module
// loads the list from the registry, opens and closes kits, and sends them game events.
// Functions are in src/kits.cpp; the others are declared where their callers live (src/main_frame.h, src/creature.h,
// src/sfc_doc.h, src/event_status_bar.h).
#pragma once
#include "main_frame.h"

// 0x0045bfd0 the four event values in one DWORD: kind (low byte), event, value, extra (high byte)
DWORD __cdecl PackKitEvent(UINT kind, UINT event, BYTE value, BYTE extra);
// 0x0045bc90 one kit list entry "name|text|description|type|requirements" (fewer fields allowed) into slot (the '|'
// separators are cut in place); the requirements are "127" unless given
void __cdecl ParseKitEntry(char* text, KitSlot* slot);
// 0x0045c000 the event (PackKitEvent) to every open kit, data 0 (each kit tried up to three times; see NotifyKit)
void __cdecl NotifyClients(UINT kind, UINT event, BYTE value, BYTE extra);
// 0x0045c120 the event and its data to one open kit: up to three tries (COleException / COleDispatchException are
// swallowed). The "not responding" box and CloseKit happen when the loop's counter ends at exactly 3, which is when
// the event went through on the second try, not when every try failed (see the ORIGINAL BUG in kits.cpp). Always true
bool __cdecl NotifyKit(int kit, UINT kind, UINT event, BYTE value, BYTE extra, DWORD data);
// 0x0045b710 the "tool" macro command: a kit added to the kit list (registry Tool<n>, NumTools + 1) and the kits reloaded,
// unless the list holds 20 kits or a kit of that name (in the main frame's slots, up to NumTools) is there already. The
// slot goes to the registry as binary; the key's digit is '0' + n, so the 11th kit on is "Tool:", "Tool;", ...
void __cdecl AddKit(const char* name, const char* text, const char* description, char image);
