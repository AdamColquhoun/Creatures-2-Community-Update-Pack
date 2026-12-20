// ScienceKit.exe genetics page: the "dDNA" tab. It shows the selected creature's genome as a tree: one branch per
// gene type (15 rows: creature genes, brain lobes, biochemistry, organs) with the number of such genes, and under it
// one item per gene with its decoded data (receptors, emitters and reactions grouped under the organ gene they
// follow). The page asks the game first ("putv game 1"): without the Advanced Science Kit it shows an advert
// (AdvSK.bmp) instead. The genome is read from <genetics directory>\<moniker>.gen (GenomeFile).
// DECLARE_DYNCREATE / DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x00416268 (0x3c8 bytes, CreateObject 0x004069f0,
// base CBasePage through the folded 0x00401080), vtable 0x004162e8, message map 0x00416280 (base CBasePage::messageMap
// through the folded 0x00401170). Layout from the constructor 0x00406a60 (member construction order and offsets), the
// destructor 0x004072e0, DoDataExchange 0x00407420 (control ids; dialog template 0x82) and the member accesses of every
// member function; members are in src/genetics_page.cpp.
#pragma once
#include "base_page.h"
#include "icon_label.h"
#include "genome_file.h"
#include "dib.h"
#include "game_link.h"
#include "layout_check.h"

class CScienceSheet;
class CChemicalTable;

// One row of the gene tree: a gene type and subtype, its caption and its icon (0xc bytes, no vtable). The constructor
// 0x00407220 and the assignment 0x004072b0 are defined in CGeneticsPage's unit (the constructor assigns the name rather
// than initialising it, as the binary does); the empty default constructor 0x00407210 and the implicit destructor
// 0x004072a0 (a jump to CString::~CString) are the vector constructor / destructor callbacks of m_geneTypes.
struct GeneTypeEntry {
    CString m_name;   // +0x00 "Creature: Genus", ...
    BYTE m_type;      // +0x04 gene type (GeneType)
    BYTE m_subtype;   // +0x05 gene subtype
    int m_image;      // +0x08 icon in CGeneticsPage::m_images

    GeneTypeEntry() {}
    GeneTypeEntry(const CString& name, BYTE type, BYTE subtype, int image);  // 0x00407220
    GeneTypeEntry& operator=(const GeneTypeEntry& other);                    // 0x004072b0
};
VALIDATE_SIZE(GeneTypeEntry, 0xc);
VALIDATE_OFFSET(GeneTypeEntry, m_type, 0x4);
VALIDATE_OFFSET(GeneTypeEntry, m_subtype, 0x5);
VALIDATE_OFFSET(GeneTypeEntry, m_image, 0x8);

class CGeneticsPage : public CBasePage {  // vtable 0x004162e8, CRuntimeClass 0x00416268; 0x3c8 bytes
public:
    enum { kGeneTypeRows = 15 };

    CButton m_collapseButton;        // +0x9c  IDC 0x3e9 "Collapse All"
    CIconLabel m_needKitLabel;       // +0xdc  IDC 0x437 "You need to find the advanced Science Kit item!"
    CStatic m_advertPicture;         // +0x12c IDC 0x438 shows m_advert
    CIconLabel m_geneCountLabel;     // +0x16c IDC 0x42c "Total number of genes:"
    CIconLabel m_monikerLabel;       // +0x1bc IDC 0x42b "Moniker:"
    CStatic m_geneCount;             // +0x20c IDC 0x40e the number of genes
    CTreeCtrl m_tree;                // +0x24c IDC 0x3ec the gene tree
    CStatic m_moniker;               // +0x28c IDC 0x40d the creature's moniker
    GenomeFile m_genome;             // +0x2cc the creature's genome
    CScienceSheet* m_sheet;          // +0x2e0 the owning sheet (SetSheet; NULL when constructed)
    GameLink* m_game;                // +0x2e4 &m_sheet->m_game (SetSheet; NULL when constructed); never read, the page
                                     //        sends through m_sheet->m_game
    CImageList m_images;             // +0x2e8 tree icons (bitmap 0x8c, 16 x 16, mask green)
    CChemicalTable* m_chemicals;     // +0x2f0 the sheet's chemical table (SetSheet; unset when constructed)
    GeneTypeEntry m_geneTypes[kGeneTypeRows];  // +0x2f4 the tree's rows, in display order (GeneTypeRow)
    Dib m_advert;                    // +0x3a8 AdvSK.bmp, loaded the first time the advert is shown

    CGeneticsPage();                 // 0x00406a60
    virtual ~CGeneticsPage();        // 0x004072e0 (scalar deleting destructor 0x00407280)
    void SetSheet(CScienceSheet* sheet, CChemicalTable* chemicals);  // 0x004073f0
    void OnCreatureChanged();        // 0x00407710 (CScienceSheet game messages 6 / 8, OnInitDialog)

    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c 0x00407420
    virtual BOOL OnInitDialog();                      // vtable +0xc4 0x004075d0

    CString GetGeneticsDirectory();                   // 0x004074e0 HKLM ...\Creatures 2\1.0 "Genetics Directory"
    void FillGeneTree();                              // 0x00407ab0
    CString DescribeHeader(const BYTE* gene);         // 0x00407c40 switch-on life stage and sex
    void AddGenes(HTREEITEM parent, int row);         // 0x00407da0 the genes of one row under its branch
    void DescribeReaction(const BYTE* gene, CString& text);  // 0x00409660 "1 a + 2 b --> 3 c"
    void CollapseBranch(HTREEITEM item);              // 0x004098b0

    void OnItemexpandingGeneTree(NMHDR* pNMHDR, LRESULT* pResult);  // TVN_ITEMEXPANDING 0x3ec 0x00407c30
    void OnItemexpandedGeneTree(NMHDR* pNMHDR, LRESULT* pResult);   // TVN_ITEMEXPANDED 0x3ec (folded into 0x00407c30)
    void OnCollapseAll();                                           // BN_CLICKED 0x3e9 0x00409860

    static CObject* __stdcall CreateObject();         // 0x004069f0
    static const CRuntimeClass classCGeneticsPage;    // 0x00416268
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00 0x00406a50

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30 0x004074d0
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x00416288
    static const AFX_MSGMAP messageMap;               // 0x00416280
};
VALIDATE_SIZE(CGeneticsPage, 0x3c8);
VALIDATE_OFFSET(CGeneticsPage, m_collapseButton, 0x9c);
VALIDATE_OFFSET(CGeneticsPage, m_needKitLabel, 0xdc);
VALIDATE_OFFSET(CGeneticsPage, m_advertPicture, 0x12c);
VALIDATE_OFFSET(CGeneticsPage, m_geneCountLabel, 0x16c);
VALIDATE_OFFSET(CGeneticsPage, m_monikerLabel, 0x1bc);
VALIDATE_OFFSET(CGeneticsPage, m_geneCount, 0x20c);
VALIDATE_OFFSET(CGeneticsPage, m_tree, 0x24c);
VALIDATE_OFFSET(CGeneticsPage, m_moniker, 0x28c);
VALIDATE_OFFSET(CGeneticsPage, m_genome, 0x2cc);
VALIDATE_OFFSET(CGeneticsPage, m_sheet, 0x2e0);
VALIDATE_OFFSET(CGeneticsPage, m_game, 0x2e4);
VALIDATE_OFFSET(CGeneticsPage, m_images, 0x2e8);
VALIDATE_OFFSET(CGeneticsPage, m_chemicals, 0x2f0);
VALIDATE_OFFSET(CGeneticsPage, m_geneTypes, 0x2f4);
VALIDATE_OFFSET(CGeneticsPage, m_advert, 0x3a8);
