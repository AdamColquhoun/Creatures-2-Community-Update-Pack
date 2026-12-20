// ChroniclesKit.exe diary page (unused in this version). Class declaration: src/diary_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CDiaryPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00405db0 scalar deleting destructor; library code
// (MFC afxwin.h / afxcmn.h class destructors instantiated here): 0x00405f30 CComboBox and 0x00405f50
// CRichEditCtrl scalar deleting destructors.
// Identical-code folding: _GetBaseClass is CBasePage::GetRuntimeClass (0x00405d10), _GetBaseMessageMap is
// CBasePage::GetMessageMap (0x004013a0), and the three empty command handlers are one function (0x00405f20,
// which other classes' empty members share too).
#include <windows.h>
#include "diary_page.h"

// Dialog template and control IDs (the binary has no resource header; named after their use).
enum {
    IDD_DIARY_PAGE = 0x84,
    IDC_DIARY_TEXT = 0x3fc,     // rich edit
    IDC_DIARY_BUTTON1 = 0x3fe,  // two buttons beside the style combo (empty handlers)
    IDC_DIARY_BUTTON2 = 0x3ff,
    IDC_DIARY_STYLE = 0x406,    // paragraph-style combo box
};

// RE_CLASS(CDiaryPage)
// RE_HOOK(CreateObject, 0x00405cb0)
// RE_HOOK(GetRuntimeClass, 0x00405d20)
// RE_HOOK(CDiaryPage, 0x00405d30)
// RE_HOOK(~CDiaryPage, 0x00405dd0)
// RE_HOOK(DoDataExchange, 0x00405e40)
// RE_HOOK(GetMessageMap, 0x00405e80)
// RE_HOOK(OnInitDialog, 0x00405e90)
// RE_HOOK(OnCreate, 0x00405f10)
// RE_HOOK(OnButton3fe, 0x00405f20)

static CRuntimeClass* __stdcall CDiaryPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CDiaryPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CDiaryPage::classCDiaryPage = {
    "CDiaryPage", sizeof(CDiaryPage), 0xFFFF, &CDiaryPage::CreateObject, &CDiaryPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CDiaryPage::_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CDiaryPage::OnCreate},
    {WM_COMMAND, 0 /* BN_CLICKED */, IDC_DIARY_BUTTON1, IDC_DIARY_BUTTON1, 12 /* AfxSig_vv */, (AFX_PMSG)&CDiaryPage::OnButton3fe},
    {WM_COMMAND, 0 /* BN_CLICKED */, IDC_DIARY_BUTTON2, IDC_DIARY_BUTTON2, 12 /* AfxSig_vv */, (AFX_PMSG)&CDiaryPage::OnButton3ff},
    {WM_COMMAND, 1 /* CBN_SELCHANGE */, IDC_DIARY_STYLE, IDC_DIARY_STYLE, 12 /* AfxSig_vv */, (AFX_PMSG)&CDiaryPage::OnStyleSelChange},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CDiaryPage::messageMap = {&CDiaryPage_GetBaseMessageMap, &CDiaryPage::_messageEntries[0]};

// MFC factory (DECLARE_DYNCREATE).
// 0x00405cb0
CObject* __stdcall CDiaryPage::CreateObject()
{
    return new CDiaryPage;
}

// Returns the class record for MFC run-time type checks.
// 0x00405d20
CRuntimeClass* CDiaryPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CDiaryPage);
}

// A diary page using dialog template 0x84.
// 0x00405d30
CDiaryPage::CDiaryPage()
    : CBasePage(IDD_DIARY_PAGE)
{
    m_value11c = 0;
}

// Nothing to free beyond the controls.
// 0x00405dd0
CDiaryPage::~CDiaryPage()
{
}

// Binds the style combo and the diary text to their dialog controls.
// 0x00405e40
void CDiaryPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_DIARY_STYLE, m_styleCombo);
    DDX_Control(pDX, IDC_DIARY_TEXT, m_diary);
}

// Returns this class's message map.
// 0x00405e80
const AFX_MSGMAP* CDiaryPage::GetMessageMap() const
{
    return &CDiaryPage::messageMap;
}

// Fills the paragraph-style combo and selects "Normal".
// 0x00405e90
BOOL CDiaryPage::OnInitDialog()
{
    CBasePage::OnInitDialog();
    m_styleCombo.AddString("Normal");
    m_styleCombo.AddString("Heading 1");
    m_styleCombo.AddString("Heading 2");
    m_styleCombo.AddString("Heading 3");
    m_styleCombo.SetCurSel(0);
    return TRUE;  // the base class result is ignored
}

// WM_CREATE: default handling only.
// 0x00405f10
int CDiaryPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (Default() == -1)
        return -1;
    return 0;
}

// First button beside the style combo: does nothing.
// 0x00405f20
void CDiaryPage::OnButton3fe()
{
}

// folded into OnButton3fe (0x00405f20) by identical-code folding
void CDiaryPage::OnButton3ff()
{
}

// folded into OnButton3fe (0x00405f20) by identical-code folding
void CDiaryPage::OnStyleSelChange()
{
}
