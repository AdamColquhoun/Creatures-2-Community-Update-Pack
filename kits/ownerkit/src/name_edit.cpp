// OwnerKit.exe filtering edit control: the owner page's creature-name box, which drops any typed character that is not
// allowed in a name. Class declaration: src/name_edit.h.
// Message map from BEGIN_MESSAGE_MAP(CNameEdit, CEdit) (MFC 4.2, _AFXDLL; CEdit has no message map of its own, so the
// base resolves to CWnd::messageMap).
// Compiler-generated, not reconstructed as source: 0x00406dd0 scalar deleting destructor; library code: 0x00406e90 CEdit's
// scalar deleting destructor (its vtable copy 0x0040fff0, emitted here for the inline CEdit constructor).
// Identical-code folding: CNameEdit::_GetBaseMessageMap is folded into CScoreBar::_GetBaseMessageMap 0x0040c0b0 (the kept
// copy sits in score_bar.obj; this unit has none: the destructor 0x00406df0 is directly followed by
// GetMessageMap 0x00406e50); this is the class's own copy, without a row.
#include <windows.h>
#include "name_edit.h"

// RE_CLASS(CNameEdit)
// RE_HOOK(CNameEdit, 0x00406d80)
// RE_HOOK(~CNameEdit, 0x00406df0)
// RE_HOOK(GetMessageMap, 0x00406e50)
// RE_HOOK(OnChar, 0x00406e60)

const AFX_MSGMAP_ENTRY CNameEdit::_messageEntries[] = {
    {WM_CHAR, 0, 0, 0, 16 /* AfxSig_vwww */, (AFX_PMSG)(void (CCmdTarget::*)(UINT, UINT, UINT))&CNameEdit::OnChar},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CNameEdit::messageMap = {&CNameEdit::_GetBaseMessageMap, &CNameEdit::_messageEntries[0]};

// folded into CScoreBar::_GetBaseMessageMap 0x0040c0b0 (that row's)
const AFX_MSGMAP* __stdcall CNameEdit::_GetBaseMessageMap()
{
    return &CEdit::messageMap;  // CEdit has no map of its own: this is CWnd::messageMap
}

// Nothing to set up: the owner page fills m_validChars.
// 0x00406d80
CNameEdit::CNameEdit()
{
}

// Nothing to do: the members clean themselves up.
// 0x00406df0
CNameEdit::~CNameEdit()
{
    // Body is empty: the vtable store (0x0040ff30), m_validChars' destructor and CEdit::~CEdit are compiler-generated.
}

// MFC message-map plumbing.
// 0x00406e50
const AFX_MSGMAP* CNameEdit::GetMessageMap() const
{
    return &CNameEdit::messageMap;
}

// WM_CHAR: lets through only allowed characters and backspace.
// LOGIC NOTE: only typing is filtered; text pasted into the box is not checked here.
// 0x00406e60: a character that is not in m_validChars is dropped (not passed to the edit control); backspace always passes
void CNameEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
    if (m_validChars.Find((char)nChar) != -1 || nChar == VK_BACK)
        Default();
}
