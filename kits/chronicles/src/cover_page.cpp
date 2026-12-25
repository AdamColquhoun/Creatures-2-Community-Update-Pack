// ChroniclesKit.exe cover page: loads and paints the cover picture. Class declaration: src/cover_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CCoverPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00405a30 scalar deleting destructor.
// Identical-code folding: CCoverPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00405d10, both return
// RUNTIME_CLASS(CBasePage)) and CCoverPage::_GetBaseMessageMap is CBasePage::GetMessageMap (0x004013a0, both
// return &CBasePage::messageMap); the class record and message map reference those functions.
#include <windows.h>
#include "cover_page.h"
#include "kit.h"

const int kAppletDataDirectory = 3;  // CBaseSheet::GetDirectory index of the game's Applet Data directory

// RE_CLASS(CCoverPage)
// RE_HOOK(CreateObject, 0x00405950)
// RE_HOOK(GetRuntimeClass, 0x004059b0)
// RE_HOOK(CCoverPage, 0x004059c0)
// RE_HOOK(~CCoverPage, 0x00405a50)
// RE_HOOK(DoDataExchange, 0x00405ac0)
// RE_HOOK(GetMessageMap, 0x00405ad0)
// RE_HOOK(Init, 0x00405ae0)
// RE_HOOK(OnCreate, 0x00405b10)
// RE_HOOK(OnPaint, 0x00405bf0)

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

// MFC factory (DECLARE_DYNCREATE).
// 0x00405950
CObject* __stdcall CCoverPage::CreateObject()
{
    return new CCoverPage;
}

// Returns the class record for MFC run-time type checks.
// 0x004059b0
CRuntimeClass* CCoverPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CCoverPage);
}

// A page not yet attached to a sheet.
// 0x004059c0
CCoverPage::CCoverPage()
{
    m_sheet = NULL;
}

// Frees the picture (through the members' destructors).
// 0x00405a50
CCoverPage::~CCoverPage()
{
    // Intentionally empty: the compiler emits the vtable store, the SEH frame and
    // the destruction in reverse declaration order:
    //   m_imageFile (CString, +0xc0) -> ~CString (0x004091d8)
    //   m_image     (Dib,     +0xa0) -> ~Dib     (0x00402ed0)
    //   CBasePage base               -> ~CBasePage (0x00401370)
}

// No dialog data of its own.
// 0x00405ac0
void CCoverPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
}

// Returns this class's message map (WM_PAINT, WM_CREATE).
// 0x00405ad0
const AFX_MSGMAP* CCoverPage::GetMessageMap() const
{
    return &CCoverPage::messageMap;
}

// Sets the owning sheet, the dialog template and the picture's file name.
// 0x00405ae0
void CCoverPage::Init(CBaseSheet* sheet, UINT nIDTemplate, LPCSTR imageFile)
{
    m_sheet = sheet;
    m_imageFile = imageFile;
    CPropertyPage::Construct(nIDTemplate, 0);
}

// WM_CREATE: uses the sheet's wallpaper as background and loads the cover picture; a load error is shown but the page still opens.
// 0x00405b10
int CCoverPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (Default() == -1) {
        return -1;
    }
    try {
        if (m_sheet != NULL) {
            SetBackground(m_sheet->m_background.hBitmap);
            m_image.LoadBmp(m_sheet->GetDirectory(kAppletDataDirectory) + m_imageFile);
        }
    }
    catch (CKitException e) {
        e.Show();
    }
    return 0;
}

// Paints the cover picture centred in the page, if it loaded.
// 0x00405bf0
void CCoverPage::OnPaint()
{
    CPaintDC dc(this);
    if (!m_image.IsValid())
        return;

    // centre the cover bitmap in the client area (a top-down DIB has a negative biHeight)
    RECT rect;
    GetClientRect(&rect);
    const BITMAPINFOHEADER& header = m_image.info->bmiHeader;
    const int x = (rect.right - rect.left - header.biWidth) / 2;
    const int y = (rect.bottom - rect.top - abs(header.biHeight)) / 2;
    m_image.Paint(&dc, x, y, 0, 0, -1, -1);
}
