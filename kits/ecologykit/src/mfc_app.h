// MFC 4.2 (MFC42.DLL, _AFXDLL) application-framework subset used by EcologyKit.exe (the same shared header as in the
// other kit programs): CCmdTarget,
// CWnd, CWinApp, runtime-class and message/dispatch/interface map records, OLE automation glue.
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
    // F4 (kits): MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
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
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    virtual void OnFinalRelease();   // ordinal 4622
#endif
    static const CRuntimeClass classCCmdTarget;  // data ordinal 1799
    static const AFX_MSGMAP messageMap;          // data ordinal 4226
    static const AFX_DISPMAP dispatchMap;        // data ordinal 2486
    static const AFX_INTERFACEMAP interfaceMap;  // data ordinal 4003
};

struct CPoint : public tagPOINT {};  // afxwin.h (only the POINT is used)
class CRgn;
class CImageList;
class CScrollBar;
struct tagSCROLLINFO;

class CMenu;
class CWnd : public CCmdTarget {
public:
#ifdef _MSC_VER
    // F4 (kits): MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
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
    void OnTimer(UINT nIDEvent) { Default(); }  // afxwin2.inl: WM_TIMER default
    void OnSize(UINT nType, int cx, int cy) { Default(); }        // afxwin2.inl: WM_SIZE default
    void OnShowWindow(BOOL bShow, UINT nStatus) { Default(); }    // afxwin2.inl: WM_SHOWWINDOW default
    int OnCreate(LPCREATESTRUCT lpCreateStruct) { return (int)Default(); }  // afxwin2.inl: WM_CREATE default
    void OnClose() { Default(); }                                         // afxwin2.inl: WM_CLOSE default
    void OnLButtonUp(UINT nFlags, CPoint point) { Default(); }            // afxwin2.inl: WM_LBUTTONUP default
    void OnMouseMove(UINT nFlags, CPoint point) { Default(); }            // afxwin2.inl: WM_MOUSEMOVE default
    HWND GetSafeHwnd() const { return this == NULL ? NULL : m_hWnd; }      // afxwin2.inl
    // afxwin2.inl inlines (one Win32 call each); declared here, the native behavior tests supply them
    CWnd* GetParent() const;                                       // CWnd::FromHandle(:GetParent(m_hWnd))
    void ScreenToClient(POINT* lpPoint) const;                     // ::ScreenToClient(m_hWnd, lpPoint)
    UINT SetTimer(UINT nIDEvent, UINT nElapse, void (__stdcall* lpfnTimer)(HWND, UINT, UINT, DWORD));  // ::SetTimer
    BOOL KillTimer(int nIDEvent);                                  // ::KillTimer(m_hWnd, nIDEvent)
    CWnd* ChildWindowFromPoint(POINT point) const;                 // FromHandle(:ChildWindowFromPoint(m_hWnd, point))
    BOOL RedrawWindow(const RECT* lpRectUpdate, CRgn* prgnUpdate, UINT flags);  // ::RedrawWindow(m_hWnd, ...)
    void MoveWindow(int x, int y, int nWidth, int nHeight, BOOL bRepaint = TRUE);  // ordinal 4299
    void GetWindowText(CString& rString) const;   // ordinal 3874
    BOOL EnableWindow(BOOL bEnable = TRUE);       // ordinal 2642
    BOOL UpdateData(BOOL bSaveAndValidate = TRUE);  // ordinal 6334 (EcologyKit: CAdvancedDialog)
    void CheckDlgButton(int nIDButton, UINT nCheck);  // ordinal 1779 (EcologyKit: CWeatherPage)
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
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
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    BOOL Create(LPCSTR lpszClassName, LPCSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd,
                UINT nID, CCreateContext* pContext = NULL);  // ordinal 2124 (virtual in MFC; not overridden here)
#endif
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    virtual BOOL DestroyWindow();        // vtable +0x60, ordinal 2446
#endif
    void OnDestroy();                    // ordinal 6453
    BOOL CreateEx(DWORD dwExStyle, LPCSTR lpszClassName, LPCSTR lpszWindowName, DWORD dwStyle,
                  const RECT& rect, CWnd* pParentWnd, UINT nID, LPVOID lpParam = NULL);  // ordinal 6442
    static const AFX_MSGMAP messageMap;  // data ordinal 4275
    // (CGrapher): virtual in MFC, overridden by CGrapher (its overrides only forward); modelled direct here
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    BOOL PreTranslateMessage(MSG* pMsg);                                              // vtable +0x98, ordinal 5290
#endif
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    BOOL OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);  // vtable +0xb0, ordinal 4407
#endif
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    void PreSubclassWindow();                                                         // vtable +0x58, ordinal 5277
#endif
    // afxwin2.inl message defaults (Default())
    void OnLButtonDown(UINT nFlags, CPoint point) { Default(); }      // WM_LBUTTONDOWN
    void OnLButtonDblClk(UINT nFlags, CPoint point) { Default(); }    // WM_LBUTTONDBLCLK
    void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) { Default(); }  // WM_KEYDOWN
    void OnCaptureChanged(CWnd* pWnd) { Default(); }                  // WM_CAPTURECHANGED
    // OwnerKit (CPhotoWnd)
    BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) { return (BOOL)Default(); }  // afxwin2.inl: WM_SETCURSOR default
    CWnd* SetCapture();                                            // CWnd::FromHandle(:SetCapture(m_hWnd)) (afxwin2.inl)
    // (COrganList, CPhysicalPage)
    void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags) { Default(); }    // WM_KEYUP
    void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) { Default(); }     // WM_CHAR
    void OnSetFocus(CWnd* pOldWnd) { Default(); }                         // WM_SETFOCUS
    void OnKillFocus(CWnd* pNewWnd) { Default(); }                        // WM_KILLFOCUS
    void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);     // ordinal 5148
    CWnd* SetFocus();                                                     // ordinal 5981
    int GetDlgCtrlID() const;                                             // ordinal 3089
    int SetScrollPos(int nBar, int nPos, BOOL bRedraw = TRUE);            // ordinal 6129
    BOOL SetScrollInfo(int nBar, tagSCROLLINFO* lpScrollInfo, BOOL bRedraw = TRUE);  // ordinal 6128
    // afxwin2.inl inlines (one Win32 call each); declared here, the native behavior tests supply them
    void InvalidateRect(const RECT* lpRect, BOOL bErase = TRUE);   // ::InvalidateRect(m_hWnd, lpRect, bErase)
    void UpdateWindow();                                           // ::UpdateWindow(m_hWnd)
    BOOL PostMessage(UINT message, WPARAM wParam = 0, LPARAM lParam = 0);  // ::PostMessage(m_hWnd, ...)
    CDC* GetDC();                                                  // CDC::FromHandle(:GetDC(m_hWnd))
    int ReleaseDC(CDC* pDC);                                       // ::ReleaseDC(m_hWnd, pDC->m_hDC)
    // (CTipWnd, CNewFitnessPage)
    void ClientToScreen(POINT* lpPoint) const;                     // ::ClientToScreen(m_hWnd, lpPoint) (afxwin2.inl)
    BOOL CreateEx(DWORD dwExStyle, LPCSTR lpszClassName, LPCSTR lpszWindowName, DWORD dwStyle, int x, int y,
                  int nWidth, int nHeight, HWND hWndParent, HMENU nIDorHMenu, LPVOID lpParam = NULL);  // ordinal 2152
    static const CWnd wndTop;                                      // data ordinal 6379
    static const CRuntimeClass classCWnd;  // data ordinal 1949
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

// CScrollBar (afxwin.h, ): only its CWnd base is used (CSyringePage::OnVScroll asks the control id).
class CScrollBar : public CWnd {
public:
    CScrollBar() {}
};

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
    // F4 (kits): MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
    // compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    virtual int DoModal();                                             // +0xc0, ordinal 2514
    virtual BOOL OnInitDialog();                                       // +0xc4, ordinal 4710
    virtual void OnSetFont(CFont* pFont);                              // +0xc8, ordinal 4998
    virtual void OnOK();                                               // +0xcc, ordinal 4853
    virtual void OnCancel();                                           // +0xd0, ordinal 4376
    virtual void PreInitDialog();                                      // +0xd4, ordinal 5265
#endif
    BYTE m_dialogData[0x60 - 0x40];
    CDialog();                                               // ordinal 326 (modeless dialogs, Create)
    CDialog(UINT nIDTemplate, CWnd* pParentWnd = NULL);      // ordinal 324
    BOOL Create(UINT nIDTemplate, CWnd* pParentWnd = NULL);  // ordinal 2086
    virtual ~CDialog();                                      // ordinal 641
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    virtual int DoModal();                                   // ordinal 2514
#endif
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    virtual BOOL OnInitDialog();                             // vtable +0xc4, ordinal 4710
#endif
    static const AFX_MSGMAP messageMap;                      // data ordinal 4234
    // (CNameDialog): virtual in MFC (vtable +0xcc / +0xd0), called direct by the overrides; modelled direct
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    void OnOK();                                             // ordinal 4853
#endif
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    void OnCancel();                                         // ordinal 4376
#endif
};
class CEdit : public CWnd {
public:
    CEdit() {}
    virtual ~CEdit();  // ordinal 656
    // afxwin2.inl: EM_SETSEL, then EM_SCROLLCARET unless bNoScroll
    void SetSel(int nStartChar, int nEndChar, BOOL bNoScroll = FALSE)
    {
        ::SendMessage(m_hWnd, EM_SETSEL, nStartChar, nEndChar);
        if (!bNoScroll)
            ::SendMessage(m_hWnd, EM_SCROLLCARET, 0, 0);
    }
};

// CDialog / CPropertyPage (afxdlgs.h): the CDialog members (+0x40..+0x5f) and the page's
// PROPSHEETPAGE, caption and first-activation flag are not modelled.
class CPropertyPage : public CWnd {  // 0x90 bytes
public:
#ifdef _MSC_VER
    // F4 (kits): MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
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
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    virtual BOOL OnInitDialog();                           // vtable +0xc4, CDialog::OnInitDialog ordinal 4710
#endif
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    virtual BOOL OnSetActive();                            // vtable +0xe0, ordinal 4976
#endif
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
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
    // afxwin2.inl inlines (:SendMessage CB_RESETCONTENT / CB_INSERTSTRING / CB_GETCURSEL); the native tests supply them
    void ResetContent();
    int InsertString(int nIndex, LPCSTR lpszString);
    int GetCurSel() const;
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
    // afxwin2.inl inlines (:SendMessage LB_INSERTSTRING / LB_SETCURSEL / LB_GETCURSEL); the native tests supply them
    int InsertString(int nIndex, LPCSTR lpszItem);
    int SetCurSel(int nSelect);
    int GetCurSel() const;
    int SetSel(int nIndex, BOOL bSelect = TRUE) { return (int)::SendMessage(m_hWnd, LB_SETSEL, bSelect, nIndex); }  // afxwin2.inl
    // afxwin2.inl inlines (:SendMessage LB_SETITEMDATA / LB_GETITEMDATA; EcologyKit); the native tests supply them
    int SetItemData(int nIndex, DWORD dwItemData);
    DWORD GetItemData(int nIndex) const;
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual struct CRuntimeClass* GetRuntimeClass() const;  // ordinal 3639
protected:
    virtual int OnChildNotify(unsigned int, unsigned int, long, long*);  // ordinal 4401
#endif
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
};
class CStatic : public CWnd {
public:
    CStatic() {}
    virtual ~CStatic();  // ordinal 795
    HBITMAP SetBitmap(HBITMAP hBitmap) { return (HBITMAP)::SendMessage(m_hWnd, STM_SETIMAGE, IMAGE_BITMAP, (LPARAM)hBitmap); }  // afxwin2.inl
    HICON SetIcon(HICON hIcon) { return (HICON)::SendMessage(m_hWnd, STM_SETICON, (WPARAM)hIcon, 0L); }  // afxwin2.inl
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
#ifndef KIT_FAKE_WIN
#include <commctrl.h>
#else
#ifndef LVIF_STATE
struct LVITEM {  // commctrl.h LVITEMA (0x28 bytes on Win32)
    UINT mask;
    int iItem;
    int iSubItem;
    UINT state;
    UINT stateMask;
    LPSTR pszText;
    int cchTextMax;
    int iImage;
    LPARAM lParam;
    int iIndent;
};
#endif
#endif
#ifndef LVM_SETEXTENDEDLISTVIEWSTYLE  // commctrl.h
#define LVM_SETEXTENDEDLISTVIEWSTYLE 0x1036
#define LVM_GETEXTENDEDLISTVIEWSTYLE 0x1037
#define LVS_EX_HEADERDRAGDROP 0x10
#define LVS_EX_FULLROWSELECT 0x20
#define LVIF_TEXT 0x0001
#define LVCFMT_LEFT 0x0000
#endif
// CSliderCtrl (afxcmn.h, ): constructed inline (CWnd() + its vtable), destroyed by the import; the position and
// tick wrappers are afxcmn.inl inlines.
class CSliderCtrl : public CWnd {
public:
    CSliderCtrl() {}
    virtual ~CSliderCtrl();  // ordinal 790
    void SetRange(int nMin, int nMax, BOOL bRedraw = FALSE);  // ordinal 6111
    int GetPos() const { return (int)::SendMessage(m_hWnd, TBM_GETPOS, 0, 0); }
    void SetPos(int nPos) { ::SendMessage(m_hWnd, TBM_SETPOS, TRUE, nPos); }
    BOOL SetTicFreq(int nFreq) { return (BOOL)::SendMessage(m_hWnd, TBM_SETTICFREQ, nFreq, 0); }
};
class CListCtrl : public CWnd {
public:
#ifdef _MSC_VER
    // F4 (kits): MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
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
    CString GetItemText(int nItem, int nSubItem) const;         // ordinal 3301
    // afxcmn.inl inlines (:SendMessage LVM_FINDITEM / LVM_DELETEITEM; EcologyKit); the native tests supply them
    int FindItem(LVFINDINFO* pFindInfo, int nStart = -1) const;
    BOOL DeleteItem(int nItem);
    // afxcmn.inl inlines (:SendMessage LVM_GETITEMCOUNT / LVM_GETITEM / LVM_SETITEM / LVM_INSERTITEM /
    // LVM_DELETEALLITEMS / LVM_SETITEMCOUNT / LVM_ENSUREVISIBLE / LVM_SETIMAGELIST); the native tests supply them
    int GetItemCount() const;
    BOOL GetItem(LVITEM* pItem) const;
    BOOL SetItem(const LVITEM* pItem);
    int InsertItem(const LVITEM* pItem);
    BOOL DeleteAllItems();
    void SetItemCount(int nItems);
    BOOL EnsureVisible(int nItem, BOOL bPartialOK);
    CImageList* SetImageList(CImageList* pImageList, int nImageListType);  // CImageList::FromHandle of the old list
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual struct CRuntimeClass* GetRuntimeClass() const;  // ordinal 3640
protected:
    virtual const struct AFX_MSGMAP* GetMessageMap() const;  // ordinal 3370
    virtual int OnChildNotify(unsigned int, unsigned int, long, long*);  // ordinal 4402
#endif
};

#ifndef TVI_ROOT  // commctrl.h (the fake windows.h of the native tests declares its own)
#include <commctrl.h>
#endif
// CTreeCtrl (afxcmn.h): constructed inline (CWnd() + its vtable), destroyed by the import. The short InsertItem
// overloads and the TVM_ wrappers are afxcmn.inl inlines.
class CTreeCtrl : public CWnd {
public:
    CTreeCtrl() {}
    virtual ~CTreeCtrl();  // ordinal 810
    HTREEITEM InsertItem(UINT nMask, LPCSTR lpszItem, int nImage, int nSelectedImage, UINT nState, UINT nStateMask,
                         LPARAM lParam, HTREEITEM hParent, HTREEITEM hInsertAfter);  // ordinal 4000
    HTREEITEM InsertItem(LPCSTR lpszItem, int nImage, int nSelectedImage, HTREEITEM hParent = TVI_ROOT,
                         HTREEITEM hInsertAfter = TVI_LAST)
    {
        return InsertItem(TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE, lpszItem, nImage, nSelectedImage, 0, 0, 0, hParent,
                          hInsertAfter);
    }
    HTREEITEM InsertItem(LPCSTR lpszItem, HTREEITEM hParent = TVI_ROOT, HTREEITEM hInsertAfter = TVI_LAST)
    {
        return InsertItem(TVIF_TEXT, lpszItem, 0, 0, 0, 0, 0, hParent, hInsertAfter);
    }
    BOOL ItemHasChildren(HTREEITEM hItem) const;  // ordinal 4125
    BOOL DeleteAllItems() { return (BOOL)::SendMessage(m_hWnd, TVM_DELETEITEM, 0, (LPARAM)TVI_ROOT); }
    HTREEITEM GetNextItem(HTREEITEM hItem, UINT nCode) const
    {
        return (HTREEITEM)::SendMessage(m_hWnd, TVM_GETNEXTITEM, nCode, (LPARAM)hItem);
    }
    HTREEITEM GetRootItem() const { return GetNextItem(NULL, TVGN_ROOT); }
    HTREEITEM GetChildItem(HTREEITEM hItem) const { return GetNextItem(hItem, TVGN_CHILD); }
    HTREEITEM GetNextSiblingItem(HTREEITEM hItem) const { return GetNextItem(hItem, TVGN_NEXT); }
    BOOL Expand(HTREEITEM hItem, UINT nCode) { return (BOOL)::SendMessage(m_hWnd, TVM_EXPAND, nCode, (LPARAM)hItem); }
    inline CImageList* SetImageList(CImageList* pImageList, int nImageListType);  // defined after CImageList
    // OwnerKit (CFamilyPage)
    DWORD GetItemData(HTREEITEM hItem) const;  // ordinal 3287
    BOOL SetItem(HTREEITEM hItem, UINT nMask, LPCSTR lpszItem, int nImage, int nSelectedImage, UINT nState,
                 UINT nStateMask, LPARAM lParam);  // ordinal 6008
    BOOL SetItem(TVITEM* pItem) { return (BOOL)::SendMessage(m_hWnd, TVM_SETITEM, 0, (LPARAM)pItem); }
    HTREEITEM InsertItem(LPTVINSERTSTRUCT lpInsertStruct)
    {
        return (HTREEITEM)::SendMessage(m_hWnd, TVM_INSERTITEM, 0, (LPARAM)lpInsertStruct);
    }
    HTREEITEM GetParentItem(HTREEITEM hItem) const { return GetNextItem(hItem, TVGN_PARENT); }
    BOOL DeleteItem(HTREEITEM hItem) { return (BOOL)::SendMessage(m_hWnd, TVM_DELETEITEM, 0, (LPARAM)hItem); }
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
    // F4 (kits): MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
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
    BOOL SetActivePage(CPropertyPage* pPage); // ordinal 5850
    CPropertyPage* GetPage(int nPage) const { return (CPropertyPage*)m_pages.GetAt(nPage); }  // inline in MFC
    CPropertySheet(LPCSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);  // ordinal 497
    virtual ~CPropertySheet();                                                          // ordinal 771
    BOOL Create(CWnd* pParentWnd = NULL, DWORD dwStyle = (DWORD)-1, DWORD dwExStyle = 0);  // ordinal 2109
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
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
    // F4 (kits): MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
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
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    virtual CWnd* GetMainWnd();  // vtable +0x7c, ordinal 3346
#endif
};
CWinThread* __stdcall AfxGetThread();  // ordinal 1175

// HTML Help (htmlhelp.h / htmlhelp.lib, statically linked: 0x00408c50)
#ifndef HH_DISPLAY_TOPIC
#define HH_DISPLAY_TOPIC 0x0000
// C linkage, as the Windows library that provides it exports it (htmlhelp.lib, ddraw.lib or dsound.lib).
extern "C" HWND __stdcall HtmlHelpA(HWND hwndCaller, LPCSTR pszFile, UINT uCommand, DWORD_PTR dwData);  // 0x0040aa00 (htmlhelp.lib)
#endif

#ifndef KIT_FAKE_WIN
#include <commctrl.h>
#else
#define PSM_GETTABCONTROL 0x0474
#define TCM_SETIMAGELIST 0x1303
#define TCM_SETITEM 0x1306
#define TCIF_IMAGE 0x0002
#define ILC_MASK 0x0001
#define ILC_COLOR24 0x0018
#endif
// CImageList (afxwin.h): the vtable pointer and the HIMAGELIST are modelled (8 bytes).
class CImageList : public CObject {
public:
    HIMAGELIST m_hImageList;  // +0x04
    CImageList();             // ordinal 384
    virtual ~CImageList();    // ordinal 686
    BOOL Create(int cx, int cy, UINT nFlags, int nInitial, int nGrow);  // ordinal 2096
    BOOL Create(UINT nBitmapID, int cx, int nGrow, COLORREF crMask);    // ordinal 2097
    // afxcmn.inl inlines (ImageList_DragMove / ImageList_EndDrag / ImageList_DragLeave / ImageList_DragShowNolock);
    // the native tests supply them
    static BOOL __stdcall DragMove(CPoint pt);
    static void __stdcall EndDrag();
    static BOOL __stdcall DragLeave(CWnd* pWndLock);
    static BOOL __stdcall DragShowNolock(BOOL bShow);
    HIMAGELIST GetSafeHandle() const { return this == NULL ? NULL : m_hImageList; }
    // afxcmn.inl inline (ImageList_Draw(m_hImageList, nImage, pDC->GetSafeHdc(), pt.x, pt.y, nStyle)); the native
    // tests supply it
    BOOL Draw(CDC* pDC, int nImage, POINT pt, UINT nStyle);
    static CImageList* __stdcall FromHandle(HIMAGELIST hImageList);  // ordinal 2862
    int Add(CBitmap* pbmImage, COLORREF crMask)  // afxcmn.inl
    {
        return ImageList_AddMasked(m_hImageList, (HBITMAP)pbmImage->GetSafeHandle(), crMask);
    }
};
inline CImageList* CTreeCtrl::SetImageList(CImageList* pImageList, int nImageListType)  // afxcmn.inl
{
    return CImageList::FromHandle(
        (HIMAGELIST)::SendMessage(m_hWnd, TVM_SETIMAGELIST, (UINT)nImageListType, (LPARAM)pImageList->GetSafeHandle()));
}
inline BOOL CBitmap::LoadBitmap(UINT nIDResource)  // afxwin1.inl
{
    return Attach(::LoadBitmap(AfxFindResourceHandle(MAKEINTRESOURCE(nIDResource), RT_BITMAP), MAKEINTRESOURCE(nIDResource)));
}

class CMenu : public CObject {  // vtable Hatchery.exe ChroniclesKit.exe 0x004087d0
public:
#ifdef _MSC_VER
    // F4 (kits): MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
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
    // F4 (kits): MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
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
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    virtual int ExitInstance();          // ordinal 2725
#endif
    BOOL Enable3dControls();             // ordinal 2621
    BOOL RunEmbedded();                  // ordinal 5717
    BOOL RunAutomated();                 // ordinal 5716
    void OnHelpFinder();                 // ordinal 4675
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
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
    BOOL m_bDLL;                          // +0x00
    CWinApp* m_pCurrentWinApp;            // +0x04
    HINSTANCE m_hCurrentInstanceHandle;   // +0x08
    HINSTANCE m_hCurrentResourceHandle;   // +0x0c
};
AFX_MODULE_STATE* __stdcall AfxGetModuleState();  // ordinal 1168
inline CWinApp* AfxGetApp() { return AfxGetModuleState()->m_pCurrentWinApp; }
inline HINSTANCE AfxGetInstanceHandle() { return AfxGetModuleState()->m_hCurrentInstanceHandle; }
inline HINSTANCE AfxGetResourceHandle() { return AfxGetModuleState()->m_hCurrentResourceHandle; }  // afxwin1.inl
void __stdcall AfxOleLockApp();    // ordinal 1206
void __stdcall AfxOleUnlockApp();  // ordinal 1223

// MFC CString: one pointer to the character data (CStringData header precedes it).
class CString {
public:
    LPSTR m_pchData;
    CString();                                  // ordinal 540
    CString(LPCSTR lpsz);                       // ordinal 537
    CString(const CString& s);                  // ordinal 535
    CString(const unsigned char* lpsz) { Init(); *this = (LPCSTR)lpsz; }  // afx.inl (Medicine::Load)
    void Init();                                // afx.inl: the empty string's data (AfxGetEmptyString, ordinal 1158)
    ~CString();                                 // ordinal 800
    const CString& operator=(const CString& s); // ordinal 858
    const CString& operator=(LPCSTR lpsz);      // ordinal 860
    BOOL LoadString(UINT nID);                  // ordinal 4160 (LoadStringA)
    int Find(char ch) const;                    // ordinal 2763 (OwnerKit: CNameEdit::OnChar)
    void __cdecl Format(LPCSTR lpszFormat, ...);  // ordinal 2818
    void __cdecl Format(UINT nFormatID, ...);     // ordinal 2817 (format string from the string table)
    const CString& operator+=(LPCSTR lpsz);       // ordinal 941
    const CString& operator+=(char ch);           // ordinal 940
    const CString& operator+=(const CString& s);  // ordinal 939
    CString Right(int nCount) const;              // ordinal 5710
    CString Left(int nCount) const;               // ordinal 4129 (OwnerKit: COwnerPage::CleanField)
    int FindOneOf(LPCSTR lpszCharSet) const;      // ordinal 2784 (OwnerKit)
    void SetAt(int nIndex, char ch);              // ordinal 5856 (OwnerKit)
    CString SpanExcluding(LPCSTR lpszCharSet) const;  // ordinal 6222
    LPSTR GetBuffer(int nMinBufLength);           // ordinal 2915
    void ReleaseBuffer(int nNewLength = -1);      // ordinal 5572
    LPSTR LockBuffer();                           // ordinal 4171 (OwnerKit: CFamilyPage's tree items)
    void UnlockBuffer();                          // ordinal 6311 (OwnerKit)
    void Empty();                                 // ordinal 2614
    void TrimRight();                             // ordinal 6283
    int GetLength() const;                        // afx.inl inline (GetData()->nDataLength); out-of-line here like IsEmpty
    BOOL IsEmpty() const;                         // afx.inl inline (GetData()->nDataLength == 0); declared here so the
                                                  // native tests can supply it
    operator LPCSTR() const { return m_pchData; }
    int Compare(LPCSTR lpsz) const { return strcmp(m_pchData, lpsz); }  // afx.inl
};
inline BOOL CDC::TextOut(int x, int y, const CString& str) { return TextOut(x, y, (LPCSTR)str, str.GetLength()); }  // afxwin1.inl
inline int CDC::DrawText(const CString& str, LPRECT lpRect, UINT nFormat) { return DrawText((LPCSTR)str, str.GetLength(), lpRect, nFormat); }  // afxwin1.inl
inline bool operator==(const CString& s1, LPCSTR s2) { return s1.Compare(s2) == 0; }  // afx.inl
inline bool operator!=(const CString& s1, LPCSTR s2) { return s1.Compare(s2) != 0; }  // afx.inl

CString __stdcall operator+(const CString& string, LPCSTR lpsz);  // ordinal 924
CString __stdcall operator+(const CString& string1, const CString& string2);  // ordinal 922
CString __stdcall operator+(const CString& string, char ch);  // ordinal 923
CString __stdcall operator+(LPCSTR lpsz, const CString& string);  // ordinal 926
CArchive& __stdcall operator<<(CArchive& ar, const CString& string);  // ordinal 882
CArchive& __stdcall operator>>(CArchive& ar, CString& string);
CString __stdcall operator+(const CString& string1, LPCSTR lpsz);       // ordinal 924        // ordinal 879
CArchive& __stdcall operator<<(CArchive& ar, CTime time);             // ordinal 887
CArchive& __stdcall operator>>(CArchive& ar, CTime& rtime);           // ordinal 880
void __stdcall AfxClassInit(CRuntimeClass* pNewClass);                // ordinal 6571 (AFX_CLASSINIT)
struct AFX_CLASSINIT {  // IMPLEMENT_SERIAL registers the class from a static object's constructor
    AFX_CLASSINIT(CRuntimeClass* pNewClass) { AfxClassInit(pNewClass); }
};

// CStringArray (afxcoll.h): 0x14 bytes like the other MFC arrays.
class CStringArray : public CObject {
public:
    CString* m_pData;  // +0x04
    int m_nSize;       // +0x08
    int m_nMaxSize;    // +0x0c
    int m_nGrowBy;     // +0x10
    CStringArray();             // ordinal 541
    virtual ~CStringArray();    // ordinal 801
    void SetSize(int nNewSize, int nGrowBy = -1);           // ordinal 6143
    void SetAtGrow(int nIndex, LPCSTR newElement);          // ordinal 5861
    void SetAtGrow(int nIndex, const CString& newElement);  // ordinal 6883
    void RemoveAt(int nIndex, int nCount = 1);              // ordinal 5608
    int GetSize() const { return m_nSize; }                 // afxcoll.inl
    CString GetAt(int nIndex) const { return m_pData[nIndex]; }  // afxcoll.inl (ScienceKit.exe out-of-line copy 0x00405f20)
    CString& ElementAt(int nIndex) { return m_pData[nIndex]; }  // afxcoll.inl
    CString operator[](int nIndex) const { return GetAt(nIndex); }  // afxcoll.inl
    CString& operator[](int nIndex) { return ElementAt(nIndex); }    // afxcoll.inl
};


// CFrameWnd / CMiniFrameWnd (afxwin.h): only what CPopGraph uses; the frame data is not modelled.
class CFrameWnd : public CWnd {  // 0xc0 bytes
public:
#ifdef _MSC_VER
    // F4 (kits): MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
    // compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    virtual BOOL LoadFrame(UINT nIDResource, DWORD dwDefaultStyle = 0, CWnd* pParentWnd = NULL,
                           CCreateContext* pContext = NULL);           // +0xc0, ordinal 4151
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
    BYTE m_frameData[0xc0 - 0x40];                 // not modelled
    int OnCreate(LPCREATESTRUCT lpCreateStruct);  // ordinal 4457
    void OnDestroy();                             // ordinal 4499
};
#define MFS_SYNCACTIVE 0x00000100L  // afxwin.h mini-frame styles
#define MFS_THICKFRAME 0x00000400L
class CMiniFrameWnd : public CFrameWnd {  // 0xd0 bytes
public:
    BYTE m_miniFrameData[0xd0 - 0xc0];  // m_bSysTracking, m_bInSys, m_bActive, m_strCaption (not modelled)
    CMiniFrameWnd();                    // ordinal 408
    virtual ~CMiniFrameWnd();           // ordinal 706
    BOOL Create(LPCSTR lpClassName, LPCSTR lpWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd = NULL,
                UINT nID = 0);          // ordinal 2103
    static const CRuntimeClass classCMiniFrameWnd;  // data ordinal 1865
    static const AFX_MSGMAP messageMap;             // data ordinal 4248
};

class CPaintDC : public CDC {  // 0x54 bytes
public:
    HWND m_hWnd;           // +0x10
    PAINTSTRUCT m_ps;      // +0x14
    CPaintDC(CWnd* pWnd);  // ordinal 470
    virtual ~CPaintDC();   // ordinal 755
};

// CCommonDialog / CFileDialog (afxdlgs.h; OwnerKit, CPhotoPage::OnExport; as Creatures2's src/mfc_app.h):
// OPENFILENAME m_ofn (+0x60), m_bOpenFileDialog (+0xac), m_szFileTitle (+0xb4), m_szFileName (+0xf4), m_pofnTemp (+0x1f8)
// are not modelled but for m_ofn.lpstrTitle; m_strFilter is (the implicit destructor destroys it).
#ifndef OFN_HIDEREADONLY
#define OFN_HIDEREADONLY 0x00000004
#endif
#ifndef OFN_OVERWRITEPROMPT
#define OFN_OVERWRITEPROMPT 0x00000002
#endif
class CCommonDialog : public CDialog {  // 0x60 bytes
};
class CFileDialog : public CCommonDialog {  // 0x1fc bytes
public:
#ifdef _MSC_VER
    // F4 (kits): MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
    // compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    virtual UINT OnShareViolation(LPCSTR lpszPathName);                // +0xd8, ordinal 5016
    virtual BOOL OnFileNameOK();                                       // +0xdc, ordinal 4608
    virtual void OnLBSelChangedNotify(UINT nIDBox, UINT iCurSel, UINT nCode);  // +0xe0, ordinal 4750
    virtual void OnInitDone();                                         // +0xe4, ordinal 4716
    virtual void OnFileNameChange();                                   // +0xe8, ordinal 4607
    virtual void OnFolderChange();                                     // +0xec, ordinal 4635
    virtual void OnTypeChange();                                       // +0xf0, ordinal 5067
#endif
    BYTE m_ofnData[0x30];           // +0x60 OPENFILENAME m_ofn (lStructSize .. lpstrInitialDir)
    LPCSTR m_ofnTitle;              // +0x90 m_ofn.lpstrTitle
    DWORD m_ofnFlags;               // +0x94 m_ofn.Flags
    BYTE m_ofnTail[0xb0 - 0x98];    // +0x98 the rest of m_ofn, +0xac m_bOpenFileDialog
    CString m_strFilter;            // +0xb0
    BYTE m_fileData[0x1fc - 0xb4];  // +0xb4 m_szFileTitle[64], +0xf4 m_szFileName[260], +0x1f8 m_pofnTemp
    CFileDialog(BOOL bOpenFileDialog, LPCSTR lpszDefExt = NULL, LPCSTR lpszFileName = NULL,
                DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, LPCSTR lpszFilter = NULL,
                CWnd* pParentWnd = NULL);  // ordinal 355
    virtual int DoModal();          // ordinal 2515
    CString GetPathName() const;    // ordinal 3499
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
inline int CString::GetLength() const { return ((const int*)m_pchData)[-2]; }  // afx.inl
inline BOOL CString::IsEmpty() const { return ((const int*)m_pchData)[-2] == 0; }  // afx.inl
inline UINT CWnd::SetTimer(UINT nIDEvent, UINT nElapse, void (CALLBACK* lpfnTimer)(HWND, UINT, UINT, DWORD)) { return ::SetTimer(m_hWnd, nIDEvent, nElapse, (TIMERPROC)lpfnTimer); }  // afxwin2.inl
inline BOOL CWnd::KillTimer(int nIDEvent) { return ::KillTimer(m_hWnd, nIDEvent); }  // afxwin2.inl
inline BOOL CWnd::RedrawWindow(LPCRECT lpRectUpdate, CRgn* prgnUpdate, UINT flags) { return ::RedrawWindow(m_hWnd, lpRectUpdate, (HRGN)((CGdiObject*)prgnUpdate)->GetSafeHandle(), flags); }  // afxwin2.inl
inline CDC* CWnd::GetDC() { return CDC::FromHandle(::GetDC(m_hWnd)); }  // afxwin2.inl
inline int CWnd::ReleaseDC(CDC* pDC) { return pDC ? ::ReleaseDC(m_hWnd, pDC->m_hDC) : 0; }  // afxwin2.inl
inline void CWnd::InvalidateRect(LPCRECT lpRect, BOOL bErase) { ::InvalidateRect(m_hWnd, lpRect, bErase); }  // afxwin2.inl
inline void CWnd::ScreenToClient(LPPOINT lpPoint) const { ::ScreenToClient(m_hWnd, lpPoint); }  // afxwin2.inl
inline int CListBox::GetCurSel() const { return (int)::SendMessage(m_hWnd, LB_GETCURSEL, 0, 0); }  // afxwin2.inl
inline int CListBox::SetCurSel(int nSelect) { return (int)::SendMessage(m_hWnd, LB_SETCURSEL, nSelect, 0); }  // afxwin2.inl
inline DWORD CListBox::GetItemData(int nIndex) const { return ::SendMessage(m_hWnd, LB_GETITEMDATA, nIndex, 0); }  // afxwin2.inl
inline int CListBox::SetItemData(int nIndex, DWORD dwItemData) { return (int)::SendMessage(m_hWnd, LB_SETITEMDATA, nIndex, (LPARAM)dwItemData); }  // afxwin2.inl
inline int CListBox::InsertString(int nIndex, LPCSTR lpszItem) { return (int)::SendMessage(m_hWnd, LB_INSERTSTRING, nIndex, (LPARAM)lpszItem); }  // afxwin2.inl
inline void CComboBox::ResetContent() { ::SendMessage(m_hWnd, CB_RESETCONTENT, 0, 0); }  // afxwin2.inl
inline int CComboBox::InsertString(int nIndex, LPCSTR lpszString) { return (int)::SendMessage(m_hWnd, CB_INSERTSTRING, nIndex, (LPARAM)lpszString); }  // afxwin2.inl
inline BOOL CDC::Polyline(LPPOINT lpPoints, int nCount) { return ::Polyline(m_hDC, lpPoints, nCount); }  // afxwin1.inl
inline BOOL CBitmap::CreateCompatibleBitmap(CDC* pDC, int nWidth, int nHeight) { return pDC ? Attach(::CreateCompatibleBitmap(pDC->m_hDC, nWidth, nHeight)) : FALSE; }  // afxwin1.inl
inline BOOL CListCtrl::DeleteAllItems() { return (BOOL)::SendMessage(m_hWnd, LVM_DELETEALLITEMS, 0, 0L); }  // afxcmn.inl
inline BOOL CListCtrl::DeleteItem(int nItem) { return (BOOL)::SendMessage(m_hWnd, LVM_DELETEITEM, nItem, 0L); }  // afxcmn.inl
inline int CListCtrl::GetItemCount() const { return (int)::SendMessage(m_hWnd, LVM_GETITEMCOUNT, 0, 0L); }  // afxcmn.inl
inline BOOL CListCtrl::GetItem(LVITEMA* pItem) const { return (BOOL)::SendMessage(m_hWnd, LVM_GETITEMA, 0, (LPARAM)pItem); }  // afxcmn.inl
inline BOOL CListCtrl::SetItem(const LVITEMA* pItem) { return (BOOL)::SendMessage(m_hWnd, LVM_SETITEMA, 0, (LPARAM)pItem); }  // afxcmn.inl
inline int CListCtrl::FindItem(LVFINDINFOA* pFindInfo, int nStart) const { return (int)::SendMessage(m_hWnd, LVM_FINDITEMA, nStart, (LPARAM)pFindInfo); }  // afxcmn.inl
inline CImageList* CListCtrl::SetImageList(CImageList* pImageList, int nImageList) { return CImageList::FromHandle((HIMAGELIST)::SendMessage(m_hWnd, LVM_SETIMAGELIST, nImageList, (LPARAM)pImageList->GetSafeHandle())); }  // afxcmn.inl
inline int CListCtrl::InsertItem(const LVITEMA* pItem) { return (int)::SendMessage(m_hWnd, LVM_INSERTITEMA, 0, (LPARAM)pItem); }  // afxcmn.inl
#endif
