// Creatures2.exe "better" toolbar (CBetterToolBar). Class declaration: src/better_tool_bar.h.
//
// Adds text labels and drop-down lists (combo boxes) to a flat toolbar. Each is placed over a separator "button" of
// the right width, so the toolbar control leaves room for it. The game's speech toolbar (g_speechBar) has one
// drop-down whose recent entries are kept by AddToHistory and saved with the world (src/sfc_doc.cpp).
//
// IMPLEMENT_SERIAL(CBetterToolBar, CFlatToolBar, VERSIONABLE_SCHEMA | 2) and its message map are expanded by hand
// (MFC 4.2, _AFXDLL). Compiler-generated, not reconstructed as source: 0x00404c90 dynamic initializer, 0x00404e00
// scalar deleting destructor, the CBetterStatic / CBetterComboBox scalar deleting destructors 0x004052c0 / 0x004052e0.
#include <windows.h>
#include <string.h>
#include "better_tool_bar.h"

// RE_CLASS(CBetterToolBar)
// RE_HOOK(CreateObject, 0x00404cb0)
// RE_HOOK(GetRuntimeClass, 0x00404d20)
// RE_HOOK(GetMessageMap, 0x00404d60)
// RE_HOOK(CBetterToolBar, 0x00404d70)
// RE_HOOK(~CBetterToolBar, 0x00404e30)
// RE_HOOK(Create, 0x00404f60)
// RE_HOOK(OnCreate, 0x00404fa0)
// RE_HOOK(SetButtonInfo, 0x00405090)
// RE_HOOK(AddComboBox, 0x004050e0)
// RE_HOOK(AddLabel, 0x00405320)
// RE_HOOK(AddToHistory, 0x00405510)
// RE_HOOK(Serialize, 0x004055b0)
// RE_HOOK(ShowText, 0x004057e0)

static CRuntimeClass* __stdcall CBetterToolBar_GetBaseClass()  // folded with CFlatToolBar::GetRuntimeClass (0x00404d10)
{
    return RUNTIME_CLASS(CFlatToolBar);
}

const CRuntimeClass CBetterToolBar::classCBetterToolBar = {"CBetterToolBar", sizeof(CBetterToolBar), 0x80000002, &CBetterToolBar::CreateObject,
                                                           &CBetterToolBar_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CBetterToolBar(RUNTIME_CLASS(CBetterToolBar));

// The window messages the toolbar handles.
// 0x00463298: ON_WM_CREATE (AfxSig_is 9); the base map getter is folded with CFlatToolBar::GetMessageMap (0x00404d50)
static const AFX_MSGMAP_ENTRY CBetterToolBar_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, 9, (AFX_PMSG)(int (CWnd::*)(LPCREATESTRUCT))(int (CBetterToolBar::*)(LPCREATESTRUCT))&CBetterToolBar::OnCreate},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
static const AFX_MSGMAP* __stdcall CBetterToolBar_GetBaseMessageMap()
{
    return &CFlatToolBar::messageMap;
}
const AFX_MSGMAP CBetterToolBar::messageMap = {&CBetterToolBar_GetBaseMessageMap, CBetterToolBar_messageEntries};

// MFC dynamic creation (DECLARE_SERIAL): a new, empty toolbar.
// 0x00404cb0
CObject* __stdcall CBetterToolBar::CreateObject()
{
    return new CBetterToolBar;
}

// MFC run-time type information: this class's CRuntimeClass.
// 0x00404d20
CRuntimeClass* CBetterToolBar::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CBetterToolBar::classCBetterToolBar;
}

// MFC message map lookup: this class's map (WM_CREATE).
// 0x00404d60
const AFX_MSGMAP* CBetterToolBar::GetMessageMap() const
{
    return &CBetterToolBar::messageMap;
}

static const int COMBO_DROPDOWN_BOTTOM = 0x61;  // the combo box rectangle's bottom: its drop-down list height

// Nothing to do beyond constructing the members (the fonts and the two control lists).
// 0x00404d70
CBetterToolBar::CBetterToolBar()
{
}

// Deletes the drop-down lists and labels the toolbar created, then frees the two fonts.
// 0x00404e30
CBetterToolBar::~CBetterToolBar()
{
    // Each list is emptied from the front, as many times as it had elements at the start.
    for (int n = m_combos.GetSize(); n > 0; n--) {
        CObject* combo = m_combos.GetAt(0);
        m_combos.RemoveAt(0, 1);
        delete combo;
    }
    for (int n = m_labels.GetSize(); n > 0; n--) {
        CObject* label = m_labels.GetAt(0);
        m_labels.RemoveAt(0, 1);
        delete label;
    }
    m_boldFont.DeleteObject();
    m_smallFont.DeleteObject();
}

// Creates the toolbar window as a child of `parent`, docked at the top with tooltips and fly-by help.
// 0x00404f60
BOOL CBetterToolBar::Create(CWnd* parent, DWORD extra, DWORD style, UINT id)
{
    if (!CToolBar::Create(parent, style | 0x50002830, id)) {  // WS_CHILD | WS_VISIBLE | CBRS_ALIGN_TOP | CBRS_BORDER_BOTTOM | CBRS_FLYBY | CBRS_TOOLTIPS
        return FALSE;
    }
    m_value = extra;
    return TRUE;
}

// Like CToolBar::SetButtonInfo, plus two extra style bits: TBBS_LABEL puts a text label (string `image`) at `index`,
// TBBS_COMBOBOX a drop-down list `image` pixels wide.
// 0x00405090
void CBetterToolBar::SetButtonInfo(int index, UINT id, UINT style, int image)
{
    if (style & TBBS_LABEL) {
        AddLabel(index, id, style, image);
        return;
    }
    if (!(style & TBBS_COMBOBOX)) {
        CFlatToolBar::SetButtonInfo(index, id, style, image);
        return;
    }
    AddComboBox(index, id, style, image);
}

// Inserts a separator of `width` pixels at `index` and puts a drop-down list over it, inside a borderless static
// control of the same size. The list uses the bold font.
// 0x004050e0
void CBetterToolBar::AddComboBox(int index, UINT id, UINT style, int width)
{
    TBBUTTON button;
    // RECONSTRUCTION NOTE: bReserved[0] appears to be used as a private tag (the drop-down's number; 0xff for a label).
    // The toolbar control ignores it.
    button.bReserved[0] = (BYTE)m_combos.GetSize();
    button.iBitmap = 0;
    button.idCommand = 0;
    button.fsState = TBSTATE_ENABLED;
    button.fsStyle = TBSTYLE_SEP;
    button.bReserved[1] = 0;
    button.dwData = 0;
    button.iString = 0;
    SendMessage(m_hWnd, TB_INSERTBUTTON, index, (LPARAM)&button);

    CFlatToolBar::SetButtonInfo(index, id, TBBS_SEPARATOR, width);

    RECT rect;
    GetItemRect(index, &rect);

    CBetterStatic* label = new CBetterStatic;
    label->m_index = index;
    if (!label->Create(NULL, WS_CHILD | WS_VISIBLE | SS_CENTERIMAGE | SS_NOPREFIX, rect, this, id)) {
        delete label;
        return;
    }
    m_labels.SetAtGrow(m_labels.GetSize(), label);

    RECT comboRect;
    comboRect.left = 0;
    comboRect.top = 3;
    comboRect.right = rect.right - rect.left;
    comboRect.bottom = COMBO_DROPDOWN_BOTTOM;  // for a drop-down list the height includes the open list

    CBetterComboBox* combo = new CBetterComboBox;
    combo->m_index = index;
    // LOGIC NOTE: the drop-down's parent is the static control, not the toolbar, so its notifications go to the static,
    // which ignores them. The game reads the drop-down directly instead (AddToHistory).
    if (!combo->Create(WS_VISIBLE | WS_VSCROLL | WS_TABSTOP | CBS_DROPDOWNLIST, comboRect, label, id)) {
        delete combo;
        return;
    }
    m_combos.SetAtGrow(m_combos.GetSize(), combo);
    ::SendMessageA(combo->m_hWnd, WM_SETFONT, (WPARAM)m_boldFont.GetSafeHandle(), TRUE);
}

// Inserts a separator just wide enough for string `stringId` (padded with a space each side, in the small font) at
// `index`, and puts a static text control showing it over the separator.
// ORIGINAL BUG: the window DC taken with GetDC is never released, and the small font is left selected into it: one
// DC is leaked per label.
// 0x00405320
void CBetterToolBar::AddLabel(int index, UINT id, UINT style, UINT stringId)
{
    CString text;
    text.LoadString(stringId);
    text = " " + text + " ";

    CDC* dc = CDC::FromHandle(::GetDC(m_hWnd));
    dc->SelectObject(&m_smallFont);

    SIZE size;
    GetTextExtentPoint32(dc->m_hAttribDC, text, text.GetLength(), &size);

    TBBUTTON button;
    button.dwData = 0;
    button.iBitmap = 0;
    button.idCommand = 0;
    button.fsState = TBSTATE_ENABLED;
    button.fsStyle = TBSTYLE_SEP;
    button.bReserved[0] = 0xff;
    button.bReserved[1] = 0;
    button.iString = 0;
    SendMessage(m_hWnd, TB_INSERTBUTTON, index, (LPARAM)&button);

    CFlatToolBar::SetButtonInfo(index, id, TBBS_SEPARATOR, size.cx);

    RECT rect;
    GetItemRect(index, &rect);

    CBetterStatic* label = new CBetterStatic;
    label->m_index = index;
    if (!label->Create(text, WS_CHILD | WS_VISIBLE | SS_CENTERIMAGE | SS_NOPREFIX, rect, this, id)) {
        delete label;
        return;
    }

    m_labels.SetAtGrow(m_labels.GetSize(), label);

    SendMessage(label->m_hWnd, WM_SETFONT, (WPARAM)m_smallFont.GetSafeHandle(), TRUE);
}

// Moves the text currently shown in drop-down `index` to the top of its list (removing any older copy) and selects
// it, keeping at most 10 entries. Called when the player says something through the speech toolbar.
// LOGIC NOTE: `text` is an output: it receives the drop-down's current text.
// 0x00405510
void CBetterToolBar::AddToHistory(CString& text, int index)
{
    CComboBox* combo = (CComboBox*)m_combos.GetAt(index);
    combo->GetWindowText(text);
    const int found = (int)SendMessage(combo->m_hWnd, CB_FINDSTRINGEXACT, 0, (LPARAM)(LPCSTR)text);
    if (found != CB_ERR) {
        SendMessage(combo->m_hWnd, CB_DELETESTRING, found, 0);
    }
    SendMessage(combo->m_hWnd, CB_INSERTSTRING, 0, (LPARAM)(LPCSTR)text);
    SendMessage(combo->m_hWnd, CB_SETCURSEL, 0, 0);
    if (SendMessage(combo->m_hWnd, CB_GETCOUNT, 0, 0) > 10) {
        SendMessage(combo->m_hWnd, CB_DELETESTRING, SendMessage(combo->m_hWnd, CB_GETCOUNT, 0, 0) - 1, 0);
    }
}

// Saves or loads each drop-down's list of entries with the world: a WORD count of drop-downs, then for each a WORD
// count of entries and the entry strings. Files older than version 2 have no drop-down count: one is assumed.
// 0x004055b0
void CBetterToolBar::Serialize(CArchive& ar)
{
    if (!ar.IsStoring()) {
        WORD count;
        if (!IsVersion2File()) {
            count = 1;
        } else {
            if (ar.m_lpBufMax < ar.m_lpBufCur + 2) {
                ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 2);
            }
            count = *(WORD*)ar.m_lpBufCur;
            ar.m_lpBufCur += 2;
        }
        int k = 0;
        if (count != 0) {
            do {
                CString text;
                // ORIGINAL BUG: the stored count is not checked against the number of drop-downs this toolbar has. A file with more
                // (damaged, or from another build) reads past the end of m_combos and uses a garbage window pointer.
                // ORIGINAL QUIRK: the window is checked before CB_RESETCONTENT but not before the CB_ADDSTRING calls below.
                CWnd* combo = (CWnd*)m_combos.GetAt(k);
                if (combo != NULL && combo->m_hWnd != NULL) {
                    SendMessage(combo->m_hWnd, CB_RESETCONTENT, 0, 0);
                }
                if (ar.m_lpBufMax < ar.m_lpBufCur + 2) {
                    ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 2);
                }
                WORD items = *(WORD*)ar.m_lpBufCur;
                ar.m_lpBufCur += 2;
                if (items != 0) {
                    do {
                        ar >> text;
                        SendMessage(((CWnd*)m_combos.GetAt(k))->m_hWnd, CB_ADDSTRING, 0, (LPARAM)(LPCSTR)text);
                        --items;
                    } while (items != 0);
                }
                ++k;
            } while (k < (int)count);
        }
    } else {
        WORD count = (WORD)m_combos.GetSize();
        if (ar.m_lpBufMax < ar.m_lpBufCur + 2) {
            ar.Flush();
        }
        *(WORD*)ar.m_lpBufCur = count;
        ar.m_lpBufCur += 2;
        int k = 0;
        if (count != 0) {
            for (;;) {
                CString text;
                int i = 0;
                WORD items = (WORD)SendMessage(((CWnd*)m_combos.GetAt(k))->m_hWnd, CB_GETCOUNT, 0, 0);
                if (ar.m_lpBufMax < ar.m_lpBufCur + 2) {
                    ar.Flush();
                }
                *(WORD*)ar.m_lpBufCur = items;
                ar.m_lpBufCur += 2;
                if (items != 0) {
                    do {
                        ((CComboBox*)m_combos.GetAt(k))->GetLBText(i, text);
                        ar << text;
                        ++i;
                    } while (i < (int)items);
                }
                ++k;
                if ((int)count <= k) {
                    break;
                }
            }
        }
    }
}

// Turns the button captions on or off (CFlatToolBar::ShowText), which changes the button sizes, then moves every
// label back over its separator and centres every drop-down vertically within its static control.
// 0x004057e0
void CBetterToolBar::ShowText(BOOL show)
{
    CFlatToolBar::ShowText(show);
    int labels = m_labels.m_nSize;
    int combos = m_combos.m_nSize;
    int k = 0;
    if (0 < labels) {
        do {
            // ORIGINAL QUIRK: the window and parent rectangles fetched for each label are never used; nor is `rect` in the
            // drop-down loop below.
            CBetterStatic* label = (CBetterStatic*)m_labels.m_pData[k];
            RECT window;
            ::GetWindowRect(label->m_hWnd, &window);
            RECT parent;
            ::GetWindowRect(CWnd::FromHandle(::GetParent(label->m_hWnd))->m_hWnd, &parent);
            RECT rect;
            GetItemRect(label->m_index, &rect);
            label->SetWindowPos(NULL, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, SWP_NOZORDER);
            k++;
        } while (k < labels);
    }
    k = 0;
    if (0 < combos) {
        do {
            CBetterComboBox* combo = (CBetterComboBox*)m_combos.m_pData[k];
            RECT window;
            ::GetWindowRect(combo->m_hWnd, &window);
            RECT parent;
            ::GetWindowRect(CWnd::FromHandle(::GetParent(combo->m_hWnd))->m_hWnd, &parent);
            RECT rect;
            GetItemRect(combo->m_index, &rect);
            combo->SetWindowPos(NULL, 0, (parent.bottom - parent.top) / 2 - (window.bottom - window.top) / 2, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
            k++;
        } while (k < combos);
    }
}

// WM_CREATE: creates the drop-downs' 12 pixel bold font and the labels' 8 pt font. On a double-byte (Far Eastern)
// Windows neither is created, and both fall back to the system font.
// 0x00404fa0
int CBetterToolBar::OnCreate(LPCREATESTRUCT cs)
{
    if (CToolBar::OnCreate(cs) == -1) {
        return -1;
    }
    LOGFONT font = { 0 };
    if (!GetSystemMetrics(SM_DBCSENABLED)) {
        font.lfHeight = -12;
        font.lfWeight = FW_BOLD;
        font.lfPitchAndFamily = VARIABLE_PITCH | FF_SWISS;
        strcpy(font.lfFaceName, "MS Sans Serif");
        m_boldFont.Attach(CreateFontIndirect(&font));
        m_smallFont.CreatePointFont(80, "MS Sans Serif");
    }
    if (m_boldFont.GetSafeHandle() == NULL) {
        m_boldFont.Attach(GetStockObject(SYSTEM_FONT));
    }
    if (m_smallFont.GetSafeHandle() == NULL) {
        m_smallFont.Attach(GetStockObject(SYSTEM_FONT));
    }
    return 0;
}
