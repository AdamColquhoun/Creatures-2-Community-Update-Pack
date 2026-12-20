// NornVerter.exe's minimal stand-in for the parts of MFC 4.2 (MFC42.DLL) it uses (the same header as in the other executables).
// This is NOT the MFC header: it declares only the members the reconstructed code calls,
// with the 32-bit layouts the binary relies on. Out-of-line members are MFC42.DLL imports
// (ordinals noted); inline members reproduce code the binary shows as inlined.
#pragma once
#include <windows.h>
#include <string.h>

#ifdef _MSC_VER
// F4 (kits): the types MFC42's virtual layout blocks below name (only declared: pointers and references)
struct CRuntimeClass; class CArchive; class CDumpContext; class CPtrArray; class CTypeLibCache; class CScrollBar;
class CDataExchange; class COleControlSite; class CFont; class CException; class CDocument; class CWnd;
struct CCreateContext; struct AFX_CMDHANDLERINFO; struct AFX_OLECMDMAP_; struct AFX_DISPMAP; struct AFX_CONNECTIONMAP;
struct AFX_INTERFACEMAP; struct AFX_EVENTSINKMAP; struct AFX_MSGMAP; struct _AFX_OCC_DIALOG_INFO; struct tagTOOLINFOA;
struct CPrintPreviewState; class CFrameWnd;
#endif

class CArchive;
class CString;
struct CRuntimeClass;

class CObject {  // vtable: GetRuntimeClass +0x00, destructor +0x04, Serialize +0x08, AssertValid +0x0c, Dump +0x10
public:
#ifdef _MSC_VER
    // F4 (kits): MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
    // compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    virtual CRuntimeClass* GetRuntimeClass() const;  // +0x00, ordinal 3663
#endif
    virtual ~CObject() {}
    virtual void Serialize(CArchive& ar) {}  // afx.inl: CObject serializes nothing
#ifdef _MSC_VER
    virtual void AssertValid() const {}      // +0x0c, release MFC42: empty
    virtual void Dump(CDumpContext& dc) const {}  // +0x10, release MFC42: empty
#endif
    BOOL IsKindOf(const CRuntimeClass* pClass) const;  // ordinal 4083
    static const CRuntimeClass classCObject;  // MFC42 data export, ordinal 1871
};

// ---- exceptions ---------------------------------------------------------------------
class CException : public CObject {
public:
    BOOL m_bAutoDelete;
#ifdef _MSC_VER
    // F20: out of line in MFC42; Convert's local CFileException calls it (0x004101d7 -> thunk 0x0041360e)
    CException();  // ordinal 350
#endif
    void Delete();                                                  // ordinal 2393
    // vtable +0x14 (MFC42; the inline body only serves the host build, so the drivers' vtables stay where they are)
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    virtual BOOL GetErrorMessage(LPSTR lpszError, UINT nMaxError, UINT* pnHelpContext = NULL) { return FALSE; }
#endif
#ifdef _MSC_VER
    // F4 (kits): +0x14, before ReportError (+0x18); release MFC42's base returns FALSE
    virtual BOOL GetErrorMessage(LPSTR lpszError, UINT nMaxError, UINT* pnHelpContext = NULL) { return FALSE; }
#endif
    virtual int ReportError(UINT nType = 0 /* MB_OK */, UINT nMessageID = 0);  // vtable +0x18, ordinal 5651
};
#ifndef _MSC_VER  // F20: the MSVC-layout build defines it in mfc_app.h, after CString (its m_strFileName)
class CFileException : public CException {  // 0x14 bytes
public:
    enum { none = 0, generic = 1 };  // afx.h (the causes this code throws)
    int m_cause;          // +0x08
    LONG m_lOsError;      // +0x0c
    void* m_strFileName;  // +0x10 CString (mfc_min.h has no CString yet: the name is kept as the pointer it was given)
    // afx.inl (inline; NornVerter.exe's converter constructs one on the stack): CException() (MFC42 ordinal 350), then the
    // cause, the OS error and the file name (a CString constructed empty, then assigned lpszArchiveName)
    CFileException(int cause = none, LONG lOsError = -1, LPCSTR lpszArchiveName = NULL)
        : m_cause(cause), m_lOsError(lOsError), m_strFileName((void*)lpszArchiveName) {}
};
#else
class CFileException;
#endif
class CArchiveException : public CException {  // 0x10 bytes
public:
    enum { none = 0, generic = 1, readOnly = 2, endOfFile = 3, writeOnly = 4, badIndex = 5, badClass = 6, badSchema = 7 };
    int m_cause;          // +0x08
    void* m_strFileName;  // +0x0c CString
};
void __stdcall AfxThrowFileException(int cause, LONG lOsError = -1, LPCSTR lpszFileName = NULL);  // ordinal 1262
// afx.h's TRY / CATCH / END_CATCH (C++ exceptions): a frame record whose destructor runs AfxTryCleanup (it deletes the
// caught exception)
void __stdcall AfxTryCleanup();      // MFC42 ordinal 1567
struct AFX_EXCEPTION_LINK {
    AFX_EXCEPTION_LINK* m_pLinkPrev;  // +0x00
    CException* m_pException;         // +0x04 the caught exception
    AFX_EXCEPTION_LINK();             // MFC42 ordinal 268
    ~AFX_EXCEPTION_LINK() { AfxTryCleanup(); }
};
#define TRY { AFX_EXCEPTION_LINK _afxExceptionLink; try {
#define CATCH(class, e) } catch (class* e) { _afxExceptionLink.m_pException = e;
#define END_CATCH } }
class CMemoryException : public CException {};
class COleException : public CException {
public:
    SCODE m_sc;
    COleException() { m_sc = S_OK; }  // afxdisp.h (CException's constructor, MFC42 ordinal 350, then m_sc)
};
class COleDispatchException : public CException {
public:
    WORD m_wCode;
};

// ---- files --------------------------------------------------------------------------
#ifdef GetCurrentTime
#undef GetCurrentTime  // winbase.h maps it to GetTickCount (MFC's afx.h undefines it too)
#endif
struct CTime {
    long m_time;  // time_t (32-bit in MSVC 6)
#ifdef _MSC_VER
    // F9: MFC 4.2's user-declared constructors (afx.inl, inline).
    // They make CTime non-POD, so the MSVC ABI returns it through a hidden pointer as the original does
    // (Medicine::GetTimeRemaining 0x00406d43: lea eax,[esp+4]; push eax; call CTime::GetCurrentTime); as an aggregate
    // clang read EAX and the stdcall callee's `ret 4` unbalanced the stack.
    CTime() {}
    CTime(long time) { m_time = time; }
    CTime(const CTime& timeSrc) { m_time = timeSrc.m_time; }
    const CTime& operator=(const CTime& timeSrc) { m_time = timeSrc.m_time; return *this; }
#endif
    static CTime __stdcall GetCurrentTime();   // MFC42 ordinal 3811
    CString Format(LPCSTR pFormat) const;      // ordinal 2820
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

// MSVCRT multibyte string compare (tchar.h maps _tcscmp / _tcsicmp to _mbscmp / _mbsicmp under _MBCS)
#include <mbstring.h>

class CFile : public CObject {
public:
    enum OpenFlags { modeRead = 0x0000, modeWrite = 0x0001, shareDenyNone = 0x0040, modeCreate = 0x1000, typeText = 0x4000,
                     typeBinary = 0x8000 };
    enum SeekPosition { begin = 0x0, current = 0x1, end = 0x2 };

    UINT m_hFile;            // +0x04
    BOOL m_bCloseOnDelete;   // +0x08
    void* m_strFileName;     // +0x0c CString
    CFile();                                      // MFC42 ordinal 354
    CFile(LPCSTR lpszFileName, UINT nOpenFlags);  // MFC42 ordinal 353
    BOOL Open(LPCSTR lpszFileName, UINT nOpenFlags, CFileException* pError = NULL);  // ordinal 5186
    virtual ~CFile();                             // ordinal 665
    DWORD GetLength() const;                      // ordinal 3318
    UINT Read(void* lpBuf, UINT nCount);          // ordinal 5442
    LONG Seek(LONG lOff, UINT nFrom);             // ordinal 5773 (virtual in MFC: vtable +0x30)
    void Write(const void* lpBuf, UINT nCount);   // ordinal 6385 (virtual in MFC: vtable +0x40)
    void Close();                                 // ordinal 1979
    static void __stdcall Remove(LPCSTR lpszFileName);  // ordinal 5583
    static void __stdcall Rename(LPCSTR lpszOldName, LPCSTR lpszNewName);  // ordinal 5645
    BOOL GetStatus(CFileStatus& rStatus) const;   // ordinal 3789
    static BOOL __stdcall GetStatus(LPCSTR lpszFileName, CFileStatus& rStatus);  // ordinal 3790
    CString GetFileTitle() const;                 // ordinal 3183 (virtual in MFC: vtable +0x1c, called direct)
};

// afx.h memory file (0x28 bytes): reads and writes a block of memory through the CFile interface
class CMemFile : public CFile {
public:
    UINT m_nGrowBytes;     // +0x10
    DWORD m_nPosition;     // +0x14
    DWORD m_nBufferSize;   // +0x18
    DWORD m_nFileSize;     // +0x1c
    BYTE* m_lpBuffer;      // +0x20
    BOOL m_bAutoDelete;    // +0x24
    CMemFile(UINT nGrowBytes = 1024);                                     // MFC42 ordinal 403
    virtual ~CMemFile();                                                  // ordinal 703
    void Attach(BYTE* lpBuffer, UINT nBufferSize, UINT nGrowBytes = 0);  // ordinal 1643
    BYTE* Detach();                                                       // ordinal 2454
    void Close();                                                         // ordinal 1989 (virtual in MFC: called direct)
};

class CStdioFile : public CFile {
public:
    void* m_pStream;                                 // +0x10 FILE*
    CStdioFile();                                    // MFC42 ordinal 533
    CStdioFile(LPCSTR lpszFileName, UINT nOpenFlags);  // MFC42 ordinal 532
    BOOL Open(LPCSTR lpszFileName, UINT nOpenFlags, CFileException* pError = NULL);  // ordinal 5194
    void WriteString(LPCSTR lpsz);                   // ordinal 6407
    BOOL ReadString(CString& rString);               // ordinal 5465
    virtual ~CStdioFile();                           // ordinal 798
    UINT Read(void* lpBuf, UINT nCount);             // ordinal 5448
    LONG Seek(LONG lOff, UINT nFrom);                // ordinal 5778
    void Write(const void* lpBuf, UINT nCount);      // ordinal 6392
    void Close();                                    // ordinal 1997
};

class CFileFind : public CObject {  // 0x20 bytes
public:
    void* m_pFoundInfo;      // +0x04
    void* m_pNextInfo;       // +0x08
    HANDLE m_hContext;       // +0x0c
    BOOL m_bGotLast;         // +0x10
    void* m_strBase;         // +0x14 CString
    char m_chDirSeparator;   // +0x18
    void* m_strRoot;         // +0x1c CString
    CFileFind();                                           // MFC42 ordinal 356
    ~CFileFind();                                          // ordinal 668 (virtual in MFC: called direct)
    BOOL FindFile(LPCSTR pstrName = NULL, DWORD dwUnused = 0);  // ordinal 2770 (virtual in MFC: called direct)
};

// ---- archives (afx.h / afx.inl; the insertion and extraction operators of the simple types are
// inline and work on the buffer directly) ----------------------------------------------------
class CArchive {  // 0x44 bytes, no vtable
public:
    enum Mode { store = 0, load = 1, bNoFlushOnDelete = 2, bNoByteSwap = 4 };

    void* m_pDocument;       // +0x00 CDocument*
    BOOL m_bForceFlat;       // +0x04
    BOOL m_bDirectBuffer;    // +0x08
    UINT m_nObjectSchema;    // +0x0c
    void* m_strFileName;     // +0x10 CString
    UINT m_nMode;            // +0x14 load = 1
    BOOL m_bUserBuf;         // +0x18
    int m_nBufSize;          // +0x1c
    CFile* m_pFile;          // +0x20
    BYTE* m_lpBufCur;        // +0x24
    BYTE* m_lpBufMax;        // +0x28
    BYTE* m_lpBufStart;      // +0x2c
    UINT m_nMapCount;        // +0x30
    void* m_pLoadArray;      // +0x34 (union with m_pStoreMap)
    void* m_pSchemaMap;      // +0x38
    UINT m_nGrowSize;        // +0x3c
    UINT m_nHashSize;        // +0x40

    CArchive(CFile* pFile, UINT nMode, int nBufSize = 4096, void* lpBuf = NULL);  // MFC42 ordinal 273
    ~CArchive();                                   // ordinal 603
    void Close();                                  // ordinal 1969
    void Flush();                                  // ordinal 2801
    void FillBuffer(UINT nBytesNeeded);            // ordinal 2740
    UINT Read(void* lpBuf, UINT nMax);             // ordinal 5440
    void Write(const void* lpBuf, UINT nMax);      // ordinal 6383
    DWORD ReadCount();                             // ordinal 5450
    CObject* ReadObject(const CRuntimeClass* pClass);  // ordinal 5460
    void WriteObject(const CObject* pOb);          // ordinal 6400
    void WriteCount(DWORD dwCount);                // ordinal 6394
    UINT GetObjectSchema();                        // ordinal 3464

    BOOL IsLoading() const { return (m_nMode & load) != 0; }
    BOOL IsStoring() const { return (m_nMode & load) == 0; }

    CArchive& operator<<(BYTE by)
    {
        if (m_lpBufCur + sizeof(BYTE) > m_lpBufMax)
            Flush();
        *(BYTE*)m_lpBufCur = by;
        m_lpBufCur += sizeof(BYTE);
        return *this;
    }
    CArchive& operator<<(WORD w)
    {
        if (m_lpBufCur + sizeof(WORD) > m_lpBufMax)
            Flush();
        *(WORD*)m_lpBufCur = w;
        m_lpBufCur += sizeof(WORD);
        return *this;
    }
    CArchive& operator<<(LONG l)
    {
        if (m_lpBufCur + sizeof(LONG) > m_lpBufMax)
            Flush();
        *(LONG*)m_lpBufCur = l;
        m_lpBufCur += sizeof(LONG);
        return *this;
    }
    CArchive& operator<<(DWORD dw)
    {
        if (m_lpBufCur + sizeof(DWORD) > m_lpBufMax)
            Flush();
        *(DWORD*)m_lpBufCur = dw;
        m_lpBufCur += sizeof(DWORD);
        return *this;
    }
    CArchive& operator>>(BYTE& by)
    {
        if (m_lpBufCur + sizeof(BYTE) > m_lpBufMax)
            FillBuffer(sizeof(BYTE) - (UINT)(m_lpBufMax - m_lpBufCur));
        by = *(BYTE*)m_lpBufCur;
        m_lpBufCur += sizeof(BYTE);
        return *this;
    }
    CArchive& operator>>(WORD& w)
    {
        if (m_lpBufCur + sizeof(WORD) > m_lpBufMax)
            FillBuffer(sizeof(WORD) - (UINT)(m_lpBufMax - m_lpBufCur));
        w = *(WORD*)m_lpBufCur;
        m_lpBufCur += sizeof(WORD);
        return *this;
    }
    CArchive& operator>>(LONG& l)
    {
        if (m_lpBufCur + sizeof(LONG) > m_lpBufMax)
            FillBuffer(sizeof(LONG) - (UINT)(m_lpBufMax - m_lpBufCur));
        l = *(LONG*)m_lpBufCur;
        m_lpBufCur += sizeof(LONG);
        return *this;
    }
    CArchive& operator>>(DWORD& dw)
    {
        if (m_lpBufCur + sizeof(DWORD) > m_lpBufMax)
            FillBuffer(sizeof(DWORD) - (UINT)(m_lpBufMax - m_lpBufCur));
        dw = *(DWORD*)m_lpBufCur;
        m_lpBufCur += sizeof(DWORD);
        return *this;
    }
    CArchive& operator<<(float f)
    {
        if (m_lpBufCur + sizeof(float) > m_lpBufMax)
            Flush();
        *(float*)m_lpBufCur = f;
        m_lpBufCur += sizeof(float);
        return *this;
    }
    CArchive& operator>>(float& f)
    {
        if (m_lpBufCur + sizeof(float) > m_lpBufMax)
            FillBuffer(sizeof(float) - (UINT)(m_lpBufMax - m_lpBufCur));
        f = *(float*)m_lpBufCur;
        m_lpBufCur += sizeof(float);
        return *this;
    }
    CArchive& operator<<(const CObject* pOb) { WriteObject(pOb); return *this; }
#ifndef KIT_FAKE_WIN  // in the native tests int is LONG and UINT is DWORD already
    CArchive& operator<<(int i) { return *this << (LONG)i; }
    CArchive& operator<<(UINT u) { return *this << (LONG)u; }
    CArchive& operator>>(int& i) { return *this >> (LONG&)i; }
    CArchive& operator>>(UINT& u) { return *this >> (LONG&)u; }
#endif
};

class CWnd;
// CDialog: see mfc_app.h (class 159)
HINSTANCE __stdcall AfxFindResourceHandle(LPCSTR lpszName, LPCSTR lpszType);  // ordinal 1146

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
    BOOL CreateStockObject(int nIndex) { return (m_hObject = ::GetStockObject(nIndex)) != NULL; }  // afxwin1.inl
    static CGdiObject* __stdcall FromHandle(HGDIOBJ hObject);  // ordinal 2860
};

class CDC;
struct CPoint;
class CFont : public CGdiObject {
public:
    BOOL CreatePointFont(int nPointSize, LPCSTR lpszFaceName, CDC* pDC = NULL);  // ordinal 2243
};
class CBrush : public CGdiObject {
public:
    CBrush() {}
    explicit CBrush(COLORREF crColor);  // ordinal 283
    virtual ~CBrush() {}
};
class CPen : public CGdiObject {
public:
    CPen(int nPenStyle, int nWidth, COLORREF crColor);  // ordinal 472
    virtual ~CPen() {}
};

class CBitmap : public CGdiObject {
public:
    CBitmap() {}
    virtual ~CBitmap() {}
    static CBitmap* FromHandle(HBITMAP hBitmap) { return (CBitmap*)CGdiObject::FromHandle(hBitmap); }
    BOOL LoadBitmap(UINT nIDResource)  // afxwin1.inl
    {
        return Attach(::LoadBitmap(AfxFindResourceHandle(MAKEINTRESOURCE(nIDResource), RT_BITMAP), MAKEINTRESOURCE(nIDResource)));
    }
    int GetBitmap(BITMAP* pBitMap) { return ::GetObject(m_hObject, sizeof(BITMAP), pBitMap); }  // afxwin1.inl
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual struct CRuntimeClass* GetRuntimeClass() const;  // ordinal 3571
#endif
};

class CDC : public CObject {
public:
#ifdef _MSC_VER
    // F4 (kits): MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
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
    static CDC* __stdcall FromHandle(HDC hDC);              // ordinal 2859
    HDC Detach();                                           // ordinal 2450
    BOOL DeleteDC();                                        // ordinal 2405
    void Draw3dRect(LPCRECT lpRect, COLORREF clrTopLeft, COLORREF clrBottomRight);  // ordinal 2567
    BOOL LineTo(int x, int y);                              // ordinal 4133
    CPoint MoveTo(int x, int y);                            // ordinal 4297
    int ExcludeClipRect(LPCRECT lpRect);                    // ordinal 2714
    int IntersectClipRect(LPCRECT lpRect);                  // ordinal 4023
    BOOL CreateCompatibleDC(CDC* pDC) { return Attach(::CreateCompatibleDC(pDC->GetSafeHdc())); }
    CBitmap* SelectObject(CBitmap* pBitmap) { return (CBitmap*)SelectGdiObject(m_hDC, pBitmap->GetSafeHandle()); }
    void FillRect(LPCRECT lpRect, CBrush* pBrush) { ::FillRect(m_hDC, lpRect, (HBRUSH)pBrush->GetSafeHandle()); }  // afxwin1.inl
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    CFont* SelectObject(CFont* pFont);                      // ordinal 5789
#endif
    CBrush* SelectObject(CBrush* pBrush);                   // ordinal 5787
    CPen* SelectObject(CPen* pPen);                         // ordinal 5788
    int SetBkMode(int nBkMode);                             // ordinal 5875
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    COLORREF SetTextColor(COLORREF crColor);                // ordinal 6172 (virtual in MFC; called directly here)
#endif
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    virtual BOOL TextOut(int x, int y, LPCSTR lpszString, int nCount);        // vtable +0x64
#endif
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    virtual int DrawText(LPCSTR lpszString, int nCount, LPRECT lpRect, UINT nFormat);  // vtable +0x70
#endif
    BOOL DrawIcon(int x, int y, HICON hIcon) { return ::DrawIcon(m_hDC, x, y, hIcon); }  // afxwin1.inl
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
    const COleDispatchDriver& operator=(const COleDispatchDriver& dispatchSrc);  // ordinal 839 (AddRef'd copy)
    void __cdecl InvokeHelper(DISPID dwDispID, WORD wFlags, VARTYPE vtRet, void* pvRet,
                              const BYTE* pbParamInfo, ...);               // ordinal 4033
};

// ---- CPtrArray (MFC42 exports: constructor ordinal 500, destructor ordinal 772) -----------------
class CPtrArray : public CObject {  // vtable: MFC42's
public:
    void** m_pData;   // +0x04
    int m_nSize;      // +0x08
    int m_nMaxSize;   // +0x0c
    int m_nGrowBy;    // +0x10
    CPtrArray();
    virtual ~CPtrArray();
    int GetSize() const { return m_nSize; }
    void* GetAt(int nIndex) const { return m_pData[nIndex]; }
    void SetSize(int nNewSize, int nGrowBy = -1);  // MFC42 ordinal 6142
    void SetAtGrow(int nIndex, void* newElement);  // MFC42 ordinal 5860
    int Add(void* newElement) { int nIndex = m_nSize; SetAtGrow(nIndex, newElement); return nIndex; }  // inline in MFC
    void RemoveAt(int nIndex, int nCount = 1);     // MFC42 ordinal 5606
    void*& ElementAt(int nIndex) { return m_pData[nIndex]; }
    void*& operator[](int nIndex) { return m_pData[nIndex]; }
    void* operator[](int nIndex) const { return m_pData[nIndex]; }
};

// ---- CByteArray (MFC42 exports: constructor ordinal 287, destructor ordinal 610) ----------------
class CByteArray : public CObject {  // vtable: MFC42's, 0x14 bytes
public:
    BYTE* m_pData;    // +0x04
    int m_nSize;      // +0x08
    int m_nMaxSize;   // +0x0c
    int m_nGrowBy;    // +0x10
    CByteArray();  // ordinal 287
    virtual ~CByteArray();  // ordinal 610
    int GetSize() const { return m_nSize; }
    void SetSize(int nNewSize, int nGrowBy = -1);  // MFC42 ordinal 6139
    void SetAtGrow(int nIndex, BYTE newElement);   // MFC42 ordinal 5857
    int Add(BYTE newElement) { int nIndex = m_nSize; SetAtGrow(nIndex, newElement); return nIndex; }  // afxcoll.inl
    void RemoveAt(int nIndex, int nCount = 1);     // MFC42 ordinal 5602
    BYTE GetAt(int nIndex) const { return m_pData[nIndex]; }
    BYTE operator[](int nIndex) const { return m_pData[nIndex]; }
    BYTE& operator[](int nIndex) { return m_pData[nIndex]; }
};

// ---- CObArray (MFC42 exports: constructor ordinal 414, destructor ordinal 713) ------------------
class CObArray : public CObject {  // vtable: MFC42's
public:
    CObject** m_pData;  // +0x04
    int m_nSize;        // +0x08
    int m_nMaxSize;     // +0x0c
    int m_nGrowBy;      // +0x10
    CObArray();  // ordinal 414
    virtual ~CObArray();  // ordinal 713
    virtual void Serialize(CArchive& ar);          // MFC42 ordinal 5821, vtable +0x08
    int GetSize() const { return m_nSize; }
    CObject* GetAt(int nIndex) const { return m_pData[nIndex]; }
    void SetSize(int nNewSize, int nGrowBy = -1);  // MFC42 ordinal 6141
    void SetAtGrow(int nIndex, CObject* newElement);  // MFC42 ordinal 5859
    int Add(CObject* newElement) { int nIndex = m_nSize; SetAtGrow(nIndex, newElement); return nIndex; }  // afxcoll.inl
    void RemoveAt(int nIndex, int nCount = 1);     // MFC42 ordinal 5604
    CObject*& ElementAt(int nIndex) { return m_pData[nIndex]; }
    CObject*& operator[](int nIndex) { return m_pData[nIndex]; }
    CObject* operator[](int nIndex) const { return m_pData[nIndex]; }
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual struct CRuntimeClass* GetRuntimeClass() const;  // ordinal 3662
#endif
};

// ---- CTypedPtrArray (afxtempl.h template; inline type-safe wrappers of the base array) ----------
template <class BASE_CLASS, class TYPE>
class CTypedPtrArray : public BASE_CLASS {
public:
    TYPE GetAt(int nIndex) const { return (TYPE)BASE_CLASS::GetAt(nIndex); }
    TYPE& ElementAt(int nIndex) { return (TYPE&)BASE_CLASS::ElementAt(nIndex); }
    void SetAtGrow(int nIndex, TYPE newElement) { BASE_CLASS::SetAtGrow(nIndex, newElement); }
    int Add(TYPE newElement) { return BASE_CLASS::Add(newElement); }
    TYPE& operator[](int nIndex) { return (TYPE&)BASE_CLASS::ElementAt(nIndex); }
    TYPE operator[](int nIndex) const { return (TYPE)BASE_CLASS::GetAt(nIndex); }
};

// ---- CMap (afxtempl.h template; the members the game's code inlines) ---------------------------
#ifndef AFXAPI
#define AFXAPI __stdcall
#endif
struct __POSITION {};
typedef __POSITION* POSITION;
#define BEFORE_START_POSITION ((POSITION)-1L)

// ---- CMapWordToPtr (MFC42 exports) ------------------------------------------------------------------------
class CMapWordToPtr : public CObject {  // vtable: MFC42's, 0x1c bytes
public:
    void* m_pHashTable;      // +0x04
    UINT m_nHashTableSize;   // +0x08
    int m_nCount;            // +0x0c
    void* m_pFreeList;       // +0x10
    void* m_pBlocks;         // +0x14
    int m_nBlockSize;        // +0x18
    CMapWordToPtr(int nBlockSize = 10);                                    // ordinal 400
    virtual ~CMapWordToPtr();                                              // ordinal 702
    int GetCount() const { return m_nCount; }
    POSITION GetStartPosition() const { return (m_nCount == 0) ? NULL : BEFORE_START_POSITION; }
    BOOL Lookup(WORD key, void*& rValue) const;                            // ordinal 4191
    BOOL RemoveKey(WORD key);                                              // ordinal 5634
    void GetNextAssoc(POSITION& rNextPosition, WORD& rKey, void*& rValue) const;  // ordinal 3441
    void*& operator[](WORD key);                                           // ordinal 915
};

template <class ARG_KEY>
inline UINT AFXAPI HashKey(ARG_KEY key)
{
    return ((UINT)(DWORD)key) >> 4;
}

// CPlex (afxplex_.h): the blocks the collection classes take their elements from. MFC42 exports its members.
struct CPlex {
    CPlex* pNext;
    void* data() { return this + 1; }
    static CPlex* PASCAL Create(CPlex*& head, UINT nMax, UINT cbElement);  // ordinal 2107
    void FreeDataChain();                                                  // ordinal 2841
};

template <class KEY, class ARG_KEY, class VALUE, class ARG_VALUE>
class CMap : public CObject {
public:
    struct CAssoc {
        CAssoc* pNext;
        UINT nHashValue;  // the bucket (HashKey(key) % m_nHashTableSize)
        KEY key;
        VALUE value;
    };
    CAssoc** m_pHashTable;   // +0x04
    UINT m_nHashTableSize;   // +0x08
    int m_nCount;            // +0x0c
    CAssoc* m_pFreeList;     // +0x10
    struct CPlex* m_pBlocks; // +0x14
    int m_nBlockSize;        // +0x18

    // afxtempl.h's out-of-line members: library code the original compiles into the executable (CObjectMap's are
    // at the addresses in object.h; NornVerter.exe's operator[] is 0x0040be10). Written out from that code for linking; defined below.
    CMap(int nBlockSize = 10);
    virtual ~CMap();
    virtual void Serialize(CArchive& ar);
    CAssoc* NewAssoc();

    int GetCount() const { return m_nCount; }
    void InitHashTable(UINT nHashSize, BOOL bAllocNow = TRUE)  // afxtempl.h (inline)
    {
        if (m_pHashTable != NULL) {
            delete[] m_pHashTable;
            m_pHashTable = NULL;
        }
        if (bAllocNow) {
            m_pHashTable = new CAssoc*[nHashSize];
            memset(m_pHashTable, 0, sizeof(CAssoc*) * nHashSize);
        }
        m_nHashTableSize = nHashSize;
    }
    POSITION GetStartPosition() const { return (m_nCount == 0) ? NULL : BEFORE_START_POSITION; }
    CAssoc* GetAssocAt(ARG_KEY key, UINT& nHash) const
    {
        nHash = HashKey<ARG_KEY>(key) % m_nHashTableSize;
        if (m_pHashTable == NULL)
            return NULL;
        CAssoc* pAssoc;
        for (pAssoc = m_pHashTable[nHash]; pAssoc != NULL; pAssoc = pAssoc->pNext) {
            if (pAssoc->key == key)
                return pAssoc;
        }
        return NULL;
    }
    VALUE& operator[](ARG_KEY key);  // out of line (library code: see the instantiation's address)
    void RemoveAll();                // out of line (library code: see the instantiation's address)
    BOOL RemoveKey(ARG_KEY key)      // afxtempl.h (inlined into the callers)
    {
        if (m_pHashTable == NULL)
            return FALSE;
        CAssoc** ppAssocPrev = &m_pHashTable[HashKey<ARG_KEY>(key) % m_nHashTableSize];
        for (CAssoc* pAssoc = *ppAssocPrev; pAssoc != NULL; pAssoc = pAssoc->pNext) {
            if (pAssoc->key == key) {
                *ppAssocPrev = pAssoc->pNext;
                FreeAssoc(pAssoc);
                return TRUE;
            }
            ppAssocPrev = &pAssoc->pNext;
        }
        return FALSE;
    }
    void FreeAssoc(CAssoc* pAssoc)
    {
        pAssoc->pNext = m_pFreeList;
        m_pFreeList = pAssoc;
        m_nCount--;
        if (m_nCount == 0)
            RemoveAll();
    }
    BOOL Lookup(ARG_KEY key, VALUE& rValue) const
    {
        UINT nHash;
        CAssoc* pAssoc = GetAssocAt(key, nHash);
        if (pAssoc == NULL)
            return FALSE;
        rValue = pAssoc->value;
        return TRUE;
    }
    void GetNextAssoc(POSITION& rNextPosition, KEY& rKey, VALUE& rValue) const
    {
        CAssoc* pAssocRet = (CAssoc*)rNextPosition;
        if (pAssocRet == (CAssoc*)BEFORE_START_POSITION) {
            for (UINT nBucket = 0; nBucket < m_nHashTableSize; nBucket++)
                if ((pAssocRet = m_pHashTable[nBucket]) != NULL)
                    break;
        }
        CAssoc* pAssocNext;
        if ((pAssocNext = pAssocRet->pNext) == NULL) {
            for (UINT nBucket = pAssocRet->nHashValue + 1; nBucket < m_nHashTableSize; nBucket++)
                if ((pAssocNext = m_pHashTable[nBucket]) != NULL)
                    break;
        }
        rNextPosition = (POSITION)pAssocNext;
        rKey = pAssocRet->key;
        rValue = pAssocRet->value;
    }
};

// The out-of-line members of CMap, as afxtempl.h (MFC 4.2) has them; the elements are plain data, so constructing one
// is zeroing it and destroying one is nothing.
template <class KEY, class ARG_KEY, class VALUE, class ARG_VALUE>
CMap<KEY, ARG_KEY, VALUE, ARG_VALUE>::CMap(int nBlockSize)
{
    m_pHashTable = NULL;
    m_nHashTableSize = 17;  // default size
    m_nCount = 0;
    m_pFreeList = NULL;
    m_pBlocks = NULL;
    m_nBlockSize = nBlockSize;
}
template <class KEY, class ARG_KEY, class VALUE, class ARG_VALUE>
CMap<KEY, ARG_KEY, VALUE, ARG_VALUE>::~CMap()
{
    RemoveAll();
}
template <class KEY, class ARG_KEY, class VALUE, class ARG_VALUE>
void CMap<KEY, ARG_KEY, VALUE, ARG_VALUE>::RemoveAll()
{
    delete[] m_pHashTable;
    m_pHashTable = NULL;
    m_nCount = 0;
    m_pFreeList = NULL;
    m_pBlocks->FreeDataChain();  // MFC's FreeDataChain accepts an empty (NULL) chain
    m_pBlocks = NULL;
}
template <class KEY, class ARG_KEY, class VALUE, class ARG_VALUE>
typename CMap<KEY, ARG_KEY, VALUE, ARG_VALUE>::CAssoc* CMap<KEY, ARG_KEY, VALUE, ARG_VALUE>::NewAssoc()
{
    if (m_pFreeList == NULL) {
        // another block: its elements go on the free list, the first one at the head
        CPlex* newBlock = CPlex::Create(m_pBlocks, m_nBlockSize, sizeof(CAssoc));
        CAssoc* pAssoc = (CAssoc*)newBlock->data();
        pAssoc += m_nBlockSize - 1;
        for (int i = m_nBlockSize - 1; i >= 0; i--, pAssoc--) {
            pAssoc->pNext = m_pFreeList;
            m_pFreeList = pAssoc;
        }
    }
    CAssoc* pAssoc = m_pFreeList;
    m_pFreeList = m_pFreeList->pNext;
    m_nCount++;
    memset(&pAssoc->key, 0, sizeof(KEY));
    memset(&pAssoc->value, 0, sizeof(VALUE));
    return pAssoc;
}
template <class KEY, class ARG_KEY, class VALUE, class ARG_VALUE>
VALUE& CMap<KEY, ARG_KEY, VALUE, ARG_VALUE>::operator[](ARG_KEY key)
{
    UINT nHash;
    CAssoc* pAssoc;
    if ((pAssoc = GetAssocAt(key, nHash)) == NULL) {
        if (m_pHashTable == NULL)
            InitHashTable(m_nHashTableSize);
        pAssoc = NewAssoc();
        pAssoc->nHashValue = nHash;
        pAssoc->key = key;
        pAssoc->pNext = m_pHashTable[nHash];
        m_pHashTable[nHash] = pAssoc;
    }
    return pAssoc->value;
}
template <class KEY, class ARG_KEY, class VALUE, class ARG_VALUE>
void CMap<KEY, ARG_KEY, VALUE, ARG_VALUE>::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar.WriteCount(m_nCount);
        if (m_nCount == 0)
            return;
        for (UINT nHash = 0; nHash < m_nHashTableSize; nHash++) {
            for (CAssoc* pAssoc = m_pHashTable[nHash]; pAssoc != NULL; pAssoc = pAssoc->pNext) {
                ar.Write(&pAssoc->key, sizeof(KEY));
                ar.Write(&pAssoc->value, sizeof(VALUE));
            }
        }
    } else {
        DWORD nNewCount = ar.ReadCount();
        while (nNewCount--) {
            KEY newKey;
            VALUE newValue;
            ar.Read(&newKey, sizeof(KEY));
            ar.Read(&newValue, sizeof(VALUE));
            (*this)[newKey] = newValue;  // SetAt
        }
    }
}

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
#ifdef _MSC_VER
    // afxtempl.h's out-of-line Serialize override (vtable +0x08); its bodies are the original's template code
    // (CArray<CPoint, CPoint&> 0x0040bc10, CArray<int, int> / CArray<DWORD, DWORD> 0x00402260 folded:
    // nornverter/replay/template_addrs.tsv). MSVC ABI only, as Creatures2's mfc_min.h (F1b).
    virtual void Serialize(CArchive& ar);
#endif
    int GetSize() const { return m_nSize; }
    TYPE& operator[](int nIndex) { return m_pData[nIndex]; }
    TYPE GetAt(int nIndex) const { return m_pData[nIndex]; }
    void SetAt(int nIndex, ARG_TYPE newElement) { m_pData[nIndex] = newElement; }
    void RemoveAll() { SetSize(0, -1); }
    int Add(ARG_TYPE newElement)
    {
        int nIndex = m_nSize;
        SetSize(nIndex + 1, -1);  // out-of-line in the binary (CArray<int,int>::SetSize Creatures2.exe 0x00404c30)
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

    // Behaviour as inlined in SpriteFile::Load (Creatures2.exe 0x00407880): new elements are zeroed;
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

#ifdef _MSC_VER
// CArray's Serialize, as afxtempl.h (MFC 4.2) has it: the count, then the elements' bytes as they are
// (SerializeElements). Written out for linking.
template <class TYPE, class ARG_TYPE>
void CArray<TYPE, ARG_TYPE>::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
        ar.WriteCount(m_nSize);
    else
        SetSize(ar.ReadCount(), -1);
    if (ar.IsStoring())
        ar.Write(m_pData, m_nSize * sizeof(TYPE));
    else
        ar.Read(m_pData, m_nSize * sizeof(TYPE));
}
#endif
