// GraveyardKit.exe: the cover page, the first tab of the Graveyard window; shows a single picture.
// Same code as ChroniclesKit.exe / InjectorKit.exe. Class declaration: src/cover_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CCoverPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004050a0 scalar deleting destructor.
// Identical-code folding: CCoverPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401070, both return
// RUNTIME_CLASS(CBasePage)) and CCoverPage::_GetBaseMessageMap is CBasePage::GetMessageMap (0x00401140, both
// return &CBasePage::messageMap; both bodies lie in CBasePage's own object, base_page.cpp's rows); the class record and
// message map reference those functions. DoDataExchange
// 0x00405130 is this unit's row (it sits in cover_page.obj, between the destructor and GetMessageMap).
#include <windows.h>
#include "cover_page.h"
#include "kit.h"

// RE_CLASS(CCoverPage)
// RE_HOOK(CreateObject, 0x00404fc0)
// RE_HOOK(GetRuntimeClass, 0x00405020)
// RE_HOOK(CCoverPage, 0x00405030)
// RE_HOOK(~CCoverPage, 0x004050c0)
// RE_HOOK(GetMessageMap, 0x00405140)
// RE_HOOK(Init, 0x00405150)
// RE_HOOK(OnCreate, 0x00405180)
// RE_HOOK(OnPaint, 0x00405260)
// RE_HOOK(DoDataExchange, 0x00405130)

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

// MFC factory (IMPLEMENT_DYNCREATE).
// 0x00404fc0
CObject* __stdcall CCoverPage::CreateObject()
{
    return new CCoverPage;
}

// MFC runtime-class boilerplate: returns this class's record.
// 0x00405020
CRuntimeClass* CCoverPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CCoverPage);
}

// Makes an unattached page; Init() supplies the sheet, template and picture.
// 0x00405030
CCoverPage::CCoverPage()
{
    m_sheet = NULL;
}

// Members clean themselves up.
// 0x004050c0
CCoverPage::~CCoverPage()
{
    // Intentionally empty: the compiler emits the vtable store, the SEH frame and
    // the destruction in reverse declaration order:
    //   m_imageFile (CString, +0xc0) -> ~CString (MFC import)
    //   m_image     (Dib,     +0xa0) -> ~Dib     (0x00402ca0)
    //   CBasePage base               -> ~CBasePage (0x00401110)
}

// No dialog controls to exchange.
// 0x00405130
void CCoverPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
}

// MFC message-map boilerplate: returns this class's map.
// 0x00405140
const AFX_MSGMAP* CCoverPage::GetMessageMap() const
{
    return &CCoverPage::messageMap;
}

// Ties the page to its sheet and dialog template and names the picture to show.
// 0x00405150
void CCoverPage::Init(CBaseSheet* sheet, UINT nIDTemplate, LPCSTR imageFile)
{
    m_sheet = sheet;
    m_imageFile = imageFile;
    CPropertyPage::Construct(nIDTemplate, 0);
}

// WM_CREATE: uses the sheet's wallpaper as background and loads the picture; a load error is shown, not fatal.
// 0x00405180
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

// WM_PAINT: draws the picture centred in the page.
// 0x00405260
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
