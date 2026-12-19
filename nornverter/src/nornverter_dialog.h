// NornVerter.exe's main window, AppWizard's dialog (template 0x66, "NornVerter") with the
// converter. Browse opens a multi-select file dialog for Creatures 1 exports (*.exp) and converts each selected file with the
// converter (src/norn_converter.h) into a Creatures 2 export, reporting progress and the result in the results box; the system
// menu has the About box (src/about_dialog.h); the background is the tiled, tinted bitmap 0x89; creating the dialog shows the
// splash window (src/splash_wnd.h). Members are in src/nornverter_dialog.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "norn_converter.h"
#include "c1_creature_data.h"

// The converter dialog: Browse picks Creatures 1 exports and converts them one by one.
class CNornVerterDlg : public CDialog {  // vtable 0x00416910, 0x15fc bytes, no CRuntimeClass
public:
    enum {
        IDD = 0x66,                  // IDD_NORNVERTER_DIALOG
        IDR_MAINFRAME = 0x80,        // the icon
        IDB_BACKGROUND = 0x89,       // the tiled background bitmap
        IDM_ABOUTBOX = 0x10,         // the system menu command
        IDC_BROWSE = 1000,           // "Browse"
        IDC_INSTRUCTIONS = 1003,     // the instructions above the results box (DDX_Text m_instructions)
        IDC_RESULTS = 1004,          // the read-only results box
        // string resources
        IDS_ABOUTBOX = 0x65,         // "&About Nornverter..."
        IDS_EXPORT_FILTER = 0x67,    // "Export Files|*.exp||"
        IDS_EXPORT_EXTENSION = 0x68, // "exp"
        IDS_CONVERT = 0x6c,          // "Convert": the file dialog's title
        IDS_CONVERTING = 0x73,       // "Converting "%1""
        IDS_COMPLETE = 0x74,         // "Conversion is complete! ... file path: %1 ... Converted Files: %2 ..."
        IDS_INSTRUCTIONS = 0x75,     // "Click the Browse button to select a Creatures 1 Export file (*.exp) for conversion."
        IDS_CLOSE = 0x78,            // "Close"
        IDS_BROWSE = 0x79,           // "Browse"
        IDS_TITLE = 0x7a,            // "Nornverter"
        // the file dialog
        FILE_DIALOG_FLAGS = OFN_NONETWORKBUTTON | OFN_ALLOWMULTISELECT | OFN_NOCHANGEDIR | OFN_OVERWRITEPROMPT,
        FILE_NAMES_SIZE = 0x1000,    // the buffer for the selected names
        RESOURCE_TEXT_LENGTH = 11    // the GetBuffer length taken for the filter and the title
    };

    CButton m_closeButton;           // +0x60 IDOK
    CButton m_browseButton;          // +0xa0 IDC_BROWSE
    CString m_instructions;          // +0xe0 IDC_INSTRUCTIONS
    HICON m_hIcon;                   // +0xe4
    CNornConverter m_converter;      // +0xe8 converts into m_data's ...
    C1CreatureData m_data;           // +0x11c ... record of the Creatures 1 creature
    bool m_batch;                    // +0x15f8 several files: the converter keeps the list of converted files (not initialized)

    CNornVerterDlg(CWnd* pParent = NULL);                          // 0x004092a0
    // the destructor is implicit: 0x004090a0 (also inlined into InitInstance) and the scalar deleting destructor 0x00409430;
    // m_data's implicit destructor 0x00409450, C1Word's constructor 0x00409530 and destructor 0x004091d0 are compiler-generated
    virtual void DoDataExchange(CDataExchange* pDX);               // 0x00409580, vtable +0x8c (the first virtual: owns the vtable)
    virtual BOOL OnInitDialog();                                   // 0x004095e0, vtable +0xc4
    virtual void OnOK();                                           // 0x00409890, vtable +0xcc

    void OnSysCommand(UINT nID, LPARAM lParam);                    // 0x00409740 WM_SYSCOMMAND (AfxSig_vwl)
    void OnPaint();                                                // 0x004097c0 WM_PAINT (AfxSig_vv)
    HCURSOR OnQueryDragIcon();                                     // 0x00409880 WM_QUERYDRAGICON (AfxSig_hv)
    void OnBrowse();                                               // 0x004098a0 BN_CLICKED IDC_BROWSE (AfxSig_vv)
    void OnDestroy();                                              // 0x00409e60 WM_DESTROY (AfxSig_vv)
    BOOL OnEraseBkgnd(CDC* pDC);                                   // 0x00409e70 WM_ERASEBKGND (AfxSig_bD)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);                   // 0x0040a020 WM_CREATE (AfxSig_is)
    // 0x00409d10 one file converted; true when the converter succeeded
    bool ConvertFile(CString path);

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();       // 0x004095c0 (CDialog's map; shared by CAboutDlg and
                                                                   // CBitmapDialog: identical bodies folded)
    virtual const AFX_MSGMAP* GetMessageMap() const;               // 0x004095d0, vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];               // 0x00416778
    static const AFX_MSGMAP messageMap;                            // 0x00416770
};
VALIDATE_OFFSET(CNornVerterDlg, m_closeButton, 0x60);
VALIDATE_OFFSET(CNornVerterDlg, m_browseButton, 0xa0);
VALIDATE_OFFSET(CNornVerterDlg, m_instructions, 0xe0);
VALIDATE_OFFSET(CNornVerterDlg, m_hIcon, 0xe4);
VALIDATE_OFFSET(CNornVerterDlg, m_converter, 0xe8);
VALIDATE_OFFSET(CNornVerterDlg, m_data, 0x11c);
VALIDATE_OFFSET(CNornVerterDlg, m_batch, 0x15f8);
VALIDATE_SIZE(CNornVerterDlg, 0x15fc);
