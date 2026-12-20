// MFC 4.2 (MFC42.DLL, _AFXDLL) application-framework subset used by ObservationKit.exe (the same header as in the other
// kits, first written for ChroniclesKit.exe / Hatchery.exe; some members serve only other kits): CCmdTarget,
// CWnd and the controls, dialogs, property sheets and pages, CWinApp, CString, runtime-class and message/dispatch/interface map records, OLE automation glue.
// Like mfc_min.h this is NOT the MFC header: only what the reconstructed code uses, with the
// 32-bit layouts the binary relies on (ordinals of the MFC42.DLL imports noted).
#pragma once
#include <windows.h>
#include "mfc_min.h"

class CCmdTarget;
struct CCreateContext;  // afxext.h, only passed through
typedef void (CCmdTarget::*AFX_PMSG)(void);

struct CRuntimeClass {
    LPCSTR m_lpszClassName;
    int m_nObjectSize;
    UINT m_wSchema;
    CObject* (__stdcall* m_pfnCreateObject)();
    CRuntimeClass* (__stdcall* m_pfnGetBaseClass)();
    mutable CRuntimeClass* m_pNextClass;  // mutable: AfxClassInit links the (const) class objects into a list (linking)
};

HINSTANCE __stdcall AfxFindResourceHandle(LPCSTR lpszName, LPCSTR lpszType);  // ordinal 1146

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

#define VTS_PVARIANT "\x4C"  // VT_VARIANT | VT_MFCBYREF

class CCmdTarget : public CObject {
public:
#ifdef _MSC_VER
    // MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
    // compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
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
#ifndef _MSC_VER  // declared in the MFC42 layout block
    virtual void OnFinalRelease();   // ordinal 4622
#endif
    static const CRuntimeClass classCCmdTarget;  // data ordinal 1799
    static const AFX_MSGMAP messageMap;          // data ordinal 4226
    static const AFX_DISPMAP dispatchMap;        // data ordinal 2486
    static const AFX_INTERFACEMAP interfaceMap;  // data ordinal 4003
};

class CMenu;
class CWnd : public CCmdTarget {
public:
#ifdef _MSC_VER
    // MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
    // compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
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
    virtual void DoDataExchange(CDataExchange* pDX) {}                 // +0x8c, afxwin2.inl inline
    virtual void BeginModalState() { ::EnableWindow(m_hWnd, FALSE); }  // +0x90, afxwin2.inl inline
    virtual void EndModalState() { ::EnableWindow(m_hWnd, TRUE); }     // +0x94, afxwin2.inl inline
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
    virtual ~CWnd();                     // ordinal 818
    BOOL SetWindowPos(const CWnd* pWndInsertAfter, int x, int y, int cx, int cy, UINT nFlags);  // ordinal 6197
    void DragAcceptFiles(BOOL bAccept = TRUE);  // ordinal 2558
    static const CWnd wndNoTopMost;      // data ordinal 6378
    static const CWnd wndTopMost;        // data ordinal 6380
    void SetWindowText(LPCSTR lpszString);  // ordinal 6199 (SetWindowTextA)
    BOOL ShowWindow(int nCmdShow);          // ordinal 6215
    CFont* GetFont() const { return (CFont*)CGdiObject::FromHandle((HGDIOBJ)::SendMessage(m_hWnd, WM_GETFONT, 0, 0)); }
    void SetFont(CFont* pFont, BOOL bRedraw = TRUE) { ::SendMessage(m_hWnd, WM_SETFONT, (WPARAM)((CGdiObject*)pFont)->GetSafeHandle(), bRedraw); }
    inline BOOL SetMenu(CMenu* pMenu);   // afxwin.inl, defined after CMenu
    static CWnd* __stdcall FromHandle(HWND hWnd);  // ordinal 2864
    HICON SetIcon(HICON hIcon, BOOL bBigIcon) { return (HICON)::SendMessage(m_hWnd, WM_SETICON, bBigIcon, (LPARAM)hIcon); }
    void GetWindowRect(LPRECT lpRect) const { ::GetWindowRect(m_hWnd, lpRect); }
    void GetClientRect(LPRECT lpRect) const { ::GetClientRect(m_hWnd, lpRect); }
    LRESULT Default();                   // ordinal 2379
    void GetWindowText(CString& rString) const;   // ordinal 3874
    BOOL EnableWindow(BOOL bEnable = TRUE);       // ordinal 2642
#ifndef _MSC_VER  // declared in the MFC42 layout block
    BOOL PreCreateWindow(CREATESTRUCT& cs);       // ordinal 5261 (virtual in MFC)
#endif
    static const MSG* __stdcall GetCurrentMessage();  // ordinal 3021
    CWnd* GetParentOwner() const;                 // ordinal 3496
    CWnd* GetDlgItem(int nID) const;              // ordinal 3092
    void ScreenToClient(LPRECT lpRect) const;     // ordinal 6880
    DWORD GetStyle() const;                       // ordinal 3797
    DWORD GetExStyle() const;                     // ordinal 3138
    BOOL ModifyStyleEx(DWORD dwRemove, DWORD dwAdd, UINT nFlags = 0);  // ordinal 4287
    BOOL ModifyStyle(DWORD dwRemove, DWORD dwAdd, UINT nFlags = 0);    // ordinal 4284
    BOOL OnHelpInfo(HELPINFO* pHelpInfo);                              // ordinal 4683 (WM_HELP default)
#ifndef _MSC_VER  // declared in the MFC42 layout block
    BOOL Create(LPCSTR lpszClassName, LPCSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd,
                UINT nID, CCreateContext* pContext = NULL);  // ordinal 2124 (virtual in MFC; not overridden here)
#endif
#ifndef _MSC_VER  // declared in the MFC42 layout block
    virtual BOOL DestroyWindow();        // vtable +0x60, ordinal 2446
#endif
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
    virtual void OnFinalRelease();  // ordinal 4627
protected:
    virtual const struct AFX_MSGMAP* GetMessageMap() const;  // ordinal 3402
#endif
};

class CDataExchange;

// CButton (afxwin.h): constructed inline (CWnd() + its vtable), destroyed by the import.
class CButton : public CWnd {
public:
#ifdef _MSC_VER
    // MFC42's own virtuals of CButton (afxwin.h; slots and ordinals from the exe's local CButton vtable)
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);           // +0xc0, ordinal 2575
#endif
    CButton() {}
    virtual ~CButton();  // ordinal 609
    BOOL Create(LPCSTR lpszCaption, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);  // ordinal 2078
    int GetCheck() const { return (int)::SendMessage(m_hWnd, BM_GETCHECK, 0, 0); }
    void SetCheck(int nCheck) { ::SendMessage(m_hWnd, BM_SETCHECK, nCheck, 0); }
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual struct CRuntimeClass* GetRuntimeClass() const;  // ordinal 3574
protected:
    virtual int OnChildNotify(unsigned int, unsigned int, long, long*);  // ordinal 4396
#endif
};

// CDialog (afxwin.h): the dialog members (+0x40..+0x5f) are not modelled.
class CDialog : public CWnd {  // 0x60 bytes
public:
#ifdef _MSC_VER
    // MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
    // compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    virtual int DoModal();                                             // +0xc0, ordinal 2514
    virtual BOOL OnInitDialog();                                       // +0xc4, ordinal 4710
    virtual void OnSetFont(CFont* pFont);                              // +0xc8, ordinal 4998
    virtual void OnOK();                                               // +0xcc, ordinal 4853
    virtual void OnCancel();                                           // +0xd0, ordinal 4376
    virtual void PreInitDialog();                                      // +0xd4, ordinal 5265
#endif
    BYTE m_dialogData[0x60 - 0x40];
    CDialog(UINT nIDTemplate, CWnd* pParentWnd = NULL);      // ordinal 324
    BOOL Create(UINT nIDTemplate, CWnd* pParentWnd = NULL);  // ordinal 2086
    virtual ~CDialog();                                      // ordinal 641
#ifndef _MSC_VER  // declared in the MFC42 layout block
    virtual int DoModal();                                   // ordinal 2514
#endif
#ifndef _MSC_VER  // declared in the MFC42 layout block
    virtual BOOL OnInitDialog();                             // vtable +0xc4, ordinal 4710
#endif
    static const AFX_MSGMAP messageMap;                      // data ordinal 4234
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual struct CRuntimeClass* GetRuntimeClass() const;  // ordinal 3597
    virtual int PreTranslateMessage(struct tagMSG*);  // ordinal 5280
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual int CheckAutoCenter();  // ordinal 1775
    virtual int OnCmdMsg(unsigned int, int, void*, struct AFX_CMDHANDLERINFO*);  // ordinal 4425
protected:
    virtual int SetOccDialogInfo(struct _AFX_OCC_DIALOG_INFO*);  // ordinal 6052
#endif
};
class CEdit : public CWnd {
public:
    CEdit() {}
    virtual ~CEdit();  // ordinal 656
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual struct CRuntimeClass* GetRuntimeClass() const;  // ordinal 3610
#endif
};

// CDialog / CPropertyPage (afxdlgs.h): the CDialog members (+0x40..+0x5f) and the page's
// PROPSHEETPAGE, caption and first-activation flag are not modelled.
class CPropertyPage : public CWnd {  // 0x90 bytes
public:
#ifdef _MSC_VER
    // MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
    // compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    // CPropertyPage derives from CDialog in MFC (from CWnd in this header): CDialog's virtuals first, at their slots
    virtual int DoModal();                                             // +0xc0, ordinal 2514
    virtual BOOL OnInitDialog();                                       // +0xc4, ordinal 4710
    virtual void OnSetFont(CFont* pFont);                              // +0xc8, ordinal 4998
    virtual void OnOK();                                               // +0xcc, ordinal 4854
    virtual void OnCancel();                                           // +0xd0, ordinal 4377
    virtual void PreInitDialog();                                      // +0xd4, ordinal 5265
    virtual BOOL OnApply();                                            // +0xd8, ordinal 4358
    virtual void OnReset();                                            // +0xdc, ordinal 4948
    virtual BOOL OnSetActive();                                        // +0xe0, ordinal 4976
    virtual BOOL OnKillActive();                                       // +0xe4, ordinal 4742
    virtual BOOL OnQueryCancel();                                      // +0xe8, ordinal 4905
    virtual LRESULT OnWizardBack();                                    // +0xec, ordinal 5160
    virtual LRESULT OnWizardNext();                                    // +0xf0, ordinal 5162
    virtual BOOL OnWizardFinish();                                     // +0xf4, ordinal 5161
#endif
    BYTE m_pageData[0x90 - 0x40];
    CPropertyPage();                                       // ordinal 491
    CPropertyPage(UINT nIDTemplate, UINT nIDCaption = 0);  // ordinal 489
    void Construct(UINT nIDTemplate, UINT nIDCaption = 0);  // ordinal 2038 (for pages constructed as members)
    virtual ~CPropertyPage();                              // ordinal 768
#ifndef _MSC_VER  // declared in the MFC42 layout block
    virtual BOOL OnInitDialog();                           // vtable +0xc4, CDialog::OnInitDialog ordinal 4710
#endif
#ifndef _MSC_VER  // declared in the MFC42 layout block
    virtual BOOL OnSetActive();                            // vtable +0xe0, ordinal 4976
#endif
#ifndef _MSC_VER  // declared in the MFC42 layout block
    virtual BOOL OnKillActive();                           // vtable +0xe4, ordinal 4742
#endif
    static const CRuntimeClass classCPropertyPage;         // data ordinal 1907
    static const AFX_MSGMAP messageMap;                    // data ordinal 4258
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
    // (An X's override belongs to MFC class X, which MFC puts between this class and CWnd.)
public:
    virtual int CheckAutoCenter();  // CDialog's, ordinal 1775
    virtual int OnCmdMsg(unsigned int, int, void*, struct AFX_CMDHANDLERINFO*);  // CDialog's, ordinal 4425
protected:
    virtual int OnNotify(unsigned int, long, long*);  // ordinal 4835
    virtual int PreTranslateMessage(struct tagMSG*);  // ordinal 5287
    virtual int SetOccDialogInfo(struct _AFX_OCC_DIALOG_INFO*);  // CDialog's, ordinal 6052
#endif
};

// Member controls (afxwin.h / afxcmn.h): constructed inline (CWnd() + their vtable), destroyed by the imports.
class CComboBox : public CWnd {
public:
#ifdef _MSC_VER
    // MFC42's own virtuals of CComboBox (afxwin.h; slots and ordinals from the exe's local CComboBox vtable)
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);           // +0xc0, ordinal 2578
    virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);  // +0xc4, ordinal 4218
    virtual int CompareItem(LPCOMPAREITEMSTRUCT lpCompareItemStruct);   // +0xc8, ordinal 2023
    virtual void DeleteItem(LPDELETEITEMSTRUCT lpDeleteItemStruct);     // +0xcc, ordinal 2411
#endif
    CComboBox() {}
    virtual ~CComboBox();  // ordinal 616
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
class CListBox : public CWnd {
public:
#ifdef _MSC_VER
    // MFC42's own virtuals of CListBox (afxwin.h; slots and ordinals from the exe's local CListBox vtable)
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);           // +0xc0, ordinal 2581
    virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);  // +0xc4, ordinal 4219
    virtual int CompareItem(LPCOMPAREITEMSTRUCT lpCompareItemStruct);   // +0xc8, ordinal 2024
    virtual void DeleteItem(LPDELETEITEMSTRUCT lpDeleteItemStruct);     // +0xcc, ordinal 2413
    virtual int VKeyToItem(UINT nKey, UINT nIndex);                     // +0xd0, ordinal 6366
    virtual int CharToItem(UINT nKey, UINT nIndex);                     // +0xd4, ordinal 1771
#endif
    CListBox() {}
    virtual ~CListBox();  // ordinal 692
};
// CCheckListBox (afxwin.h): constructed inline (CWnd() + its vtable); its destructor is CListBox's.
struct CRect;
class CCheckListBox : public CListBox {
public:
#ifdef _MSC_VER
    // MFC42's own virtuals of CCheckListBox (afxwin.h; slots and ordinals from the exe's local CCheckListBox vtable)
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);           // +0xc0, ordinal 2576
    virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);  // +0xc4, ordinal 4217
    virtual CRect OnGetCheckPosition(CRect rectItem, CRect rectCheckBox);// +0xd8, ordinal 4644
#endif
    CCheckListBox() {}
    void SetCheck(int nIndex, int nCheck);  // ordinal 5890
    int GetCheck(int nIndex);               // ordinal 2937
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual struct CRuntimeClass* GetRuntimeClass() const;  // ordinal 3577
protected:
    virtual const struct AFX_MSGMAP* GetMessageMap() const;  // ordinal 3352
    virtual int OnChildNotify(unsigned int, unsigned int, long, long*);  // ordinal 4397
#endif
};
class CStatic : public CWnd {
public:
    CStatic() {}
    virtual ~CStatic();  // ordinal 795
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
#ifdef _MSC_VER
    // MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
    // compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);          // +0xc0, ordinal 2582
#endif
    CListCtrl() {}
    virtual ~CListCtrl();  // ordinal 693
    HWND GetSafeHwnd() const { return this == NULL ? NULL : m_hWnd; }
    int InsertColumn(int nCol, LPCSTR lpszColumnHeading, int nFormat = LVCFMT_LEFT, int nWidth = -1,
                     int nSubItem = -1);  // ordinal 3996
    int InsertItem(UINT nMask, int nItem, LPCSTR lpszItem, UINT nState, UINT nStateMask, int nImage,
                   LPARAM lParam);  // ordinal 3998
    BOOL SetItemText(int nItem, int nSubItem, LPCSTR lpszText);  // ordinal 6907
    BOOL SetItem(int nItem, int nSubItem, UINT nMask, LPCSTR lpszItem, int nImage, UINT nState, UINT nStateMask,
                 LPARAM lParam);                                // ordinal 6007
    BOOL SetItemState(int nItem, UINT nState, UINT nMask);      // ordinal 6905
    DWORD GetItemData(int nItem) const;                         // ordinal 3286
    int HitTest(POINT pt, UINT* pFlags = NULL) const;           // ordinal 3910 (CPoint in MFC)
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual struct CRuntimeClass* GetRuntimeClass() const;  // ordinal 3640
protected:
    virtual const struct AFX_MSGMAP* GetMessageMap() const;  // ordinal 3370
    virtual int OnChildNotify(unsigned int, unsigned int, long, long*);  // ordinal 4402
#endif
};

// CPtrArray (afxcoll.h): only the members the kits read inline are modelled (0x14 bytes in the binary).
class CPtrArray : public CObject {
public:
    void** m_pData;  // +0x04
    int m_nSize;     // +0x08
    int m_nMaxSize;  // +0x0c
    int m_nGrowBy;   // +0x10
    CPtrArray() : m_pData(NULL), m_nSize(0), m_nMaxSize(0), m_nGrowBy(0) {}
    void* GetAt(int nIndex) const { return m_pData[nIndex]; }
};

// CPropertySheet (afxdlgs.h): PROPSHEETHEADER m_psh (+0x40, 0x28 bytes) and the page array (+0x68) are laid out;
// the caption, parent and flags after them are not modelled.
class CPropertyPage;
class CPropertySheet : public CWnd {  // 0x8c bytes
public:
#ifdef _MSC_VER
    // MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
    // compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    virtual int DoModal();                                             // +0xc0, ordinal 2528
    virtual void BuildPropPageArray();                                 // +0xc4, ordinal 1690
    virtual BOOL OnInitDialog();                                       // +0xc8, ordinal 4715
#endif
    BYTE m_psh[0x28];      // +0x40 PROPSHEETHEADER
    CPtrArray m_pages;     // +0x68 (m_pData at +0x6c)
    BYTE m_sheetData[0x8c - 0x7c];
    int GetPageCount() const;                 // ordinal 3475
    BOOL SetActivePage(int nPage);            // ordinal 5849
    CPropertyPage* GetPage(int nPage) const { return (CPropertyPage*)m_pages.GetAt(nPage); }  // inline in MFC
    CPropertySheet(LPCSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);  // ordinal 497
    virtual ~CPropertySheet();                                                          // ordinal 771
    BOOL Create(CWnd* pParentWnd = NULL, DWORD dwStyle = (DWORD)-1, DWORD dwExStyle = 0);  // ordinal 2109
#ifndef _MSC_VER  // declared in the MFC42 layout block
    virtual BOOL OnInitDialog();         // ordinal 4715
#endif
    void EnableStackedTabs(BOOL bStacked);  // ordinal 2637
    int GetActiveIndex() const;          // ordinal 2881
    void AddPage(CPropertyPage* pPage);  // ordinal 1008
    static const CRuntimeClass classCPropertySheet;  // data ordinal 1908
    static const AFX_MSGMAP messageMap;  // ordinal 4259
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual int ContinueModal();  // ordinal 2054
    virtual int OnCmdMsg(unsigned int, int, void*, struct AFX_CMDHANDLERINFO*);  // ordinal 4431
    virtual int OnCommand(unsigned int, long);  // ordinal 4439
    virtual int PreTranslateMessage(struct tagMSG*);  // ordinal 5288
#endif
};

class CWinThread : public CCmdTarget {
public:
#ifdef _MSC_VER
    // MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
    // compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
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
    CWnd* m_pMainWnd;  // +0x20
#ifndef _MSC_VER  // declared in the MFC42 layout block
    virtual CWnd* GetMainWnd();  // vtable +0x7c, ordinal 3346
#endif
};
CWinThread* __stdcall AfxGetThread();  // ordinal 1175

// HTML Help (htmlhelp.h / htmlhelp.lib, statically linked: 0x00408c50)
#ifndef HH_DISPLAY_TOPIC
#define HH_DISPLAY_TOPIC 0x0000
// C linkage, as the Windows library that provides it exports it (htmlhelp.lib, ddraw.lib or dsound.lib).
extern "C" HWND __stdcall HtmlHelpA(HWND hwndCaller, LPCSTR pszFile, UINT uCommand, DWORD_PTR dwData);  // 0x00408c50 (htmlhelp.lib)
#endif

#ifndef KIT_FAKE_WIN
#include <commctrl.h>
#else
#define PSM_GETTABCONTROL 0x0474
#define TCM_SETIMAGELIST 0x1303
#define TCM_SETITEM 0x1306
#define TCIF_IMAGE 0x0002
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

class CMenu : public CObject {  // vtable Hatchery.exe ChroniclesKit.exe 0x004087d0
public:
#ifdef _MSC_VER
    // MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
    // compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);          // +0x14, ordinal 2584
    virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct); // +0x18, ordinal 4220
#endif
    HMENU m_hMenu;  // +0x04
    CMenu() : m_hMenu(NULL) {}
    virtual ~CMenu() { DestroyMenu(); }
    BOOL Attach(HMENU hMenu);  // ordinal 1644
    HMENU Detach();            // ordinal 2455
    BOOL DestroyMenu();        // ordinal 2438
    HMENU GetSafeHmenu() const { return this == NULL ? NULL : m_hMenu; }
    BOOL LoadMenu(UINT nIDResource)
    {
        return Attach(::LoadMenu(AfxFindResourceHandle(MAKEINTRESOURCE(nIDResource), RT_MENU), MAKEINTRESOURCE(nIDResource)));
    }
};
inline BOOL CWnd::SetMenu(CMenu* pMenu) { return ::SetMenu(m_hWnd, pMenu->GetSafeHmenu()); }

class CWinApp : public CWinThread {  // remaining CWinThread / CWinApp members up to +0xc4, not modelled
public:
#ifdef _MSC_VER
    // MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
    // compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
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
    virtual void WinHelp(DWORD dwData, UINT nCmd);                     // +0xa0, ordinal 6375
#endif
    BYTE m_winAppData[0xc4 - 0x24];
    CWinApp(LPCSTR lpszAppName = NULL);  // ordinal 561
    virtual ~CWinApp();                  // ordinal 815
#ifndef _MSC_VER  // declared in the MFC42 layout block
    virtual int ExitInstance();          // ordinal 2725
#endif
    BOOL Enable3dControls();             // ordinal 2621
    BOOL RunEmbedded();                  // ordinal 5717
    BOOL RunAutomated();                 // ordinal 5716
    void OnHelpFinder();                 // ordinal 4675
#ifndef _MSC_VER  // declared in the MFC42 layout block
    virtual void WinHelp(DWORD dwData, UINT nCmd);  // vtable +0xa0
#endif
    void OnHelp();                       // ordinal 4673
    HICON LoadIcon(UINT nIDResource) const
    {
        return ::LoadIcon(AfxFindResourceHandle(MAKEINTRESOURCE(nIDResource), RT_GROUP_ICON), MAKEINTRESOURCE(nIDResource));
    }
    static const AFX_MSGMAP messageMap;  // data ordinal 4274
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual struct CRuntimeClass* GetRuntimeClass() const;  // ordinal 3738
    virtual long ProcessWndProcException(class CException*, const struct tagMSG*);  // ordinal 5302
#endif
};

struct AFX_MODULE_STATE {
    BOOL m_bDLL;                  // +0x00
    CWinApp* m_pCurrentWinApp;    // +0x04
};
AFX_MODULE_STATE* __stdcall AfxGetModuleState();  // ordinal 1168
inline CWinApp* AfxGetApp() { return AfxGetModuleState()->m_pCurrentWinApp; }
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
    void __cdecl Format(LPCSTR lpszFormat, ...);  // ordinal 2818
    const CString& operator+=(LPCSTR lpsz);       // ordinal 941
    const CString& operator+=(char ch);           // ordinal 940
    const CString& operator+=(const CString& s);  // ordinal 939
    CString Right(int nCount) const;              // ordinal 5710
    void Empty();                                 // ordinal 2614
    void TrimRight();                             // ordinal 6283
    int GetLength() const;                        // afx.inl inline (GetData()->nDataLength); out-of-line here like IsEmpty
    BOOL IsEmpty() const;                         // afx.inl inline (GetData()->nDataLength == 0); declared here so the
                                                  // native tests can supply it
    operator LPCSTR() const { return m_pchData; }
};

CString __stdcall operator+(const CString& string, LPCSTR lpsz);  // ordinal 924
CString __stdcall operator+(const CString& string1, const CString& string2);  // ordinal 922
CArchive& __stdcall operator<<(CArchive& ar, const CString& string);  // ordinal 882
CArchive& __stdcall operator>>(CArchive& ar, CString& string);  // ordinal 879
CString __stdcall operator+(const CString& string1, LPCSTR lpsz);       // ordinal 924        // ordinal 879
CArchive& __stdcall operator<<(CArchive& ar, CTime time);             // ordinal 887
CArchive& __stdcall operator>>(CArchive& ar, CTime& rtime);           // ordinal 880
void __stdcall AfxClassInit(CRuntimeClass* pNewClass);                // ordinal 6571 (AFX_CLASSINIT)
struct AFX_CLASSINIT {  // IMPLEMENT_SERIAL registers the class from a static object's constructor
    AFX_CLASSINIT(CRuntimeClass* pNewClass) { AfxClassInit(pNewClass); }
};

struct CPoint : public tagPOINT {};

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
int __stdcall AfxMessageBox(LPCSTR lpszText, UINT nType, UINT nIDHelp);  // ordinal 1200

class COleObjectFactory : public CCmdTarget {
public:
    BYTE m_factoryData[0x30];  // m_pNextFactory, m_dwRegister, m_clsid, ... (not modelled)
    COleObjectFactory(REFCLSID clsid, CRuntimeClass* pRuntimeClass, BOOL bMultiInstance, LPCSTR lpszProgID);  // ordinal 446
    virtual ~COleObjectFactory();  // ordinal 743
    static BOOL __stdcall RegisterAll();                  // ordinal 5500
    static void __stdcall UpdateRegistryAll(BOOL bRegister);  // ordinal 6354
};

#ifdef _MSC_VER
// MSVC-ABI builds (the XP trace replay) run against the real MFC42, which has no export for these
// MFC 4.2 inlines that this header declares out of line (the native tests supply them): the bodies of afx.inl, afxwin1.inl, afxwin2.inl and afxcmn.inl (their ASSERTs are empty in the release build).
inline BOOL CString::IsEmpty() const { return ((const int*)m_pchData)[-2] == 0; }  // afx.inl
#endif
