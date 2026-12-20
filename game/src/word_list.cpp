// Creatures2.exe word list: a '|' separated list of strings. Class declaration and overview: src/word_list.h.
//
// Compiler-generated, not reconstructed as source: the catch funclet 0x0045dd4a of Load and the inline destructor.
#include <windows.h>
#include "word_list.h"

// RE_CLASS(WordList)
// RE_HOOK(GetItem, 0x0045dba0)
// RE_HOOK(Load, 0x0045dc30)
// Also here, installed by hand (overloaded constructors; the validation tools cannot name them): WordList(UINT, BYTE) 0x0045db10,
// WordList(const char*, BYTE) 0x0045db30

// A list that will be loaded from string resource id the first time it is used.
// 0x0045db10
WordList::WordList(UINT id, BYTE encoded)
{
    m_encoded = encoded;
    m_id = id;
}

// A list made from the given text. An empty text becomes " ", so that Load treats the list as already loaded and
// never looks at m_id, which this constructor does not set.
// 0x0045db30
WordList::WordList(const char* text, BYTE encoded)
{
    m_encoded = encoded;
    m_text = text;
    if (m_text.GetLength() == 0) {
        m_text = " ";
    }
}

// Copies item number index (counting from 0) into item. Returns FALSE when the list will not load or the item does
// not exist.
// LOGIC NOTE: every item, including the last, must be followed by a '|'. An item that runs to the end of the text
// without one gives FALSE, although item then holds its text.
// 0x0045dba0
BOOL WordList::GetItem(int index, CString& item)
{
    if (!Load()) {
        return FALSE;
    }
    item.Empty();
    int bars = 0;
    int pos = 0;
    int length = m_text.GetLength();
    if (index != 0) {
        do {  // skip past index '|' characters
            if (length <= pos) {
                return FALSE;
            }
            if (m_text[pos++] == '|') {
                bars++;
            }
        } while (bars != index);
    }
    if (pos >= length) {
        return FALSE;
    }
    while (m_text[pos] != '|') {
        item += m_text[pos];
        pos++;
        if (length <= pos) {
            return FALSE;
        }
    }
    return TRUE;
}

// Loads the list from its string resource if it is still empty, decoding it when it is encoded. Returns the
// LoadString result (TRUE when the list was already loaded).
// RECONSTRUCTION NOTE: in the original the body sits in a try block whose compiler-generated catch handler
// (0x0045dd4a) reports a CException and makes Load return FALSE; the handler is not written out here.
// 0x0045dc30
BOOL WordList::Load()
{
    BOOL ok = TRUE;
    if (m_text.GetLength() == 0) {
        ok = m_text.LoadString(m_id);
        if (m_encoded) {
            int length = m_text.GetLength();
            char* p = m_text.GetBuffer(length);
            for (int i = 0; i < length; i++, p++) {
                if (*p > '`' && *p < '{') {  // 'a' .. 'z'
                    char key[26] = {'y', 'z', 'w', 'x', 'u', 'v', 's', 't', 'q', 'r', 'o', 'p', 'm', 'n', 'k', 'l', 'i', 'j', 'g', 'h', 'e', 'f', 'c', 'd', 'a', 'b'};
                    *p = key[*p - 'a'];  // the key swaps letters in pairs (a<->y, b<->z, c<->w, ...), so it is its own inverse
                }
            }
            m_text.ReleaseBuffer(-1);
        }
    }
    return ok;
}
