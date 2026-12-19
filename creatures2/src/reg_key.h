// Creatures2.exe registry key helper: a small wrapper that opens a registry key for one query and closes it again.
// SFCApp::LoadWorldName (src/sfc_app.cpp) uses it to read the name of the world to open from
// "...\Creatures 2\Current World". The game's other settings go through CRegistry (src/registry.h) instead.
// Code 0x0041fbc0 .. 0x0041fc8c. Members are in src/reg_key.cpp.
#pragma once
#include "mfc_app.h"

// One registry key, held only for the length of a query.
class RegKey {
public:
    HKEY m_hKey;  // +0x00 the key Create / QueryValue opened

    // 0x0041fbc0 RegOpenKeyEx(root, path's buffer, KEY_ALL_ACCESS) succeeds: the buffer is released and the key closed again
    bool Exists(CString& path, HKEY root);
    // 0x0041fc10 Create(path, root), RegQueryValueEx(name) into type / data / size, the key closed; true when the query succeeded
    bool QueryValue(BYTE* data, DWORD* size, LPCSTR name, LPCSTR path, DWORD* type, HKEY root);
    // 0x0041fc60 RegCreateKeyEx(root, path, class "", KEY_ALL_ACCESS) into m_hKey; returns m_hKey
    HKEY Create(LPCSTR path, HKEY root);
};
