// Creatures2.exe word list: a list of words or phrases kept as one '|' separated string, for example "hello|goodbye|".
//
// The list comes from a string resource in the executable (loaded the first time an item is asked for) or from a text
// given to the constructor. An "encoded" resource has its lower-case letters scrambled in the executable, presumably so
// the words are not readable with a resource viewer; they are swapped back through a fixed key when loaded.
//
// Members are in src/word_list.cpp.
#pragma once
#include "mfc_app.h"

// A '|' separated list of strings, read item by item with GetItem.
class WordList {
public:
    UINT m_id;                                   // +0x00 the string resource (left unset by the text constructor)
    CString m_text;                              // +0x04 the list (loaded on first use)
    BYTE m_encoded;                              // +0x08 the resource's letters are encoded
    WordList(UINT id, BYTE encoded);             // 0x0045db10 (the list loads on first use)
    // 0x0045db30 the given text (" " when it is empty); m_id is left alone
    WordList(const char* text, BYTE encoded);
    // 0x0045dba0 item `index` (the text up to the next '|'); FALSE when the list does not load or the item is missing or
    // not closed by a '|' (the item then holds what was read)
    BOOL GetItem(int index, CString& item);
    // 0x0045dc30 an empty list loads its resource (LoadString's result; an encoded one is decoded); a CException is
    // reported and gives FALSE
    BOOL Load();
};
