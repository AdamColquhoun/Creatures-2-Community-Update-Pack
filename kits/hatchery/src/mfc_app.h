// MFC 4.2 (MFC42.DLL, _AFXDLL) application-framework subset used by Hatchery.exe: CCmdTarget, CWnd, CWinApp,
// runtime-class and message/dispatch/interface map records, OLE automation glue. Shared by the kits (each program
// keeps its own copy). Like mfc_min.h this is NOT the MFC header: only what the reconstructed code uses, with the
// 32-bit layouts the binary relies on (ordinals of the MFC42.DLL imports noted).
#pragma once
#include <windows.h>
#include "mfc_min.h"

class CCmdTarget;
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
    inline BOOL SetMenu(CMenu* pMenu);   // afxwin.inl, defined after CMenu
    HICON SetIcon(HICON hIcon, BOOL bBigIcon) { return (HICON)::SendMessage(m_hWnd, WM_SETICON, bBigIcon, (LPARAM)hIcon); }
    void GetWindowRect(LPRECT lpRect) const { ::GetWindowRect(m_hWnd, lpRect); }
    LRESULT Default();                   // ordinal 2379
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

// HTML Help (htmlhelp.h / htmlhelp.lib, statically linked: 0x00406480)
#ifndef HH_DISPLAY_TOPIC
#define HH_DISPLAY_TOPIC 0x0000
// C linkage, as the Windows library that provides it exports it (htmlhelp.lib, ddraw.lib or dsound.lib).
extern "C" HWND __stdcall HtmlHelpA(HWND hwndCaller, LPCSTR pszFile, UINT uCommand, DWORD_PTR dwData);  // 0x00406480 (htmlhelp.lib)
#endif

class CMenu : public CObject {  // vtable 0x004087d0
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
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual struct CRuntimeClass* GetRuntimeClass() const;  // ordinal 3654
#endif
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
    operator LPCSTR() const { return m_pchData; }
};

CString __stdcall operator+(const CString& string, LPCSTR lpsz);  // ordinal 924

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
