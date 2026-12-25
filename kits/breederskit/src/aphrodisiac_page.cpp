// BreedersKit.exe aphrodisiac page: the shelf of aphrodisiac COB files and the "Add" button. Class declaration:
// src/aphrodisiac_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CAphrodisiacPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00401150 the scalar deleting destructor, the catch funclets
// 0x0040151f / 0x004015a3, and the inline / template code emitted in this object: CObject's deleting / inline destructor
// 0x00401640 / 0x00401660, the empty CObject::Serialize / AssertValid slots 0x00401670 / 0x00401690, 0x00401680, the
// CArray<CobFile*> / CArray<Medicine*> destructors 0x004016a0 / 0x00401700 and their deleting destructors 0x00401760 /
// 0x00401780. MedicineCabinet's destructor is inline (src/medicine.h): the page destructor inlines it.
// Identical-code folding: CAphrodisiacPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401060),
// CAphrodisiacPage::_GetBaseMessageMap is CBasePage::GetMessageMap (0x00401930), OnTimer is CLevelBar::OnTimer
// (0x00407d80, that row's). OnKillActive 0x00401540 is also CReproductivePage's (vtable 0x004105f0 +0xe4): the row is this
// object's; src/reproductive_page.cpp writes its own copy without a row.
#include <windows.h>
#include <ctype.h>
#include "aphrodisiac_page.h"
#include "breeders_sheet.h"
#include "kit.h"

// RE_CLASS(CAphrodisiacPage)
// RE_HOOK(CreateObject, 0x00401000)
// RE_HOOK(GetRuntimeClass, 0x00401070)
// RE_HOOK(CAphrodisiacPage, 0x00401080)
// RE_HOOK(~CAphrodisiacPage, 0x00401170)
// RE_HOOK(SetSheet, 0x00401280)
// RE_HOOK(DoDataExchange, 0x00401290)
// RE_HOOK(GetMessageMap, 0x004012e0)
// RE_HOOK(OnInitDialog, 0x004012f0)
// RE_HOOK(OnSetActive, 0x00401530)
// RE_HOOK(OnKillActive, 0x00401540)
// RE_HOOK(OnAddClicked, 0x00401550)
// RE_HOOK(OnMedicineSelected, 0x004015c0)

static const UINT IDD_APHRODISIACS = 0x82;
static const UINT IDC_SHELVES = 0x3e8;              // the placeholder the shelves are created over
static const UINT IDC_ADD = 0x3e9;
static const UINT IDC_DESCRIPTION = 0x3f3;
static const UINT IDC_SELECTED = 0x3f4;
static const int kAppletDataDirectory = 3;          // CBaseSheet::GetDirectory
static const char kAphrodisiacDirectory[] = "Aphrodisiacs";
static const char kShelvesFile[] = "AphroShelves.bmp";
static const char kEnglish[] = "en";                // the language with no suffix on the aphrodisiac directory

// The three shelves drawn in AphroShelves.bmp: the line the aphrodisiacs stand on, and the margins at both ends
static const int kShelfLines[] = {0x54, 0x85, 0xb4};
static const int kShelfCount = sizeof(kShelfLines) / sizeof(kShelfLines[0]);
static const int kShelfMargin = 40;

// ---- class records ---------------------------------------------------------------------------------------------
static CRuntimeClass* __stdcall CAphrodisiacPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CAphrodisiacPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CAphrodisiacPage::classCAphrodisiacPage = {
    "CAphrodisiacPage", sizeof(CAphrodisiacPage), 0xFFFF, &CAphrodisiacPage::CreateObject, &CAphrodisiacPage_GetBaseClass,
    NULL};

const AFX_MSGMAP_ENTRY CAphrodisiacPage::_messageEntries[] = {
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CAphrodisiacPage::OnTimer},
    {WM_COMMAND, BN_CLICKED, IDC_ADD, IDC_ADD, 12 /* AfxSig_vv */, (AFX_PMSG)&CAphrodisiacPage::OnAddClicked},
    {WM_MEDICINE_SELECTED, 0, 0, 0, 10 /* AfxSig_lwl */,
     (AFX_PMSG)(LRESULT (CCmdTarget::*)(WPARAM, LPARAM))&CAphrodisiacPage::OnMedicineSelected},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CAphrodisiacPage::messageMap = {&CAphrodisiacPage_GetBaseMessageMap, &CAphrodisiacPage::_messageEntries[0]};

// Creates the page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x00401000
CObject* __stdcall CAphrodisiacPage::CreateObject()
{
    return new CAphrodisiacPage;
}

// MFC runtime-class plumbing.
// 0x00401070
CRuntimeClass* CAphrodisiacPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CAphrodisiacPage);
}

// A page on dialog template 0x82; no sheet yet.
// 0x00401080
CAphrodisiacPage::CAphrodisiacPage() : CBasePage(IDD_APHRODISIACS, 0)
{
    m_sheet = NULL;
}

// Nothing to do: the members (shelf, cabinet, pictures) clean themselves up.
// 0x00401170
CAphrodisiacPage::~CAphrodisiacPage()
{
}

// Remembers the owning sheet (for the game link and the directories).
// 0x00401280
void CAphrodisiacPage::SetSheet(CBreedersSheet* sheet)
{
    m_sheet = sheet;
}

// Attaches the dialog's controls to their member objects.
// 0x00401290
void CAphrodisiacPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_SELECTED, m_selected);
    DDX_Control(pDX, IDC_DESCRIPTION, m_description);
    DDX_Control(pDX, IDC_ADD, m_addButton);
}

// MFC message-map plumbing.
// 0x004012e0
const AFX_MSGMAP* CAphrodisiacPage::GetMessageMap() const
{
    return &CAphrodisiacPage::messageMap;
}

// Page set-up: finds the aphrodisiacs and puts them on the shelves.
// 0x004012f0: loads the shelves and the aphrodisiacs (a language other than English has its own directory,
// "Aphrodisiacs" + the first two letters of the language's abbreviation) and puts them on the page; nothing is loaded
// when the dialog has no placeholder control
BOOL CAphrodisiacPage::OnInitDialog()
{
    CString directory;
    CString aphrodisiacDirectory;
    CBasePage::OnInitDialog();
    if (m_sheet == NULL)
        return TRUE;
    try
    {
        SetBackground(m_sheet->m_background.hBitmap);
        CWnd* placeholder = GetDlgItem(IDC_SHELVES);
        if (placeholder != NULL)
        {
            directory = m_sheet->GetDirectory(kAppletDataDirectory);
            m_shelvesPicture.LoadBmp(directory + kShelvesFile);
            aphrodisiacDirectory = directory + kAphrodisiacDirectory;

            char language[4];
            if (GetLocaleInfo(LOCALE_USER_DEFAULT, LOCALE_SABBREVLANGNAME, language, sizeof(language)) >= 3)
            {
                if (tolower((unsigned char)language[0]) != kEnglish[0] || tolower((unsigned char)language[1]) != kEnglish[1])
                {
                    aphrodisiacDirectory += language[0];
                    aphrodisiacDirectory += language[1];
                }
            }
            aphrodisiacDirectory += "\\";
            m_cabinet.LoadDirectory(aphrodisiacDirectory, 0);

            RECT rect;
            placeholder->GetWindowRect(&rect);
            ScreenToClient(&rect);
            if (m_shelf.Create(&m_shelvesPicture, rect, this, 0, (DWORD)CMedicineShelf::kDefault, "", NULL))
            {
                for (int shelf = 0; shelf < kShelfCount; ++shelf)
                    m_shelf.AddShelf(kShelfLines[shelf], kShelfMargin, kShelfMargin);
                m_shelf.SetMedicines(&m_cabinet);
            }
        }
    }
    catch (CKitException e)
    {
        e.Show();
    }
    return TRUE;
}

// Page shown: nothing of its own to do.
// 0x00401530
BOOL CAphrodisiacPage::OnSetActive()
{
    return CBasePage::OnSetActive();
}

// Page hidden: nothing of its own to do (shared with the reproductive page).
// 0x00401540
BOOL CAphrodisiacPage::OnKillActive()
{
    return CBasePage::OnKillActive();
}

// WM_TIMER: identical-code folded into CLevelBar::OnTimer 0x00407d80 (that row's)
void CAphrodisiacPage::OnTimer(UINT nIDEvent)
{
    CBasePage::OnTimer(nIDEvent);
}

// "Add" button.
// 0x00401550: gives the selected aphrodisiac to the game
void CAphrodisiacPage::OnAddClicked()
{
    if (m_sheet == NULL)
        return;
    try
    {
        m_shelf.UseSelected(&m_sheet->m_game);
    }
    catch (CKitException e)
    {
        e.Show();
    }
}

// The shelf's selection changed.
// 0x004015c0: shows the selection's name and description; the "Add" button is enabled only with a selection
LRESULT CAphrodisiacPage::OnMedicineSelected(WPARAM wParam, LPARAM lParam)
{
    Medicine* aphrodisiac = m_shelf.GetSelection();
    if (aphrodisiac != NULL)
    {
        m_selected.SetWindowText(aphrodisiac->m_name);
        m_description.SetWindowText(aphrodisiac->m_description);
        m_addButton.EnableWindow(TRUE);
    }
    else
    {
        m_selected.SetWindowText("");
        m_description.SetWindowText("");
        m_addButton.EnableWindow(FALSE);
    }
    return 0;
}
