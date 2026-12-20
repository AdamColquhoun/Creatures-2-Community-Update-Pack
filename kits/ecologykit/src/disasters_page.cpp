// EcologyKit.exe "Disasters" property page: an empty, unfinished page that the kit never shows. Class declaration:
// src/disasters_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CDisastersPage, CPropertyPage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00405590 scalar deleting destructor.
// Identical-code folding (rows by object file, the folded-body rule): the class record's base getter is
// CBasePage::_GetBaseClass 0x00402020 (base_page.obj's row; it returns RUNTIME_CLASS(CPropertyPage) for both classes).
// The other way round, this object holds the bodies CBasePage shares: DoDataExchange 0x004055c0 (CBasePage's vtable +0x8c)
// and _GetBaseMessageMap 0x004055d0 (the base getter of CBasePage's and CGrowthPage's maps) are this class's rows;
// base_page.cpp keeps its copies without rows.
#include <windows.h>
#include "disasters_page.h"

// RE_CLASS(CDisastersPage)
// RE_HOOK(CreateObject, 0x004054f0)
// RE_HOOK(GetRuntimeClass, 0x00405550)
// RE_HOOK(CDisastersPage, 0x00405560)
// RE_HOOK(~CDisastersPage, 0x004055b0)
// RE_HOOK(DoDataExchange, 0x004055c0)
// RE_HOOK(_GetBaseMessageMap, 0x004055d0)
// RE_HOOK(GetMessageMap, 0x004055e0)

enum { IDD_DISASTERS = 0x85 };  // DIALOG 0x85 "Disasters" (no controls)

static CRuntimeClass* __stdcall CDisastersPage_GetBaseClass()  // folded into CBasePage::_GetBaseClass (0x00402020)
{
    return RUNTIME_CLASS(CPropertyPage);
}

const CRuntimeClass CDisastersPage::classCDisastersPage = {
    "CDisastersPage", sizeof(CDisastersPage), 0xFFFF, &CDisastersPage::CreateObject, &CDisastersPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CDisastersPage::_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CDisastersPage::messageMap = {&CDisastersPage::_GetBaseMessageMap, &CDisastersPage::_messageEntries[0]};

// Creates a page object for MFC's dynamic creation.
// 0x004054f0
CObject* __stdcall CDisastersPage::CreateObject()
{
    return new CDisastersPage;
}

// Returns the class record (MFC run-time type information).
// 0x00405550
CRuntimeClass* CDisastersPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CDisastersPage);
}

// Constructs the page from dialog template 0x85.
// 0x00405560
CDisastersPage::CDisastersPage()
    : CPropertyPage(IDD_DISASTERS)
{
    m_unused = 0;  // ORIGINAL QUIRK: a ClassWizard data member that nothing reads (the page has no controls)
}

// Destructor.
// 0x004055b0: stores the vtable and tail-jumps to CPropertyPage::~CPropertyPage
CDisastersPage::~CDisastersPage()
{
}

// No controls to exchange.
// 0x004055c0: ClassWizard's `CPropertyPage::DoDataExchange(pDX);` is CWnd's empty afxwin2.inl inline: nothing is emitted
// (`ret 4`; the dialog has no controls, so there are no DDX entries either)
void CDisastersPage::DoDataExchange(CDataExchange* pDX)
{
}

// Message map plumbing (MFC macros written out): base map is CPropertyPage's.
// 0x004055d0
const AFX_MSGMAP* __stdcall CDisastersPage::_GetBaseMessageMap()
{
    return &CPropertyPage::messageMap;
}

// Returns the page's (empty) message map.
// 0x004055e0
const AFX_MSGMAP* CDisastersPage::GetMessageMap() const
{
    return &CDisastersPage::messageMap;
}
