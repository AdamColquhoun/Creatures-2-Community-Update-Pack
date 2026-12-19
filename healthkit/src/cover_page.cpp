// HealthKit.exe cover page (shared kit code, as in ChroniclesKit.exe): the first tab, a picture shown before the game is
// connected. Class declaration: src/cover_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CCoverPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00407450 scalar deleting destructor.
// Identical-code folding: CCoverPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401070, both return
// RUNTIME_CLASS(CBasePage)) and CCoverPage::_GetBaseMessageMap is CBasePage::GetMessageMap (0x00401140, both
// return &CBasePage::messageMap); the class record and message map reference those functions.
#include <windows.h>
#include "cover_page.h"
#include "kit.h"

// RE_CLASS(CCoverPage)
// RE_HOOK(CreateObject, 0x00407370)
// RE_HOOK(GetRuntimeClass, 0x004073d0)
// RE_HOOK(CCoverPage, 0x004073e0)
// RE_HOOK(~CCoverPage, 0x00407470)
// RE_HOOK(DoDataExchange, 0x00404320)
// RE_HOOK(GetMessageMap, 0x004074e0)
// RE_HOOK(Init, 0x004074f0)
// RE_HOOK(OnCreate, 0x00407520)
// RE_HOOK(OnPaint, 0x00407600)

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

// No dialog data of its own (the brain monitor and fitness pages share this body).
// 0x00404320
void CCoverPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
}

// Creates a cover page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x00407370
CObject* __stdcall CCoverPage::CreateObject()
{
    return new CCoverPage;
}

// MFC runtime-class plumbing.
// 0x004073d0
CRuntimeClass* CCoverPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CCoverPage);
}

// No owning sheet yet (Init sets it).
// 0x004073e0
CCoverPage::CCoverPage()
{
    m_sheet = NULL;
}

// Nothing to do: the members clean themselves up.
// 0x00407470
CCoverPage::~CCoverPage()
{
    // Intentionally empty: the compiler emits the vtable store, the SEH frame and
    // the destruction in reverse declaration order:
    //   m_imageFile (CString, +0xc0) -> ~CString (MFC import)
    //   m_image     (Dib,     +0xa0) -> ~Dib     (0x00402cb0)
    //   CBasePage base               -> ~CBasePage (0x00401110)
}

// MFC message-map plumbing.
// 0x004074e0
const AFX_MSGMAP* CCoverPage::GetMessageMap() const
{
    return &CCoverPage::messageMap;
}

// Sets the owning sheet, the picture's file name and the dialog template.
// 0x004074f0
void CCoverPage::Init(CBaseSheet* sheet, UINT nIDTemplate, LPCSTR imageFile)
{
    m_sheet = sheet;
    m_imageFile = imageFile;
    CPropertyPage::Construct(nIDTemplate, 0);
}

// WM_CREATE: takes the sheet's wallpaper and loads the cover picture (a failure is reported, the page still opens).
// 0x00407520
int CCoverPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (Default() == -1) {
        return -1;
    }
    try {
        SetBackground(m_sheet->m_background.hBitmap);
        m_image.LoadBmp(m_sheet->GetDirectory(3) + m_imageFile);
    }
    catch (CKitException e) {
        e.Show();
    }
    return 0;
}

// WM_PAINT: draws the cover picture centred in the page.
// 0x00407600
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

