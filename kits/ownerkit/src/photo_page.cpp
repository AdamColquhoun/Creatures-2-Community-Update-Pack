// OwnerKit.exe photo page: the "Photo" tab, the selected creature's photo album, where the player can take new photos
// through the game, delete them or export one as a .bmp file. Class declaration: src/photo_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CPhotoPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00409600 scalar deleting destructor, the catch funclets 0x004098b1
// (OnInitDialog), 0x00409a0c (Update), 0x00409b35 (OnDelete), 0x00409f49 (OnTakePhoto), 0x0040a101 (OnExport); library
// code: 0x0040a120 CFileDialog's implicit destructor (out-of-line copy; OnExport inlines it) and 0x0040a170 (a jump to
// CDialog::~CDialog: CCommonDialog's implicit destructor).
// Identical-code folding: CPhotoPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401070) and _GetBaseMessageMap is
// CBasePage::GetMessageMap (0x00401140); this unit's copies have no rows. OnPhotoSelected 0x00409ca0 is byte-identical to
// ScienceKit.exe's CPhysicalPage::OnOrganSelected (a different class: not ported).
#include <windows.h>
#include "photo_page.h"
#include "owner_sheet.h"
#include "macro_reply.h"
#include "kit.h"

// RE_CLASS(CPhotoPage)
// RE_HOOK(CreateObject, 0x00409470)
// RE_HOOK(GetRuntimeClass, 0x004094d0)
// RE_HOOK(CPhotoPage, 0x004094e0)
// RE_HOOK(~CPhotoPage, 0x00409620)
// RE_HOOK(SetSheet, 0x00409700)
// RE_HOOK(DoDataExchange, 0x00409710)
// RE_HOOK(GetMessageMap, 0x00409780)
// RE_HOOK(OnInitDialog, 0x00409790)
// RE_HOOK(Update, 0x004098d0)
// RE_HOOK(OnPrevious, 0x00409a20)
// RE_HOOK(OnNext, 0x00409a40)
// RE_HOOK(OnDelete, 0x00409a60)
// RE_HOOK(UpdateControls, 0x00409b50)
// RE_HOOK(OnPhotoSelected, 0x00409ca0)
// RE_HOOK(OnTakePhoto, 0x00409cb0)
// RE_HOOK(OnExport, 0x00409f60)

static const UINT IDD_PHOTO = 0x8a;  // "Photo"
static const UINT IDC_NEXT = 0x3f8;
static const UINT IDC_PREVIOUS = 0x3f9;
static const UINT IDC_TAKE_PHOTO = 0x3fa;
static const UINT IDC_DELETE = 0x3fb;
static const UINT IDC_EXPORT = 0x3fd;
static const UINT IDC_PHOTOWND_PLACEHOLDER = 0x3fe;  // a hidden static the film strip is created over
static const UINT IDC_COUNTER = 0x3ff;
static const UINT IDC_PHOTOWND = 0xb0;               // the film strip's window id

// String resources.
static const UINT IDS_EXPORT_TITLE = 0x74;   // "Save as BMP (24 bit)"
static const UINT IDS_EXPORT_FILTER = 0x75;  // "Windows Bitmap Files (*.bmp)|*.bmp|All Files (*.*)|*.*||"
static const UINT IDS_PHOTO_FAILED = 0x76;   // "Photo failed"
static const UINT IDS_OF = 0x7c;             // "Of"

// CBaseSheet::GetDirectory
static const int kMainDirectory = 0;
static const int kAppletDataDirectory = 3;
static const int kHistoryDirectory = 6;

static const char kAlbumFormat[] = "Photo_%s.s16";       // in the History directory: the creature's moniker
static const char kTempPhotoFormat[] = "temp%d.s16";     // in the main directory: the tick count
static const char kPanMacro[] = "inst,dde: panc,endm";   // the game's view follows the creature
static const char kPhotoMacro[] = "inst,dde: pic2 %d %d [%s],endm";
static const int kPhotoWidth = 120;
static const int kPhotoHeight = 140;
static const DWORD kPanDelay = 100;                      // ms between the two macros
static const int kExportFormat = 6;                      // Dib::Create: 24-bit

static CRuntimeClass* __stdcall CPhotoPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CPhotoPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CPhotoPage::classCPhotoPage = {
    "CPhotoPage", sizeof(CPhotoPage), 0xFFFF, &CPhotoPage::CreateObject, &CPhotoPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CPhotoPage::_messageEntries[] = {
    {WM_COMMAND, (WORD)BN_CLICKED, IDC_PREVIOUS, IDC_PREVIOUS, 12 /* AfxSig_vv */,
     (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoPage::OnPrevious},
    {WM_COMMAND, (WORD)BN_CLICKED, IDC_NEXT, IDC_NEXT, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoPage::OnNext},
    {WM_COMMAND, (WORD)BN_CLICKED, IDC_DELETE, IDC_DELETE, 12 /* AfxSig_vv */,
     (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoPage::OnDelete},
    {WM_COMMAND, (WORD)BN_CLICKED, IDC_TAKE_PHOTO, IDC_TAKE_PHOTO, 12 /* AfxSig_vv */,
     (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoPage::OnTakePhoto},
    {WM_COMMAND, (WORD)BN_CLICKED, IDC_EXPORT, IDC_EXPORT, 12 /* AfxSig_vv */,
     (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoPage::OnExport},
    {WM_PHOTO_SELECTED, 0, 0, 0, 10 /* AfxSig_lwl */,
     (AFX_PMSG)(LRESULT (CCmdTarget::*)(WPARAM, LPARAM))&CPhotoPage::OnPhotoSelected},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CPhotoPage::messageMap = {&CPhotoPage_GetBaseMessageMap, &CPhotoPage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x00409470
CObject* __stdcall CPhotoPage::CreateObject()
{
    return new CPhotoPage;
}

// MFC runtime-class plumbing.
// 0x004094d0
CRuntimeClass* CPhotoPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CPhotoPage);
}

// A page for the "Photo" dialog template, with no sheet yet.
// 0x004094e0
CPhotoPage::CPhotoPage()
    : CBasePage(IDD_PHOTO, 0)
{
    m_sheet = NULL;
    m_unused = 0;  // ORIGINAL QUIRK: zeroed here and never read or written again
}

// Nothing to do: the members clean themselves up.
// 0x00409620
CPhotoPage::~CPhotoPage()
{
}

// Sets the owning sheet.
// 0x00409700
void CPhotoPage::SetSheet(COwnerSheet* sheet)
{
    m_sheet = sheet;
}

// Binds the buttons and the counter to their dialog items.
// 0x00409710
void CPhotoPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_EXPORT, m_export);
    DDX_Control(pDX, IDC_COUNTER, m_counter);
    DDX_Control(pDX, IDC_PREVIOUS, m_previous);
    DDX_Control(pDX, IDC_NEXT, m_next);
    DDX_Control(pDX, IDC_DELETE, m_delete);
}

// MFC message-map plumbing.
// 0x00409780
const AFX_MSGMAP* CPhotoPage::GetMessageMap() const
{
    return &CPhotoPage::messageMap;
}

// Page set-up: wallpaper, the film strip in place of its placeholder, then the album.
// 0x00409790: the sheet's wallpaper, the History directory, the film strip over the placeholder (its film edges from the
// Applet Data directory), then the album. A missing placeholder or a failed strip is reported in a message box; a
// CKitException is shown.
BOOL CPhotoPage::OnInitDialog()
{
    CBasePage::OnInitDialog();
    try {
        SetBackground(m_sheet->m_background.hBitmap);
        m_directory = m_sheet->GetDirectory(kHistoryDirectory);
        CWnd* placeholder = GetDlgItem(IDC_PHOTOWND_PLACEHOLDER);
        if (placeholder == NULL) {
            AfxMessageBox("GetDlgItem( IDC_PHOTOWND_PLACEHOLDER ) failed", MB_OK, 0);
            return TRUE;
        }
        CRect rect;
        placeholder->GetWindowRect(&rect);
        ScreenToClient(&rect);
        if (!m_wndPhoto.Create(rect, this, IDC_PHOTOWND, m_sheet->GetDirectory(kAppletDataDirectory))) {
            AfxMessageBox("m_wndPhoto.Create() failed", MB_OK, 0);
            return TRUE;
        }
        Update();
    }
    catch (CKitException e) {
        e.Show();
    }
    return TRUE;
}

// Loads the album of the creature now selected in the game.
// 0x004098d0: the selected creature's album (when the game reports an owner; nothing while the page has no window); a
// CKitException is shown
void CPhotoPage::Update()
{
    CString moniker;
    if (m_hWnd == NULL)
        return;

    try {
        m_photos.Clear();
        m_wndPhoto.SetPhotos(NULL);
        m_fileName = "";
        if (m_sheet->m_hasOwner) {
            m_sheet->GetCreatureMoniker(moniker);
            m_fileName.Format(kAlbumFormat, (LPCSTR)moniker);
            if (GetFileAttributes(m_directory + m_fileName) != INVALID_FILE_ATTRIBUTES)
                m_photos.Load(m_directory + m_fileName);
            m_wndPhoto.SetPhotos(&m_photos);
            // FIXED (was ORIGINAL QUIRK): only select photo 0 when the album is non-empty.
            m_wndPhoto.Select(m_photos.images.GetSize() > 0 ? 0 : CPhotoWnd::kNoSelection, TRUE);
        }
        UpdateControls();
    }
    catch (CKitException e) {
        e.Show();
    }
}

// "< Prev" button.
// 0x00409a20
void CPhotoPage::OnPrevious()
{
    m_wndPhoto.SelectPrevious();
    UpdateControls();
}

// "Next >" button.
// 0x00409a40
void CPhotoPage::OnNext()
{
    m_wndPhoto.SelectNext();
    UpdateControls();
}

// "Delete Photo" button: removes the selected photo from the album file.
// 0x00409a60: the selected photo leaves the album (the next one, else the new last one, is selected) and the album file is
// rewritten; a CKitException is shown
void CPhotoPage::OnDelete()
{
    try {
        int selection = m_wndPhoto.GetSelection();
        if (selection == CPhotoWnd::kNoSelection)
            return;

        m_wndPhoto.Select(CPhotoWnd::kNoSelection, TRUE);
        m_photos.RemoveAt(selection);
        int count = m_photos.images.GetSize();
        if (selection < count)
            m_wndPhoto.Select(selection, TRUE);
        else
            m_wndPhoto.Select(count > 0 ? count - 1 : CPhotoWnd::kNoSelection, TRUE);
        if (!m_fileName.IsEmpty())
            m_photos.Save(m_directory + m_fileName);
        UpdateControls();
    }
    catch (CKitException e) {
        e.Show();
    }
}

// Enables the buttons and sets the "<n> (Of <count>)" counter for the current selection.
// 0x00409b50
void CPhotoPage::UpdateControls()
{
    CString counter;
    CString of;
    int selection = m_wndPhoto.GetSelection();
    if (selection != CPhotoWnd::kNoSelection && m_photos.images.GetSize() != 0) {
        m_next.EnableWindow(selection < m_photos.images.GetSize() - 1);
        m_previous.EnableWindow(selection > 0);
        m_delete.EnableWindow(TRUE);
        m_export.EnableWindow(TRUE);
        of.LoadString(IDS_OF);
        counter.Format("%d (%s %d)", selection + 1, (LPCSTR)of, m_photos.images.GetSize());
        m_counter.SetWindowText(counter);
    } else {
        m_next.EnableWindow(FALSE);
        m_previous.EnableWindow(FALSE);
        m_delete.EnableWindow(FALSE);
        m_counter.SetWindowText("-");
        m_export.EnableWindow(FALSE);
    }
}

// The film strip reports a click on a photo: updates the buttons and counter.
// 0x00409ca0
LRESULT CPhotoPage::OnPhotoSelected(WPARAM wParam, LPARAM lParam)
{
    UpdateControls();
    return 0;
}

// "Take Photo" button: has the game photograph the creature and adds the picture to the album.
// 0x00409cb0: the game centres its view on the creature, then writes a 120 x 140 picture of it to a temporary .s16 file
// in the main directory; the picture joins the album (the temporary file is deleted, the album file rewritten) and is
// selected. A failed picture throws "Photo failed"; a CKitException is shown.
void CPhotoPage::OnTakePhoto()
{
    CString macro;
    CString directory;
    // FIXED (was ORIGINAL QUIRK): removed two unused local CStrings.
    CString tempName;
    if (!m_sheet->m_hasOwner)
        return;

    try {
        directory = m_sheet->GetDirectory(kMainDirectory);
        tempName.Format(kTempPhotoFormat, GetTickCount());
        macro = kPanMacro;
        m_sheet->m_game.SendMacro(macro);
        Sleep(kPanDelay);  // gives the game time to move its view before the picture is taken
        macro.Format(kPhotoMacro, kPhotoWidth, kPhotoHeight, (LPCSTR)tempName);
        LPCSTR reply = m_sheet->m_game.SendMacro(macro);
        if (ReadReplyInt(&reply) != 1) {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_PHOTO_FAILED));
        }
        Sprite* photo = new Sprite;
        // FIXED (was ORIGINAL BUG): delete `photo` and remove the temporary file if Load or Add throws.
        try {
            photo->Load(directory + tempName, 0, TRUE);
            m_photos.images.Add(photo);
            photo = NULL;
        }
        catch (...) {
            delete photo;
            DeleteFile(directory + tempName);
            throw;
        }
        DeleteFile(directory + tempName);
        if (!m_fileName.IsEmpty())
            m_photos.Save(m_directory + m_fileName);
        m_wndPhoto.Select(m_photos.images.GetSize() - 1, TRUE);
        UpdateControls();
    }
    catch (CKitException e) {
        e.Show();
    }
}

// "Export..." button: saves the selected photo as a .bmp file of the player's choice.
// 0x00409f60: the selected photo as a 24-bit .bmp file chosen in a save dialog; a CKitException is shown
void CPhotoPage::OnExport()
{
    CString text;
    text.LoadString(IDS_EXPORT_FILTER);
    CFileDialog dialog(FALSE, "bmp", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, text, this);
    CString path;
    Dib picture;
    int selection = m_wndPhoto.GetSelection();
    if (selection == CPhotoWnd::kNoSelection || selection < 0 || selection >= m_photos.images.GetSize())
        return;

    text.LoadString(IDS_EXPORT_TITLE);
    dialog.m_ofnTitle = text;  // m_ofn.lpstrTitle
    if (dialog.DoModal() != IDOK)
        return;

    path = dialog.GetPathName();
    try {
        Sprite* photo = m_photos.images[selection];
        picture.Create(photo->width, photo->height, kExportFormat);
        photo->DrawOpaque(&picture, 0, 0);
        // FIXED (was ORIGINAL QUIRK): check SaveBmp's return value and report an error if writing fails.
        if (!picture.SaveBmp(path)) {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatString(buffer, "Error writing file \"%s\"", (LPCSTR)path));
        }
    }
    catch (CKitException e) {
        e.Show();
    }
}
