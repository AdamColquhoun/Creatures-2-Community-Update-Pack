// MFC 4.2 stand-in, part 2: the application-framework classes Creatures2.exe uses from MFC42.DLL (_AFXDLL): CCmdTarget,
// CWnd and its controls, frames, views, documents, dialogs, CWinApp, the runtime-class and message / dispatch /
// interface map records and the OLE automation glue. The basic classes are in src/mfc_min.h.
// This is NOT Microsoft's header: it declares only what the reconstructed code uses, with the 32-bit layouts the
// binary relies on (the ordinals of the MFC42.DLL imports are noted). The file began as the kits' copy (ChroniclesKit.exe,
// byte-identical to Hatchery.exe) and was extended for this program.
#pragma once
#include <windows.h>
#include "mfc_min.h"
#include <mbstring.h>

class CCmdTarget;
struct CCreateContext;  // afxext.h, only passed through
typedef void (CCmdTarget::*AFX_PMSG)(void);

// ---- run-time class records and the message, dispatch and interface maps (afx.h / afxwin.h / afxdisp.h) ----
struct CRuntimeClass {
    LPCSTR m_lpszClassName;
    int m_nObjectSize;
    UINT m_wSchema;
    CObject* (__stdcall* m_pfnCreateObject)();
    CRuntimeClass* (__stdcall* m_pfnGetBaseClass)();
    mutable CRuntimeClass* m_pNextClass;  // mutable: AfxClassInit links the (const) class objects into a list (linking)
};


#define RUNTIME_CLASS(class_name) ((CRuntimeClass*)(&class_name::class##class_name))  // afx.h

struct AFX_MSGMAP_ENTRY {
    UINT nMessage, nCode, nID, nLastID, nSig;
    AFX_PMSG pfn;
};
struct AFX_MSGMAP {
    const AFX_MSGMAP* (__stdcall* pfnGetBaseMap)();
    const AFX_MSGMAP_ENTRY* lpEntries;
};
enum AFX_DISPMAP_FLAGS { afxDispCustom = 0, afxDispStock = 1 };
struct AFX_DISPMAP_ENTRY {
    LPCSTR lpszName;
    long lDispID;
    LPCSTR lpszParams;
    WORD vt;
    AFX_PMSG pfn;
    AFX_PMSG pfnSet;
    size_t nPropOffset;
    AFX_DISPMAP_FLAGS flags;
};
struct AFX_DISPMAP {
    const AFX_DISPMAP* (__stdcall* pfnGetBaseMap)();
    const AFX_DISPMAP_ENTRY* lpEntries;
    UINT* lpEntryCount;
    DWORD* lpStockPropMask;
};
struct AFX_INTERFACEMAP_ENTRY {
    const void* piid;
    size_t nOffset;
};
struct AFX_INTERFACEMAP {
    const AFX_INTERFACEMAP* (__stdcall* pfnGetBaseMap)();
    const AFX_INTERFACEMAP_ENTRY* pEntry;
};

// OLE automation parameter types for dispatch maps
#define VTS_PVARIANT "\x4C"  // VT_VARIANT | VT_MFCBYREF
#define VTS_I2 "\x02"
#define VTS_I4 "\x03"
#define VTS_BSTR "\x0E"       // VT_BSTRA (ANSI LPCSTR)
#define VTS_PBSTR "\x48"      // VT_BSTR | VT_MFCBYREF

#ifdef _MSC_VER
// F4: MFC42 types the virtual signatures of the layout blocks name (only pointers or references to them are used)
struct AFX_CMDHANDLERINFO; class CTypeLibCache; struct AFX_OLECMDMAP_; struct AFX_CONNECTIONMAP; struct AFX_EVENTSINKMAP;
struct ITypeLib; struct IConnectionPoint; struct _GUID; class COleControlSite; struct tagVARIANT; struct tagTOOLINFOA;
struct _AFX_OCC_DIALOG_INFO; class CPrintInfo; class CPreviewView; class COleDataObject; struct CPrintPreviewState;
struct AFX_SIZEPARENTPARAMS; class CScrollBar; class CView; class CFrameWnd; class CDocument; class CPoint; struct CSize;
#endif
// ---- CCmdTarget: the base of every MFC object that receives commands or OLE calls ----
class CCmdTarget : public CObject {
public:
#ifdef _MSC_VER
    // F4: MFC42's virtual layout for this class (the exe's vtables), every new virtual in its order, so that a
    // virtual call compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo);  // +0x14, ordinal 4424
    virtual void OnFinalRelease();                                     // +0x18, ordinal 4622
    virtual BOOL IsInvokeAllowed(long dispid);                         // +0x1c, ordinal 4080
    virtual BOOL GetDispatchIID(struct _GUID* pIID);                   // +0x20, ordinal 3079
    virtual UINT GetTypeInfoCount();                                   // +0x24, ordinal 3825
    virtual CTypeLibCache* GetTypeLibCache();                          // +0x28, ordinal 3831
    virtual long GetTypeLib(DWORD lcid, struct ITypeLib** ppTypeLib);  // +0x2c, ordinal 3830
    virtual const AFX_MSGMAP* GetMessageMap() const;                   // +0x30 (protected in MFC)
    virtual const AFX_OLECMDMAP_* GetCommandMap() const;               // +0x34, ordinal 2976
    virtual const AFX_DISPMAP* GetDispatchMap() const;                 // +0x38, ordinal 3081
    virtual const AFX_CONNECTIONMAP* GetConnectionMap() const;         // +0x3c, ordinal 2985
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;           // +0x40, ordinal 3262
    virtual const AFX_EVENTSINKMAP* GetEventSinkMap() const;           // +0x44, ordinal 3136
    virtual BOOL OnCreateAggregates();                                 // +0x48, ordinal 4465
    virtual LPUNKNOWN GetInterfaceHook(const void* iid);               // +0x4c, ordinal 3259
    virtual BOOL GetExtraConnectionPoints(CPtrArray* pConnPoints);     // +0x50, ordinal 3147
    virtual struct IConnectionPoint* GetConnectionHook(const struct _GUID& iid);  // +0x54, ordinal 2982
#endif
    long m_dwRef;                    // +0x04
    LPUNKNOWN m_pOuterUnknown;       // +0x08
    DWORD m_xInnerUnknown;           // +0x0c
    struct XDispatch { DWORD m_vtbl; } m_xDispatch;  // +0x10 (IDispatch implementation)
    BOOL m_bResultExpected;          // +0x14
    struct XConnPtContainer { DWORD m_vtbl; } m_xConnPtContainer;  // +0x18
    void* m_pModuleState;            // +0x1c AFX_MODULE_STATE*
    CCmdTarget();                    // ordinal 290
    virtual ~CCmdTarget();           // ordinal 614
    void EnableAutomation();         // ordinal 2623
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    virtual void OnFinalRelease();   // ordinal 4622
#endif
    static const CRuntimeClass classCCmdTarget;  // data ordinal 1799
    static const AFX_MSGMAP messageMap;          // data ordinal 4226
    static const AFX_DISPMAP dispatchMap;        // data ordinal 2486
    static const AFX_INTERFACEMAP interfaceMap;  // data ordinal 4003
};

class CMenu;
class CDataExchange;
// ---- CWnd: a window (its HWND at +0x20) ----
class CWnd : public CCmdTarget {
public:
#ifdef _MSC_VER
    // F4: MFC42's virtual layout for this class (the exe's vtables), every new virtual in its order, so that a
    // virtual call compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    virtual void PreSubclassWindow();                                  // +0x58, ordinal 5277
    virtual BOOL Create(LPCSTR lpszClassName, LPCSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd,
                        UINT nID, CCreateContext* pContext = NULL);   // +0x5c, ordinal 2124
    virtual BOOL DestroyWindow();                                      // +0x60, ordinal 2446
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);                    // +0x64, ordinal 5261
    virtual void CalcWindowRect(LPRECT lpClientRect, UINT nAdjustType = 0);  // +0x68, ordinal 1727
    virtual int OnToolHitTest(CPoint point, struct tagTOOLINFOA* pTI) const;  // +0x6c, ordinal 5065
    virtual CScrollBar* GetScrollBarCtrl(int nBar) const;              // +0x70, ordinal 3749
    virtual void WinHelp(DWORD dwData, UINT nCmd);                     // +0x74, ordinal 6376
    virtual BOOL ContinueModal();                                      // +0x78, ordinal 2055
    virtual void EndModalLoop(int nResult);                            // +0x7c, ordinal 2648
    virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);              // +0x80, ordinal 4441
    virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);  // +0x84, ordinal 4837
    virtual WNDPROC* GetSuperWndProcAddr();                            // +0x88, ordinal 3798
    virtual void DoDataExchange(CDataExchange* pDX) {}                 // +0x8c, afxwin2.inl inline (in-image copy 0x0041a030)
    virtual void BeginModalState() { ::EnableWindow(m_hWnd, FALSE); }  // +0x90, afxwin2.inl inline (in-image copy 0x00404c60)
    virtual void EndModalState() { ::EnableWindow(m_hWnd, TRUE); }     // +0x94, afxwin2.inl inline (in-image copy 0x00404c70)
    virtual BOOL PreTranslateMessage(MSG* pMsg);                       // +0x98, ordinal 5290
    virtual BOOL OnAmbientProperty(COleControlSite* pSite, long dispid, struct tagVARIANT* pvar);  // +0x9c, ordinal 4353
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);  // +0xa0, ordinal 6374
    virtual BOOL OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);  // +0xa4, ordinal 5163
    virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);  // +0xa8, ordinal 2385
    virtual void PostNcDestroy();                                      // +0xac, ordinal 5241
    virtual BOOL OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);  // +0xb0, ordinal 4407
    virtual BOOL CheckAutoCenter();                                    // +0xb4, ordinal 1776
    virtual BOOL IsFrameWnd() const;                                   // +0xb8, ordinal 4078
    virtual BOOL SetOccDialogInfo(struct _AFX_OCC_DIALOG_INFO* pOccDialogInfo);  // +0xbc, ordinal 6055
#endif
    CWnd();                              // ordinal 567
    HWND GetSafeHwnd() const { return this == NULL ? NULL : m_hWnd; }  // afxwin.inl
    virtual ~CWnd();                     // ordinal 818
    BOOL SetWindowPos(const CWnd* pWndInsertAfter, int x, int y, int cx, int cy, UINT nFlags);  // ordinal 6197
    void DragAcceptFiles(BOOL bAccept = TRUE);  // ordinal 2558
    static const CWnd wndNoTopMost;      // data ordinal 6378
    static const CWnd wndTopMost;        // data ordinal 6380
    static const CWnd wndTop;            // data ordinal 6379 (SFCView::OnSmoothScrolling)
    void SetWindowText(LPCSTR lpszString);  // ordinal 6199 (SetWindowTextA)
    BOOL ShowWindow(int nCmdShow);          // ordinal 6215
    CFont* GetFont() const { return (CFont*)CGdiObject::FromHandle((HGDIOBJ)::SendMessage(m_hWnd, WM_GETFONT, 0, 0)); }
    void SetFont(CFont* pFont, BOOL bRedraw = TRUE) { ::SendMessage(m_hWnd, WM_SETFONT, (WPARAM)((CGdiObject*)pFont)->GetSafeHandle(), bRedraw); }
    inline BOOL SetMenu(CMenu* pMenu);   // afxwin.inl, defined after CMenu
    static CWnd* __stdcall FromHandle(HWND hWnd);  // ordinal 2864
    static CWnd* __stdcall GetSafeOwner(CWnd* pParent = NULL, HWND* pWndTop = NULL);  // ordinal 3744
    CWnd* SetFocus();                              // ordinal 5981
    HICON SetIcon(HICON hIcon, BOOL bBigIcon) { return (HICON)::SendMessage(m_hWnd, WM_SETICON, bBigIcon, (LPARAM)hIcon); }
    void GetWindowRect(LPRECT lpRect) const { ::GetWindowRect(m_hWnd, lpRect); }
    void GetClientRect(LPRECT lpRect) const { ::GetClientRect(m_hWnd, lpRect); }
    LRESULT Default();                   // ordinal 2379
    void OnSize(UINT nType, int cx, int cy) { Default(); }  // afxwin2.inl
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    void CalcWindowRect(LPRECT lpClientRect, UINT nAdjustType = 0);  // ordinal 1727 (virtual in MFC, vtable +0x68; modelled direct)
#endif
    BOOL CreateEx(DWORD dwExStyle, LPCSTR lpszClassName, LPCSTR lpszWindowName, DWORD dwStyle, int x, int y, int nWidth,
                  int nHeight, HWND hWndParent, HMENU nIDorHMenu, LPVOID lpParam = NULL);  // ordinal 2152
    void MoveWindow(int x, int y, int nWidth, int nHeight, BOOL bRepaint = TRUE);  // ordinal 4299
    void OnTimer(UINT nIDEvent) { Default(); }    // afxwin2.inl
    int GetDlgCtrlID() const;                     // ordinal 3089
    BOOL EnableWindow(BOOL bEnable = TRUE);       // ordinal 2642
    void GetWindowText(CString& rString) const;   // ordinal 3874
    CWnd* GetParentOwner() const;                 // ordinal 3496
    CWnd* GetDlgItem(int nID) const;              // ordinal 3092
    void ScreenToClient(LPRECT lpRect) const;     // ordinal 6880
    DWORD GetStyle() const;                       // ordinal 3797
    DWORD GetExStyle() const;                     // ordinal 3138
    BOOL ModifyStyleEx(DWORD dwRemove, DWORD dwAdd, UINT nFlags = 0);  // ordinal 4287
    BOOL ModifyStyle(DWORD dwRemove, DWORD dwAdd, UINT nFlags = 0);    // ordinal 4284
    // (class 173) the scroll bars, tooltips and message pre-translation (virtual in MFC where noted; modelled direct)
    void EnableScrollBarCtrl(int nBar, BOOL bEnable = TRUE);          // ordinal 2634 (virtual in MFC)
    BOOL EnableToolTips(BOOL bEnable = TRUE);                         // ordinal 2639
    void SetScrollRange(int nBar, int nMinPos, int nMaxPos, BOOL bRedraw = TRUE);  // ordinal 6130
    int SetScrollPos(int nBar, int nPos, BOOL bRedraw = TRUE);        // ordinal 6129
    int GetScrollPos(int nBar) const;                                 // ordinal 3754
    void ClientToScreen(LPRECT lpRect) const;                         // ordinal 6605 (the exe imports only this one: thunk 0x45e888 -> IAT 0x484328)
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    BOOL PreTranslateMessage(MSG* pMsg);                              // CWnd's, vtable +0x98 (virtual in MFC)
#endif
    BOOL GetWindowPlacement(WINDOWPLACEMENT* lpwndpl) const;          // ordinal 3870
    BOOL SetWindowPlacement(const WINDOWPLACEMENT* lpwndpl);          // ordinal 6195
    void OnHelpFinder();                                              // ordinal 4676 (CFrameWnd's help commands)
    class CFrameWnd* GetParentFrame() const;                           // ordinal 3495
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    BOOL Create(LPCSTR lpszClassName, LPCSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd,
                UINT nID, CCreateContext* pContext = NULL);  // ordinal 2124 (virtual in MFC; not overridden here)
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    virtual BOOL DestroyWindow();        // vtable +0x60, ordinal 2446
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    virtual void DoDataExchange(CDataExchange* pDX) {}  // vtable +0x8c, afxwin2.inl inline (in-image copy 0x0041a030)
#endif
    BOOL UpdateData(BOOL bSaveAndValidate = TRUE);       // ordinal 6334
    void OnDestroy();                    // ordinal 6453
    BOOL CreateEx(DWORD dwExStyle, LPCSTR lpszClassName, LPCSTR lpszWindowName, DWORD dwStyle,
                  const RECT& rect, CWnd* pParentWnd, UINT nID, LPVOID lpParam = NULL);  // ordinal 6442
    static const AFX_MSGMAP messageMap;  // data ordinal 4275
    HWND m_hWnd;            // +0x20
    HWND m_hWndOwner;       // +0x24
    UINT m_nFlags;          // +0x28
    WNDPROC m_pfnSuper;     // +0x2c
    int m_nModalResult;     // +0x30
    void* m_pDropTarget;    // +0x34 COleDropTarget*
    void* m_pCtrlCont;      // +0x38 COleControlContainer*
    void* m_pCtrlSite;      // +0x3c COleControlSite*
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual struct CRuntimeClass* GetRuntimeClass() const;  // ordinal 3742
    virtual void OnFinalRelease();  // ordinal 4627
protected:
    virtual const struct AFX_MSGMAP* GetMessageMap() const;  // ordinal 3402
#endif
};
// MFC's status bar, as the UI library calls it (CControlBar between them is not modelled: no member of it is used)
class CStatusBarCtrl : public CWnd {
public:
    BOOL GetBorders(int& nHorz, int& nVert, int& nSpacing) const;  // ordinal 2910
};
class CStatusBar : public CWnd {
public:
#ifdef _MSC_VER
    // F4: MFC42's virtual layout for this class (the exe's vtables), every new virtual in its order, so that a
    // virtual call compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    // (CControlBar is not modelled: its virtuals are declared here, at their slots)
    virtual CSize CalcFixedLayout(BOOL bStretch, BOOL bHorz);          // +0xc0, ordinal 1714
    virtual CSize CalcDynamicLayout(int nLength, DWORD nMode);         // +0xc4, ordinal 1709
    virtual void OnUpdateCmdUI(CFrameWnd* pTarget, BOOL bDisableIfNoHndler);  // +0xc8, ordinal 5085
    virtual void DelayShow(BOOL bShow);                                // +0xcc, CControlBar's, ordinal 2389
    virtual BOOL IsVisible() const;                                    // +0xd0, CControlBar's, ordinal 4121
    virtual DWORD RecalcDelayShow(AFX_SIZEPARENTPARAMS* lpLayout);     // +0xd4, CControlBar's, ordinal 5471
    virtual BOOL IsDockBar() const;                                    // +0xd8, CControlBar's, ordinal 4056
    virtual void OnBarStyleChange(DWORD dwOldStyle, DWORD dwNewStyle); // +0xdc, ordinal 4365
    virtual void DoPaint(CDC* pDC);                                    // +0xe0, CControlBar's, ordinal 2530
    virtual BOOL SetStatusText(int nHit);                              // +0xe4, CControlBar's, ordinal 6154
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);          // +0xe8
#endif
    CStatusBar();                                       // ordinal 529
    virtual ~CStatusBar();                              // ordinal 796
    void GetItemRect(int nIndex, LPRECT lpRect) const;  // ordinal 3294
    void SetPaneInfo(int nIndex, UINT nID, UINT nStyle, int cxWidth);  // ordinal 6067
    BOOL Create(CWnd* pParentWnd, DWORD dwStyle, UINT nID);         // ordinal 2117
    CString GetPaneText(int nIndex) const;              // ordinal 3484
    UINT GetPaneStyle(int nIndex) const;                // ordinal 3483
    BOOL SetIndicators(const UINT* lpIDArray, int nIDCount);  // ordinal 6000
    void SetPaneStyle(int nIndex, UINT nStyle);         // ordinal 6068
    void OnLButtonDblClk(UINT nFlags, CPoint point);    // CControlBar::OnLButtonDblClk, ordinal 4755
    int OnCreate(LPCREATESTRUCT lpCreateStruct);        // CControlBar::OnCreate, ordinal 4454
    static const CRuntimeClass classCStatusBar;         // data ordinal 1930
    static const AFX_MSGMAP messageMap;                 // data ordinal 4265
    CStatusBarCtrl& GetStatusBarCtrl() const { return *(CStatusBarCtrl*)this; }  // afxext.inl
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
    // (An X's override belongs to MFC class X, which MFC puts between this class and CWnd.)
public:
    virtual int DestroyWindow();  // CControlBar's, ordinal 2444
    virtual void PostNcDestroy();  // CControlBar's, ordinal 5234
    virtual int PreCreateWindow(struct tagCREATESTRUCTA &);  // ordinal 5258
    virtual int PreTranslateMessage(struct tagMSG*);  // CControlBar's, ordinal 5279
    virtual long WindowProc(unsigned int, unsigned int, long);  // CControlBar's, ordinal 6369
protected:
    virtual int OnChildNotify(unsigned int, unsigned int, long, long*);  // ordinal 4404
#endif
};
// afxext.h toolbar / control bar constants
#define CBRS_FLOATING 0x0001
#define CBRS_TOOLTIPS 0x0010
#define CBRS_SIZE_DYNAMIC 0x0020
#define CBRS_FLYBY 0x0800
#define CBRS_ALIGN_TOP 0x2000
#define TBBS_SEPARATOR 0x00000001
#define ID_SEPARATOR 0  // afxres.h
#define CBRS_ORIENT_HORZ 0xA000
#define LM_VERTDOCK 0x0008
#define TBBS_BUTTON 0x00000000
#define TBBS_CHECKBOX 0x00000002
#define TBBS_CHECKED 0x00010000
#define TBBS_PRESSED 0x00020000
#define TBBS_DISABLED 0x00040000
struct CSize : public tagSIZE {};
class CToolBar;
// afxext.h docking constants
#define CBRS_ALIGN_LEFT 0x1000
#define CBRS_ALIGN_RIGHT 0x4000
#define CBRS_ALIGN_BOTTOM 0x8000
#define CBRS_ALIGN_ANY 0xF000
#define AFX_IDW_DOCKBAR_TOP 0xE81B
#define AFX_IDW_DOCKBAR_LEFT 0xE81C
#define AFX_IDW_DOCKBAR_RIGHT 0xE81D
#define AFX_IDW_DOCKBAR_BOTTOM 0xE81E
// ---- CFrameWnd: the main window frame with its toolbars and status bar ----
class CFrameWnd : public CWnd {  // 0xc0 bytes
public:
#ifdef _MSC_VER
    // F4: MFC42's virtual layout for this class (the exe's vtables), every new virtual in its order, so that a
    // virtual call compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    virtual BOOL LoadFrame(UINT nIDResource, DWORD dwDefaultStyle, CWnd* pParentWnd, CCreateContext* pContext);  // +0xc0, ordinal 4151
    virtual CDocument* GetActiveDocument();                            // +0xc4, ordinal 2878
    virtual CFrameWnd* GetActiveFrame();                               // +0xc8, ordinal 2879
    virtual void GetMessageString(UINT nID, CString& rMessage) const;  // +0xcc, ordinal 3403
    virtual void RecalcLayout(BOOL bNotify = TRUE);                    // +0xd0, ordinal 5472
    virtual void ActivateFrame(int nCmdShow = -1);                     // +0xd4, ordinal 975
    virtual void OnSetPreviewMode(BOOL bPreview, CPrintPreviewState* pModeStuff);  // +0xd8, ordinal 5012
    virtual CWnd* GetMessageBar();                                     // +0xdc, ordinal 3350
    virtual BOOL NegotiateBorderSpace(UINT nBorderCmd, LPRECT lpRectBorder);  // +0xe0, ordinal 4303
    virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);  // +0xe4, ordinal 4467
    virtual void OnUpdateFrameTitle(BOOL bAddToTitle);                 // +0xe8, ordinal 5103
    virtual void OnUpdateFrameMenu(HMENU hMenuAlt);                    // +0xec, ordinal 5100
    virtual HACCEL GetDefaultAccelerator();                            // +0xf0, ordinal 3059
    virtual void DelayUpdateFrameMenu(HMENU hMenuAlt);                 // +0xf4, ordinal 2390
    virtual void ExitHelpMode();                                       // +0xf8, ordinal 2723
#endif
    BYTE m_frameData[0xc0 - 0x40];  // not modelled
    CFrameWnd();                             // ordinal 366
    virtual ~CFrameWnd();                    // ordinal 674
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    void RecalcLayout(BOOL bNotify = TRUE);  // virtual in MFC (vtable +0xd0), called through the vtable; modelled direct
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    virtual void GetMessageString(UINT nID, CString& rMessage) const;  // vtable +0xcc, ordinal 3403
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    virtual void ActivateFrame(int nCmdShow = -1);                     // vtable +0xd4, ordinal 975
#endif
    int OnCreate(LPCREATESTRUCT lpCreateStruct);                       // ordinal 4457
    void EnableDocking(DWORD dwDockStyle);                             // ordinal 2627
    // ordinal 2494 (CControlBar* in MFC: only toolbars are docked here)
    void DockControlBar(CToolBar* pBar, UINT nDockBarID = 0, LPCRECT lpRect = NULL);  // ordinal 2494
    void ShowControlBar(CToolBar* pBar, BOOL bShow, BOOL bDelay);     // ordinal 6209 (CControlBar* in MFC)
    void LoadBarState(LPCSTR lpszProfileName);                         // ordinal 4146
    void SaveBarState(LPCSTR lpszProfileName) const;                   // ordinal 5732
    void OnClose();                                                    // ordinal 4413
    void OnSize(UINT nType, int cx, int cy);                           // ordinal 5030
    void OnPaletteChanged(CWnd* pFocusWnd);                            // ordinal 4875
    BOOL OnToolTipText(UINT id, NMHDR* pNMHDR, LRESULT* pResult);      // ordinal 5066
    static const CRuntimeClass classCFrameWnd;                         // data ordinal 1842
    static const AFX_MSGMAP messageMap;                                // data ordinal 4242
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual void BeginModalState();  // ordinal 1665
    virtual void EndModalState();  // ordinal 2649
    virtual int IsFrameWnd() const;  // ordinal 4077
    virtual int OnCmdMsg(unsigned int, int, void*, struct AFX_CMDHANDLERINFO*);  // ordinal 4427
    virtual int PreTranslateMessage(struct tagMSG*);  // ordinal 5282
protected:
    virtual int OnCommand(unsigned int, long);  // ordinal 4436
    virtual void PostNcDestroy();  // ordinal 5237
    virtual int PreCreateWindow(struct tagCREATESTRUCTA &);  // ordinal 5252
#endif
};
// a device context for a whole window, and MFC's array of UINTs
class CWindowDC : public CDC {
public:
    HWND m_hWnd;                // +0x10
    CWindowDC(CWnd* pWnd);      // ordinal 562
    virtual ~CWindowDC();       // ordinal 816
};
class CUIntArray : public CObject {
public:
    UINT* m_pData;    // +0x04
    int m_nSize;      // +0x08
    int m_nMaxSize;   // +0x0c
    int m_nGrowBy;    // +0x10
    CUIntArray();                             // ordinal 559
    virtual ~CUIntArray();                    // ordinal 812
    void SetAtGrow(int nIndex, UINT newElement);  // ordinal 5862
    UINT operator[](int nIndex) const { return m_pData[nIndex]; }
};
// MFC's toolbar with its CControlBar part (the fields the UI library uses are modelled; 0xa0 bytes)
class CToolBar : public CWnd {
public:
#ifdef _MSC_VER
    // F4: MFC42's virtual layout for this class (the exe's vtables), every new virtual in its order, so that a
    // virtual call compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    // (CControlBar is not modelled: its virtuals are declared here, at their slots)
    virtual CSize CalcFixedLayout(BOOL bStretch, BOOL bHorz);          // +0xc0, ordinal 1715
    virtual CSize CalcDynamicLayout(int nLength, DWORD nMode);         // +0xc4, ordinal 1710
    virtual void OnUpdateCmdUI(CFrameWnd* pTarget, BOOL bDisableIfNoHndler);  // +0xc8, ordinal 5086
    virtual void DelayShow(BOOL bShow);                                // +0xcc, CControlBar's, ordinal 2389
    virtual BOOL IsVisible() const;                                    // +0xd0, CControlBar's, ordinal 4121
    virtual DWORD RecalcDelayShow(AFX_SIZEPARENTPARAMS* lpLayout);     // +0xd4, CControlBar's, ordinal 5471
    virtual BOOL IsDockBar() const;                                    // +0xd8, CControlBar's, ordinal 4056
    virtual void OnBarStyleChange(DWORD dwOldStyle, DWORD dwNewStyle); // +0xdc, ordinal 4366
    virtual void DoPaint(CDC* pDC);                                    // +0xe0, CControlBar's, ordinal 2530
    virtual BOOL SetStatusText(int nHit);                              // +0xe4, CControlBar's, ordinal 6154
    virtual void GetItemRect(int nIndex, LPRECT lpRect) const;         // +0xe8, ordinal 3295
#endif
    int m_cxLeftBorder;     // +0x40
    int m_cxRightBorder;    // +0x44
    int m_cyTopBorder;      // +0x48
    int m_cyBottomBorder;   // +0x4c
    int m_cxDefaultGap;     // +0x50
    UINT m_nMRUWidth;       // +0x54
    BOOL m_bAutoDelete;     // +0x58
    int m_nCount;           // +0x5c
    void* m_pData;          // +0x60
    UINT m_nStateFlags;     // +0x64
    DWORD m_dwStyle;        // +0x68
    BYTE m_toolBarData[0xa0 - 0x6c];  // the rest of CControlBar / CToolBar (not modelled)
    CToolBar();                                                     // ordinal 554
    virtual ~CToolBar();                                            // ordinal 807
    BOOL Create(CWnd* pParentWnd, DWORD dwStyle, UINT nID);         // ordinal 2120
    void EnableDocking(DWORD dwDockStyle);                          // CControlBar::EnableDocking, ordinal 2626
    BOOL LoadToolBar(LPCSTR lpszResourceName);                      // ordinal 4163
    BOOL LoadBitmap(LPCSTR lpszResourceName);                       // ordinal 4147 (LoadBitmapA)
    UINT GetButtonStyle(int nIndex) const;                          // ordinal 2921
    BOOL SetButtons(const UINT* lpIDArray, int nIDCount);           // ordinal 5883
    void SetButtonStyle(int nIndex, UINT nStyle);                   // ordinal 5884
    BOOL SetButtonText(int nIndex, LPCSTR lpszText);                // ordinal 5885
    void SetButtonInfo(int nIndex, UINT nID, UINT nStyle, int iImage);  // ordinal 5882
    void SetSizes(SIZE sizeButton, SIZE sizeImage);                 // ordinal 6146
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    CSize CalcDynamicLayout(int nLength, DWORD nMode);              // ordinal 1710 (virtual in MFC)
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    void OnUpdateCmdUI(CFrameWnd* pTarget, BOOL bDisableIfNoHndler);  // ordinal 5086 (virtual in MFC)
#endif
    void OnPaint();                                                 // ordinal 4873
    void OnWindowPosChanging(LPWINDOWPOS lpWndPos);                 // ordinal 5158
    void OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp);  // ordinal 4800
    void DrawBorders(CDC* pDC, RECT& rect);                         // CControlBar::DrawBorders, ordinal 2569 (CRect& in MFC)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);                    // CControlBar::OnCreate, ordinal 4454
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);  // CWnd vtable +0xa8 (virtual in MFC; modelled direct)
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    void GetItemRect(int nIndex, LPRECT lpRect) const;              // ordinal 3295 (virtual in MFC, vtable +0xe8; modelled direct)
#endif
    static const CRuntimeClass classCToolBar;                       // data ordinal 1938
    static const AFX_MSGMAP messageMap;                             // data ordinal 4268
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
    // (An X's override belongs to MFC class X, which MFC puts between this class and CWnd.)
public:
    virtual int DestroyWindow();  // CControlBar's, ordinal 2444
    virtual int OnToolHitTest(class CPoint, struct tagTOOLINFOA*) const;  // ordinal 5064
    virtual void PostNcDestroy();  // CControlBar's, ordinal 5234
    virtual int PreCreateWindow(struct tagCREATESTRUCTA &);  // CControlBar's, ordinal 5248
    virtual int PreTranslateMessage(struct tagMSG*);  // CControlBar's, ordinal 5279
    virtual long WindowProc(unsigned int, unsigned int, long);  // CControlBar's, ordinal 6369
#endif
};

class CDataExchange;

void AFXAPI DDX_Text(CDataExchange* pDX, int nIDC, CString& value);           // ordinal 2370
void AFXAPI DDV_MaxChars(CDataExchange* pDX, const CString& value, int nChars);  // ordinal 2289
void AFXAPI DDX_Check(CDataExchange* pDX, int nIDC, int& value);              // ordinal 2301
void AFXAPI DDX_Text(CDataExchange* pDX, int nIDC, UINT& value);              // ordinal 2363
void AFXAPI DDV_MinMaxUInt(CDataExchange* pDX, UINT value, UINT minVal, UINT maxVal);  // ordinal 2297

// CButton (afxwin.h): constructed inline (CWnd() + its vtable), destroyed by the import.
class CButton : public CWnd {
public:
    CButton() {}
    virtual ~CButton();  // ordinal 609
    BOOL Create(LPCSTR lpszCaption, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);  // ordinal 2078
    int GetCheck() const { return (int)::SendMessage(m_hWnd, BM_GETCHECK, 0, 0); }
    void SetCheck(int nCheck) { ::SendMessage(m_hWnd, BM_SETCHECK, nCheck, 0); }
};

// (class 180) CEdit (afxwin.h): the afxwin2.inl inlines the log window uses (:SendMessage on m_hWnd).
class CEdit : public CWnd {
public:
    int GetLineCount() const { return (int)::SendMessage(m_hWnd, EM_GETLINECOUNT, 0, 0); }
    void LineScroll(int nLines, int nChars = 0) { ::SendMessage(m_hWnd, EM_LINESCROLL, nChars, nLines); }
    void SetSel(int nStartChar, int nEndChar, BOOL bNoScroll = FALSE)
    {
        ::SendMessage(m_hWnd, EM_SETSEL, nStartChar, nEndChar);
        if (!bNoScroll) ::SendMessage(m_hWnd, EM_SCROLLCARET, 0, 0);
    }
    int GetFirstVisibleLine() const { return (int)::SendMessage(m_hWnd, EM_GETFIRSTVISIBLELINE, 0, 0); }
    int LineIndex(int nLine = -1) const { return (int)::SendMessage(m_hWnd, EM_LINEINDEX, nLine, 0); }
    void Copy() { ::SendMessage(m_hWnd, WM_COPY, 0, 0); }
};

#ifndef WM_CTLCOLOR
#define WM_CTLCOLOR 0x0019  // afxwin.h (the Win16 message MFC still maps)
#endif
// CDialog (afxwin.h): the dialog members (+0x40..+0x5f) are not modelled.
class CDialog : public CWnd {  // 0x60 bytes
public:
#ifdef _MSC_VER
    // F4: MFC42's virtual layout for this class (the exe's vtables), every new virtual in its order, so that a
    // virtual call compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    virtual int DoModal();                                             // +0xc0, ordinal 2514
    virtual BOOL OnInitDialog();                                       // +0xc4, ordinal 4710
    virtual void OnSetFont(CFont* pFont);                              // +0xc8, ordinal 4998
    virtual void OnOK();                                               // +0xcc, ordinal 4853
    virtual void OnCancel();                                           // +0xd0, ordinal 4376
    virtual void PreInitDialog();                                      // +0xd4, ordinal 5265
#endif
    BYTE m_dialogData[0x60 - 0x40];
    CDialog(UINT nIDTemplate, CWnd* pParentWnd = NULL);    // ordinal 324
    BOOL Create(UINT nIDTemplate, CWnd* pParentWnd = NULL);  // ordinal 2086
    virtual ~CDialog();                                    // ordinal 641
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    virtual int DoModal();                                 // ordinal 2514
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    virtual BOOL OnInitDialog();                           // vtable +0xc4, ordinal 4710
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    virtual void OnOK();                                   // vtable +0xcc, ordinal 4853
#endif
    HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);  // ordinal 4476
    static const AFX_MSGMAP messageMap;                    // data ordinal 4234 (0x00483ee0)
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual int CheckAutoCenter();  // ordinal 1775
    virtual struct CRuntimeClass* GetRuntimeClass() const;  // ordinal 3597
    virtual int OnCmdMsg(unsigned int, int, void*, struct AFX_CMDHANDLERINFO*);  // ordinal 4425
    virtual int PreTranslateMessage(struct tagMSG*);  // ordinal 5280
protected:
    virtual int SetOccDialogInfo(struct _AFX_OCC_DIALOG_INFO*);  // ordinal 6052
#endif
};

// CDialog / CPropertyPage (afxdlgs.h): the CDialog members (+0x40..+0x5f) and the page's
// PROPSHEETPAGE, caption and first-activation flag are not modelled.
class CPropertyPage : public CWnd {  // 0x90 bytes
public:
    BYTE m_pageData[0x90 - 0x40];
    CPropertyPage();                                       // ordinal 491
    CPropertyPage(UINT nIDTemplate, UINT nIDCaption = 0);  // ordinal 489
    void Construct(UINT nIDTemplate, UINT nIDCaption = 0);  // ordinal 2038 (for pages constructed as members)
    virtual ~CPropertyPage();                              // ordinal 768
    virtual BOOL OnInitDialog();                           // vtable +0xc4, CDialog::OnInitDialog ordinal 4710
    virtual BOOL OnSetActive();                            // vtable +0xe0, ordinal 4976
    virtual BOOL OnKillActive();                           // vtable +0xe4, ordinal 4742
    static const CRuntimeClass classCPropertyPage;         // data ordinal 1907
    static const AFX_MSGMAP messageMap;                    // data ordinal 4258
};

// Member controls (afxwin.h / afxcmn.h): constructed inline (CWnd() + their vtable), destroyed by the imports.
class CComboBox : public CWnd {
public:
#ifdef _MSC_VER
    // F4: MFC42's virtual layout for this class (the exe's vtables), every new virtual in its order, so that a
    // virtual call compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);          // +0xc0, ordinal 2578
    virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct); // +0xc4, ordinal 4218
    virtual int CompareItem(LPCOMPAREITEMSTRUCT lpCompareItemStruct);  // +0xc8, ordinal 2023
    virtual void DeleteItem(LPDELETEITEMSTRUCT lpDeleteItemStruct);    // +0xcc, ordinal 2411
#endif
    CComboBox() {}
    virtual ~CComboBox();  // ordinal 616
    BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);  // ordinal 2080
    void GetLBText(int nIndex, CString& rString) const;                         // ordinal 3317
    int AddString(LPCSTR lpszString) { return (int)::SendMessage(m_hWnd, CB_ADDSTRING, 0, (LPARAM)lpszString); }
    int SetCurSel(int nSelect) { return (int)::SendMessage(m_hWnd, CB_SETCURSEL, nSelect, 0); }
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual struct CRuntimeClass* GetRuntimeClass() const;  // ordinal 3582
protected:
    virtual int OnChildNotify(unsigned int, unsigned int, long, long*);  // ordinal 4398
#endif
};
class CScrollBar;
class CDocument;
// MFC's view (afxwin.h), as SFCView uses it; its virtuals are modelled direct (SFCView's overrides are virtual)
class CView : public CWnd {  // 0x44 bytes
public:
#ifdef _MSC_VER
    // F4: MFC42's virtual layout for this class (the exe's vtables), every new virtual in its order, so that a
    // virtual call compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);                    // (CWnd +0x64) ordinal 5260
    virtual BOOL IsSelected(const CObject* pDocItem) const;            // +0xc0, ordinal 4108
    virtual BOOL OnScroll(UINT nScrollCode, UINT nPos, BOOL bDoScroll = TRUE);  // +0xc4, ordinal 4961
    virtual BOOL OnScrollBy(CSize sizeScroll, BOOL bDoScroll = TRUE);  // +0xc8, ordinal 4964
    virtual DWORD OnDragEnter(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);  // +0xcc, ordinal 4524
    virtual DWORD OnDragOver(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);   // +0xd0, ordinal 4529
    virtual void OnDragLeave();                                        // +0xd4, ordinal 4526
    virtual BOOL OnDrop(COleDataObject* pDataObject, DWORD dropEffect, CPoint point);  // +0xd8, ordinal 4543
    virtual DWORD OnDropEx(COleDataObject* pDataObject, DWORD dropDefault, DWORD dropList, CPoint point);  // +0xdc, ordinal 4545
    virtual DWORD OnDragScroll(DWORD dwKeyState, CPoint point);        // +0xe0, ordinal 4531
    virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo = NULL);      // +0xe4, ordinal 4890
    virtual void OnInitialUpdate();                                    // +0xe8, ordinal 4723
    virtual void OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView);  // +0xec, ordinal 4349
    virtual void OnActivateFrame(UINT nState, CFrameWnd* pFrameWnd);   // +0xf0, ordinal 4341
    virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);  // +0xf4, ordinal 5076
    virtual void OnDraw(CDC* pDC);                                     // +0xf8 (pure in MFC)
    virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);                 // +0xfc, ordinal 4892
    virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);         // +0x100, ordinal 4370
    virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);                 // +0x104, ordinal 4899
    virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);           // +0x108, ordinal 4588
    virtual void OnEndPrintPreview(CDC* pDC, CPrintInfo* pInfo, POINT point, CPreviewView* pView);  // +0x10c, ordinal 4589
#endif
    CDocument* m_pDocument;  // +0x40
    CView();                 // ordinal 560
    virtual ~CView();        // ordinal 813
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    BOOL PreCreateWindow(CREATESTRUCT& cs);  // vtable +0x64, ordinal 5260
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    void OnInitialUpdate();                  // vtable +0xe8, ordinal 4723
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    void OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView);  // vtable +0xec
#endif
    void OnDestroy();                        // CView's WM_DESTROY handler, ordinal 4508
    static const CRuntimeClass classCView;   // data ordinal 1945
    static const AFX_MSGMAP messageMap;      // data ordinal 4273
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual void CalcWindowRect(struct tagRECT*, unsigned int);  // ordinal 1726
    virtual class CScrollBar* GetScrollBarCtrl(int) const;  // ordinal 3748
    virtual int OnCmdMsg(unsigned int, int, void*, struct AFX_CMDHANDLERINFO*);  // ordinal 4432
protected:
    virtual void PostNcDestroy();  // ordinal 5240
#endif
};
// ---- common controls (afxwin.h / afxcmn.h): thin wrappers that send the control's messages ----
class CToolTipCtrl : public CWnd {
public:
    BYTE m_toolTipData[0x5c - 0x40];      // m_mapString (CMapStringToPtr), not modelled
    CToolTipCtrl();                       // ordinal 556
    virtual ~CToolTipCtrl();              // ordinal 809
    BOOL Create(CWnd* pParentWnd, DWORD dwStyle = 0);  // ordinal 2122
    BOOL AddTool(CWnd* pWnd, LPCSTR lpszText = (LPCSTR)-1, LPCRECT lpRectTool = NULL, UINT nIDTool = 0);  // ordinal 1088
    static const AFX_MSGMAP messageMap;   // data ordinal 4270
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual struct CRuntimeClass* GetRuntimeClass() const;  // ordinal 3732
#endif
};
class CStatic : public CWnd {
public:
    CStatic() {}
    virtual ~CStatic();  // ordinal 795
    BOOL Create(LPCSTR lpszText, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID = 0xffff);  // ordinal 2116
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual struct CRuntimeClass* GetRuntimeClass() const;  // ordinal 3721
#endif
};
class CRichEditCtrl : public CWnd {
public:
    CRichEditCtrl() {}
    virtual ~CRichEditCtrl();  // ordinal 781
};
void __stdcall DDX_Control(CDataExchange* pDX, int nIDC, CWnd& rControl);  // ordinal 2302
#ifndef PBM_SETRANGE  // commctrl.h
#define PBM_SETRANGE (WM_USER + 1)
#define PBM_SETPOS (WM_USER + 2)
#define PBM_SETSTEP (WM_USER + 4)
#define PBM_STEPIT (WM_USER + 5)
#endif
class CProgressCtrl : public CWnd {
public:
    CProgressCtrl() {}
    virtual ~CProgressCtrl();  // ordinal 765
    // afxcmn.inl inlines (:SendMessage on m_hWnd)
    void SetRange(short nLower, short nUpper) { ::SendMessage(m_hWnd, PBM_SETRANGE, 0, MAKELPARAM(nLower, nUpper)); }
    int SetPos(int nPos) { return (int)::SendMessage(m_hWnd, PBM_SETPOS, nPos, 0L); }
    int SetStep(int nStep) { return (int)::SendMessage(m_hWnd, PBM_SETSTEP, nStep, 0L); }
    int StepIt() { return (int)::SendMessage(m_hWnd, PBM_STEPIT, 0, 0L); }
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual struct CRuntimeClass* GetRuntimeClass() const;  // ordinal 3698
#endif
};
#ifndef LVM_SETEXTENDEDLISTVIEWSTYLE  // commctrl.h
#define LVM_SETEXTENDEDLISTVIEWSTYLE 0x1036
#define LVM_GETEXTENDEDLISTVIEWSTYLE 0x1037
#define LVS_EX_HEADERDRAGDROP 0x10
#define LVS_EX_FULLROWSELECT 0x20
#define LVIF_TEXT 0x0001
#define LVCFMT_LEFT 0x0000
#endif
class CListCtrl : public CWnd {
public:
    CListCtrl() {}
    virtual ~CListCtrl();  // ordinal 693
    HWND GetSafeHwnd() const { return this == NULL ? NULL : m_hWnd; }
    int InsertColumn(int nCol, LPCSTR lpszColumnHeading, int nFormat = LVCFMT_LEFT, int nWidth = -1,
                     int nSubItem = -1);  // ordinal 3996
    int InsertItem(UINT nMask, int nItem, LPCSTR lpszItem, UINT nState, UINT nStateMask, int nImage,
                   LPARAM lParam);  // ordinal 3998
    BOOL SetItemText(int nItem, int nSubItem, LPCSTR lpszText);  // ordinal 6907
};

// CPropertySheet (afxdlgs.h): the page array, PROPSHEETHEADER, caption and flags are not modelled.
class CPropertySheet : public CWnd {  // 0x8c bytes
public:
    BYTE m_sheetData[0x8c - 0x40];
    CPropertySheet(LPCSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);  // ordinal 497
    virtual ~CPropertySheet();                                                          // ordinal 771
    BOOL Create(CWnd* pParentWnd = NULL, DWORD dwStyle = (DWORD)-1, DWORD dwExStyle = 0);  // ordinal 2109
    virtual BOOL OnInitDialog();         // ordinal 4715
    void EnableStackedTabs(BOOL bStacked);  // ordinal 2637
    int GetActiveIndex() const;          // ordinal 2881
    void AddPage(CPropertyPage* pPage);  // ordinal 1008
    static const CRuntimeClass classCPropertySheet;  // data ordinal 1908
    static const AFX_MSGMAP messageMap;
};

// ---- CWinThread: a thread with a message loop (CWinApp's base) ----
class CWinThread : public CCmdTarget {
public:
#ifdef _MSC_VER
    // F4: MFC42's virtual layout for this class (the exe's vtables), every new virtual in its order, so that a
    // virtual call compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    virtual BOOL InitInstance();                                       // +0x58
    virtual int Run();                                                 // +0x5c, ordinal 5715
    virtual BOOL PreTranslateMessage(MSG* pMsg);                       // +0x60, ordinal 5289
    virtual BOOL PumpMessage();                                        // +0x64, ordinal 5307
    virtual BOOL OnIdle(LONG lCount);                                  // +0x68, ordinal 4699
    virtual BOOL IsIdleMessage(MSG* pMsg);                             // +0x6c, ordinal 4079
    virtual int ExitInstance();                                        // +0x70, ordinal 2726
    virtual LRESULT ProcessWndProcException(CException* e, const MSG* pMsg);  // +0x74, ordinal 5303
    virtual BOOL ProcessMessageFilter(int code, LPMSG lpMsg);          // +0x78, ordinal 5300
    virtual CWnd* GetMainWnd();                                        // +0x7c, ordinal 3346
    virtual void Delete();                                             // +0x80, ordinal 2396
#endif
    CWnd* m_pMainWnd;    // +0x20
    CWnd* m_pActiveWnd;  // +0x24
    BOOL m_bAutoDelete;  // +0x28
    CWinThread();                  // ordinal 565
    virtual ~CWinThread();         // ordinal 817
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    virtual BOOL InitInstance();   // vtable +0x58
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    virtual int ExitInstance();    // vtable +0x70, ordinal 2726
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    virtual CWnd* GetMainWnd();    // vtable +0x7c
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    virtual BOOL PreTranslateMessage(MSG* pMsg);  // vtable +0x60, ordinal 5289
#endif
    static const CRuntimeClass classCWinThread;  // data ordinal 1948
};
CWinThread* __stdcall AfxGetThread();  // ordinal 1175

// HTML Help (htmlhelp.h / htmlhelp.lib, statically linked: 0x00408ed0)
#ifndef HH_DISPLAY_TOPIC
#define HH_DISPLAY_TOPIC 0x0000
// C linkage, as the Windows library that provides it exports it (htmlhelp.lib, ddraw.lib or dsound.lib).
extern "C" HWND __stdcall HtmlHelpA(HWND hwndCaller, LPCSTR pszFile, UINT uCommand, DWORD_PTR dwData);
#endif

#ifndef KIT_FAKE_WIN
#include <commctrl.h>
#else
#define PSM_GETTABCONTROL 0x0474
#define TCM_SETIMAGELIST 0x1303
#define TCM_SETITEM 0x1306
#define TCIF_IMAGE 0x0002
#define TB_INSERTBUTTON 0x0415
#define TB_BUTTONCOUNT 0x0418
#define TB_SETBUTTONSIZE 0x041F
#define TB_SETBITMAPSIZE 0x0420
#define TB_AUTOSIZE 0x0421
#define TB_SETBUTTONWIDTH 0x043B
#define TBSTYLE_FLAT 0x0800
#define TBSTATE_ENABLED 0x04
#define TBSTYLE_SEP 0x01
typedef struct _TBBUTTON {
    int iBitmap;
    int idCommand;
    BYTE fsState;
    BYTE fsStyle;
    BYTE bReserved[2];
    DWORD_PTR dwData;
    INT_PTR iString;
} TBBUTTON;
#endif
// CImageList (afxwin.h): the vtable pointer and the HIMAGELIST are modelled (8 bytes).
class CImageList : public CObject {
public:
    HIMAGELIST m_hImageList;  // +0x04
    CImageList();             // ordinal 384
    virtual ~CImageList();    // ordinal 686
    BOOL Create(int cx, int cy, UINT nFlags, int nInitial, int nGrow);  // ordinal 2096
    HIMAGELIST GetSafeHandle() const { return this == NULL ? NULL : m_hImageList; }
    static CImageList* __stdcall FromHandle(HIMAGELIST hImageList);  // ordinal 2862
};

// ---- menus and menu-item state ----
class CMenu : public CObject {  // vtable Hatchery.exe 0x004087d0
public:
    HMENU m_hMenu;  // +0x04
    CMenu() : m_hMenu(NULL) {}
    virtual ~CMenu() { DestroyMenu(); }
#ifdef _MSC_VER
    // F4: MFC42's two CMenu virtuals (Creatures2.exe vtable 0x00464644 +0x14, +0x18)
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);          // +0x14, ordinal 2584
    virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct); // +0x18, ordinal 4220
#endif
    BOOL Attach(HMENU hMenu);  // ordinal 1644
    HMENU Detach();            // ordinal 2455
    BOOL DestroyMenu();        // ordinal 2438
    static CMenu* __stdcall FromHandle(HMENU hMenu);  // ordinal 2863
    HMENU GetSafeHmenu() const { return this == NULL ? NULL : m_hMenu; }
    BOOL LoadMenu(UINT nIDResource)
    {
        return Attach(::LoadMenu(AfxFindResourceHandle(MAKEINTRESOURCE(nIDResource), RT_MENU), MAKEINTRESOURCE(nIDResource)));
    }
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual struct CRuntimeClass* GetRuntimeClass() const;  // ordinal 3654
#endif
};
inline BOOL CWnd::SetMenu(CMenu* pMenu) { return ::SetMenu(m_hWnd, pMenu->GetSafeHmenu()); }

class CDocTemplate;
class CDocument;
class CCmdUI {  // afxwin.h: the command user-interface state
public:
    UINT m_nID;  // +0x04
    UINT m_nIndex;  // +0x08 the menu item's position
    CMenu* m_pMenu;  // +0x0c NULL unless a menu item
    virtual void Enable(BOOL bOn = TRUE);       // vtable +0x00
    virtual void SetCheck(int nCheck = 1);      // vtable +0x04
    virtual void SetRadio(BOOL bOn = TRUE);     // vtable +0x08
};
class CCommandLineInfo : public CObject {  // 0x24 bytes (was 0x20: MFC42's constructor sets four CStrings; linking)
public:
    BOOL m_bShowSplash;       // +0x04
    BOOL m_bRunEmbedded;      // +0x08
    BOOL m_bRunAutomated;     // +0x0c
    int m_nShellCommand;      // +0x10
    BYTE m_strings[0x24 - 0x14];  // +0x14 m_strFileName, m_strPrinterName, m_strDriverName, m_strPortName (CStrings),
                                  // not modelled
    CCommandLineInfo();       // ordinal 296
    virtual ~CCommandLineInfo();  // ordinal 617
};
// ---- CWinApp: the application object (one per program) ----
class CWinApp : public CWinThread {  // CWinThread members up to +0x6c are not modelled
public:
#ifdef _MSC_VER
    // F4: MFC42's virtual layout for this class (the exe's vtables), every new virtual in its order, so that a
    // virtual call compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    virtual int Run();                                                 // (CWinThread +0x5c) ordinal 5714
    virtual BOOL OnIdle(LONG lCount);                                  // (CWinThread +0x68) ordinal 4698
    virtual int ExitInstance();                                        // (CWinThread +0x70) ordinal 2725
    virtual CDocument* OpenDocumentFile(LPCSTR lpszFileName);          // +0x84, ordinal 5199
    virtual void AddToRecentFileList(LPCSTR lpszPathName);             // +0x88, ordinal 1089
    virtual BOOL InitApplication();                                    // +0x8c, ordinal 3922
    virtual BOOL SaveAllModified();                                    // +0x90, ordinal 5731
    virtual int DoMessageBox(LPCSTR lpszPrompt, UINT nType, UINT nIDPrompt);  // +0x94, ordinal 2512
    virtual void DoWaitCursor(int nCode);                              // +0x98, ordinal 2554
    virtual BOOL OnDDECommand(LPSTR lpszCommand);                      // +0x9c, ordinal 4486
    virtual void WinHelp(DWORD dwData, UINT nCmd);                     // +0xa0
    // OnFileOpen / OnFileNew are not virtual in MFC42 (CWinApp's vtable ends at +0xa0: NornVerter.exe's
    // CNornVerterApp 0x004166a8 has 41 slots); SFCApp's +0xa4 / +0xa8 are its own new virtuals (sfc_app.h)
    void OnFileOpen();                                                 // ordinal 4612
    void OnFileNew();                                                  // ordinal 4610
#endif
    BYTE m_threadData[0x6c - 0x2c];
    HINSTANCE m_hInstance;       // +0x6c
    HINSTANCE m_hPrevInstance;   // +0x70
    LPSTR m_lpCmdLine;           // +0x74
    int m_nCmdShow;              // +0x78
    LPCSTR m_pszAppName;         // +0x7c
    LPCSTR m_pszRegistryKey;     // +0x80
    void* m_pDocManager;         // +0x84
    BOOL m_bHelpMode;            // +0x88
    LPCSTR m_pszExeName;         // +0x8c
    LPCSTR m_pszHelpFilePath;    // +0x90
    LPCSTR m_pszProfileName;     // +0x94
    BYTE m_winAppData[0xc4 - 0x98];
    CWinApp(LPCSTR lpszAppName = NULL);  // ordinal 561
    virtual ~CWinApp();                  // ordinal 815
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    virtual int ExitInstance();          // ordinal 2725
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    virtual BOOL OnIdle(LONG lCount);    // vtable +0x68, ordinal 4698
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    virtual CDocument* OpenDocumentFile(LPCSTR lpszFileName);  // vtable +0x84
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    virtual void OnFileOpen();           // vtable +0xa4 here (a virtual in this build), ordinal 4612
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    virtual void OnFileNew();            // vtable +0xa8 here, ordinal 4610
#endif
    void LoadStdProfileSettings(UINT nMaxMRU = 4);  // ordinal 4159
    void EnableModeless(BOOL bEnable);   // ordinal 2629
    void AddDocTemplate(CDocTemplate* pTemplate);   // ordinal 986
    void ParseCommandLine(CCommandLineInfo& rCmdInfo);  // ordinal 5214
    static const CRuntimeClass classCWinApp;  // data ordinal 1946
    BOOL Enable3dControls();             // ordinal 2621
    BOOL RunEmbedded();                  // ordinal 5717
    BOOL RunAutomated();                 // ordinal 5716
    void OnHelpFinder();                 // ordinal 4675
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    virtual void WinHelp(DWORD dwData, UINT nCmd);  // vtable +0xa0
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    void DoWaitCursor(int nCode);        // vtable +0x98, ordinal 2554 (called through the vtable; SFCApp keeps MFC's)
#endif
    void OnHelp();                       // ordinal 4673
    HCURSOR LoadStandardCursor(LPCSTR lpszCursorName) const { return ::LoadCursor(NULL, lpszCursorName); }  // afxwin2.inl
    HCURSOR LoadCursor(UINT nIDResource) const
    {
        return ::LoadCursor(AfxFindResourceHandle(MAKEINTRESOURCE(nIDResource), RT_GROUP_CURSOR), MAKEINTRESOURCE(nIDResource));
    }  // afxwin2.inl
    HICON LoadIcon(UINT nIDResource) const
    {
        return ::LoadIcon(AfxFindResourceHandle(MAKEINTRESOURCE(nIDResource), RT_GROUP_ICON), MAKEINTRESOURCE(nIDResource));
    }
    static const AFX_MSGMAP messageMap;  // data ordinal 4274
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual long ProcessWndProcException(class CException*, const struct tagMSG*);  // ordinal 5302
#endif
};

// ---- MFC's per-module state and the global helpers that read it ----
struct AFX_MODULE_STATE {
    BOOL m_bDLL;                  // +0x00
    CWinApp* m_pCurrentWinApp;    // +0x04
};
AFX_MODULE_STATE* __stdcall AfxGetModuleState();  // ordinal 1168
inline CWinApp* AfxGetApp() { return AfxGetModuleState()->m_pCurrentWinApp; }
inline CWnd* AfxGetMainWnd()  // afxwin1.inl
{
    CWinThread* pThread = AfxGetThread();
    return pThread != NULL ? pThread->GetMainWnd() : NULL;
}
void __stdcall AfxOleLockApp();    // ordinal 1206
void __stdcall AfxOleUnlockApp();  // ordinal 1223

// MFC CString: one pointer to the character data (CStringData header precedes it).
class CString {
public:
    LPSTR m_pchData;
    CString();                                  // ordinal 540
    CString(LPCSTR lpsz);                       // ordinal 537
    CString(const CString& s);                  // ordinal 535
    ~CString();                                 // ordinal 800
    const CString& operator=(const CString& s); // ordinal 858
    const CString& operator=(LPCSTR lpsz);      // ordinal 860
    BOOL LoadString(UINT nID);                  // ordinal 4160 (LoadStringA)
    void MakeLower();                           // ordinal 4202
    void __cdecl Format(LPCSTR lpszFormat, ...);  // ordinal 2818
    void __cdecl Format(UINT nFormatID, ...);     // ordinal 2817
    const CString& operator+=(LPCSTR lpsz);       // ordinal 941
    const CString& operator+=(char ch);           // ordinal 940
    const CString& operator+=(const CString& s);  // ordinal 939
    CString Right(int nCount) const;              // ordinal 5710
    CString Mid(int nFirst) const;                // ordinal 4277
    CString Left(int nCount) const;               // ordinal 4129
    int Find(char ch) const;                      // ordinal 2763
    void MakeReverse();                           // ordinal 4203
    char GetAt(int nIndex) const { return m_pchData[nIndex]; }        // afx.inl
    char operator[](int nIndex) const { return m_pchData[nIndex]; }   // afx.inl
    void SetAt(int nIndex, char ch);              // ordinal 5856
    LPSTR GetBuffer(int nMinBufLength);           // ordinal 2915
    LPSTR GetBufferSetLength(int nNewLength);     // ordinal 2919
    BSTR SetSysString(BSTR* pbstr) const;         // ordinal 6159
    void ReleaseBuffer(int nNewLength = -1);      // ordinal 5572
    void TrimRight();                             // ordinal 6283
    int Compare(LPCSTR lpsz) const { return _mbscmp((const unsigned char*)m_pchData, (const unsigned char*)lpsz); }  // afx.inl
    void Empty();                                 // ordinal 2614
#ifdef _MSC_VER
    // MSVC-ABI builds (the XP trace replay) run against the real MFC42, which has no export for these: afx.inl's
    // bodies. CStringData {nRefs, nDataLength, nAllocLength} sits just before m_pchData.
    int GetLength() const { return ((const int*)m_pchData)[-2]; }
    BOOL IsEmpty() const { return ((const int*)m_pchData)[-2] == 0; }
#else
    int GetLength() const;                        // afx.inl inline (GetData()->nDataLength); out-of-line here like IsEmpty
    BOOL IsEmpty() const;                         // afx.inl inline (GetData()->nDataLength == 0); declared here so the
                                                  // native tests can supply it
#endif
    operator LPCSTR() const { return m_pchData; }
};

CString __stdcall operator+(const CString& string, LPCSTR lpsz);  // ordinal 924
CString __stdcall operator+(LPCSTR lpsz, const CString& string);  // ordinal 926
CString __stdcall operator+(const CString& string1, const CString& string2);  // ordinal 922
CString __stdcall operator+(const CString& string, char ch);  // ordinal 923
CArchive& __stdcall operator<<(CArchive& ar, const CString& string);  // ordinal 882
CArchive& __stdcall operator>>(CArchive& ar, CString& string);        // ordinal 879
CArchive& __stdcall operator<<(CArchive& ar, CTime time);             // ordinal 887
CArchive& __stdcall operator>>(CArchive& ar, CTime& rtime);           // ordinal 880
void __stdcall AfxClassInit(CRuntimeClass* pNewClass);                // ordinal 6571 (AFX_CLASSINIT)
struct AFX_CLASSINIT {  // IMPLEMENT_SERIAL registers the class from a static object's constructor
    AFX_CLASSINIT(CRuntimeClass* pNewClass) { AfxClassInit(pNewClass); }
};

// a class, as in MFC (afxwin.h): the tag is part of the MSVC names, e.g. CArray<CPoint, CPoint&>'s RTTI
// `.?AV?$CArray@VCPoint@@AAV1@@@` (F1b, xpvalidate/NOTES.md)
class CPoint : public tagPOINT {};

class CPaintDC : public CDC {  // 0x54 bytes
public:
    HWND m_hWnd;           // +0x10
    PAINTSTRUCT m_ps;      // +0x14
    CPaintDC(CWnd* pWnd);  // ordinal 470
    virtual ~CPaintDC();   // ordinal 755
};

LPCSTR __stdcall AfxRegisterWndClass(UINT nClassStyle, HCURSOR hCursor = 0, HBRUSH hbrBackground = 0,
                                     HICON hIcon = 0);  // ordinal 1233

BOOL __stdcall AfxOleInit();                                       // ordinal 1205
BOOL __stdcall AfxInitRichEdit();                                  // ordinal 6438
int __stdcall AfxMessageBox(UINT nIDPrompt, UINT nType, UINT nIDHelp);   // ordinal 1199
typedef UINT (__cdecl* AFX_THREADPROC)(LPVOID);
#ifndef THREAD_PRIORITY_NORMAL
#define THREAD_PRIORITY_NORMAL 0
#endif
CWinThread* __stdcall AfxBeginThread(AFX_THREADPROC pfnThreadProc, LPVOID pParam, int nPriority = THREAD_PRIORITY_NORMAL,
                                     UINT nStackSize = 0, DWORD dwCreateFlags = 0,
                                     LPSECURITY_ATTRIBUTES lpSecurityAttrs = NULL);  // ordinal 1105
int __stdcall AfxMessageBox(LPCSTR lpszText, UINT nType, UINT nIDHelp);  // ordinal 1200

// CObList (afxcoll.h): doubly linked list of CObject pointers, nodes allocated in blocks
class CObList : public CObject {  // 0x1c bytes
public:
    struct CNode {
        CNode* pNext;
        CNode* pPrev;
        CObject* data;
    };
    CNode* m_pNodeHead;   // +0x04
    CNode* m_pNodeTail;   // +0x08
    int m_nCount;         // +0x0c
    CNode* m_pNodeFree;   // +0x10
    void* m_pBlocks;      // +0x14 CPlex*
    int m_nBlockSize;     // +0x18
    CObList(int nBlockSize = 10);  // ordinal 415
    virtual ~CObList();            // ordinal 715
    POSITION GetHeadPosition() const { return (POSITION)m_pNodeHead; }  // afxcoll.inl
    CObject*& GetNext(POSITION& rPosition)                             // afxcoll.inl
    {
        CNode* pNode = (CNode*)rPosition;
        rPosition = (POSITION)pNode->pNext;
        return pNode->data;
    }
    POSITION AddHead(CObject* newElement);                         // ordinal 996
    void RemoveAt(POSITION position);                               // ordinal 5605
    POSITION Find(CObject* searchValue, POSITION startAfter = NULL) const;  // ordinal 2761
    void RemoveAll();                                               // ordinal 5597
};

// MFC's document (afxwin.h), as SFCDoc uses it; its virtuals are modelled direct (SFCDoc's overrides are virtual)
class CDocument : public CCmdTarget {  // 0x54 bytes
public:
#ifdef _MSC_VER
    // F4: MFC42's virtual layout for this class (the exe's vtables), every new virtual in its order, so that a
    // virtual call compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    virtual void SetTitle(LPCSTR lpszTitle);                           // +0x58, ordinal 6175
    virtual void SetPathName(LPCSTR lpszPathName, BOOL bAddToMRU = TRUE);  // +0x5c, ordinal 6080
    virtual BOOL IsModified();                                         // +0x60
    virtual void SetModifiedFlag(BOOL bModified = TRUE);               // +0x64
    virtual POSITION GetFirstViewPosition() const;                     // +0x68, ordinal 3198
    virtual CView* GetNextView(POSITION& rPosition) const;             // +0x6c, ordinal 3454
    virtual void OnChangedViewList();                                  // +0x70, ordinal 4387
    virtual void DeleteContents();                                     // +0x74, ordinal 2399
    virtual BOOL OnNewDocument();                                      // +0x78, ordinal 4823
    virtual BOOL OnOpenDocument(LPCSTR lpszPathName);                  // +0x7c, ordinal 4858
    virtual BOOL OnSaveDocument(LPCSTR lpszPathName);                  // +0x80, ordinal 4953
    virtual void OnCloseDocument();                                    // +0x84, ordinal 4420
    virtual void ReportSaveLoadException(LPCSTR lpszPathName, CException* e, BOOL bSaving, UINT nIDPDefault);  // +0x88, ordinal 5653
    virtual CFile* GetFile(LPCSTR lpszFileName, UINT nOpenFlags, CFileException* pError);  // +0x8c, ordinal 3172
    virtual void ReleaseFile(CFile* pFile, BOOL bAbort);               // +0x90, ordinal 5577
    virtual BOOL CanCloseFrame(CFrameWnd* pFrame);                     // +0x94, ordinal 1746
    virtual BOOL SaveModified();                                       // +0x98, ordinal 5740
    virtual void PreCloseFrame(CFrameWnd* pFrame);                     // +0x9c, ordinal 5243
    virtual BOOL DoSave(LPCSTR lpszPathName, BOOL bReplace = TRUE);    // +0xa0, ordinal 2542
    virtual BOOL DoFileSave();                                         // +0xa4, ordinal 2510
    virtual void UpdateFrameCounts();                                  // +0xa8, ordinal 6336
    virtual HMENU GetDefaultMenu();                                    // +0xac, ordinal 3065
    virtual HACCEL GetDefaultAccelerator();                            // +0xb0, ordinal 3058
    virtual void OnIdle();                                             // +0xb4, ordinal 4696
    virtual void OnFileSave();                                         // +0xb8 (a virtual in this build: SFCDoc's vtable), ordinal 4616
    virtual void OnFileSaveAs();                                       // +0xbc (likewise), ordinal 4617
#endif
    CString m_strTitle;      // +0x20
    CString m_strPathName;   // +0x24
    void* m_pDocTemplate;    // +0x28
    BYTE m_viewList[0x1c];   // +0x2c CPtrList (not modelled)
    BOOL m_bModified;        // +0x48
    BOOL m_bAutoDelete;      // +0x4c
    BOOL m_bEmbedded;        // +0x50
    CDocument();             // ordinal 338 (exe IAT 0x484214)
    virtual ~CDocument();    // ordinal 652 (exe IAT 0x484210)
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    BOOL OnNewDocument();                    // vtable +0x78
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    BOOL OnOpenDocument(LPCSTR lpszPathName);  // vtable +0x7c
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    BOOL OnSaveDocument(LPCSTR lpszPathName);  // vtable +0x80, ordinal 4953
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    void OnCloseDocument();                    // vtable +0x84, ordinal 4420
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    void DeleteContents();                   // vtable +0x74
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    void OnFileSave();                       // ordinal 4616 (was noted 4602: the exe imports 4616)
#endif
#ifndef _MSC_VER  // F4: declared in the MFC42 layout block above
    void OnFileSaveAs();                     // ordinal 4617 (was noted 4603)
#endif
    static const CRuntimeClass classCDocument;  // data ordinal 1825
    static const AFX_MSGMAP messageMap;         // data ordinal 4238
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual int OnCmdMsg(unsigned int, int, void*, struct AFX_CMDHANDLERINFO*);  // ordinal 4426
    virtual void OnFinalRelease();  // ordinal 4623
#endif
};
// ---- OLE server registration and document templates ----
class COleObjectFactory : public CCmdTarget {
public:
    BYTE m_factoryData[0x30];  // m_pNextFactory, m_dwRegister, m_clsid, ... (not modelled)
    COleObjectFactory(REFCLSID clsid, CRuntimeClass* pRuntimeClass, BOOL bMultiInstance, LPCSTR lpszProgID);  // ordinal 446
    virtual ~COleObjectFactory();  // ordinal 743
    static BOOL __stdcall RegisterAll();                  // ordinal 5500
    static void __stdcall UpdateRegistryAll(BOOL bRegister = TRUE);  // ordinal 6354
};
enum OLE_APPTYPE { OAT_INPLACE_SERVER = 0, OAT_SERVER = 1, OAT_CONTAINER = 2, OAT_DISPATCH_OBJECT = 3 };
class COleTemplateServer : public COleObjectFactory {  // 0x50 bytes (m_pDocTemplate is inside the factory data block)
public:
    COleTemplateServer();  // ordinal 459 (exe IAT 0x484360)
    void ConnectTemplate(REFCLSID clsid, CDocTemplate* pDocTemplate, BOOL bMultiInstance);  // ordinal 2036
    void UpdateRegistry(OLE_APPTYPE nAppType = OAT_INPLACE_SERVER, LPCSTR* rglpszRegister = NULL,
                        LPCSTR* rglpszOverwrite = NULL);  // ordinal 6352
};
class CDocTemplate : public CCmdTarget {};
class CSingleDocTemplate : public CDocTemplate {  // 0x6c bytes
public:
    BYTE m_templateData[0x6c - 0x20];
    CSingleDocTemplate(UINT nIDResource, CRuntimeClass* pDocClass, CRuntimeClass* pFrameClass,
                       CRuntimeClass* pViewClass);  // ordinal 520
};

// CCommonDialog / CFileDialog (afxdlgs.h): OPENFILENAME m_ofn (+0x60), m_bOpenFileDialog (+0xac), m_szFileTitle
// (+0xb4), m_szFileName (+0xf4), m_pofnTemp (+0x1f8) are not modelled; m_strFilter is (the implicit destructor
// destroys it).
// the same values as commdlg.h (the compiler's "redefined" warning is harmless)
#ifndef OFN_HIDEREADONLY
#define OFN_HIDEREADONLY 0x00000004
#endif
#ifndef OFN_OVERWRITEPROMPT
#define OFN_OVERWRITEPROMPT 0x00000002
#endif
class CCommonDialog : public CDialog {  // 0x60 bytes
public:
    CCommonDialog(CWnd* pParentWnd);  // ordinal 315 (not called directly: CFileDialog's constructor does)
    static const AFX_MSGMAP messageMap;  // data ordinal 4229
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
protected:
    virtual void OnCancel();  // ordinal 4375
    virtual void OnOK();  // ordinal 4852
#endif
};
class CFileDialog : public CCommonDialog {  // 0x1fc bytes
public:
#ifdef _MSC_VER
    // F4: MFC42's virtual layout for this class (the exe's vtables), every new virtual in its order, so that a
    // virtual call compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    virtual UINT OnShareViolation(LPCSTR lpszPathName);                // +0xd8, ordinal 5016
    virtual BOOL OnFileNameOK();                                       // +0xdc, ordinal 4608
    virtual void OnLBSelChangedNotify(UINT nIDBox, UINT iCurSel, UINT nCode);  // +0xe0, ordinal 4750
    virtual void OnInitDone();                                         // +0xe4, ordinal 4716
    virtual void OnFileNameChange();                                   // +0xe8, ordinal 4607
    virtual void OnFolderChange();                                     // +0xec, ordinal 4635
    virtual void OnTypeChange();                                       // +0xf0, ordinal 5067
#endif
    BYTE m_ofnData[0x30];         // +0x60 OPENFILENAME m_ofn (lStructSize .. lpstrInitialDir)
    LPCSTR m_ofnTitle;            // +0x90 m_ofn.lpstrTitle
    DWORD m_ofnFlags;             // +0x94 m_ofn.Flags
    BYTE m_ofnTail[0xb0 - 0x98];  // +0x98 the rest of m_ofn, +0xac m_bOpenFileDialog
    CString m_strFilter;          // +0xb0
    BYTE m_fileData[0x1fc - 0xb4];  // +0xb4 m_szFileTitle[64], +0xf4 m_szFileName[260], +0x1f8 m_pofnTemp
    CFileDialog(BOOL bOpenFileDialog, LPCSTR lpszDefExt = NULL, LPCSTR lpszFileName = NULL,
                DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, LPCSTR lpszFilter = NULL,
                CWnd* pParentWnd = NULL);  // ordinal 355
    virtual int DoModal();        // ordinal 2515
    CString GetPathName() const;  // ordinal 3499
    static const CRuntimeClass classCFileDialog;  // data ordinal 1834
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
protected:
    virtual int OnNotify(unsigned int, long, long*);  // ordinal 4834
#endif
};
