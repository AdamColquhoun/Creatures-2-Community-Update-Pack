// Creatures2.exe "better" toolbar (CBetterToolBar).
//
// A CFlatToolBar (src/flat_tool_bar.h) that can also hold, in place of a button, a text label or a drop-down list. The
// game uses it for the speech toolbar: a drop-down remembering the last few things typed for the creatures to hear.
// The drop-down's history is saved with the world. Part of the UI library at the bottom of the image. Members are in
// src/better_tool_bar.cpp.
#pragma once
#include "flat_tool_bar.h"

// 0x004508a0 the file being loaded is a version 2 one (g_fileVersion 0x004738e8 == 2; declared only)
BOOL __cdecl IsVersion2File();

#define TBBS_LABEL 0x01000000     // SetButtonInfo: a separator holding the text of string `image`
#define TBBS_COMBOBOX 0x02000000  // SetButtonInfo: a separator holding a combo box `image` pixels wide

// A static control sitting over a toolbar separator. Used for the text labels and as the parent window of each
// drop-down list.
class CBetterStatic : public CStatic {  // vtable 0x004634c4 (scalar deleting destructor 0x004052c0), 0x44 bytes
public:
    int m_index;  // +0x40 the toolbar button it sits on
};
// A drop-down list sitting over a toolbar separator (inside a CBetterStatic).
class CBetterComboBox : public CComboBox {  // vtable 0x004633f0 (scalar deleting destructor 0x004052e0), 0x44 bytes
public:
    int m_index;  // +0x40 the toolbar button it sits on
};

// A flat toolbar that can also show text labels and drop-down lists with a history.
class CBetterToolBar : public CFlatToolBar {  // vtable 0x004632cc, CRuntimeClass 0x00470620 (schema 0x80000002), 0x104 bytes
public:
    // DECLARE_SERIAL members first
    static CObject* __stdcall CreateObject();         // (class 154) 0x00404cb0 new CBetterToolBar
    static const CRuntimeClass classCBetterToolBar;   // 0x00470620 (its _GetBaseClass is folded with CFlatToolBar's GetRuntimeClass)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, (class 154) 0x00404d20

    CFont m_boldFont;    // +0xc8 the combo boxes' font: 12 px bold MS Sans Serif (SYSTEM_FONT when unavailable)
    CFont m_smallFont;   // +0xd0 the labels' font: 8 pt MS Sans Serif
    DWORD m_value;       // +0xd8 Create's second argument (stored, meaning unknown: nothing here reads it)
    CTypedPtrArray<CObArray, CBetterComboBox*> m_combos;  // +0xdc owned (RTTI; vtable 0x004633d8)
    CTypedPtrArray<CObArray, CBetterStatic*> m_labels;    // +0xf0 owned (RTTI; vtable 0x004633c0)

    CBetterToolBar();                                 // (class 154) 0x00404d70 the members only
    // (class 154) vtable +0x04 (scalar deleting 0x00404e00), body 0x00404e30: the combo boxes and labels deleted, the fonts
    virtual ~CBetterToolBar();
    // (class 154) vtable +0x08 0x004055b0 the combo boxes' strings (WORD counts; loading a version 1 file: one combo box)
    virtual void Serialize(CArchive& ar);
    BOOL Create(CWnd* parent, DWORD value, DWORD style, UINT id);  // (class 154) 0x00404f60 the toolbar styles added
    // (class 154) 0x00405090 TBBS_LABEL: AddLabel, TBBS_COMBOBOX: AddComboBox, else CFlatToolBar's
    void SetButtonInfo(int index, UINT id, UINT style, int image);
    void AddComboBox(int index, UINT id, UINT style, int width);   // (class 154) 0x004050e0
    void AddLabel(int index, UINT id, UINT style, UINT stringId);  // (class 154) 0x00405320 (ORIGINAL BUG: its DC is not released)
    void AddToHistory(CString& text, int index);      // (class 154) 0x00405510 the combo box's text first, at most 10 kept
    virtual void ShowText(BOOL show);                 // (class 154) vtable +0xec 0x004057e0 the labels and combo boxes moved

    // DECLARE_MESSAGE_MAP (0x00463290: WM_CREATE; base CFlatToolBar's)
    static const AFX_MSGMAP messageMap;
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30, (class 154) 0x00404d60
    int OnCreate(LPCREATESTRUCT cs);                  // (class 154) 0x00404fa0 the two fonts
};
VALIDATE_SIZE(CBetterToolBar, 0x104);
VALIDATE_OFFSET(CBetterToolBar, m_boldFont, 0xc8);
VALIDATE_OFFSET(CBetterToolBar, m_combos, 0xdc);
VALIDATE_OFFSET(CBetterToolBar, m_labels, 0xf0);
