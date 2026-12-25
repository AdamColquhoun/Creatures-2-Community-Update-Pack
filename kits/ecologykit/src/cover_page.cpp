// EcologyKit.exe: the cover page, the kit's first tab, which shows a title picture (the same code as OwnerKit.exe's and
// ChroniclesKit.exe's). Class declaration: src/cover_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CCoverPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00404f20 scalar deleting destructor.
// Identical-code folding: CCoverPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00402030, both return
// RUNTIME_CLASS(CBasePage)) and CCoverPage::_GetBaseMessageMap is CBasePage::GetMessageMap (0x004087b0, both
// return &CBasePage::messageMap; the body lies in CLocationPage's object: CLocationPage::_GetBaseMessageMap's row); the class record and message map reference those functions. DoDataExchange
// 0x00404fb0 is this unit's row (it sits in cover_page.obj, between the destructor and GetMessageMap).
#include <windows.h>
#include "cover_page.h"
#include "kit.h"

// RE_CLASS(CCoverPage)
// RE_HOOK(CreateObject, 0x00404e40)
// RE_HOOK(GetRuntimeClass, 0x00404ea0)
// RE_HOOK(CCoverPage, 0x00404eb0)
// RE_HOOK(~CCoverPage, 0x00404f40)
// RE_HOOK(GetMessageMap, 0x00404fc0)
// RE_HOOK(Init, 0x00404fd0)
// RE_HOOK(OnCreate, 0x00405000)
// RE_HOOK(OnPaint, 0x004050e0)
// RE_HOOK(DoDataExchange, 0x00404fb0)  // from BreedersKit.exe

static CRuntimeClass* __stdcall CCoverPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CCoverPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CCoverPage::classCCoverPage = {
    "CCoverPage", sizeof(CCoverPage), 0xFFFF, &CCoverPage::CreateObject, &CCoverPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CCoverPage::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CCoverPage::OnPaint},
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CCoverPage::OnCreate},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CCoverPage::messageMap = {&CCoverPage_GetBaseMessageMap, &CCoverPage::_messageEntries[0]};

// Creates a page object for MFC's dynamic creation.
// 0x00404e40
CObject* __stdcall CCoverPage::CreateObject()
{
    return new CCoverPage;
}

// Returns the class record (MFC run-time type information).
// 0x00404ea0
CRuntimeClass* CCoverPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CCoverPage);
}

// Constructor: no sheet until Init.
// 0x00404eb0
CCoverPage::CCoverPage()
{
    m_sheet = NULL;
}

// Destructor.
// 0x00404f40
CCoverPage::~CCoverPage()
{
    // Intentionally empty: the compiler emits the vtable store, the SEH frame and
    // the destruction in reverse declaration order:
    //   m_imageFile (CString, +0xc0) -> ~CString (MFC import)
    //   m_image     (Dib,     +0xa0) -> ~Dib     (0x00403ac0)
    //   CBasePage base               -> ~CBasePage (0x004020d0)
}

// No dialog controls to exchange; defers to the base.
// 0x00404fb0
void CCoverPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
}

// Returns the page's message map (WM_PAINT, WM_CREATE).
// 0x00404fc0
const AFX_MSGMAP* CCoverPage::GetMessageMap() const
{
    return &CCoverPage::messageMap;
}

// Sets the owning sheet, the picture file and the dialog template.
// 0x00404fd0
void CCoverPage::Init(CBaseSheet* sheet, UINT nIDTemplate, LPCSTR imageFile)
{
    m_sheet = sheet;
    m_imageFile = imageFile;
    CPropertyPage::Construct(nIDTemplate, 0);
}

// On creation: takes the sheet's wallpaper and loads the cover picture from the Applet Data directory; errors are shown, not fatal.
// 0x00405000
int CCoverPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (Default() == -1) {
        return -1;
    }
    try {
        if (m_sheet != NULL) {
            SetBackground(m_sheet->m_background.hBitmap);
            m_image.LoadBmp(m_sheet->GetDirectory(3) + m_imageFile);
        }
    }
    catch (CKitException e) {
        e.Show();
    }
    return 0;
}

// Draws the cover picture centred in the page.
// 0x004050e0
void CCoverPage::OnPaint()
{
    CPaintDC dc(this);
    RECT rect;

    if (m_image.IsValid())
    {
        GetClientRect(&rect);
        m_image.Paint(&dc,
                      ((rect.right - m_image.info->bmiHeader.biWidth) - rect.left) / 2,
                      ((rect.bottom - rect.top) - abs(m_image.info->bmiHeader.biHeight)) / 2,
                      0, 0, -1, -1);
    }
}

