// NeuroscienceKit.exe cover page (the same code as ChroniclesKit.exe's and GraveyardKit.exe's): the first page of the
// sheet, showing the kit's title picture (NeuroScience.bmp) centred on the wallpaper. Class declaration: src/cover_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CCoverPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004074a0 scalar deleting destructor.
// Identical-code folding: CCoverPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401080, both return
// RUNTIME_CLASS(CBasePage); the body lies in CBasePage's object, base_page.cpp's row) and CCoverPage::_GetBaseMessageMap is
// CBasePage::GetMessageMap (0x00407540, both return &CBasePage::messageMap): that body lies in THIS object (between
// DoDataExchange 0x00407530 and GetMessageMap 0x00407550), so its row is CCoverPage::_GetBaseMessageMap
// (base_page.cpp keeps CBasePage::GetMessageMap as a copy without a
// row); the class record and message map reference those functions. DoDataExchange
// 0x00407530 is this unit's row (it sits in cover_page.obj, between the destructor and GetMessageMap).
#include <windows.h>
#include "cover_page.h"
#include "kit.h"

// RE_CLASS(CCoverPage)
// RE_HOOK(CreateObject, 0x004073c0)
// RE_HOOK(GetRuntimeClass, 0x00407420)
// RE_HOOK(CCoverPage, 0x00407430)
// RE_HOOK(~CCoverPage, 0x004074c0)
// RE_HOOK(GetMessageMap, 0x00407550)
// RE_HOOK(Init, 0x00407560)
// RE_HOOK(OnCreate, 0x00407590)
// RE_HOOK(OnPaint, 0x00407670)
// RE_HOOK(DoDataExchange, 0x00407530)
// RE_HOOK(_GetBaseMessageMap, 0x00407540)

static CRuntimeClass* __stdcall CCoverPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
// MFC message-map plumbing: the base map is CBasePage's.
// 0x00407540 (folded with CBasePage::GetMessageMap: mov eax, 0x0040c528 (&CBasePage::messageMap); ret)
const AFX_MSGMAP* __stdcall CCoverPage::_GetBaseMessageMap()
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CCoverPage::classCCoverPage = {
    "CCoverPage", sizeof(CCoverPage), 0xFFFF, &CCoverPage::CreateObject, &CCoverPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CCoverPage::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CCoverPage::OnPaint},
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CCoverPage::OnCreate},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CCoverPage::messageMap = {&CCoverPage::_GetBaseMessageMap, &CCoverPage::_messageEntries[0]};

// Creates a cover page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x004073c0
CObject* __stdcall CCoverPage::CreateObject()
{
    return new CCoverPage;
}

// MFC runtime-class plumbing.
// 0x00407420
CRuntimeClass* CCoverPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CCoverPage);
}

// No owning sheet yet (Init sets it).
// 0x00407430
CCoverPage::CCoverPage()
{
    m_sheet = NULL;
}

// Nothing to do: the members clean themselves up.
// 0x004074c0
CCoverPage::~CCoverPage()
{
    // Intentionally empty: the compiler emits the vtable store, the SEH frame and
    // the destruction in reverse declaration order:
    //   m_imageFile (CString, +0xc0) -> ~CString (MFC import)
    //   m_image     (Dib,     +0xa0) -> ~Dib     (0x00402c90)
    //   CBasePage base               -> ~CBasePage (0x00401140)
}

// No dialog data of its own.
// 0x00407530
void CCoverPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
}

// MFC message-map plumbing.
// 0x00407550
const AFX_MSGMAP* CCoverPage::GetMessageMap() const
{
    return &CCoverPage::messageMap;
}

// Sets the owning sheet, the picture's file name and the dialog template.
// 0x00407560
void CCoverPage::Init(CBaseSheet* sheet, UINT nIDTemplate, LPCSTR imageFile)
{
    m_sheet = sheet;
    m_imageFile = imageFile;
    CPropertyPage::Construct(nIDTemplate, 0);
}

// WM_CREATE: takes the sheet's wallpaper and loads the cover picture (a failure is reported, the page still opens).
// 0x00407590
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
// 0x00407670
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
