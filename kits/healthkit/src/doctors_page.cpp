// HealthKit.exe doctor's page: loads the medicines, shows them on the shelves and gives the chosen one to the creature.
// Class declaration: src/doctors_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CDoctorsPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00407be0 the scalar deleting destructor, 0x004080d0 CStatic's
// scalar deleting destructor (m_description's vtable), the catch funclets 0x00407f90 / 0x00408003. MedicineCabinet's
// inline destructor is emitted in this object (0x00407b50, a row in src/medicine_cabinet.cpp).
// Identical-code folding: CDoctorsPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401070),
// CDoctorsPage::_GetBaseMessageMap is CBasePage::GetMessageMap (0x00401140); OnCreate 0x00407d50 is also the WM_CREATE
// handler of CBrainMonitorPage and CLevelBar.
#include <windows.h>
#include <ctype.h>
#include "doctors_page.h"
#include "health_sheet.h"
#include "kit.h"

// RE_CLASS(CDoctorsPage)
// RE_HOOK(CreateObject, 0x00407a30)
// RE_HOOK(GetRuntimeClass, 0x00407a90)
// RE_HOOK(CDoctorsPage, 0x00407aa0)
// RE_HOOK(~CDoctorsPage, 0x00407c00)
// RE_HOOK(SetSheet, 0x00407cf0)
// RE_HOOK(DoDataExchange, 0x00407d00)
// RE_HOOK(GetMessageMap, 0x00407d40)
// RE_HOOK(OnCreate, 0x00407d50)
// RE_HOOK(OnInitDialog, 0x00407d60)
// RE_HOOK(OnUseClicked, 0x00407fb0)
// RE_HOOK(OnMedicineSelected, 0x00408020)

static const UINT IDD_DOCTORS = 0x84;
static const UINT IDC_USE = 0x3f9;
static const UINT IDC_DESCRIPTION = 0x401;
static const UINT IDC_SHELVES = 0x3eb;              // the placeholder the shelves are created over
static const int kAppletDataDirectory = 3;          // CBaseSheet::GetDirectory
static const char kMedicineDirectory[] = "medicine";
static const char kShelvesFile[] = "Shelves.bmp";
static const char kEnglish[] = "en";                // the language with no suffix on the medicine directory

// ---- class records ---------------------------------------------------------------------------------------------
static CRuntimeClass* __stdcall CDoctorsPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CDoctorsPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CDoctorsPage::classCDoctorsPage = {
    "CDoctorsPage", sizeof(CDoctorsPage), 0xFFFF, &CDoctorsPage::CreateObject, &CDoctorsPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CDoctorsPage::_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CDoctorsPage::OnCreate},
    {WM_COMMAND, BN_CLICKED, IDC_USE, IDC_USE, 12 /* AfxSig_vv */, (AFX_PMSG)&CDoctorsPage::OnUseClicked},
    {WM_MEDICINE_SELECTED, 0, 0, 0, 10 /* AfxSig_lwl */,
     (AFX_PMSG)(LRESULT (CCmdTarget::*)(WPARAM, LPARAM))&CDoctorsPage::OnMedicineSelected},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CDoctorsPage::messageMap = {&CDoctorsPage_GetBaseMessageMap, &CDoctorsPage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x00407a30
CObject* __stdcall CDoctorsPage::CreateObject()
{
    return new CDoctorsPage;
}

// MFC runtime-class plumbing.
// 0x00407a90
CRuntimeClass* CDoctorsPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CDoctorsPage);
}

// Page for dialog template 0x84, no sheet yet.
// 0x00407aa0
CDoctorsPage::CDoctorsPage() : CBasePage(IDD_DOCTORS, 0)
{
    m_sheet = NULL;
}

// Nothing to do: the members clean themselves up.
// 0x00407c00
CDoctorsPage::~CDoctorsPage()
{
}

// Remembers the owning sheet.
// 0x00407cf0
void CDoctorsPage::SetSheet(CHealthSheet* sheet)
{
    m_sheet = sheet;
}

// Binds the "use" button and the description text.
// 0x00407d00
void CDoctorsPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_USE, m_useButton);
    DDX_Control(pDX, IDC_DESCRIPTION, m_description);
}

// MFC message-map plumbing.
// 0x00407d40
const AFX_MSGMAP* CDoctorsPage::GetMessageMap() const
{
    return &CDoctorsPage::messageMap;
}

// WM_CREATE: base handling only.
// 0x00407d50
int CDoctorsPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CBasePage::OnCreate(lpCreateStruct) == -1)
        return -1;
    return 0;
}

// Loads the medicines and the shelves picture and builds the shelves control.
// 0x00407d60: loads the medicines (a language other than English has its own directory, "medicine" + the first two
// letters of the language's abbreviation) and the shelves, and puts them on the page
BOOL CDoctorsPage::OnInitDialog()
{
    CString directory;
    CString medicineDirectory;
    CBasePage::OnInitDialog();
    try
    {
        SetBackground(m_sheet->m_background.hBitmap);
        directory = m_sheet->GetDirectory(kAppletDataDirectory);
        medicineDirectory = directory + kMedicineDirectory;

        char language[4] = { 0, 0, 0, 0 };
        if (GetLocaleInfo(LOCALE_USER_DEFAULT, LOCALE_SABBREVLANGNAME, language, sizeof(language)) >= 3)
        {
            if (tolower((unsigned char)language[0]) != kEnglish[0] ||
                tolower((unsigned char)language[1]) != kEnglish[1])
            {
                medicineDirectory += language[0];
                medicineDirectory += language[1];
            }
        }
        medicineDirectory += "\\";
        m_cabinet.LoadDirectory(medicineDirectory, 0);

        m_shelvesPicture.LoadBmp(directory + kShelvesFile);
        m_useButton.EnableWindow(FALSE);

        CWnd* placeholder = GetDlgItem(IDC_SHELVES);
        if (placeholder != NULL)
        {
            RECT rect;
            placeholder->GetWindowRect(&rect);
            ScreenToClient(&rect);
            if (m_shelf.Create(&m_shelvesPicture, rect, this, 0, (DWORD)CMedicineShelf::kDefault, "", NULL))
            {
                m_shelf.AddShelf(0x45, 48, 48);
                m_shelf.AddShelf(0x81, 32, 32);
                m_shelf.AddShelf(0xb9, 32, 32);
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

// "Use" button: gives the selected medicine to the creature.
// 0x00407fb0
void CDoctorsPage::OnUseClicked()
{
    if (m_sheet == NULL)
        return;
    try
    {
        // FIXED (was ORIGINAL QUIRK): refresh description and button state after UseSelected clears the selection
        m_shelf.UseSelected(&m_sheet->m_game);
        OnMedicineSelected(0, 0);
    }
    catch (CKitException e)
    {
        e.Show();
    }
}

// A medicine was picked (or the pick cleared): shows its name and description and enables the button.
// 0x00408020
LRESULT CDoctorsPage::OnMedicineSelected(WPARAM wParam, LPARAM lParam)
{
    CString text;
    Medicine* medicine = m_shelf.GetSelection();
    if (medicine != NULL)
    {
        text.Format("%s - %s", (LPCSTR)medicine->m_name, (LPCSTR)medicine->m_description);
        m_description.SetWindowText(text);
        m_useButton.EnableWindow(TRUE);
    }
    else
    {
        m_description.SetWindowText("");
        m_useButton.EnableWindow(FALSE);
    }
    return 0;
}
