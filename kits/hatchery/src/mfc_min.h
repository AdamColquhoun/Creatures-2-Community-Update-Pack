// Minimal stand-in for the core parts of MFC 4.2 (MFC42.DLL) that Hatchery.exe uses: CObject, CString, CFile,
// exceptions, CDC and GDI objects, collections and OLE dispatch. Shared by the kits (each program keeps its own copy).
// This is NOT the MFC header: it declares only the members the reconstructed code calls, with the 32-bit layouts the
// binary relies on. Out-of-line members are MFC42.DLL imports (ordinals noted); inline members reproduce code the
// binary shows as inlined.
#pragma once
#include <windows.h>
#include <string.h>

#ifdef _MSC_VER
// the types MFC42's virtual layout blocks below name (only declared: pointers and references)
struct CRuntimeClass; class CArchive; class CDumpContext; class CPtrArray; class CTypeLibCache; class CScrollBar;
class CDataExchange; class COleControlSite; class CFont; class CException; class CDocument; class CWnd;
struct CCreateContext; struct AFX_CMDHANDLERINFO; struct AFX_OLECMDMAP_; struct AFX_DISPMAP; struct AFX_CONNECTIONMAP;
struct AFX_INTERFACEMAP; struct AFX_EVENTSINKMAP; struct AFX_MSGMAP; struct _AFX_OCC_DIALOG_INFO; struct tagTOOLINFOA;
struct CPrintPreviewState; class CFrameWnd;
struct CPoint;  // CWnd::OnToolHitTest only declares it (this header has no CPoint)
#endif

class CObject {
public:
#ifdef _MSC_VER
    // MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
    // compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    virtual CRuntimeClass* GetRuntimeClass() const;  // +0x00, ordinal 3663
#endif
    virtual ~CObject() {}
#ifdef _MSC_VER
    virtual void Serialize(CArchive& ar) {}  // +0x08, afx.inl: CObject serializes nothing
    virtual void AssertValid() const {}      // +0x0c, release MFC42: empty
    virtual void Dump(CDumpContext& dc) const {}  // +0x10, release MFC42: empty
#endif
};

// ---- exceptions ---------------------------------------------------------------------
class CException : public CObject {
public:
    BOOL m_bAutoDelete;
    void Delete();                                                  // ordinal 2393
#ifdef _MSC_VER
    // +0x14, before ReportError (+0x18); release MFC42's base returns FALSE
    virtual BOOL GetErrorMessage(LPSTR lpszError, UINT nMaxError, UINT* pnHelpContext = NULL) { return FALSE; }
#endif
    virtual int ReportError(UINT nType = 0 /* MB_OK */, UINT nMessageID = 0);  // vtable +0x18
};
class CFileException : public CException {};
class CMemoryException : public CException {};
class COleException : public CException {
public:
    SCODE m_sc;
};
class COleDispatchException : public CException {
public:
    WORD m_wCode;
};

// ---- files --------------------------------------------------------------------------
struct CTime {
    long m_time;  // time_t (32-bit in MSVC 6)
#ifdef _MSC_VER
    // MFC 4.2's user-declared constructors (afx.inl, inline).
    // They make CTime non-POD, so the MSVC ABI returns it through a hidden pointer as the original does
    // (Medicine::GetTimeRemaining 0x00406d43: lea eax,[esp+4]; push eax; call CTime::GetCurrentTime); as an aggregate
    // clang read EAX and the stdcall callee's `ret 4` unbalanced the stack.
    CTime() {}
    CTime(long time) { m_time = time; }
    CTime(const CTime& timeSrc) { m_time = timeSrc.m_time; }
    const CTime& operator=(const CTime& timeSrc) { m_time = timeSrc.m_time; return *this; }
#endif
};

struct CFileStatus {
    CTime m_ctime;           // +0x00
    CTime m_mtime;           // +0x04
    CTime m_atime;           // +0x08
    LONG m_size;             // +0x0c
    BYTE m_attribute;        // +0x10
    BYTE m_padding;
    char m_szFullName[260];  // _MAX_PATH
};

class CFile : public CObject {
public:
    enum OpenFlags { modeRead = 0x0000, modeWrite = 0x0001, modeCreate = 0x1000, typeBinary = 0x8000 };
    enum SeekPosition { begin = 0x0, current = 0x1, end = 0x2 };

    UINT m_hFile;            // +0x04
    BOOL m_bCloseOnDelete;   // +0x08
    void* m_strFileName;     // +0x0c CString
    CFile();                                      // MFC42 ordinal 354
    CFile(LPCSTR lpszFileName, UINT nOpenFlags);  // MFC42 ordinal 353
    virtual ~CFile();                             // ordinal 665
    DWORD GetLength() const;                      // ordinal 3318
    UINT Read(void* lpBuf, UINT nCount);          // ordinal 5442
    void Close();                                 // ordinal 1979
    BOOL GetStatus(CFileStatus& rStatus) const;   // ordinal 3789
};

class CStdioFile : public CFile {
public:
    void* m_pStream;                                 // +0x10 FILE*
    CStdioFile(LPCSTR lpszFileName, UINT nOpenFlags);  // MFC42 ordinal 532
    virtual ~CStdioFile();                           // ordinal 798
    UINT Read(void* lpBuf, UINT nCount);             // ordinal 5448
    LONG Seek(LONG lOff, UINT nFrom);                // ordinal 5778
    void Write(const void* lpBuf, UINT nCount);      // ordinal 6392
    void Close();                                    // ordinal 1997
};

class CWnd;
class CDialog {  // only constructed on the stack; layout not modelled (0x60 bytes)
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
    BYTE m_dialogData[0x60];
    CDialog(UINT nIDTemplate, CWnd* pParentWnd = NULL);  // ordinal 324
    ~CDialog();                                         // ordinal 641
#ifndef _MSC_VER  // declared in the MFC42 layout block
    int DoModal();                                      // ordinal 2514
#endif
};

// ---- GDI wrappers -------------------------------------------------------------------
class CGdiObject : public CObject {
public:
#ifdef _MSC_VER
    // MFC's own. The inlined ~CGdiObject stores the exe's local copy of CGdiObject's vtable, which holds it in
    // slot 0 (gen_vtables.py finds that copy by it); declared so that the vtable compiled here does too (linking).
    virtual CRuntimeClass* GetRuntimeClass() const;  // ordinal 3626
#endif
    HGDIOBJ m_hObject;  // +0x04
    CGdiObject() : m_hObject(NULL) {}
    virtual ~CGdiObject() { DeleteObject(); }
    BOOL Attach(HGDIOBJ hObject);  // ordinal 1641
    HGDIOBJ Detach();              // ordinal 2452
    BOOL DeleteObject();           // ordinal 2414
    HGDIOBJ GetSafeHandle() const { return this == NULL ? NULL : m_hObject; }
};

class CBitmap : public CGdiObject {
public:
    CBitmap() {}
    virtual ~CBitmap() {}
};

class CDC : public CObject {
public:
#ifdef _MSC_VER
    // MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
    // compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    // MFC42's CDC virtuals after CObject's, in slot order (Creatures2.exe's evidence, MFC42.DLL's CPaintDC vtable);
    // the placeholders are never called by name
    virtual void MfcSlot14();  // vtable +0x14, MFC42 #6897
    virtual void MfcSlot18();  // vtable +0x18, MFC42 #6180
    virtual void MfcSlot1c();  // vtable +0x1c, MFC42 #5571
    virtual void MfcSlot20();  // vtable +0x20, MFC42 #5579
    virtual void MfcSlot24();  // vtable +0x24, MFC42 #5736
    virtual void MfcSlot28();  // vtable +0x28, MFC42 #5678
    virtual void MfcSlot2c();  // vtable +0x2c, MFC42 #5794
    virtual CFont* SelectObject(CFont* pFont);                         // +0x30, ordinal 5789
    virtual COLORREF SetBkColor(COLORREF crColor);                     // +0x34, ordinal 5873
    virtual COLORREF SetTextColor(COLORREF crColor);                   // +0x38, ordinal 6172
    virtual void MfcSlot3c();  // vtable +0x3c, MFC42 #6021
    virtual void MfcSlot40();  // vtable +0x40, MFC42 #6189
    virtual void MfcSlot44();  // vtable +0x44, MFC42 #4330
    virtual void MfcSlot48();  // vtable +0x48, MFC42 #6186
    virtual void MfcSlot4c();  // vtable +0x4c, MFC42 #5756
    virtual void MfcSlot50();  // vtable +0x50, MFC42 #6192
    virtual void MfcSlot54();  // vtable +0x54, MFC42 #5759
    virtual void MfcSlot58();  // vtable +0x58, MFC42 #2971
    virtual void MfcSlot5c();  // vtable +0x5c, MFC42 #5305
    virtual void MfcSlot60();  // vtable +0x60, MFC42 #5485
    virtual BOOL TextOut(int x, int y, LPCSTR lpszString, int nCount);  // +0x64, ordinal 6250
    virtual void MfcSlot68();  // vtable +0x68, MFC42 #2731 (ExtTextOut)
    virtual void MfcSlot6c();  // vtable +0x6c, MFC42 #6246 (TabbedTextOut)
    virtual int DrawText(LPCSTR lpszString, int nCount, LPRECT lpRect, UINT nFormat);  // +0x70, ordinal 2590
#endif
    HDC m_hDC;        // +0x04
    HDC m_hAttribDC;  // +0x08
    BOOL m_bPrinting; // +0x0c
    CDC();                                                  // ordinal 323
    virtual ~CDC();                                         // ordinal 640
    BOOL Attach(HDC hDC);                                   // ordinal 1640
    static CGdiObject* __stdcall SelectGdiObject(HDC hDC, HGDIOBJ h);  // ordinal 5785
    HDC GetSafeHdc() const { return this == NULL ? NULL : m_hDC; }
    BOOL CreateCompatibleDC(CDC* pDC) { return Attach(::CreateCompatibleDC(pDC->GetSafeHdc())); }
    CBitmap* SelectObject(CBitmap* pBitmap) { return (CBitmap*)SelectGdiObject(m_hDC, pBitmap->GetSafeHandle()); }
    BOOL BitBlt(int x, int y, int nWidth, int nHeight, CDC* pSrcDC, int xSrc, int ySrc, DWORD dwRop)
    {
        return ::BitBlt(m_hDC, x, y, nWidth, nHeight, pSrcDC->GetSafeHdc(), xSrc, ySrc, dwRop);
    }
};

// ---- OLE automation client ------------------------------------------------------------
// Parameter-type bytes for InvokeHelper (afxdisp.h, ANSI build: VTS_BSTR is VT_BSTRA = 14).
#define VTS_I2 "\x02"
#define VTS_BSTR "\x0E"
#define VTS_PBSTR "\x48"

class COleDispatchDriver {  // no vtable
public:
    LPDISPATCH m_lpDispatch;  // +0x00
    BOOL m_bAutoRelease;      // +0x04
    COleDispatchDriver();                         // MFC42 ordinal 434
    ~COleDispatchDriver() { ReleaseDispatch(); }  // afxdisp.inl
    BOOL CreateDispatch(LPCSTR lpszProgID, COleException* pError = NULL);  // MFC42 ordinal 2141
    void ReleaseDispatch();                                                // ordinal 5575
    void __cdecl InvokeHelper(DISPID dwDispID, WORD wFlags, VARTYPE vtRet, void* pvRet,
                              const BYTE* pbParamInfo, ...);               // ordinal 4033
};

// ---- CArray (afxtempl.h template; its members are inlined into the callers) ------------
template <class TYPE, class ARG_TYPE>
class CArray : public CObject {
public:
    TYPE* m_pData;    // +0x04
    int m_nSize;      // +0x08
    int m_nMaxSize;   // +0x0c
    int m_nGrowBy;    // +0x10

    CArray() : m_pData(NULL), m_nSize(0), m_nMaxSize(0), m_nGrowBy(0) {}
    virtual ~CArray()
    {
        if (m_pData != NULL)
            operator delete(m_pData);
    }
    int GetSize() const { return m_nSize; }
    TYPE& operator[](int nIndex) { return m_pData[nIndex]; }
    TYPE GetAt(int nIndex) const { return m_pData[nIndex]; }
    void SetAt(int nIndex, ARG_TYPE newElement) { m_pData[nIndex] = newElement; }
    void RemoveAll() { SetSize(0, -1); }
    int Add(ARG_TYPE newElement)
    {
        int nIndex = m_nSize;
        SetSize(nIndex + 1, -1);  // out-of-line in the binary (CArray<int,int>::SetSize 0x00404a70)
        m_pData[nIndex] = newElement;
        return nIndex;
    }
    void RemoveAt(int nIndex, int nCount = 1)
    {
        int nMoveCount = m_nSize - (nIndex + nCount);
        if (nMoveCount)
            memmove(&m_pData[nIndex], &m_pData[nIndex + nCount], nMoveCount * sizeof(TYPE));
        m_nSize -= nCount;
    }

    // Behaviour as inlined in SpriteFile::Load (0x00406090): new elements are zeroed;
    // growing past m_nMaxSize reallocates by max(m_nGrowBy or clamp(m_nSize / 8, 4, 1024), needed).
    void SetSize(int nNewSize, int nGrowBy = -1)
    {
        if (nGrowBy != -1)
            m_nGrowBy = nGrowBy;
        if (nNewSize == 0) {
            if (m_pData != NULL) {
                operator delete(m_pData);
                m_pData = NULL;
            }
            m_nMaxSize = 0;
            m_nSize = 0;
        } else if (m_pData == NULL) {
            m_pData = (TYPE*)operator new(nNewSize * sizeof(TYPE));
            memset(m_pData, 0, nNewSize * sizeof(TYPE));
            m_nMaxSize = nNewSize;
            m_nSize = nNewSize;
        } else if (nNewSize <= m_nMaxSize) {
            if (nNewSize > m_nSize)
                memset(&m_pData[m_nSize], 0, (nNewSize - m_nSize) * sizeof(TYPE));
            m_nSize = nNewSize;
        } else {
            int grow = m_nGrowBy;
            if (grow == 0) {
                grow = m_nSize / 8;
                grow = grow < 4 ? 4 : (grow > 1024 ? 1024 : grow);
            }
            int newMax = m_nMaxSize + grow;
            if (newMax < nNewSize)
                newMax = nNewSize;
            TYPE* newData = (TYPE*)operator new(newMax * sizeof(TYPE));
            memcpy(newData, m_pData, m_nSize * sizeof(TYPE));
            memset(&newData[m_nSize], 0, (nNewSize - m_nSize) * sizeof(TYPE));
            operator delete(m_pData);
            m_pData = newData;
            m_nSize = nNewSize;
            m_nMaxSize = newMax;
        }
    }
};
