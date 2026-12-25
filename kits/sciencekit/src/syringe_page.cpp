// ScienceKit.exe syringe page: choosing a chemical or mixture and a dose, and injecting it into the selected creature.
// Class declaration: src/syringe_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CSyringePage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00410230 the scalar deleting destructor; the catch funclets
// 0x004108b6 (OnInitDialog), 0x00410a72 (OnInject), 0x00410fcb (UpdateMode); m_bits is constructed inline (SpriteFile's
// implicit constructor: the CArray vtable 0x00416cd8 and four zeroes), m_mixtures likewise (vtable 0x00417538).
// Identical-code folding: CSyringePage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401080),
// CSyringePage::_GetBaseMessageMap is CBasePage::GetMessageMap (0x00401170).
#include <windows.h>
#include <stdlib.h>
#include "syringe_page.h"
#include "science_sheet.h"
#include "chemical_table.h"
#include "locale_file.h"
#include "kit.h"
#include "macro_reply.h"

// RE_CLASS(CSyringePage)
// RE_HOOK(CreateObject, 0x0040ff80)
// RE_HOOK(GetRuntimeClass, 0x0040ffe0)
// RE_HOOK(CSyringePage, 0x0040fff0)
// RE_HOOK(~CSyringePage, 0x00410250)
// RE_HOOK(DoDataExchange, 0x00410460)
// RE_HOOK(GetMessageMap, 0x004105a0)
// RE_HOOK(SetSheet, 0x004105b0)
// RE_HOOK(OnInitDialog, 0x004105d0)
// RE_HOOK(OnInject, 0x004108d0)
// RE_HOOK(DrawSyringe, 0x00410a90)
// RE_HOOK(OnVScroll, 0x00410b50)
// RE_HOOK(OnAdvancedClicked, 0x00410bc0)
// RE_HOOK(UpdateMode, 0x00410be0)
// RE_HOOK(LoadMixtures, 0x00410fe0)
// RE_HOOK(StartInjection, 0x00411380)
// RE_HOOK(OnTimer, 0x004113f0)
// RE_HOOK(UpdateSelection, 0x004114b0)
// RE_HOOK(ShowMixture, 0x00411610)
// RE_HOOK(OnSelchangeList, 0x00411760)
// RE_HOOK(OnDblclkList, 0x00411770)

// ---- resources -------------------------------------------------------------------------------------------------
static const UINT IDD_SYRINGE = 0x84;
static const UINT IDC_SLIDER = 0x3f0;
static const UINT IDC_CHEMICALS = 0x3fe;
static const UINT IDC_MIXTURES = 0x3ff;
static const UINT IDC_INJECT = 0x405;
static const UINT IDC_SYRINGE = 0x41a;
static const UINT IDC_COMPOSITION = 0x41c;
static const UINT IDC_ADVANCED = 0x41e;
static const UINT IDC_COMPOSITION_LABEL = 0x41f;
static const UINT IDC_LIST_LABEL = 0x420;
static const UINT IDC_ADVERT_LINE1 = 0x421;
static const UINT IDC_FULL_LABEL = 0x422;
static const UINT IDC_HALF_LABEL = 0x423;
static const UINT IDC_EMPTY_LABEL = 0x424;
static const UINT IDC_ADVERT_LINE2 = 0x426;
static const UINT IDC_ADVERT_PICTURE = 0x42e;
static const UINT IDC_LIST_FRAME = 0x432;
static const UINT IDS_CHEMICAL = 0x9f;               // "Chemical"
static const UINT IDS_MIXTURE = 0xa0;                // "Mixture"
static const UINT IDS_ERROR_READING_FILE = 0x18c8;   // "Error reading from file \"%s\""
static const int kAppletDataDirectory = 3;           // CBaseSheet::GetDirectory
static const char kMixturesFile[] = "ChemMixtures";
static const char kBitsFile[] = "SyringeBits.s16";
static const char kBackgroundFile[] = "SyringeBG.bmp";
static const char kFluidFile[] = "SyringeFluid.bmp";
static const char kAdvertFile[] = "AdvSK.bmp";

static const int kChemicals = 256;
static const int kFullLevel = 255;                   // m_level and the slider range
static const int kTickFrequency = 8;
static const int kNoSelection = -1;
static const UINT kInjectTimer = 42;
static const UINT kInjectPeriod = 20;                // ms
static const COLORREF kChemicalColour = RGB(0x20, 0x40, 0x20);  // the fluid's tint in advanced mode
static const int kWhole = -1;                        // Dib::BlitTo: the whole width / height
static const UINT kRedraw = RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW;

// The syringe picture (SyringeBG.bmp): the barrel strip redrawn on every update, the fluid image (SyringeFluid.bmp)
// bottom-aligned in it up to the fill height, the plunger sprite on top of the fluid and the needle sprite.
static const int kBarrelX = 16;
static const int kBarrelWidth = 31;
static const int kBarrelHeight = 199;
static const int kFluidX = 17;
static const int kFluidTop = 64;
static const int kFluidWidth = 29;
static const int kFluidHeight = 129;                 // at m_level 255
static const int kPlungerSprite = 0;
static const int kPlungerX = 16;
static const int kPlungerBase = 201;                 // the plunger's bottom edge with no fluid
static const int kNeedleSprite = 1;
static const int kNeedleX = 9;
static const int kNeedleY = 38;

// ChemMixtures lines
static const char kComment = '#';
static const int kLineSize = 0x400;
static const int kFieldSize = 0x200;

// ---- class records ---------------------------------------------------------------------------------------------
static CRuntimeClass* __stdcall CSyringePage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CSyringePage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CSyringePage::classCSyringePage = {
    "CSyringePage", sizeof(CSyringePage), 0xFFFF, &CSyringePage::CreateObject, &CSyringePage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CSyringePage::_messageEntries[] = {
    {WM_COMMAND, BN_CLICKED, IDC_INJECT, IDC_INJECT, 12 /* AfxSig_vv */, (AFX_PMSG)&CSyringePage::OnInject},
    {WM_VSCROLL, 0, 0, 0, 29 /* AfxSig_vwwW */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, UINT, CScrollBar*))&CSyringePage::OnVScroll},
    {WM_COMMAND, BN_CLICKED, IDC_ADVANCED, IDC_ADVANCED, 12 /* AfxSig_vv */, (AFX_PMSG)&CSyringePage::OnAdvancedClicked},
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CSyringePage::OnTimer},
    {WM_COMMAND, LBN_SELCHANGE, IDC_MIXTURES, IDC_MIXTURES, 12 /* AfxSig_vv */, (AFX_PMSG)&CSyringePage::OnSelchangeList},
    {WM_COMMAND, LBN_SELCHANGE, IDC_CHEMICALS, IDC_CHEMICALS, 12 /* AfxSig_vv */, (AFX_PMSG)&CSyringePage::OnSelchangeList},
    {WM_COMMAND, LBN_DBLCLK, IDC_MIXTURES, IDC_MIXTURES, 12 /* AfxSig_vv */, (AFX_PMSG)&CSyringePage::OnDblclkList},
    {WM_COMMAND, LBN_DBLCLK, IDC_CHEMICALS, IDC_CHEMICALS, 12 /* AfxSig_vv */, (AFX_PMSG)&CSyringePage::OnDblclkList},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CSyringePage::messageMap = {&CSyringePage_GetBaseMessageMap, &CSyringePage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x0040ff80
CObject* __stdcall CSyringePage::CreateObject()
{
    return new CSyringePage;
}

// MFC runtime-class plumbing.
// 0x0040ffe0
CRuntimeClass* CSyringePage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CSyringePage);
}

// A page on dialog template 0x84 with an empty syringe, not yet attached to a sheet.
// 0x0040fff0
CSyringePage::CSyringePage() : CBasePage(IDD_SYRINGE, 0)
{
    // FIXED (was ORIGINAL QUIRK): initialise m_advanced, m_tick, and m_selected in the constructor
    m_sheet = NULL;
    m_chemicals = NULL;
    m_timerId = 0;
    m_level = 0;
    m_advanced = FALSE;
    m_tick = 0;
    m_selected = kNoSelection;
}

// Frees the mixtures read from ChemMixtures.
// 0x00410250
CSyringePage::~CSyringePage()
{
    for (int i = 0; i < m_mixtures.GetSize(); i++)
        delete m_mixtures[i];
    m_mixtures.RemoveAll();
}

// Binds the dialog's controls to the members.
// 0x00410460
void CSyringePage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST_FRAME, m_listFrame);
    DDX_Control(pDX, IDC_ADVERT_LINE2, m_advertLine2);
    DDX_Control(pDX, IDC_ADVERT_LINE1, m_advertLine1);
    DDX_Control(pDX, IDC_ADVERT_PICTURE, m_advertPicture);
    DDX_Control(pDX, IDC_HALF_LABEL, m_halfLabel);
    DDX_Control(pDX, IDC_FULL_LABEL, m_fullLabel);
    DDX_Control(pDX, IDC_EMPTY_LABEL, m_emptyLabel);
    DDX_Control(pDX, IDC_ADVANCED, m_advancedCheck);
    DDX_Control(pDX, IDC_COMPOSITION_LABEL, m_compositionLabel);
    DDX_Control(pDX, IDC_LIST_LABEL, m_listLabel);
    DDX_Control(pDX, IDC_COMPOSITION, m_composition);
    DDX_Control(pDX, IDC_MIXTURES, m_mixtureList);
    DDX_Control(pDX, IDC_SYRINGE, m_syringe);
    DDX_Control(pDX, IDC_INJECT, m_injectButton);
    DDX_Control(pDX, IDC_SLIDER, m_slider);
    DDX_Control(pDX, IDC_CHEMICALS, m_chemicalList);
}

// MFC message-map plumbing.
// 0x004105a0
const AFX_MSGMAP* CSyringePage::GetMessageMap() const
{
    return &CSyringePage::messageMap;
}

// Attaches the page to the sheet and the shared chemical table.
// 0x004105b0
void CSyringePage::SetSheet(CScienceSheet* sheet, CChemicalTable* chemicals)
{
    m_sheet = sheet;
    m_chemicals = chemicals;
}

// Fills the lists and loads the syringe pictures the first time the page is shown.
// 0x004105d0: the chemical names, the slider, the mixtures, the syringe images, then the mode and the selection
BOOL CSyringePage::OnInitDialog()
{
    CString mixturesPath;
    try
    {
        CBasePage::OnInitDialog();
        SetBackground(m_sheet->m_background.hBitmap);
        for (int chemical = 0; chemical < kChemicals; chemical++)
            m_chemicalList.InsertString(-1, m_chemicals->GetName(chemical));
        // FIXED (was ORIGINAL BUG): use SetCurSel(0) for a single-selection list box instead of LB_SETSEL (SetSel)
        m_chemicalList.SetCurSel(0);
        m_slider.SetRange(0, kFullLevel);
        m_slider.SetTicFreq(kTickFrequency);
        m_slider.SetPos(kFullLevel);

        if (!FindLocalisedFile(m_sheet->GetDirectory(kAppletDataDirectory), kMixturesFile, "", mixturesPath))
        {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatResourceString(
                buffer, IDS_ERROR_READING_FILE, (LPCSTR)(m_sheet->GetDirectory(kAppletDataDirectory) + kMixturesFile)));
        }
        // FIXED (was ORIGINAL QUIRK): report an error if LoadMixtures fails to open the file
        if (!LoadMixtures(mixturesPath))
        {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatResourceString(
                buffer, IDS_ERROR_READING_FILE, (LPCSTR)mixturesPath));
        }
        for (int i = 0; i < m_mixtures.GetSize(); i++)
            m_mixtureList.InsertString(-1, m_mixtures[i]->m_name);

        CString directory = m_sheet->GetDirectory(kAppletDataDirectory);
        m_bits.Load(directory + kBitsFile);
        m_background.LoadBmp(directory + kBackgroundFile);
        m_fluid.LoadBmp(directory + kFluidFile);
        m_fluidWork.CopyFrom(&m_fluid, TRUE);
        m_backgroundWork.CopyFrom(&m_background, TRUE);
        m_syringe.ModifyStyle(0, SS_BITMAP);
        m_syringe.SetBitmap(m_backgroundWork.hBitmap);
        UpdateMode();
        UpdateSelection();
    }
    catch (CKitException e)
    {
        e.Show();
    }
    return TRUE;
}

// "Inject": sends the dose to the game.
// 0x004108d0: the selected chemical at the dose, or the selected mixture with every amount scaled by the dose, then
// the syringe empties
void CSyringePage::OnInject()
{
    CString macro;
    if (m_selected == kNoSelection || m_sheet == NULL || !m_sheet->m_hasOwner)
        return;
    // LOGIC NOTE: an empty syringe (m_level 0) still sends the macro, with zero amounts; StartInjection then does nothing
    try
    {
        if (m_advanced)
        {
            if (m_selected < 0 || m_selected > kFullLevel)
                return;
            macro.Format("inst,chem %d %d,endm", m_selected, m_level);
            m_sheet->m_game.SendMacro(macro);
            StartInjection();
        }
        else
        {
            // FIXED (was ORIGINAL BUG): use >= instead of > so m_selected == m_mixtures.GetSize() cannot read past the array
            if (m_selected < 0 || m_selected >= m_mixtures.GetSize())
                return;
            CMixture* mixture = m_mixtures[m_selected];
            CString item;
            macro = "inst,";
            int count = mixture->m_count;
            if (count < 0)
                count = 0;
            else if (count > 16)
                count = 16;
            for (int i = 0; i < count; i++)
            {
                item.Format("chem %d %d,", mixture->m_chemicals[i], mixture->m_amounts[i] * m_level / kFullLevel);
                macro += item;
            }
            macro += "endm";
            m_sheet->m_game.SendMacro(macro);
            StartInjection();
        }
    }
    catch (CKitException e)
    {
        e.Show();
    }
}

// Redraws the syringe picture at the current fluid level.
// 0x00410a90: the fluid column is m_level / 255 of its full height, the plunger rests on it
void CSyringePage::DrawSyringe()
{
    if (!m_background.IsValid() || !m_backgroundWork.IsValid() || !m_fluidWork.IsValid())
        return;
    m_background.BlitTo(&m_backgroundWork, kBarrelX, 0, kBarrelX, 0, kBarrelWidth, kBarrelHeight);
    int fill = m_level * kFluidHeight / kFullLevel;
    m_fluidWork.BlitTo(&m_backgroundWork, kFluidX, kFluidTop + kFluidHeight - fill, 0, kFluidHeight - fill, kFluidWidth,
                       fill);
    // FIXED (was ORIGINAL BUG): check m_bits.images bounds and non-NULL pointers before drawing sprites
    if (m_bits.images.GetSize() > kPlungerSprite && m_bits.images[kPlungerSprite] != NULL)
    {
        Sprite* plunger = m_bits.images[kPlungerSprite];
        plunger->Draw(&m_backgroundWork, kPlungerX, kPlungerBase - plunger->height - fill);
    }
    if (m_bits.images.GetSize() > kNeedleSprite && m_bits.images[kNeedleSprite] != NULL)
    {
        m_bits.images[kNeedleSprite]->Draw(&m_backgroundWork, kNeedleX, kNeedleY);
    }
    m_syringe.RedrawWindow(NULL, NULL, kRedraw);
}

// WM_VSCROLL: the dose slider moved.
// 0x00410b50: the slider sets the dose, except while an injection runs
void CSyringePage::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
    if (pScrollBar != NULL && pScrollBar->GetDlgCtrlID() == IDC_SLIDER && m_timerId == 0)
    {
        m_level = kFullLevel - m_slider.GetPos();
        DrawSyringe();
    }
    CBasePage::OnVScroll(nSBCode, nPos, pScrollBar);
}

// "Use advanced mode" clicked: switches the list and refreshes the selection.
// 0x00410bc0
void CSyringePage::OnAdvancedClicked()
{
    UpdateMode();
    UpdateSelection();
}

// Shows the list (or the advert) that fits the advanced-mode check box.
// 0x00410be0: "Use advanced mode" shows the chemicals if the game says the Advanced Science Kit was found, the advert
// in the list's place otherwise; unchecked, the mixtures and the composition
void CSyringePage::UpdateMode()
{
    CString macro;
    try
    {
        m_advanced = FALSE;
        if (m_advancedCheck.GetCheck())
        {
            macro.Format("inst,dde: putv game 1 %d,endm", m_sheet->m_appletId);
            LPCSTR reply = m_sheet->m_game.SendMacro(macro);
            if (ReadReplyInt(&reply) > 0)
            {
                CString text;
                m_advanced = TRUE;
                m_listLabel.ShowWindow(SW_HIDE);
                text.LoadString(IDS_CHEMICAL);
                m_listLabel.SetWindowText(text);
                m_listLabel.ShowWindow(SW_SHOW);
                m_chemicalList.ShowWindow(SW_SHOW);
                m_mixtureList.ShowWindow(SW_HIDE);
                m_compositionLabel.ShowWindow(SW_HIDE);
                m_composition.ShowWindow(SW_HIDE);
                m_advertLine1.ShowWindow(SW_HIDE);
                m_advertLine2.ShowWindow(SW_HIDE);
                m_listFrame.ShowWindow(SW_HIDE);
                m_advertPicture.ShowWindow(SW_HIDE);
                m_injectButton.EnableWindow(TRUE);
                m_slider.EnableWindow(TRUE);
            }
            else
            {
                if (!m_advert.IsValid())
                {
                    m_advert.LoadBmp(m_sheet->GetDirectory(kAppletDataDirectory) + kAdvertFile);
                    m_advertPicture.SetBitmap(m_advert.hBitmap);
                }
                // the advert picture is centred across the list
                CRect list;
                CRect picture;
                m_mixtureList.GetWindowRect(&list);
                ScreenToClient(&list);
                m_advertPicture.GetWindowRect(&picture);
                ScreenToClient(&picture);
                m_advertPicture.MoveWindow(list.left + (list.Width() - picture.Width()) / 2, picture.top,
                                           picture.Width(), picture.Height(), TRUE);
                m_listLabel.ShowWindow(SW_HIDE);
                m_chemicalList.ShowWindow(SW_HIDE);
                m_mixtureList.ShowWindow(SW_HIDE);
                m_compositionLabel.ShowWindow(SW_HIDE);
                m_composition.ShowWindow(SW_HIDE);
                m_advertLine1.ShowWindow(SW_SHOW);
                m_advertLine2.ShowWindow(SW_SHOW);
                m_listFrame.ShowWindow(SW_SHOW);
                m_advertPicture.ShowWindow(SW_SHOW);
                m_injectButton.EnableWindow(FALSE);
                m_slider.EnableWindow(FALSE);
            }
        }
        else
        {
            CString text;
            m_listLabel.ShowWindow(SW_HIDE);
            text.LoadString(IDS_MIXTURE);
            m_listLabel.SetWindowText(text);
            m_listLabel.ShowWindow(SW_SHOW);
            m_chemicalList.ShowWindow(SW_HIDE);
            m_mixtureList.ShowWindow(SW_SHOW);
            m_compositionLabel.ShowWindow(SW_SHOW);
            m_composition.ShowWindow(SW_SHOW);
            m_advertLine1.ShowWindow(SW_HIDE);
            m_advertLine2.ShowWindow(SW_HIDE);
            m_listFrame.ShowWindow(SW_HIDE);
            m_advertPicture.ShowWindow(SW_HIDE);
            m_injectButton.EnableWindow(TRUE);
            m_slider.EnableWindow(TRUE);
            // FIXED (was ORIGINAL QUIRK): removed ignored GetCurSel() call
        }
    }
    catch (CKitException e)
    {
        e.Show();
    }
}

// Reads the ChemMixtures file into m_mixtures.
// 0x00410fe0: one mixture per line that is neither a '#' comment nor empty; FALSE only when the file cannot be opened
BOOL CSyringePage::LoadMixtures(LPCSTR path)
{
    CStdioFile file;
    if (!file.Open(path, CFile::modeRead | CFile::typeText))
        return FALSE;

    char line[kLineSize];
    char field[kFieldSize];
    while (file.ReadString(line, sizeof(line)))
    {
        if (line[0] == kComment)
            continue;
        LPCSTR cursor = line;
        ReadReplyField(&cursor, field, sizeof(field));
        if (field[0] == '\n' || field[0] == '\0')
            continue;

        CMixture* mixture = new CMixture;
        mixture->m_name = field;
        ReadReplyField(&cursor, field, sizeof(field));
        mixture->m_description = field;
        int red = ReadReplyInt(&cursor);
        int green = ReadReplyInt(&cursor);
        int blue = ReadReplyInt(&cursor);
        mixture->m_colour = RGB(red, green, blue);
        int chemical;
        while ((chemical = ReadReplyInt(&cursor)) > 0)
            mixture->AddChemical(chemical, ReadReplyInt(&cursor));
        m_mixtures.Add(mixture);
    }
    file.Close();
    return TRUE;
}

// Starts the emptying animation and locks the controls (only with something in the syringe).
// 0x00411380: the controls stay disabled while the syringe empties
void CSyringePage::StartInjection()
{
    if (m_level != 0 && m_timerId == 0)
    {
        m_injectButton.EnableWindow(FALSE);
        m_chemicalList.EnableWindow(FALSE);
        m_mixtureList.EnableWindow(FALSE);
        m_slider.EnableWindow(FALSE);
        m_timerId = SetTimer(kInjectTimer, kInjectPeriod, NULL);
        m_tick = 0;
    }
}

// WM_TIMER: one step of the emptying animation.
// 0x004113f0: the level drops by half the step count each step; empty, the slider shows an empty syringe again
void CSyringePage::OnTimer(UINT nIDEvent)
{
    if (m_timerId != 0 && nIDEvent == m_timerId)
    {
        m_level -= m_tick++ / 2;
        if (m_level <= 0)
        {
            m_level = 0;
            KillTimer(m_timerId);
            m_timerId = 0;
            m_slider.EnableWindow(TRUE);
            m_slider.SetPos(kFullLevel);
            m_injectButton.EnableWindow(TRUE);
            m_chemicalList.EnableWindow(TRUE);
            m_mixtureList.EnableWindow(TRUE);
        }
        DrawSyringe();
    }
    CBasePage::OnTimer(nIDEvent);
}

// Reads the selection of the visible list and recolours the fluid.
// 0x004114b0: the selection of the visible list; the fluid in the mixture's colour (advanced mode: always green)
void CSyringePage::UpdateSelection()
{
    if (m_fluid.IsValid() && m_fluidWork.IsValid())
        m_fluid.BlitTo(&m_fluidWork, 0, 0, 0, 0, kWhole, kWhole);
    if (m_advanced)
    {
        // FIXED (was ORIGINAL QUIRK): LB_ERR is already kNoSelection (-1), no redundant reassignment needed
        m_selected = m_chemicalList.GetCurSel();
        if (m_fluidWork.IsValid())
        {
            const BITMAPINFOHEADER& fluid = m_fluidWork.info->bmiHeader;
            m_fluidWork.Tint(0, 0, fluid.biWidth, abs(fluid.biHeight), kChemicalColour);
        }
    }
    else
    {
        // FIXED (was ORIGINAL QUIRK): removed unused CString local and redundant LB_ERR check
        m_selected = m_mixtureList.GetCurSel();
        if (m_fluidWork.IsValid() && m_selected >= 0 && m_selected < m_mixtures.GetSize())
        {
            const BITMAPINFOHEADER& fluid = m_fluidWork.info->bmiHeader;
            m_fluidWork.Tint(0, 0, fluid.biWidth, abs(fluid.biHeight), m_mixtures[m_selected]->m_colour);
        }
        ShowMixture();
    }
    if (m_selected == kNoSelection)
    {
        m_injectButton.EnableWindow(FALSE);
        m_slider.EnableWindow(FALSE);
    }
    else
    {
        m_injectButton.EnableWindow(TRUE);
        m_slider.EnableWindow(TRUE);
    }
    DrawSyringe();
}

// Lists the selected mixture's chemicals as percentages in the composition box.
// 0x00411610: one "<percent>% <chemical>" line per chemical of the selected mixture
void CSyringePage::ShowMixture()
{
    CString text;
    CString line;
    if (m_selected >= 0 && m_selected < m_mixtures.GetSize() && m_chemicals != NULL)
    {
        CMixture* mixture = m_mixtures[m_selected];
        int count = mixture->m_count;
        if (count < 0)
            count = 0;
        else if (count > 16)
            count = 16;
        for (int i = 0; i < count; i++)
        {
            line.Format("%d%% %s\r\n", mixture->m_amounts[i] * 100 / kFullLevel,
                        (LPCSTR)m_chemicals->GetName(mixture->m_chemicals[i]));
            text += line;
        }
    }
    m_composition.SetWindowText(text);
}

// LBN_SELCHANGE (either list): follows the new selection.
// 0x00411760
void CSyringePage::OnSelchangeList()
{
    UpdateSelection();
}

// LBN_DBLCLK (either list): refills the syringe.
// 0x00411770: a double-click refills the syringe (not while an injection runs)
void CSyringePage::OnDblclkList()
{
    if (m_timerId == 0)
    {
        m_level = kFullLevel;
        m_slider.SetPos(0);
        UpdateSelection();
    }
}
