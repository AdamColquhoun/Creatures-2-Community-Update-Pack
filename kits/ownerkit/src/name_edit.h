// OwnerKit.exe filtering edit control: the owner page's name box (COwnerPage member at +0x38c,
// constructed by COwnerPage's constructor at 0x00408390). A CEdit that passes a typed character on only when it is one of
// m_validChars (COwnerPage::OnInitDialog fills it: letters, digits, " _?!" and the Latin-1 letters 0xc0..0xff, 0xbf, 0xa1)
// or a backspace. No DECLARE_DYNAMIC (GetRuntimeClass is CEdit's); the class name is not in the binary.
// Members are in src/name_edit.cpp; the DECLARE_MESSAGE_MAP members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// An edit box that only accepts the characters allowed in a creature's name.
class CNameEdit : public CEdit {  // vtable 0x0040ff30 (CEdit's own copy 0x0040fff0)
public:
    CString m_validChars;  // +0x40 the characters OnChar lets through

    CNameEdit();
    virtual ~CNameEdit();
    void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);  // WM_CHAR

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040ff00
    static const AFX_MSGMAP messageMap;               // 0x0040fef8
    // folded into CScoreBar::_GetBaseMessageMap 0x0040c0b0 (that row's): returns &CEdit::messageMap, which is
    // CWnd::messageMap (CEdit has no message map of its own)
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
};
VALIDATE_SIZE(CNameEdit, 0x44);
VALIDATE_OFFSET(CNameEdit, m_validChars, 0x40);
