// OwnerKit.exe birth certificate page: the "Birth" tab, which draws the selected creature's certificate (name, parents,
// date and time of birth) over Certificate.bmp. Class declaration: src/certificate_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CCertificatePage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004054d0 scalar deleting destructor; library code (afxwin1.inl): CFont's
// scalar deleting / implicit destructor 0x00405d30 / 0x00405d50 (inline ~CGdiObject; CFont's vtable 0x0040fb60 is emitted
// in this unit).
// Identical-code folding: CCertificatePage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401070) and
// _GetBaseMessageMap is CBasePage::GetMessageMap (0x00401140); DoDataExchange 0x00405600 is shared with
// CCoverPage::DoDataExchange (both only call the base): the kept copy sits in this unit (between SetSheet 0x004055f0 and
// GetMessageMap 0x00405610; cover_page.obj has none), so the row is this class's and src/cover_page.cpp writes its own
// copy without a row. OnSetActive / OnKillActive (0x00405810 / 0x00405820) only call the base (byte-identical to
// BreedersKit.exe's CAphrodisiacPage overrides).
#include <windows.h>
#include <stdlib.h>
#include "certificate_page.h"
#include "owner_sheet.h"
#include "locale_file.h"
#include "kit.h"

// RE_CLASS(CCertificatePage)
// RE_HOOK(CreateObject, 0x004053a0)
// RE_HOOK(GetRuntimeClass, 0x00405400)
// RE_HOOK(CCertificatePage, 0x00405410)
// RE_HOOK(~CCertificatePage, 0x004054f0)
// RE_HOOK(SetSheet, 0x004055f0)
// RE_HOOK(DoDataExchange, 0x00405600)
// RE_HOOK(GetMessageMap, 0x00405610)
// RE_HOOK(OnInitDialog, 0x00405620)
// RE_HOOK(OnSetActive, 0x00405810)
// RE_HOOK(OnKillActive, 0x00405820)
// RE_HOOK(OnPaint, 0x00405830)
// RE_HOOK(Update, 0x00405b60)

static const UINT IDD_CERTIFICATE = 0x85;  // "Birth"

// String resources.
static const UINT IDS_UNREGISTERED = 0x67;  // "<Unregistered>"
static const UINT IDS_DATE = 0x6c;          // "Date"
static const UINT IDS_MOTHER = 0x77;        // "Mother"
static const UINT IDS_FATHER = 0x78;        // "Father"
static const UINT IDS_NAME = 0x79;          // "Name"

// CBaseSheet::GetDirectory
static const int kAppletDataDirectory = 3;
static const int kHistoryDirectory = 6;

static const char kCertificateName[] = "Certificate";  // Certificate.bmp in the Applet Data directory (localised)
static const char kCertificateExtension[] = ".bmp";
static const char kLabelSuffix[] = ":";

// The text font: 19 pixels, italic, a TrueType Roman face (no face name given).
static const LONG kFontHeight = 19;

// Text positions relative to the picture's top left corner.
static const int kLabelX = 14;   // "Name:", "Mother:", ...
static const int kValueX = 74;   // the creature's details
static const int kNameY = 107;
static const int kMotherY = 155;
static const int kFatherY = 202;
static const int kDateY = 252;
static const int kTimeY = 274;   // value only, under the date

static const char kDateFormat[] = "%d %B %Y";
static const char kTimeFormat[] = "%I:%M %p";

static CRuntimeClass* __stdcall CCertificatePage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CCertificatePage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CCertificatePage::classCCertificatePage = {
    "CCertificatePage", sizeof(CCertificatePage), 0xFFFF, &CCertificatePage::CreateObject, &CCertificatePage_GetBaseClass,
    NULL};

const AFX_MSGMAP_ENTRY CCertificatePage::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CCertificatePage::OnPaint},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CCertificatePage::messageMap = {&CCertificatePage_GetBaseMessageMap, &CCertificatePage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x004053a0
CObject* __stdcall CCertificatePage::CreateObject()
{
    return new CCertificatePage;
}

// MFC runtime-class plumbing.
// 0x00405400
CRuntimeClass* CCertificatePage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CCertificatePage);
}

// A page for the "Birth" dialog template, showing no creature yet.
// 0x00405410
CCertificatePage::CCertificatePage()
    : CBasePage(IDD_CERTIFICATE, 0)
{
    // FIXED (was ORIGINAL QUIRK): initialise m_sheet to NULL.
    m_sheet = NULL;
    m_moniker = 0;
}

// Forgets the sheet; the members clean themselves up.
// 0x004054f0
CCertificatePage::~CCertificatePage()
{
    m_sheet = NULL;
}

// Sets the owning sheet (called by COwnerSheet before the page is created).
// 0x004055f0
void CCertificatePage::SetSheet(COwnerSheet* sheet)
{
    m_sheet = sheet;
}

// No dialog data of its own (the cover page shares this body).
// 0x00405600
void CCertificatePage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
}

// MFC message-map plumbing.
// 0x00405610
const AFX_MSGMAP* CCertificatePage::GetMessageMap() const
{
    return &CCertificatePage::messageMap;
}

// Page set-up: loads the certificate picture and the font, then shows the selected creature.
// 0x00405620: loads the picture, points the game log at the History directory, creates the font and shows the selected
// creature; a CKitException is shown and the page stays empty. Always TRUE (the base result is ignored).
BOOL CCertificatePage::OnInitDialog()
{
    CString directory;
    CBasePage::OnInitDialog();
    try {
        CString path;
        char text[1024];
        SetBackground(m_sheet->m_background.hBitmap);
        directory = m_sheet->GetDirectory(kAppletDataDirectory);
        if (!FindLocalisedFile(directory, kCertificateName, kCertificateExtension, path))
            throw CKitException(*(CKitException*)FormatString(text, "Couldn't load Certificate.bmp"));
        m_picture.LoadBmp(path);
        m_log.SetDirectory(m_sheet->GetDirectory(kHistoryDirectory));

        LOGFONT font;
        memset(&font, 0, sizeof(font));
        font.lfHeight = kFontHeight;
        font.lfWidth = 0;
        font.lfEscapement = 0;
        font.lfOrientation = 0;
        font.lfWeight = FW_NORMAL;
        font.lfItalic = TRUE;
        font.lfUnderline = FALSE;
        font.lfStrikeOut = FALSE;
        font.lfCharSet = ANSI_CHARSET;
        font.lfOutPrecision = OUT_TT_PRECIS;
        font.lfClipPrecision = CLIP_TT_ALWAYS;
        font.lfQuality = PROOF_QUALITY;
        font.lfPitchAndFamily = VARIABLE_PITCH | FF_ROMAN;
        font.lfFaceName[0] = '\0';
        if (!m_font.CreateFontIndirect(&font))
            throw CKitException(*(CKitException*)FormatString(text, "Error: Couldn't create an appropriate font"));

        Update();
    }
    catch (CKitException e) {
        e.Show();
    }
    return TRUE;
}

// Page shown: nothing extra beyond the base.
// 0x00405810
BOOL CCertificatePage::OnSetActive()
{
    return CBasePage::OnSetActive();
}

// Page hidden: nothing extra beyond the base.
// 0x00405820
BOOL CCertificatePage::OnKillActive()
{
    return CBasePage::OnKillActive();
}

// WM_PAINT: draws the certificate and writes the creature's details on it.
// 0x00405830: the picture centred in the page, the labels on it and, while a creature is shown, its details
void CCertificatePage::OnPaint()
{
    CString text;
    CPaintDC dc(this);
    CFont* oldFont = dc.SelectObject(&m_font);

    RECT client;
    ::GetClientRect(m_hWnd, &client);
    // FIXED (was ORIGINAL BUG): guard against NULL m_picture.info when Certificate.bmp failed to load.
    if (!m_picture.IsValid()) {
        if (oldFont != NULL)
            dc.SelectObject(oldFont);
        return;
    }
    int x = (client.right - client.left) / 2 - m_picture.info->bmiHeader.biWidth / 2;
    int y = (client.bottom - client.top) / 2 - abs(m_picture.info->bmiHeader.biHeight) / 2;
    m_picture.Paint(&dc, x, y, 0, 0, -1, -1);
    dc.SetBkMode(TRANSPARENT);

    static const UINT labels[] = {IDS_NAME, IDS_MOTHER, IDS_FATHER, IDS_DATE};
    static const int rows[] = {kNameY, kMotherY, kFatherY, kDateY};
    for (int i = 0; i < (int)(sizeof(labels) / sizeof(labels[0])); i++) {
        text.LoadString(labels[i]);
        text += kLabelSuffix;
        dc.TextOut(x + kLabelX, y + rows[i], text);
    }

    if (m_moniker != 0) {
        dc.TextOut(x + kValueX, y + kNameY, CString((LPCSTR)m_creature.m_name));
        dc.TextOut(x + kValueX, y + kMotherY, m_motherName);
        dc.TextOut(x + kValueX, y + kFatherY, m_fatherName);
        CTime born = m_creature.m_birthTime;
        text = born.Format(kDateFormat);
        dc.TextOut(x + kValueX, y + kDateY, text);
        text = born.Format(kTimeFormat);
        dc.TextOut(x + kValueX, y + kTimeY, text);
    }

    if (oldFont != NULL)
        dc.SelectObject(oldFont);
}

// Reloads the certificate for the creature now selected in the game.
// 0x00405b60: reads the selected creature's register and its parents' names, then repaints (nothing while the page has no
// window). A CKitException (an unreadable register file) is shown.
void CCertificatePage::Update()
{
    CCreatureRegister mother;
    CCreatureRegister father;
    if (m_hWnd == NULL || m_sheet == NULL)
        return;

    try {
        m_moniker = m_sheet->GetSelectedMoniker();
        if (m_moniker != 0 && m_log.Exists(m_moniker)) {
            // FIXED (was ORIGINAL BUG): check m_log.Exists before loading and also catch CException* (deleting it) so missing/corrupt register files never escape to MFC.
            m_log.Load(m_moniker, &m_creature);

            if (m_creature.m_motherMoniker == 0) {
                m_motherName.LoadString(IDS_UNREGISTERED);
            } else if (m_log.Exists(m_creature.m_motherMoniker)) {
                m_log.Load(m_creature.m_motherMoniker, &mother);
                m_motherName = (LPCSTR)mother.m_name;
            } else {
                m_motherName = (LPCSTR)m_creature.m_mother;  // no register: the name the creature's record holds
                if (m_motherName.IsEmpty())
                    m_motherName.LoadString(IDS_UNREGISTERED);
            }

            if (m_creature.m_fatherMoniker == 0) {
                m_fatherName.LoadString(IDS_UNREGISTERED);
            } else if (m_log.Exists(m_creature.m_fatherMoniker)) {
                m_log.Load(m_creature.m_fatherMoniker, &father);
                m_fatherName = (LPCSTR)father.m_name;
            } else {
                m_fatherName = (LPCSTR)m_creature.m_father;
                if (m_fatherName.IsEmpty())
                    m_fatherName.LoadString(IDS_UNREGISTERED);
            }
        } else {
            m_moniker = 0;
            m_motherName.Empty();
            m_fatherName.Empty();
        }
        ::RedrawWindow(m_hWnd, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
    }
    catch (CKitException e) {
        e.Show();
    }
    catch (CException* e) {
        m_moniker = 0;
        m_motherName.Empty();
        m_fatherName.Empty();
        e->ReportError();
        e->Delete();
        ::RedrawWindow(m_hWnd, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
    }
}
