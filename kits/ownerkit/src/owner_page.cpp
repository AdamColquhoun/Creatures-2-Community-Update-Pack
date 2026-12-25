// OwnerKit.exe owner page: the "Owner" tab, where the player names the selected creature and records its owner's name,
// e-mail, homepage and notes in the creature's register in the game. Class declaration: src/owner_page.h.
// Expanded from IMPLEMENT_DYNCREATE(COwnerPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00408430 scalar deleting destructor, the catch funclets 0x004088c3
// (Update) and 0x00408adf (OnRegisterBirth), the eh tail 0x00408af2.
// Identical-code folding: COwnerPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401070) and _GetBaseMessageMap is
// CBasePage::GetMessageMap (0x00401140). OnKeyDown 0x00408d40 (only Default()) is byte-identical to BreedersKit.exe's
// CLevelBar::OnSize; it sits in this unit, so the row is this class's.
#include <windows.h>
#include "owner_page.h"
#include "owner_sheet.h"
#include "macro_reply.h"
#include "kit.h"

// RE_CLASS(COwnerPage)
// RE_HOOK(CreateObject, 0x00408230)
// RE_HOOK(GetRuntimeClass, 0x00408290)
// RE_HOOK(COwnerPage, 0x004082a0)
// RE_HOOK(~COwnerPage, 0x00408450)
// RE_HOOK(SetSheet, 0x004085a0)
// RE_HOOK(DoDataExchange, 0x004085b0)
// RE_HOOK(GetMessageMap, 0x004086e0)
// RE_HOOK(Update, 0x004086f0)
// RE_HOOK(CleanField, 0x004088e0)
// RE_HOOK(OnRegisterBirth, 0x00408980)
// RE_HOOK(OnInitDialog, 0x00408b20)
// RE_HOOK(ShowSexAndAge, 0x00408c40)
// RE_HOOK(OnKeyDown, 0x00408d40)

static const UINT IDD_OWNER = 0x88;  // "Owner"

// Control ids (dialog 0x88).
enum {
    IDC_NAME_LABEL = 0x3f3,
    IDC_OWNER_NAME_LABEL = 0x3f4,
    IDC_NOTES_LABEL = 0x3f5,
    IDC_HOMEPAGE_LABEL = 0x3f6,
    IDC_EMAIL_LABEL = 0x3f7,
    IDC_NAME = 0x419,
    IDC_REGISTER_BIRTH = 0x41b,
    IDC_NOTES = 0x41e,
    IDC_OWNER_NAME = 0x41f,
    IDC_HOMEPAGE = 0x420,
    IDC_EMAIL = 0x423,
    IDC_SEX = 0x45b,
    IDC_AGE = 0x45c,
    IDC_AGE_LABEL = 0x45d,
    IDC_SEX_LABEL = 0x463
};

// Icon resources of the labels.
enum {
    IDI_CREATURE = 0xa1,
    IDI_HOMEPAGE = 0xa2,
    IDI_NOTES = 0xa4,
    IDI_OWNER = 0xa6
};
static const int kIconAfterText = 0;  // CIconLabel::SetIcon alignment (1 = before the text)

// String resources.
static const UINT IDS_MALE = 0x65;
static const UINT IDS_FEMALE = 0x66;

// "dde: putv gend" values.
static const int kMale = 1;
static const int kFemale = 2;

static const int kMaxFieldLength = 500;         // characters of one record field
static const char kRecordSpecials[] = "[]|";   // record / macro syntax, replaced by spaces
static const char kFieldFiller = ' ';

// The characters the name box lets through: letters, digits, " _?!", the Latin-1 letters 0xc0..0xff, then 0xbf and 0xa1.
static const char kNameCharacters[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ _?!0123456789";
static const int kFirstLatin1Letter = 0xc0;
static const int kLastLatin1Letter = 0xff;
static const char kInvertedQuestionMark = '\xbf';
static const char kInvertedExclamationMark = '\xa1';

static const char kGetRecordMacro[] = "inst,dde: getb data,endm";
static const char kPutRecordMacro[] = "inst,dde: putb [%s] data,rmev norn,endm";
static const char kGetSexAndAgeMacro[] = "inst,dde: putv gend,dde: getb ctim,endm";

static CRuntimeClass* __stdcall COwnerPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall COwnerPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass COwnerPage::classCOwnerPage = {
    "COwnerPage", sizeof(COwnerPage), 0xFFFF, &COwnerPage::CreateObject, &COwnerPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY COwnerPage::_messageEntries[] = {
    {WM_COMMAND, 0 /* BN_CLICKED */, IDC_REGISTER_BIRTH, IDC_REGISTER_BIRTH, 12 /* AfxSig_vv */,
     (AFX_PMSG)&COwnerPage::OnRegisterBirth},
    {WM_KEYDOWN, 0, 0, 0, 16 /* AfxSig_vwww */, (AFX_PMSG)(void (CCmdTarget::*)(UINT, UINT, UINT))&COwnerPage::OnKeyDown},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP COwnerPage::messageMap = {&COwnerPage_GetBaseMessageMap, &COwnerPage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x00408230
CObject* __stdcall COwnerPage::CreateObject()
{
    return new COwnerPage;
}

// MFC runtime-class plumbing.
// 0x00408290
CRuntimeClass* COwnerPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(COwnerPage);
}

// A page for the "Owner" dialog template, with no sheet yet.
// 0x004082a0
COwnerPage::COwnerPage()
    : CBasePage(IDD_OWNER, 0)
{
    m_sheet = NULL;
}

// Nothing to do: the controls clean themselves up.
// 0x00408450
COwnerPage::~COwnerPage()
{
}

// Sets the owning sheet.
// 0x004085a0
void COwnerPage::SetSheet(COwnerSheet* sheet)
{
    m_sheet = sheet;
}

// Binds the labels, boxes and button to their dialog items.
// 0x004085b0
void COwnerPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_AGE_LABEL, m_ageLabel);
    DDX_Control(pDX, IDC_SEX_LABEL, m_sexLabel);
    DDX_Control(pDX, IDC_HOMEPAGE_LABEL, m_homepageLabel);
    DDX_Control(pDX, IDC_OWNER_NAME_LABEL, m_ownerNameLabel);
    DDX_Control(pDX, IDC_EMAIL_LABEL, m_emailLabel);
    DDX_Control(pDX, IDC_NOTES_LABEL, m_notesLabel);
    DDX_Control(pDX, IDC_NAME_LABEL, m_nameLabel);
    DDX_Control(pDX, IDC_REGISTER_BIRTH, m_registerButton);
    DDX_Control(pDX, IDC_AGE, m_age);
    DDX_Control(pDX, IDC_SEX, m_sex);
    DDX_Control(pDX, IDC_NAME, m_name);
    DDX_Control(pDX, IDC_HOMEPAGE, m_homepage);
    DDX_Control(pDX, IDC_OWNER_NAME, m_ownerName);
    DDX_Control(pDX, IDC_EMAIL, m_email);
    DDX_Control(pDX, IDC_NOTES, m_notes);
}

// MFC message-map plumbing.
// 0x004086e0
const AFX_MSGMAP* COwnerPage::GetMessageMap() const
{
    return &COwnerPage::messageMap;
}

// Refreshes the page from the creature now selected in the game.
// 0x004086f0: while the game reports an owner, the selected creature's record fills the boxes and the page is enabled;
// otherwise the boxes are cleared and disabled (nothing while the page has no window). A CKitException is shown.
void COwnerPage::Update()
{
    // FIXED (was ORIGINAL QUIRK): removed unused local CString.
    if (m_hWnd == NULL || m_sheet == NULL)
        return;

    try {
        if (m_sheet->m_hasOwner) {
            LPCSTR reply = m_sheet->m_game.SendMacro(kGetRecordMacro);
            if (reply != NULL)
                m_creature.ParseRecord(reply);
            m_name.SetWindowText(m_creature.m_name);
            m_ownerName.SetWindowText(m_creature.m_ownerName);
            m_notes.SetWindowText(m_creature.m_ownerNotes);
            m_homepage.SetWindowText(m_creature.m_ownerHomepage);
            m_email.SetWindowText(m_creature.m_ownerEmail);
            ShowSexAndAge();
            m_name.EnableWindow(TRUE);
            m_ownerName.EnableWindow(TRUE);
            m_notes.EnableWindow(TRUE);
            m_homepage.EnableWindow(TRUE);
            m_email.EnableWindow(TRUE);
            m_registerButton.EnableWindow(TRUE);
        } else {
            // FIXED (was ORIGINAL QUIRK): also clear sex and age texts when no creature is selected.
            m_sex.SetWindowText("");
            m_age.SetWindowText("");
            m_name.SetWindowText("");
            m_ownerName.SetWindowText("");
            m_notes.SetWindowText("");
            m_homepage.SetWindowText("");
            m_email.SetWindowText("");
            m_name.EnableWindow(FALSE);
            m_ownerName.EnableWindow(FALSE);
            m_notes.EnableWindow(FALSE);
            m_homepage.EnableWindow(FALSE);
            m_email.EnableWindow(FALSE);
            m_registerButton.EnableWindow(FALSE);
        }
    }
    catch (CKitException e) {
        e.Show();
    }
}

// Makes a typed field safe to send: cut to 500 characters, '[', ']' and '|' turned into spaces.
// 0x004088e0: a field fit for the "|" separated record and the "[...]" macro argument
void COwnerPage::CleanField(CString& text)
{
    if (text.GetLength() >= kMaxFieldLength)
        text = text.Left(kMaxFieldLength);

    int special;
    while ((special = text.FindOneOf(kRecordSpecials)) != -1)
        text.SetAt(special, kFieldFiller);
}

// "Register Birth" button: sends the edited name and owner details to the game.
// 0x00408980: "Register Birth" writes the boxes into the creature's record in the game (only while it reports an owner).
// A CKitException is shown.
void COwnerPage::OnRegisterBirth()
{
    CString text;
    CString macro;
    if (m_sheet == NULL || !m_sheet->m_hasOwner)
        return;

    try {
        GameLink& game = m_sheet->m_game;

        m_name.GetWindowText(text);
        CleanField(text);
        m_creature.m_name = (LPCSTR)text;
        m_ownerName.GetWindowText(text);
        CleanField(text);
        m_creature.m_ownerName = (LPCSTR)text;
        m_notes.GetWindowText(text);
        CleanField(text);
        m_creature.m_ownerNotes = (LPCSTR)text;
        m_homepage.GetWindowText(text);
        CleanField(text);
        m_creature.m_ownerHomepage = (LPCSTR)text;
        m_email.GetWindowText(text);
        CleanField(text);
        m_creature.m_ownerEmail = (LPCSTR)text;

        m_creature.FormatRecord(text);
        macro.Format(kPutRecordMacro, (LPCSTR)text);
        game.SendMacro(macro);  // "dde: putb [record] data" stores the record in the selected creature
    }
    catch (CKitException e) {
        e.Show();
    }
}

// Page set-up: wallpaper, allowed name characters, label icons, then the selected creature.
// 0x00408b20: the sheet's wallpaper, the name box's characters and the label icons, then the selected creature. Always
// TRUE (the base result is ignored).
BOOL COwnerPage::OnInitDialog()
{
    CString validChars;
    CBasePage::OnInitDialog();
    SetBackground(m_sheet->m_background.hBitmap);

    validChars = kNameCharacters;
    for (int letter = kFirstLatin1Letter; letter <= kLastLatin1Letter; letter++)
        validChars += (char)letter;
    validChars += kInvertedQuestionMark;
    validChars += kInvertedExclamationMark;
    m_name.m_validChars = (LPCSTR)validChars;

    m_nameLabel.SetIcon(IDI_CREATURE, kIconAfterText);
    m_ownerNameLabel.SetIcon(IDI_OWNER, kIconAfterText);
    m_notesLabel.SetIcon(IDI_NOTES, kIconAfterText);
    m_homepageLabel.SetIcon(IDI_HOMEPAGE, kIconAfterText);
    // ORIGINAL QUIRK: the e-mail label gets the notes icon 0xa4; the group icon 0xa3 is never used
    m_emailLabel.SetIcon(IDI_NOTES, kIconAfterText);

    Update();
    return TRUE;
}

// Asks the game for the creature's sex and age and shows them.
// 0x00408c40: "Male" / "Female" (empty for any other answer) and the age text of the selected creature; nothing for the
// game's error reply
void COwnerPage::ShowSexAndAge()
{
    if (m_sheet == NULL)
        return;
    CString sex;
    LPCSTR reply = m_sheet->m_game.SendMacro(kGetSexAndAgeMacro);
    char age[16];
    age[0] = '\0';
    if (!IsReplyValid(reply))
        return;

    int gender = ReadReplyInt(&reply);
    ReadReplyField(&reply, age, sizeof age);
    // FIXED (was ORIGINAL QUIRK): removed redundant sex.Empty() on a newly constructed CString.
    if (gender == kMale)
        sex.LoadString(IDS_MALE);
    else if (gender == kFemale)
        sex.LoadString(IDS_FEMALE);
    m_sex.SetWindowText(sex);
    m_age.SetWindowText(age);
}

// WM_KEYDOWN: default handling only.
// 0x00408d40: the default handling only (the base handler is afxwin2.inl's inline Default())
void COwnerPage::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
    CBasePage::OnKeyDown(nChar, nRepCnt, nFlags);
}
