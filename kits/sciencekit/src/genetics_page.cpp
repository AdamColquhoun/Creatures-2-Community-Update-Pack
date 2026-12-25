// ScienceKit.exe genetics page: reads the selected creature's genome and lists its genes, decoded, in a tree.
// Class declaration: src/genetics_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CGeneticsPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00407210 GeneTypeEntry's default constructor and 0x004072a0 its
// implicit destructor (the vector constructor / destructor callbacks of m_geneTypes), 0x00407280 the scalar deleting
// destructor, 0x00407a80 / 0x00407a90 CWaitDialog's destructor (CDialog's) and its scalar deleting destructor,
// 0x00409920 CTreeCtrl's scalar deleting destructor (its vtable is emitted here because m_tree is constructed inline).
// Identical-code folding: CGeneticsPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401080),
// CGeneticsPage::_GetBaseMessageMap is CBasePage::GetMessageMap (0x00401170), OnItemexpandedGeneTree is
// OnItemexpandingGeneTree (0x00407c30, also CBiochemPage::OnBegindragChemicalList).
#include <windows.h>
#include "genetics_page.h"
#include "science_sheet.h"
#include "chemical_table.h"
#include "registry_key.h"
#include "wait_dialog.h"
#include "kit.h"
#include "macro_reply.h"

// RE_CLASS(CGeneticsPage)
// RE_HOOK(CreateObject, 0x004069f0)
// RE_HOOK(GetRuntimeClass, 0x00406a50)
// RE_HOOK(CGeneticsPage, 0x00406a60)
// RE_HOOK(~CGeneticsPage, 0x004072e0)
// RE_HOOK(SetSheet, 0x004073f0)
// RE_HOOK(DoDataExchange, 0x00407420)
// RE_HOOK(GetMessageMap, 0x004074d0)
// RE_HOOK(GetGeneticsDirectory, 0x004074e0)
// RE_HOOK(OnInitDialog, 0x004075d0)
// RE_HOOK(OnCreatureChanged, 0x00407710)
// RE_HOOK(FillGeneTree, 0x00407ab0)
// RE_HOOK(OnItemexpandingGeneTree, 0x00407c30)
// RE_HOOK(DescribeHeader, 0x00407c40)
// RE_HOOK(AddGenes, 0x00407da0)
// RE_HOOK(DescribeReaction, 0x00409660)
// RE_HOOK(OnCollapseAll, 0x00409860)
// RE_HOOK(CollapseBranch, 0x004098b0)

// ---- resources -------------------------------------------------------------------------------------------------
static const UINT IDD_GENETICS = 0x82;
static const UINT IDD_READING_GENOME = 0x93;     // CWaitDialog "Reading genetic data - please wait..."
static const UINT IDB_GENE_ICONS = 0x8c;
static const COLORREF kGeneIconMask = RGB(0, 255, 0);
static const int kGeneIconSize = 16;
static const int kGeneIconGrow = 16;
static const UINT IDC_COLLAPSE_ALL = 0x3e9;
static const UINT IDC_GENE_TREE = 0x3ec;
static const UINT IDC_MONIKER = 0x40d;
static const UINT IDC_GENE_COUNT = 0x40e;
static const UINT IDC_MONIKER_LABEL = 0x42b;
static const UINT IDC_GENE_COUNT_LABEL = 0x42c;
static const UINT IDC_NEED_KIT_LABEL = 0x437;
static const UINT IDC_ADVERT = 0x438;
static const int kAppletDataDirectory = 3;      // CBaseSheet::GetDirectory
static const char kAdvertBitmap[] = "AdvSK.bmp";
static const char kGeneticsKey[] = "Software\\CyberLife Technology\\Creatures 2\\1.0";  // under HKEY_LOCAL_MACHINE

enum {
    IDS_ORGAN = 0x05, IDS_LOBE = 0x0c, IDS_POSE = 0x0e, IDS_GAIT = 0x0f, IDS_INSTINCT = 0x10, IDS_GENUS = 0x11,
    IDS_GENE = 0x15, IDS_GENES = 0x16, IDS_MALE = 0x17, IDS_FEMALE = 0x18,
    // the row captions, in gene type order ("Brain: Lobe" .. "Organ: Organ Definition")
    IDS_ROW_LOBE = 0x19, IDS_ROW_RECEPTOR, IDS_ROW_EMITTER, IDS_ROW_REACTION, IDS_ROW_HALF_LIVES,
    IDS_ROW_INITIAL_CONCENTRATION, IDS_ROW_STIMULUS, IDS_ROW_GENUS, IDS_ROW_APPEARANCE, IDS_ROW_POSE, IDS_ROW_GAIT,
    IDS_ROW_INSTINCT, IDS_ROW_PIGMENT, IDS_ROW_PIGMENT_BLEED, IDS_ROW_ORGAN,
    IDS_HEAD = 0x28, IDS_BODY, IDS_TAIL, IDS_LEGS, IDS_ARMS, IDS_NEURONS, IDS_RED, IDS_GREEN, IDS_BLUE,
    IDS_MOTHER_MONIKER = 0x35, IDS_FATHER_MONIKER, IDS_UNKNOWN_STIMULUS, IDS_ACTION,
    IDS_FIRST_STIMULUS = 0x3c,         // kStimuli names
    IDS_FIRST_SENSORY_NEURONE = 0x6a,  // kSensoryNeurones names
    IDS_FIRST_ACTION = 0x8a,           // kActions names
    IDS_TOTAL = 0x9a, IDS_SENSORY_NEURONE, IDS_INTENSITY, IDS_FLAGS, IDS_SIGNIFICANCE,
    IDS_CHEM = 0xa1, IDS_TYPE = 0xa2,
    IDS_FIRST_LIFE_STAGE = 0x1901,     // kLifeStages names, "Baby" .. "Senile"
};
static const int kStimuli = 46;
static const int kSensoryNeurones = 32;
static const int kActions = 16;
static const int kLifeStages = 7;
static const int kChemicals = 256;

// The tree's icons (bitmap 0x8c)
enum GeneIcon {
    ICON_INFO = 1, ICON_RECEPTOR = 2, ICON_EMITTER = 3, ICON_REACTION = 4, ICON_ORGAN = 5, ICON_PIGMENT = 6,
    ICON_HALF_LIVES = 7, ICON_BRAIN = 8, ICON_GENUS = 9, ICON_GAIT = 10, ICON_CONCENTRATION = 11, ICON_CHEMICAL = 12,
    ICON_BODY = 13,
};

// ---- genes (Creatures 2 genome format) ------------------------------------------------------------------------
enum GeneType { GENE_BRAIN = 0, GENE_BIOCHEMISTRY = 1, GENE_CREATURE = 2, GENE_ORGAN = 3 };
enum { BRAIN_LOBE = 0 };
enum { BIOCHEMISTRY_RECEPTOR, BIOCHEMISTRY_EMITTER, BIOCHEMISTRY_REACTION, BIOCHEMISTRY_HALF_LIVES,
       BIOCHEMISTRY_INITIAL_CONCENTRATION };
enum { CREATURE_STIMULUS, CREATURE_GENUS, CREATURE_APPEARANCE, CREATURE_POSE, CREATURE_GAIT, CREATURE_INSTINCT,
       CREATURE_PIGMENT, CREATURE_PIGMENT_BLEED };
enum { ORGAN_ORGAN = 0 };
enum { GENE_FLAG_MALE_ONLY = 0x08, GENE_FLAG_FEMALE_ONLY = 0x10 };
enum { GENUS_NORN, GENUS_GRENDEL, GENUS_ETTIN };
enum { PIGMENT_RED, PIGMENT_GREEN, PIGMENT_BLUE };
static const BYTE kNoSensoryNeurone = 0xff;
static const int kNoOrgan = -1;  // receptors / emitters / reactions before the first organ gene

// The rows of the tree (m_geneTypes), in display order
enum GeneTypeRow {
    ROW_GENUS, ROW_STIMULUS, ROW_APPEARANCE, ROW_POSE, ROW_GAIT, ROW_INSTINCT, ROW_PIGMENT, ROW_PIGMENT_BLEED,
    ROW_LOBE, ROW_RECEPTOR, ROW_EMITTER, ROW_REACTION, ROW_HALF_LIVES, ROW_INITIAL_CONCENTRATION, ROW_ORGAN,
};

// A gene as GenomeFile::GetGene returns it: the header, then the data of its type (bytes throughout)
struct GeneHeader {
    BYTE type, subtype, id, generation, switchOn, flags, mutability;
};
struct ChemicalAmount { BYTE amount, chemical; };
struct ChemicalEffect { BYTE chemical, amount; };
struct LobeGene { GeneHeader header; BYTE x, y, width, height; };
struct ReceptorGene { GeneHeader header; BYTE organ, tissue, locus, chemical; };
struct EmitterGene { GeneHeader header; BYTE organ, tissue, locus, chemical; };
struct ReactionGene { GeneHeader header; ChemicalAmount reactants[2], products[2]; };
struct HalfLivesGene { GeneHeader header; BYTE halfLives[kChemicals]; };
struct InitialConcentrationGene { GeneHeader header; BYTE chemical, amount; };
struct StimulusGene { GeneHeader header; BYTE stimulus, significance, sensoryNeurone, intensity, flags; ChemicalEffect effects[4]; };
struct GenusGene { GeneHeader header; BYTE genus; char mother[4], father[4]; };
struct AppearanceGene { GeneHeader header; BYTE part, variant; };
struct PoseGene { GeneHeader header; BYTE pose; char parts[15]; };
struct GaitGene { GeneHeader header; BYTE gait, poses[8]; };
struct InstinctInput { BYTE lobe, cell; };
struct InstinctGene { GeneHeader header; InstinctInput inputs[3]; BYTE action; BYTE chemical, amount; };
struct PigmentGene { GeneHeader header; BYTE colour, amount; };
struct PigmentBleedGene { GeneHeader header; BYTE rotation, swap; };
VALIDATE_SIZE(GeneHeader, 7);
VALIDATE_OFFSET(LobeGene, width, 9);
VALIDATE_OFFSET(ReceptorGene, chemical, 10);
VALIDATE_OFFSET(ReactionGene, products, 11);
VALIDATE_OFFSET(StimulusGene, effects, 12);
VALIDATE_OFFSET(GenusGene, father, 12);
VALIDATE_OFFSET(PoseGene, parts, 8);
VALIDATE_OFFSET(InstinctGene, action, 13);

// 0x0041b3b4 (.data): body part names by AppearanceGene::part.
// FIXED (was ORIGINAL BUG): AddGenes now checks appearance->part against kBodyPartCount before indexing s_bodyPartNames.
static UINT s_bodyPartNames[] = {IDS_HEAD, IDS_BODY, IDS_LEGS, IDS_ARMS, IDS_TAIL};
static const int kBodyPartCount = sizeof(s_bodyPartNames) / sizeof(s_bodyPartNames[0]);

static BOOL HasGeneBytes(const GenomeFile& genome, size_t requiredBytes)
{
    if (genome.m_data == NULL || genome.m_position < 0)
        return FALSE;
    UINT offset = (UINT)genome.m_position + sizeof(DWORD);
    if (offset > genome.m_length)
        return FALSE;
    return (size_t)(genome.m_length - offset) >= requiredBytes;
}

// ---- class records ---------------------------------------------------------------------------------------------
static CRuntimeClass* __stdcall CGeneticsPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CGeneticsPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CGeneticsPage::classCGeneticsPage = {
    "CGeneticsPage", sizeof(CGeneticsPage), 0xFFFF, &CGeneticsPage::CreateObject, &CGeneticsPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CGeneticsPage::_messageEntries[] = {
    {WM_NOTIFY, (WORD)TVN_ITEMEXPANDING, IDC_GENE_TREE, IDC_GENE_TREE, 38 /* AfxSig_vNMHDRpl */,
     (AFX_PMSG)(void (CCmdTarget::*)(NMHDR*, LRESULT*))&CGeneticsPage::OnItemexpandingGeneTree},
    {WM_NOTIFY, (WORD)TVN_ITEMEXPANDED, IDC_GENE_TREE, IDC_GENE_TREE, 38 /* AfxSig_vNMHDRpl */,
     (AFX_PMSG)(void (CCmdTarget::*)(NMHDR*, LRESULT*))&CGeneticsPage::OnItemexpandedGeneTree},
    {WM_COMMAND, BN_CLICKED, IDC_COLLAPSE_ALL, IDC_COLLAPSE_ALL, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CGeneticsPage::OnCollapseAll},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CGeneticsPage::messageMap = {&CGeneticsPage_GetBaseMessageMap, &CGeneticsPage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x004069f0
CObject* __stdcall CGeneticsPage::CreateObject()
{
    return new CGeneticsPage;
}

// MFC runtime-class plumbing.
// 0x00406a50
CRuntimeClass* CGeneticsPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CGeneticsPage);
}

// A page on dialog template 0x82 with the captions, gene types and icons of the tree's 15 rows.
// 0x00406a60
CGeneticsPage::CGeneticsPage() : CBasePage(IDD_GENETICS, 0)
{
    CString name;
    m_sheet = NULL;
    m_game = NULL;
    m_chemicals = NULL;
    // the rows are filled in gene type order (their caption ids), each into its display row
    name.LoadString(IDS_ROW_LOBE);
    m_geneTypes[ROW_LOBE] = GeneTypeEntry(name, GENE_BRAIN, BRAIN_LOBE, ICON_BRAIN);
    name.LoadString(IDS_ROW_RECEPTOR);
    m_geneTypes[ROW_RECEPTOR] = GeneTypeEntry(name, GENE_BIOCHEMISTRY, BIOCHEMISTRY_RECEPTOR, ICON_RECEPTOR);
    name.LoadString(IDS_ROW_EMITTER);
    m_geneTypes[ROW_EMITTER] = GeneTypeEntry(name, GENE_BIOCHEMISTRY, BIOCHEMISTRY_EMITTER, ICON_EMITTER);
    name.LoadString(IDS_ROW_REACTION);
    m_geneTypes[ROW_REACTION] = GeneTypeEntry(name, GENE_BIOCHEMISTRY, BIOCHEMISTRY_REACTION, ICON_REACTION);
    name.LoadString(IDS_ROW_HALF_LIVES);
    m_geneTypes[ROW_HALF_LIVES] = GeneTypeEntry(name, GENE_BIOCHEMISTRY, BIOCHEMISTRY_HALF_LIVES, ICON_HALF_LIVES);
    name.LoadString(IDS_ROW_INITIAL_CONCENTRATION);
    m_geneTypes[ROW_INITIAL_CONCENTRATION] =
        GeneTypeEntry(name, GENE_BIOCHEMISTRY, BIOCHEMISTRY_INITIAL_CONCENTRATION, ICON_CONCENTRATION);
    name.LoadString(IDS_ROW_STIMULUS);
    m_geneTypes[ROW_STIMULUS] = GeneTypeEntry(name, GENE_CREATURE, CREATURE_STIMULUS, ICON_BRAIN);
    name.LoadString(IDS_ROW_GENUS);
    m_geneTypes[ROW_GENUS] = GeneTypeEntry(name, GENE_CREATURE, CREATURE_GENUS, ICON_GENUS);
    name.LoadString(IDS_ROW_APPEARANCE);
    m_geneTypes[ROW_APPEARANCE] = GeneTypeEntry(name, GENE_CREATURE, CREATURE_APPEARANCE, ICON_BODY);
    name.LoadString(IDS_ROW_POSE);
    m_geneTypes[ROW_POSE] = GeneTypeEntry(name, GENE_CREATURE, CREATURE_POSE, ICON_BODY);
    name.LoadString(IDS_ROW_GAIT);
    m_geneTypes[ROW_GAIT] = GeneTypeEntry(name, GENE_CREATURE, CREATURE_GAIT, ICON_GAIT);
    name.LoadString(IDS_ROW_INSTINCT);
    m_geneTypes[ROW_INSTINCT] = GeneTypeEntry(name, GENE_CREATURE, CREATURE_INSTINCT, ICON_BRAIN);
    name.LoadString(IDS_ROW_PIGMENT);
    m_geneTypes[ROW_PIGMENT] = GeneTypeEntry(name, GENE_CREATURE, CREATURE_PIGMENT, ICON_PIGMENT);
    name.LoadString(IDS_ROW_PIGMENT_BLEED);
    m_geneTypes[ROW_PIGMENT_BLEED] = GeneTypeEntry(name, GENE_CREATURE, CREATURE_PIGMENT_BLEED, ICON_PIGMENT);
    name.LoadString(IDS_ROW_ORGAN);
    m_geneTypes[ROW_ORGAN] = GeneTypeEntry(name, GENE_ORGAN, ORGAN_ORGAN, ICON_ORGAN);
}

// One tree row: caption, gene type and subtype, icon.
// 0x00407220 (GeneTypeEntry, emitted in this unit)
GeneTypeEntry::GeneTypeEntry(const CString& name, BYTE type, BYTE subtype, int image)
{
    m_name = name;
    m_type = type;
    m_subtype = subtype;
    m_image = image;
}

// Copies a tree row.
// 0x004072b0 (GeneTypeEntry, emitted in this unit)
GeneTypeEntry& GeneTypeEntry::operator=(const GeneTypeEntry& other)
{
    m_name = other.m_name;
    m_type = other.m_type;
    m_subtype = other.m_subtype;
    m_image = other.m_image;
    return *this;
}

// Nothing to do: the members clean themselves up.
// 0x004072e0
CGeneticsPage::~CGeneticsPage()
{
    // Intentionally empty: the compiler destroys the members in reverse declaration order (m_advert, the 15 rows
    // through the vector destructor iterator, m_images, m_genome, the eight controls) and then the CBasePage base.
}

// Attaches the page to the sheet and the shared chemical table.
// 0x004073f0
void CGeneticsPage::SetSheet(CScienceSheet* sheet, CChemicalTable* chemicals)
{
    m_sheet = sheet;
    m_game = &sheet->m_game;
    m_chemicals = chemicals;
}

// Binds the dialog's controls to the members.
// 0x00407420
void CGeneticsPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_COLLAPSE_ALL, m_collapseButton);
    DDX_Control(pDX, IDC_NEED_KIT_LABEL, m_needKitLabel);
    DDX_Control(pDX, IDC_ADVERT, m_advertPicture);
    DDX_Control(pDX, IDC_GENE_COUNT_LABEL, m_geneCountLabel);
    DDX_Control(pDX, IDC_MONIKER_LABEL, m_monikerLabel);
    DDX_Control(pDX, IDC_GENE_COUNT, m_geneCount);
    DDX_Control(pDX, IDC_GENE_TREE, m_tree);
    DDX_Control(pDX, IDC_MONIKER, m_moniker);
}

// MFC message-map plumbing.
// 0x004074d0
const AFX_MSGMAP* CGeneticsPage::GetMessageMap() const
{
    return &CGeneticsPage::messageMap;
}

// Where the game keeps its genome files.
// 0x004074e0: the game's genetics directory as the installation registered it ("Genetics" when the value is missing)
CString CGeneticsPage::GetGeneticsDirectory()
{
    RegistryKey key;
    CString keyName;
    CString directory;
    keyName = kGeneticsKey;
    key.Open(HKEY_LOCAL_MACHINE, keyName);
    directory = "Genetics";
    key.QueryString("Genetics Directory", directory);
    return CString(directory);  // MSVC 5 has no NRVO: a copy (#535), then ~CString of directory (#800)
}

// Sets up the tree's icons and shows the current creature, the first time the page is shown.
// 0x004075d0
BOOL CGeneticsPage::OnInitDialog()
{
    CBasePage::OnInitDialog();
    CBitmap icons;
    SetBackground(m_sheet->m_background.hBitmap);
    if (m_images.Create(kGeneIconSize, kGeneIconSize, ILC_COLOR24 | ILC_MASK, 0, kGeneIconGrow)
        && icons.LoadBitmap(IDB_GENE_ICONS)
        && m_images.Add(&icons, kGeneIconMask) != -1)
    {
        m_tree.SetImageList(&m_images, TVSIL_NORMAL);
        OnCreatureChanged();
    }
    return TRUE;
}

// Another creature was selected (or the page was first shown).
// 0x00407710: shows the genome of the sheet's creature, or the advert when the game says the Advanced Science Kit
// has not been found
void CGeneticsPage::OnCreatureChanged()
{
    CString moniker;
    CString text;
    CString directory;
    CWaitDialog wait;
    if (m_hWnd == NULL || m_sheet == NULL)  // the page's window is created the first time the page is shown
        return;

    try
    {
        text.Format("inst,dde: putv game 1 %d,endm", m_sheet->m_appletId);
        LPCSTR reply = m_sheet->m_game.SendMacro(text);
        if (ReadReplyInt(&reply) > 0)
        {
            m_geneCountLabel.ShowWindow(SW_SHOW);
            m_monikerLabel.ShowWindow(SW_SHOW);
            m_geneCount.ShowWindow(SW_SHOW);
            m_moniker.ShowWindow(SW_SHOW);
            m_tree.ShowWindow(SW_SHOW);
            m_collapseButton.ShowWindow(SW_SHOW);
            m_advertPicture.ShowWindow(SW_HIDE);
            m_needKitLabel.ShowWindow(SW_HIDE);
            m_moniker.SetWindowText("");
            m_geneCount.SetWindowText("");
            // FIXED (was ORIGINAL BUG): always clear the previous creature's tree and genome before loading a new one
            m_tree.DeleteAllItems();
            m_genome.Clear();
            if (m_sheet->m_hasOwner)
            {
                wait.Create(IDD_READING_GENOME, this);
                m_sheet->GetCreatureMoniker(moniker);
                m_moniker.SetWindowText(moniker);
                if (!moniker.IsEmpty())
                {
                    directory = GetGeneticsDirectory();
                    m_genome.Load(moniker, directory);
                    int genes = 0;
                    for (m_genome.Rewind(); m_genome.AtGene(); m_genome.NextGene())
                        genes++;
                    text.Format("%d", genes);
                    m_geneCount.SetWindowText(text);
                    FillGeneTree();
                }
                wait.DestroyWindow();
            }
        }
        else
        {
            if (!m_advert.IsValid())
            {
                m_advert.LoadBmp(m_sheet->GetDirectory(kAppletDataDirectory) + kAdvertBitmap);
                m_advertPicture.SetBitmap(m_advert.hBitmap);
            }
            m_geneCountLabel.ShowWindow(SW_HIDE);
            m_monikerLabel.ShowWindow(SW_HIDE);
            m_geneCount.ShowWindow(SW_HIDE);
            m_moniker.ShowWindow(SW_HIDE);
            m_tree.ShowWindow(SW_HIDE);
            m_collapseButton.ShowWindow(SW_HIDE);
            m_advertPicture.ShowWindow(SW_SHOW);
            m_needKitLabel.ShowWindow(SW_SHOW);
        }
    }
    catch (CKitException e)
    {
        if (wait.m_hWnd != NULL)
            wait.DestroyWindow();
        e.Show();
    }
    catch (CException* e)
    {
        if (wait.m_hWnd != NULL)
            wait.DestroyWindow();
        e->ReportError();
        e->Delete();
    }
}

// Rebuilds the whole tree from the loaded genome.
// 0x00407ab0: one branch per row, captioned with its number of genes
void CGeneticsPage::FillGeneTree()
{
    CString text;
    CString genesWord;
    m_tree.DeleteAllItems();
    for (int row = 0; row < kGeneTypeRows; row++)
    {
        const GeneTypeEntry& entry = m_geneTypes[row];
        int count = 0;
        for (m_genome.Rewind(); m_genome.AtGene(); m_genome.NextGene())
        {
            if (!HasGeneBytes(m_genome, sizeof(GeneHeader)))
                continue;
            const GeneHeader* header = (const GeneHeader*)m_genome.GetGene();
            if (header->type == entry.m_type && header->subtype == entry.m_subtype)
                count++;
        }
        if (count == 1)
        {
            genesWord.LoadString(IDS_GENE);
            text.Format("%s (1 %s)", (LPCSTR)entry.m_name, (LPCSTR)genesWord);
        }
        else
        {
            genesWord.LoadString(IDS_GENES);
            text.Format("%s (%d %s)", (LPCSTR)entry.m_name, count, (LPCSTR)genesWord);
        }
        HTREEITEM branch = m_tree.InsertItem(text, entry.m_image, entry.m_image);
        if (branch == NULL)
            break;
        AddGenes(branch, row);
    }
}

// TVN_ITEMEXPANDING: nothing to do.
// 0x00407c30 (also TVN_ITEMEXPANDED and CBiochemPage's LVN_BEGINDRAG, folded): let the branch open or close
void CGeneticsPage::OnItemexpandingGeneTree(NMHDR* pNMHDR, LRESULT* pResult)
{
    if (pResult != NULL)
        *pResult = 0;
}

// folded into 0x00407c30 (identical body)
void CGeneticsPage::OnItemexpandedGeneTree(NMHDR* pNMHDR, LRESULT* pResult)
{
    if (pResult != NULL)
        *pResult = 0;
}

// Describes when a gene is active: its life stage and, for one-sex genes, the sex.
// 0x00407c40: the life stage the gene switches on at ("Adult"; empty past the last stage).
// FIXED (was ORIGINAL BUG): load the sex letter into `sex` instead of overwriting `text`, so one-sex genes read "Adult,M" / "Adult,F".
CString CGeneticsPage::DescribeHeader(const BYTE* gene)
{
    const GeneHeader* header = (const GeneHeader*)gene;
    CString text;
    CString sex;
    // FIXED (was ORIGINAL QUIRK): removed unused CString local
    if (header->switchOn < kLifeStages)
        text.LoadString(IDS_FIRST_LIFE_STAGE + header->switchOn);
    else
        text.Empty();
    if ((header->flags & GENE_FLAG_MALE_ONLY) && !(header->flags & GENE_FLAG_FEMALE_ONLY))
    {
        sex.LoadString(IDS_MALE);
        text += "," + sex;
    }
    else if (!(header->flags & GENE_FLAG_MALE_ONLY) && (header->flags & GENE_FLAG_FEMALE_ONLY))
    {
        sex.LoadString(IDS_FEMALE);
        text += "," + sex;
    }
    return CString(text);  // MSVC 5 has no NRVO: a copy (#535), then ~CString of text (#800)
}

// Adds the decoded genes of one tree row.
// 0x00407da0: the items of one row (m_geneTypes[row]) under its branch. Every case walks the whole genome and decodes
// the genes of the row's type and subtype.
void CGeneticsPage::AddGenes(HTREEITEM parent, int row)
{
    CString detail;
    CString actionName;
    CString label;
    CString text;
    CString organText;
    CString lobeWord;
    CString neuronsWord;
    CString organWord;
    // FIXED (was ORIGINAL QUIRK): bounds-check row against kGeneTypeRows before indexing m_geneTypes
    if (row < 0 || row >= kGeneTypeRows)
        return;
    BYTE type = m_geneTypes[row].m_type;
    BYTE subtype = m_geneTypes[row].m_subtype;
    organWord.LoadString(IDS_ORGAN);
    lobeWord.LoadString(IDS_LOBE);
    neuronsWord.LoadString(IDS_NEURONS);

    switch (row)
    {
    case ROW_LOBE:  // "Lobe <n> (<width * height> Neurons)", then the totals
    {
        int lobes = 0;
        int neurons = 0;
        for (m_genome.Rewind(); m_genome.AtGene(); m_genome.NextGene())
        {
            if (!HasGeneBytes(m_genome, sizeof(LobeGene)))
                continue;
            const LobeGene* lobe = (const LobeGene*)m_genome.GetGene();
            if (lobe->header.type == type && lobe->header.subtype == subtype)
            {
                text.Format("%s %d (%d %s)", (LPCSTR)lobeWord, lobes, lobe->width * lobe->height, (LPCSTR)neuronsWord);
                neurons += lobe->width * lobe->height;
                lobes++;
                m_tree.InsertItem(text, ICON_BRAIN, ICON_BRAIN, parent);
            }
        }
        label.LoadString(IDS_TOTAL);
        detail.LoadString(IDS_NEURONS);
        text.Format("%s: %d %s, %d %s", (LPCSTR)label, lobes, (LPCSTR)lobeWord, neurons, (LPCSTR)detail);
        m_tree.InsertItem(text, ICON_INFO, ICON_INFO, parent);
        break;
    }

    case ROW_RECEPTOR:  // "<chemical> (<header>)", under "Organ <n>" once an organ gene was seen
    {
        int organ = kNoOrgan;
        HTREEITEM organItem = NULL;
        for (m_genome.Rewind(); m_genome.AtGene(); m_genome.NextGene())
        {
            if (!HasGeneBytes(m_genome, sizeof(ReceptorGene)))
                continue;
            const ReceptorGene* receptor = (const ReceptorGene*)m_genome.GetGene();
            if (receptor->header.type == GENE_ORGAN && receptor->header.subtype == ORGAN_ORGAN)
            {
                organ++;
                organItem = NULL;
            }
            else if (receptor->header.type == type && receptor->header.subtype == subtype)
            {
                text.Format("%s (%s)", (LPCSTR)m_chemicals->GetName(receptor->chemical),
                            (LPCSTR)DescribeHeader((const BYTE*)receptor));
                if (organ == kNoOrgan)
                {
                    m_tree.InsertItem(text, ICON_RECEPTOR, ICON_RECEPTOR, parent);
                }
                else
                {
                    if (organItem == NULL)
                    {
                        organText.Format("%s %d", (LPCSTR)organWord, organ);
                        organItem = m_tree.InsertItem(organText, ICON_ORGAN, ICON_ORGAN, parent);
                    }
                    m_tree.InsertItem(text, ICON_RECEPTOR, ICON_RECEPTOR, organItem);
                }
            }
        }
        break;
    }

    case ROW_EMITTER:  // as the receptors
    {
        int organ = kNoOrgan;
        HTREEITEM organItem = NULL;
        for (m_genome.Rewind(); m_genome.AtGene(); m_genome.NextGene())
        {
            if (!HasGeneBytes(m_genome, sizeof(EmitterGene)))
                continue;
            const EmitterGene* emitter = (const EmitterGene*)m_genome.GetGene();
            if (emitter->header.type == GENE_ORGAN && emitter->header.subtype == ORGAN_ORGAN)
            {
                organ++;
                organItem = NULL;
            }
            else if (emitter->header.type == type && emitter->header.subtype == subtype)
            {
                text.Format("%s (%s)", (LPCSTR)m_chemicals->GetName(emitter->chemical),
                            (LPCSTR)DescribeHeader((const BYTE*)emitter));
                if (organ == kNoOrgan)
                {
                    m_tree.InsertItem(text, ICON_EMITTER, ICON_EMITTER, parent);
                }
                else
                {
                    if (organItem == NULL)
                    {
                        organText.Format("%s %d", (LPCSTR)organWord, organ);
                        organItem = m_tree.InsertItem(organText, ICON_ORGAN, ICON_ORGAN, parent);
                    }
                    m_tree.InsertItem(text, ICON_EMITTER, ICON_EMITTER, organItem);
                }
            }
        }
        break;
    }

    case ROW_REACTION:  // "<reaction> (<header>)", grouped by organ as the receptors
    {
        int organ = kNoOrgan;
        HTREEITEM organItem = NULL;
        for (m_genome.Rewind(); m_genome.AtGene(); m_genome.NextGene())
        {
            const BYTE* gene = m_genome.GetGene();
            const GeneHeader* header = (const GeneHeader*)gene;
            if (header->type == GENE_ORGAN && header->subtype == ORGAN_ORGAN)
            {
                organ++;
                organItem = NULL;
            }
            else if (header->type == type && header->subtype == subtype && HasGeneBytes(m_genome, sizeof(ReactionGene)))
            {
                DescribeReaction(gene, text);
                text += " (";
                text += DescribeHeader(gene);
                text += ")";
                if (organ == kNoOrgan)
                {
                    m_tree.InsertItem(text, ICON_REACTION, ICON_REACTION, parent);
                }
                else
                {
                    if (organItem == NULL)
                    {
                        organText.Format("%s %d", (LPCSTR)organWord, organ);
                        organItem = m_tree.InsertItem(organText, ICON_ORGAN, ICON_ORGAN, parent);
                    }
                    m_tree.InsertItem(text, ICON_REACTION, ICON_REACTION, organItem);
                }
            }
        }
        break;
    }

    case ROW_HALF_LIVES:  // "<chemical>: <half life>" for chemicals 1..255
        for (m_genome.Rewind(); m_genome.AtGene(); m_genome.NextGene())
        {
            if (!HasGeneBytes(m_genome, sizeof(HalfLivesGene)))
                continue;
            const HalfLivesGene* halfLives = (const HalfLivesGene*)m_genome.GetGene();
            if (halfLives->header.type == type && halfLives->header.subtype == subtype)
            {
                for (int chemical = 1; chemical < kChemicals; chemical++)
                {
                    text.Format("%s: %d", (LPCSTR)m_chemicals->GetName(chemical), halfLives->halfLives[chemical]);
                    m_tree.InsertItem(text, ICON_CHEMICAL, ICON_CHEMICAL, parent);
                }
            }
        }
        break;

    case ROW_INITIAL_CONCENTRATION:  // "<chemical>: <amount>"
        for (m_genome.Rewind(); m_genome.AtGene(); m_genome.NextGene())
        {
            if (!HasGeneBytes(m_genome, sizeof(InitialConcentrationGene)))
                continue;
            const InitialConcentrationGene* initial = (const InitialConcentrationGene*)m_genome.GetGene();
            if (initial->header.type == type && initial->header.subtype == subtype)
            {
                text.Format("%s: %d", (LPCSTR)m_chemicals->GetName(initial->chemical), initial->amount);
                m_tree.InsertItem(text, ICON_CHEMICAL, ICON_CHEMICAL, parent);
            }
        }
        break;

    case ROW_GENUS:  // the genus and both parents' monikers
        for (m_genome.Rewind(); m_genome.AtGene(); m_genome.NextGene())
        {
            if (!HasGeneBytes(m_genome, sizeof(GenusGene)))
                continue;
            const GenusGene* genus = (const GenusGene*)m_genome.GetGene();
            if (genus->header.type == type && genus->header.subtype == subtype)
            {
                text.LoadString(IDS_GENUS);
                text += ": ";
                switch (genus->genus)
                {
                case GENUS_NORN:
                    text += "Norn";
                    break;
                case GENUS_GRENDEL:
                    text += "Grendel";
                    break;
                case GENUS_ETTIN:
                    text += "Ettin";
                    break;
                default:
                    text += "?";
                    break;
                }
                m_tree.InsertItem(text, ICON_INFO, ICON_INFO, parent);

                label.LoadString(IDS_MOTHER_MONIKER);
                text.Format("%s \"%c%c%c%c\"", (LPCSTR)label, genus->mother[0], genus->mother[1], genus->mother[2],
                            genus->mother[3]);
                m_tree.InsertItem(text, ICON_GENUS, ICON_GENUS, parent);
                if (genus->father[0] && genus->father[1] && genus->father[2] && genus->father[3])
                {
                    label.LoadString(IDS_FATHER_MONIKER);
                    // FIXED (was ORIGINAL QUIRK): removed duplicate colon (IDS_FATHER_MONIKER already ends in ':')
                    text.Format("%s \"%c%c%c%c\"", (LPCSTR)label, genus->father[0], genus->father[1],
                                genus->father[2], genus->father[3]);
                }
                else
                {
                    text.LoadString(IDS_FATHER_MONIKER);
                    text += "----";
                }
                m_tree.InsertItem(text, ICON_GENUS, ICON_GENUS, parent);
            }
        }
        break;

    case ROW_APPEARANCE:  // "<body part>: Type <letter>"
        for (m_genome.Rewind(); m_genome.AtGene(); m_genome.NextGene())
        {
            if (!HasGeneBytes(m_genome, sizeof(AppearanceGene)))
                continue;
            const AppearanceGene* appearance = (const AppearanceGene*)m_genome.GetGene();
            if (appearance->header.type == type && appearance->header.subtype == subtype)
            {
                CString part;
                if (appearance->part < kBodyPartCount)
                    part.LoadString(s_bodyPartNames[appearance->part]);
                else
                    part = "?";
                label.LoadString(IDS_TYPE);
                text.Format("%s: %s %c", (LPCSTR)part, (LPCSTR)label, appearance->variant + 'A');
                m_tree.InsertItem(text, ICON_BODY, ICON_BODY, parent);
            }
        }
        break;

    case ROW_POSE:  // "Pose <n>: <the 15 part letters>"
        for (m_genome.Rewind(); m_genome.AtGene(); m_genome.NextGene())
        {
            if (!HasGeneBytes(m_genome, sizeof(PoseGene)))
                continue;
            const PoseGene* pose = (const PoseGene*)m_genome.GetGene();
            if (pose->header.type == type && pose->header.subtype == subtype)
            {
                CString poseWord;
                poseWord.LoadString(IDS_POSE);
                const char* p = pose->parts;
                text.Format("%s %d: %c%c%c%c%c%c%c%c%c%c%c%c%c%c%c", (LPCSTR)poseWord, pose->pose, p[0], p[1], p[2],
                            p[3], p[4], p[5], p[6], p[7], p[8], p[9], p[10], p[11], p[12], p[13], p[14]);
                m_tree.InsertItem(text, ICON_BODY, ICON_BODY, parent);
            }
        }
        break;

    case ROW_GAIT:  // "Gait <n>: (<the 8 poses>)"
        for (m_genome.Rewind(); m_genome.AtGene(); m_genome.NextGene())
        {
            if (!HasGeneBytes(m_genome, sizeof(GaitGene)))
                continue;
            const GaitGene* gait = (const GaitGene*)m_genome.GetGene();
            if (gait->header.type == type && gait->header.subtype == subtype)
            {
                label.LoadString(IDS_GAIT);
                const BYTE* p = gait->poses;
                text.Format("%s %d: (%d,%d,%d,%d,%d,%d,%d,%d)", (LPCSTR)label, gait->gait, p[0], p[1], p[2], p[3], p[4],
                            p[5], p[6], p[7]);
                m_tree.InsertItem(text, ICON_GAIT, ICON_GAIT, parent);
            }
        }
        break;

    case ROW_INSTINCT:  // "Instinct (<header>)" with its inputs, action and reinforcement below
        for (m_genome.Rewind(); m_genome.AtGene(); m_genome.NextGene())
        {
            if (!HasGeneBytes(m_genome, sizeof(InstinctGene)))
                continue;
            const InstinctGene* instinct = (const InstinctGene*)m_genome.GetGene();
            if (instinct->header.type == type && instinct->header.subtype == subtype)
            {
                label.LoadString(IDS_INSTINCT);
                text.Format("%s (%s)", (LPCSTR)label, (LPCSTR)DescribeHeader((const BYTE*)instinct));
                HTREEITEM item = m_tree.InsertItem(text, ICON_BRAIN, ICON_BRAIN, parent);
                if (item != NULL)
                {
                    CString lobeName;
                    CString cellName;
                    lobeName.LoadString(IDS_LOBE);
                    cellName = "Cell";
                    const InstinctInput* inputs = instinct->inputs;
                    if (inputs[0].lobe != 0)
                    {
                        text.Format("%s %d, %s %d", (LPCSTR)lobeName, inputs[0].lobe, (LPCSTR)cellName, inputs[0].cell);
                        m_tree.InsertItem(text, ICON_BRAIN, ICON_BRAIN, item);
                    }
                    if (inputs[1].lobe != 0)
                    {
                        text.Format("%s %d, %s %d", (LPCSTR)lobeName, inputs[1].lobe, (LPCSTR)cellName, inputs[1].cell);
                        m_tree.InsertItem(text, ICON_BRAIN, ICON_BRAIN, item);
                    }
                    if (inputs[2].lobe != 0)
                    {
                        text.Format("%s %d, %s %d", (LPCSTR)lobeName, inputs[2].lobe, (LPCSTR)cellName, inputs[2].cell);
                        m_tree.InsertItem(text, ICON_BRAIN, ICON_BRAIN, item);
                    }
                    detail.LoadString(IDS_ACTION);
                    if (instinct->action < kActions)
                    {
                        actionName.LoadString(IDS_FIRST_ACTION + instinct->action);
                        text.Format("%s: %s", (LPCSTR)detail, (LPCSTR)actionName);
                    }
                    else
                    {
                        // FIXED (was ORIGINAL QUIRK): format with `detail` ("Action"), not `label` ("Instinct")
                        text.Format("%s: <unknown>", (LPCSTR)detail);
                    }
                    m_tree.InsertItem(text, ICON_REACTION, ICON_REACTION, item);
                    text.Format("--> %d %s", instinct->amount, (LPCSTR)m_chemicals->GetName(instinct->chemical));
                    m_tree.InsertItem(text, ICON_CONCENTRATION, ICON_CONCENTRATION, item);
                }
            }
        }
        break;

    case ROW_PIGMENT:  // "<colour>: <amount> (<header>)"
        for (m_genome.Rewind(); m_genome.AtGene(); m_genome.NextGene())
        {
            if (!HasGeneBytes(m_genome, sizeof(PigmentGene)))
                continue;
            CString colour;
            const PigmentGene* pigment = (const PigmentGene*)m_genome.GetGene();
            if (pigment->header.type == type && pigment->header.subtype == subtype)
            {
                if (pigment->colour == PIGMENT_RED)
                    colour.LoadString(IDS_RED);
                else if (pigment->colour == PIGMENT_GREEN)
                    colour.LoadString(IDS_GREEN);
                else
                    colour.LoadString(IDS_BLUE);
                text.Format("%s: %d (", (LPCSTR)colour, pigment->amount);
                text += DescribeHeader((const BYTE*)pigment);
                text += ")";
                m_tree.InsertItem(text, ICON_PIGMENT, ICON_PIGMENT, parent);
            }
        }
        break;

    case ROW_PIGMENT_BLEED:  // "Rot: <rotation>, Swp <swap> (<header>) "
        for (m_genome.Rewind(); m_genome.AtGene(); m_genome.NextGene())
        {
            if (!HasGeneBytes(m_genome, sizeof(PigmentBleedGene)))
                continue;
            const PigmentBleedGene* bleed = (const PigmentBleedGene*)m_genome.GetGene();
            if (bleed->header.type == type && bleed->header.subtype == subtype)
            {
                text.Format("Rot: %d, Swp %d (%s) ", bleed->rotation, bleed->swap,
                            (LPCSTR)DescribeHeader((const BYTE*)bleed));
                m_tree.InsertItem(text, ICON_PIGMENT, ICON_PIGMENT, parent);
            }
        }
        break;

    case ROW_ORGAN:  // "Organ <n> (<header>)"
    {
        int organ = 0;
        for (m_genome.Rewind(); m_genome.AtGene(); m_genome.NextGene())
        {
            const BYTE* gene = m_genome.GetGene();
            const GeneHeader* header = (const GeneHeader*)gene;
            if (header->type == type && header->subtype == subtype)
            {
                text.Format("%s %d (%s)", (LPCSTR)organWord, organ, (LPCSTR)DescribeHeader(gene));
                m_tree.InsertItem(text, ICON_ORGAN, ICON_ORGAN, parent);
                organ++;
            }
        }
        break;
    }

    case ROW_STIMULUS:  // "\"<stimulus>\" (<header>)" with its significance, input, intensity, flags and chemicals below
        for (m_genome.Rewind(); m_genome.AtGene(); m_genome.NextGene())
        {
            if (!HasGeneBytes(m_genome, sizeof(StimulusGene)))
                continue;
            const StimulusGene* stimulus = (const StimulusGene*)m_genome.GetGene();
            if (stimulus->header.type == type && stimulus->header.subtype == subtype)
            {
                if (stimulus->stimulus < kStimuli)
                {
                    label.LoadString(IDS_FIRST_STIMULUS + stimulus->stimulus);
                    text.Format("\"%s\" (%s)", (LPCSTR)label, (LPCSTR)DescribeHeader((const BYTE*)stimulus));
                }
                else
                {
                    text.LoadString(IDS_UNKNOWN_STIMULUS);
                }
                HTREEITEM item = m_tree.InsertItem(text, ICON_BRAIN, ICON_BRAIN, parent);
                if (item != NULL)
                {
                    label.LoadString(IDS_SIGNIFICANCE);
                    text.Format("%s: %d", (LPCSTR)label, stimulus->significance);
                    m_tree.InsertItem(text, ICON_BRAIN, ICON_BRAIN, item);

                    label.LoadString(IDS_SENSORY_NEURONE);
                    if (stimulus->sensoryNeurone == kNoSensoryNeurone)
                    {
                        // FIXED (was ORIGINAL QUIRK): removed unused extra format argument kNoSensoryNeurone
                        text.Format("%s: ---", (LPCSTR)label);
                    }
                    else if (stimulus->sensoryNeurone < kSensoryNeurones)
                    {
                        detail.LoadString(IDS_FIRST_SENSORY_NEURONE + stimulus->sensoryNeurone);
                        text.Format("%s: \"%s\"", (LPCSTR)label, (LPCSTR)detail);
                    }
                    else
                    {
                        text.Format("%s: ?", (LPCSTR)label);
                    }
                    m_tree.InsertItem(text, ICON_BRAIN, ICON_BRAIN, item);

                    label.LoadString(IDS_INTENSITY);
                    text.Format("%s: %d", (LPCSTR)label, stimulus->intensity);
                    m_tree.InsertItem(text, ICON_REACTION, ICON_REACTION, item);

                    label.LoadString(IDS_FLAGS);
                    text.Format("%s: 0x%x", (LPCSTR)label, stimulus->flags);
                    m_tree.InsertItem(text, ICON_BRAIN, ICON_BRAIN, item);

                    label.LoadString(IDS_CHEM);
                    const ChemicalEffect* effects = stimulus->effects;
                    if (effects[0].amount > 0)
                    {
                        text.Format("%s 0: %d %s", (LPCSTR)label, effects[0].amount,
                                    (LPCSTR)m_chemicals->GetName(effects[0].chemical));
                        m_tree.InsertItem(text, ICON_CHEMICAL, ICON_CHEMICAL, item);
                    }
                    if (effects[1].amount > 0)
                    {
                        text.Format("%s 1: %d %s", (LPCSTR)label, effects[1].amount,
                                    (LPCSTR)m_chemicals->GetName(effects[1].chemical));
                        m_tree.InsertItem(text, ICON_CHEMICAL, ICON_CHEMICAL, item);
                    }
                    if (effects[2].amount > 0)
                    {
                        text.Format("%s 2: %d %s", (LPCSTR)label, effects[2].amount,
                                    (LPCSTR)m_chemicals->GetName(effects[2].chemical));
                        m_tree.InsertItem(text, ICON_CHEMICAL, ICON_CHEMICAL, item);
                    }
                    if (effects[3].amount > 0)
                    {
                        text.Format("%s 3: %d %s", (LPCSTR)label, effects[3].amount,
                                    (LPCSTR)m_chemicals->GetName(effects[3].chemical));
                        m_tree.InsertItem(text, ICON_CHEMICAL, ICON_CHEMICAL, item);
                    }
                }
            }
        }
        break;

    default:  // "<n> Genes", a text-only item (FillGeneTree never asks for another row)
    {
        int count = 0;
        for (m_genome.Rewind(); m_genome.AtGene(); m_genome.NextGene())
        {
            const GeneHeader* header = (const GeneHeader*)m_genome.GetGene();
            if (header->type == type && header->subtype == subtype)
                count++;
        }
        label.LoadString(IDS_GENES);
        text.Format("%d %s", count, (LPCSTR)label);
        m_tree.InsertItem(text, parent);
        break;
    }
    }
}

// Writes a reaction gene as a chemical equation.
// 0x00409660: "<amount> <chemical> + <amount> <chemical> --> <amount> <chemical> + <amount> <chemical>"; a missing
// side shows as three spaces
void CGeneticsPage::DescribeReaction(const BYTE* gene, CString& text)
{
    const ReactionGene* reaction = (const ReactionGene*)gene;
    CString term;
    text.Empty();
    if (reaction->reactants[0].chemical != 0)
        text.Format("%d %s", reaction->reactants[0].amount, (LPCSTR)m_chemicals->GetName(reaction->reactants[0].chemical));
    if (reaction->reactants[0].chemical != 0 && reaction->reactants[1].chemical != 0)
        text += " + ";
    if (reaction->reactants[1].chemical != 0)
    {
        term.Format("%d %s", reaction->reactants[1].amount, (LPCSTR)m_chemicals->GetName(reaction->reactants[1].chemical));
        text += term;
    }
    if (reaction->reactants[0].chemical == 0 && reaction->reactants[1].chemical == 0)
        text += "   ";

    text += " --> ";
    if (reaction->products[0].chemical != 0)
    {
        term.Format("%d %s", reaction->products[0].amount, (LPCSTR)m_chemicals->GetName(reaction->products[0].chemical));
        text += term;
    }
    if (reaction->products[0].chemical != 0 && reaction->products[1].chemical != 0)
        text += " + ";
    if (reaction->products[1].chemical != 0)
    {
        term.Format("%d %s", reaction->products[1].amount, (LPCSTR)m_chemicals->GetName(reaction->products[1].chemical));
        text += term;
    }
    if (reaction->products[0].chemical == 0 && reaction->products[1].chemical == 0)
        text += "   ";
}

// "Collapse All": closes every branch of the tree.
// 0x00409860
void CGeneticsPage::OnCollapseAll()
{
    // FIXED (was ORIGINAL QUIRK): check item != NULL before collapsing (handles an empty tree cleanly)
    HTREEITEM item = m_tree.GetRootItem();
    while (item != NULL)
    {
        CollapseBranch(item);
        item = m_tree.GetNextSiblingItem(item);
    }
}

// Collapses a branch and everything below it.
// 0x004098b0: collapses the item and, depth first, every branch below it
void CGeneticsPage::CollapseBranch(HTREEITEM item)
{
    if (m_tree.ItemHasChildren(item))
    {
        m_tree.Expand(item, TVE_COLLAPSE);
        HTREEITEM child = m_tree.GetChildItem(item);
        while (child != NULL)
        {
            CollapseBranch(child);
            child = m_tree.GetNextSiblingItem(child);
        }
    }
}
