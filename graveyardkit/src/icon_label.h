// GraveyardKit.exe: CIconLabel, shared kit code (from ChroniclesKit.exe's stats_controls.h): a static text control that can draw an icon in
// front of or after its text in the parent's font. Members are in src/icon_label.cpp; the DECLARE_MESSAGE_MAP
// members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// A text label that can show a small icon; here it is the New Deaths tab's "<n> new deaths" label.
class CIconLabel : public CStatic {  // vtable 0x0040d858 (GetRuntimeClass is CStatic's)
public:
    int m_iconAlign;    // +0x40 1 = icon at the left of the text, otherwise at the right
    HICON m_hIcon;      // +0x44 NULL when constructed = no icon
    int m_iconWidth;    // +0x48 small-icon width (SM_CXSMICON), set by SetIcon
    int m_iconHeight;   // +0x4c small-icon height (SM_CYSMICON), set by SetIcon

    CIconLabel();
    virtual ~CIconLabel();
    void OnPaint();  // WM_PAINT
    void SetIcon(UINT iconId, int align);  // ScienceKit.exe 0x0040ff30 (ScienceKit.exe / HealthKit.exe only)

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // ChroniclesKit.exe 0x0040c3d0
    static const AFX_MSGMAP messageMap;               // 0x0040d820
    // folded into CScoreBar::_GetBaseMessageMap 0x0040a030 (shared by four message maps; that row's): returns
    // &CWnd::messageMap (CStatic has no message map of its own)
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
};
VALIDATE_SIZE(CIconLabel, 0x50);
VALIDATE_OFFSET(CIconLabel, m_iconAlign, 0x40);
VALIDATE_OFFSET(CIconLabel, m_hIcon, 0x44);
VALIDATE_OFFSET(CIconLabel, m_iconWidth, 0x48);
VALIDATE_OFFSET(CIconLabel, m_iconHeight, 0x4c);
