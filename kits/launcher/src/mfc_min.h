// Minimal stand-in for the parts of MFC 4.2 (MFC42.DLL) that Launcher.exe uses; the same library header is shared, with
// small per-program differences, by all the programs.
// This is NOT the MFC header: it declares only the members the reconstructed code calls,
// with the 32-bit layouts the binary relies on. Out-of-line members are MFC42.DLL imports
// (ordinals noted); inline members reproduce code the binary shows as inlined.
#pragma once
#include <windows.h>
#include <string.h>

#ifdef _MSC_VER
// The types MFC42's virtual layout blocks below name (only declared: pointers and references)
struct CRuntimeClass; class CArchive; class CDumpContext; class CPtrArray; class CTypeLibCache; class CScrollBar;
class CDataExchange; class COleControlSite; class CFont; class CException; class CDocument; class CWnd;
struct CCreateContext; struct AFX_CMDHANDLERINFO; struct AFX_OLECMDMAP_; struct AFX_DISPMAP; struct AFX_CONNECTIONMAP;
struct AFX_INTERFACEMAP; struct AFX_EVENTSINKMAP; struct AFX_MSGMAP; struct _AFX_OCC_DIALOG_INFO; struct tagTOOLINFOA;
struct CPrintPreviewState; class CFrameWnd;
#endif

class CArchive;
class CString;
struct CRuntimeClass;

#ifdef KIT_FAKE_WIN
// Native behaviour tests only: MSVC 6 lets a destructor throw, and the original's
// unwind maps cover the MFC destructors a destructor calls. C++11 makes destructors noexcept unless a subobject's may
// throw; this empty base gives CObject and CString (so every class built from them) a potentially-throwing implicit
// exception specification, and a suite's faked destructor can throw like the original's. No layout change (empty base).
struct KitDestructorMayThrow {
    ~KitDestructorMayThrow() noexcept(false) {}
};
#endif

class CObject  // vtable: GetRuntimeClass +0x00, destructor +0x04, Serialize +0x08, AssertValid +0x0c, Dump +0x10
#ifdef KIT_FAKE_WIN
    : private KitDestructorMayThrow
#endif
{
public:
#ifdef _MSC_VER
    // F4 (kits): MFC42's virtual layout for this class, every new virtual in its slot order, so that a virtual call
    // compiled here uses the original's slot. MSVC ABI only; see xpvalidate/NOTES.md F4.
    virtual CRuntimeClass* GetRuntimeClass() const;  // +0x00, ordinal 3663
#endif
    // afx.inl inline (`{ }`: only the vptr store). Launcher.exe keeps an out-of-line copy, row 0x00402d20
    // (src/cobject.cpp). The native tests keep the inline unless the row's own suite builds it (-DHAVE_ROW_00402D20:
    // a second definition would emit a second strong vtable).
#if defined(KIT_FAKE_WIN) && !defined(HAVE_ROW_00402D20)
    virtual ~CObject() {}
#else
    virtual ~CObject();
#endif
    virtual void Serialize(CArchive& ar) {}  // afx.inl: CObject serializes nothing
#ifdef _MSC_VER
    virtual void AssertValid() const {}      // +0x0c, release MFC42: empty
    virtual void Dump(CDumpContext& dc) const {}  // +0x10, release MFC42: empty
#endif
    static const CRuntimeClass classCObject;  // MFC42 data export, ordinal 1871
};

// MFC CString: one pointer to the character data (CStringData header precedes it).
class CString
#ifdef KIT_FAKE_WIN
    : private KitDestructorMayThrow
#endif
{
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
    LPSTR GetBufferSetLength(int nNewLength);     // ordinal 2919 (Launcher: a world file's name)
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

// ---- exceptions ---------------------------------------------------------------------
class CException : public CObject {  // 8 bytes
public:
    BOOL m_bAutoDelete;  // +0x04
    // ordinal 350. The native tests make it an inline no-op unless a driver records it (-DKIT_OWN_CEXCEPTION_CTOR).
#if defined(KIT_FAKE_WIN) && !defined(KIT_OWN_CEXCEPTION_CTOR)
    CException() {}
#else
    CException();  // ordinal 350
#endif
    void Delete();                                                  // ordinal 2393
#ifdef _MSC_VER
    // F4 (kits): +0x14, before ReportError (+0x18); release MFC42's base returns FALSE
    virtual BOOL GetErrorMessage(LPSTR lpszError, UINT nMaxError, UINT* pnHelpContext = NULL) { return FALSE; }
#endif
    virtual int ReportError(UINT nType = 0 /* MB_OK */, UINT nMessageID = 0);  // vtable +0x18, ordinal 5651
};
class CFileException : public CException {
public:
    enum { none, generic, fileNotFound, badPath, tooManyOpenFiles, accessDenied, invalidFile, removeCurrentDir,
           directoryFull, badSeek, hardIO, sharingViolation, lockViolation, diskFull, endOfFile };  // afx.h causes
    int m_cause;             // +0x08
    LONG m_lOsError;         // +0x0c
    CString m_strFileName;   // +0x10
    CFileException(int cause = none, LONG lOsError = -1, LPCSTR pstrFileName = NULL)  // afx.inl
    {
        m_cause = cause;
        m_lOsError = lOsError;
        m_strFileName = pstrFileName;
    }
    // afx.inl inline (`{ }`); Launcher.exe's out-of-line copy is row 0x00402d50 (src/file_exception.cpp), kept inline in
    // the native tests unless the row's own suite builds it (-DHAVE_ROW_00402D50).
#if defined(KIT_FAKE_WIN) && !defined(HAVE_ROW_00402D50)
    virtual ~CFileException() {}
#else
    virtual ~CFileException();
#endif
#ifdef _MSC_VER
    // MFC42's own overrides of inherited virtuals: declared so that the vtables compiled here hold them (linking).
public:
    virtual int GetErrorMessage(char*, unsigned int, unsigned int*);  // ordinal 3127
    virtual struct CRuntimeClass* GetRuntimeClass() const;  // ordinal 3616
#endif
};
void __stdcall AfxThrowFileException(int cause, LONG lOsError = -1, LPCSTR lpszFileName = NULL);  // ordinal 1262
class CMemoryException : public CException {};
class COleException : public CException {
public:
    SCODE m_sc;                       // +0x08
    COleException() { m_sc = S_OK; }  // afxdisp.h inline (Launcher.exe: the module's vtable copy 0x004096e0)
};
class COleDispatchException : public CException {
public:
    WORD m_wCode;
};

// ---- files --------------------------------------------------------------------------
#ifdef GetCurrentTime
#undef GetCurrentTime  // winbase.h maps it to GetTickCount (MFC's afx.h undefines it too)
#endif
class CTimeSpan;
struct CTime {
    long m_time;  // time_t (32-bit in MSVC 6)
#ifdef _MSC_VER
    // F9 (Creatures2, ported 2026-12-14 after HealthKit k2): MFC 4.2's user-declared constructors (afx.inl, inline).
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
    CTimeSpan operator-(CTime time) const;     // afx.inl (HealthKit.exe's out-of-line copy 0x00407010)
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
    enum OpenFlags { modeRead = 0x0000, modeWrite = 0x0001, modeReadWrite = 0x0002, modeCreate = 0x1000, typeText = 0x4000,
                     typeBinary = 0x8000 };
    enum SeekPosition { begin = 0x0, current = 0x1, end = 0x2 };

    UINT m_hFile;            // +0x04
    BOOL m_bCloseOnDelete;   // +0x08
    void* m_strFileName;     // +0x0c CString
    CFile();                                      // MFC42 ordinal 354
    CFile(LPCSTR lpszFileName, UINT nOpenFlags);  // MFC42 ordinal 353
    BOOL Open(LPCSTR lpszFileName, UINT nOpenFlags, CFileException* pError = NULL);  // ordinal 5186 (virtual in MFC)
    virtual ~CFile();                             // ordinal 665
    DWORD GetLength() const;                      // ordinal 3318
    UINT Read(void* lpBuf, UINT nCount);          // ordinal 5442
    void Close();                                 // ordinal 1979
    BOOL GetStatus(CFileStatus& rStatus) const;   // ordinal 3789
    static BOOL __stdcall GetStatus(LPCSTR lpszFileName, CFileStatus& rStatus);  // ordinal 3790
    static void __stdcall Remove(LPCSTR lpszFileName);  // ordinal 5583 (Launcher: DeleteFiles)
    // (CobFile, Medicine::Save): virtual in MFC, called direct on a local CFile
    DWORD GetPosition() const;                    // ordinal 3507
    LONG Seek(LONG lOff, UINT nFrom);             // ordinal 5773
    void Write(const void* lpBuf, UINT nCount);   // ordinal 6385
};

class CStdioFile : public CFile {
public:
    void* m_pStream;                                 // +0x10 FILE*
    CStdioFile();                                    // MFC42 ordinal 533
    CStdioFile(LPCSTR lpszFileName, UINT nOpenFlags);  // MFC42 ordinal 532
    virtual ~CStdioFile();                           // ordinal 798
    BOOL Open(LPCSTR lpszFileName, UINT nOpenFlags, CFileException* pError = NULL);  // ordinal 5194 (virtual in MFC)
    LPSTR ReadString(LPSTR lpsz, UINT nMax);         // ordinal 5466
    UINT Read(void* lpBuf, UINT nCount);             // ordinal 5448
    LONG Seek(LONG lOff, UINT nFrom);                // ordinal 5778
    void Write(const void* lpBuf, UINT nCount);      // ordinal 6392
    void Close();                                    // ordinal 1997
    void WriteString(LPCSTR lpsz);                   // ordinal 6407 (EcologyKit: AgentSchema::Write)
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
    void WriteCount(DWORD dwCount);                // ordinal 6394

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
#ifndef KIT_FAKE_WIN  // in the native tests int is LONG and UINT is DWORD already
    CArchive& operator<<(int i) { return *this << (LONG)i; }
    CArchive& operator<<(UINT u) { return *this << (LONG)u; }
    CArchive& operator>>(int& i) { return *this >> (LONG&)i; }
    CArchive& operator>>(UINT& u) { return *this >> (LONG&)u; }
#endif
};

class CWnd;
// CDialog: see src/mfc_app.h (it derives from CWnd).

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
    static CGdiObject* __stdcall FromHandle(HGDIOBJ hObject);  // ordinal 2860
};

class CDC;
struct CPoint;  // afxwin.h types: CPoint is in mfc_app.h, CSize / CRect in mfc_gdi.h
struct CSize;
class CFont : public CGdiObject {
public:
    // afxwin1.inl inline (Attach(:CreateFontIndirect(lpLogFont))); declared here, the native tests supply it (OwnerKit
    // CCertificatePage::OnInitDialog)
    BOOL CreateFontIndirect(const struct tagLOGFONTA* lpLogFont);
    BOOL CreatePointFont(int nPointSize, LPCSTR lpszFaceName, CDC* pDC = NULL);  // ordinal 2243
};

// CPen: the constructor is the import, the implicit destructor is inline (~CGdiObject: DeleteObject)
class CPen : public CGdiObject {
public:
    CPen(int nPenStyle, int nWidth, COLORREF crColor);  // ordinal 472
    // NeuroscienceKit (CBrainActivityPage::DrawMarker): afxwin1.inl inlines (CreatePen: Attach(:CreatePen(...));
    // declared here, the native tests supply it: the shared fake windows.h of the other harnesses has no CreatePen)
    CPen() {}
    BOOL CreatePen(int nPenStyle, int nWidth, COLORREF crColor);
};

class CBitmap : public CGdiObject {
public:
    CBitmap() {}
    virtual ~CBitmap() {}
    static CBitmap* FromHandle(HBITMAP hBitmap) { return (CBitmap*)CGdiObject::FromHandle(hBitmap); }
    // afxwin1.inl inline (Attach(:CreateCompatibleBitmap(pDC->m_hDC, ...))); declared here, the native tests supply it
    BOOL CreateCompatibleBitmap(CDC* pDC, int nWidth, int nHeight);
    inline BOOL LoadBitmap(UINT nIDResource);  // afxwin1.inl, defined in mfc_app.h (after AfxFindResourceHandle)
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
    BOOL CreateCompatibleDC(CDC* pDC) { return Attach(::CreateCompatibleDC(pDC->GetSafeHdc())); }
    CBitmap* SelectObject(CBitmap* pBitmap) { return (CBitmap*)SelectGdiObject(m_hDC, pBitmap->GetSafeHandle()); }
    // virtual in MFC (vtable +0x30): CGrapher::DrawAxes calls it through a CDC*; modelled direct
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    CFont* SelectObject(CFont* pFont);                      // ordinal 5789
#endif
    CPen* SelectObject(CPen* pPen);                         // ordinal 5788
    int SetBkMode(int nBkMode);                             // ordinal 5875
    // virtual in MFC (vtable +0x38): called directly on a CPaintDC, through the vtable on a CDC*; modelled direct
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    COLORREF SetTextColor(COLORREF crColor);                // ordinal 6172
#endif
    CPoint MoveTo(int x, int y);                            // ordinal 4297
    BOOL LineTo(int x, int y);                              // ordinal 4133
    void FillSolidRect(int x, int y, int cx, int cy, COLORREF clr);  // ordinal 2753
    BOOL DeleteDC();                                        // ordinal 2405
    // afxwin1.inl inlines (one Win32 call each); declared here, the native behavior tests supply them
    BOOL Polyline(POINT* lpPoints, int nCount);             // ::Polyline(m_hDC, lpPoints, nCount) (LPPOINT in MFC)
    CSize GetOutputTextExtent(const CString& str) const;    // ::GetTextExtentPoint32(m_hDC, str, str.GetLength(), &size)
    CSize GetTextExtent(const CString& str) const;          // afxwin1.inl inline (:GetTextExtentPoint32 on m_hAttribDC), defined in mfc_gdi.h
    BOOL DrawIcon(int x, int y, HICON hIcon) { return ::DrawIcon(m_hDC, x, y, hIcon); }  // afxwin1.inl (Launcher)
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    virtual BOOL TextOut(int x, int y, LPCSTR lpszString, int nCount);        // vtable +0x64
#endif
    // (COrganList)
    BOOL TextOut(int x, int y, const CString& str);         // afxwin1.inl inline (defined in mfc_app.h, after CString)
    void FillSolidRect(const RECT* lpRect, COLORREF clr);   // ordinal 2754
    static CDC* __stdcall FromHandle(HDC hDC);              // ordinal 2859
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    virtual int DrawText(LPCSTR lpszString, int nCount, LPRECT lpRect, UINT nFormat);  // vtable +0x70
#endif
    // (CTipWnd)
    int DrawText(const CString& str, LPRECT lpRect, UINT nFormat);  // afxwin1.inl inline (defined in mfc_app.h, after CString)
    // virtual in MFC (vtable +0x34): called directly on a CPaintDC; modelled direct
#ifndef _MSC_VER  // F4 (kits): declared in the MFC42 layout block
    COLORREF SetBkColor(COLORREF crColor);                  // ordinal 5873
#endif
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
    // afxdisp.inl inline (`{ ReleaseDispatch(); }`); Launcher.exe's out-of-line copy is row 0x00402c40
    // (src/ole_dispatch_driver.cpp), kept inline in the native tests unless that row's suite builds it.
#if defined(KIT_FAKE_WIN) && !defined(HAVE_ROW_00402C40)
    ~COleDispatchDriver() { ReleaseDispatch(); }
#else
    ~COleDispatchDriver();
#endif
    BOOL CreateDispatch(LPCSTR lpszProgID, COleException* pError = NULL);  // MFC42 ordinal 2141
    void ReleaseDispatch();                                                // ordinal 5575
    void __cdecl InvokeHelper(DISPID dwDispID, WORD wFlags, VARTYPE vtRet, void* pvRet,
                              const BYTE* pbParamInfo, ...);               // ordinal 4033
};

// ---- CTimeSpan (afx.h; the members used are afx.inl inlines) ---------------------------------------------------
// (CMedicineShelf). m_timeSpan is a 32-bit time_t in MSVC 6 (MinGW's time_t is 64-bit, hence long).
class CTimeSpan {
public:
    long m_timeSpan;  // +0x00 seconds
    CTimeSpan() {}
    CTimeSpan(long seconds) : m_timeSpan(seconds) {}
    long GetTotalSeconds() const { return m_timeSpan; }
    long GetTotalMinutes() const { return m_timeSpan / 60; }
    int GetSeconds() const { return (int)(m_timeSpan - GetTotalMinutes() * 60); }
    // afx.inl (InjectorKit: CInjectorPage::UpdatePicture)
    long GetDays() const { return m_timeSpan / (24 * 3600L); }
    long GetTotalHours() const { return m_timeSpan / 3600; }
    int GetHours() const { return (int)(GetTotalHours() - GetDays() * 24); }
    int GetMinutes() const { return (int)(GetTotalMinutes() - GetTotalHours() * 60); }
    // (Medicine): out-of-line copies in HealthKit.exe, 0x00407010 (folded with CTime's) / 0x00407030
    CTimeSpan operator-(CTimeSpan timeSpan) const { return CTimeSpan(m_timeSpan - timeSpan.m_timeSpan); }
    BOOL operator!=(CTimeSpan timeSpan) const { return m_timeSpan != timeSpan.m_timeSpan; }
};
inline CTimeSpan CTime::operator-(CTime time) const { return CTimeSpan(m_time - time.m_time); }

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
        SetSize(nIndex + 1, -1);  // out-of-line in the binary (CArray<int,int>::SetSize ChroniclesKit.exe 0x00404c30)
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

    // Behaviour as inlined in SpriteFile::Load (ChroniclesKit.exe 0x00407880): new elements are zeroed;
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

// ---- CList (afxtempl.h template; its members are inlined into the callers) ----------------------
// Layout as MFC 4.2: vptr, m_pNodeHead +0x04, m_pNodeTail +0x08, m_nCount +0x0c, m_pNodeFree +0x10,
// m_pBlocks +0x14, m_nBlockSize +0x18; nodes {pNext, pPrev, data} come from CPlex blocks of m_nBlockSize.
// RemoveAll is out-of-line in the binary (an instantiation per element type); the rest is inlined.
typedef void* POSITION;
struct CPlex {
    CPlex* pNext;
    void* data() { return this + 1; }
    static CPlex* __stdcall Create(CPlex*& head, UINT nMax, UINT cbElement);  // ordinal 2107
    void FreeDataChain();                                                    // ordinal 2841
};
template <class TYPE, class ARG_TYPE>
class CList : public CObject {
public:
    struct CNode {
        CNode* pNext;
        CNode* pPrev;
        TYPE data;
    };
    CNode* m_pNodeHead;
    CNode* m_pNodeTail;
    int m_nCount;
    CNode* m_pNodeFree;
    CPlex* m_pBlocks;
    int m_nBlockSize;

    CList(int nBlockSize = 10)
        : m_pNodeHead(NULL), m_pNodeTail(NULL), m_nCount(0), m_pNodeFree(NULL), m_pBlocks(NULL), m_nBlockSize(nBlockSize) {}
    virtual ~CList() { RemoveAll(); }

    int GetCount() const { return m_nCount; }
    BOOL IsEmpty() const { return m_nCount == 0; }
    POSITION GetHeadPosition() const { return (POSITION)m_pNodeHead; }
    POSITION GetTailPosition() const { return (POSITION)m_pNodeTail; }
    TYPE& GetNext(POSITION& rPosition) { CNode* p = (CNode*)rPosition; rPosition = (POSITION)p->pNext; return p->data; }
    TYPE& GetAt(POSITION position) { return ((CNode*)position)->data; }
    void SetAt(POSITION pos, ARG_TYPE newElement) { ((CNode*)pos)->data = newElement; }
    // afxtempl.h inline (GraveyardKit, CSnuffedItPage): NULL for an index outside 0 .. m_nCount - 1
    POSITION FindIndex(int nIndex) const
    {
        if (nIndex >= m_nCount || nIndex < 0)
            return NULL;
        CNode* pNode = m_pNodeHead;
        while (nIndex--)
            pNode = pNode->pNext;
        return (POSITION)pNode;
    }

    void RemoveAll()
    {
        m_nCount = 0;
        m_pNodeFree = NULL;
        m_pNodeTail = NULL;
        m_pNodeHead = NULL;
        m_pBlocks->FreeDataChain();
        m_pBlocks = NULL;
    }
    CNode* NewNode(CNode* pPrev, CNode* pNext)
    {
        if (m_pNodeFree == NULL) {
            CPlex* pNewBlock = CPlex::Create(m_pBlocks, m_nBlockSize, sizeof(CNode));
            CNode* pNode = (CNode*)pNewBlock->data();
            pNode += m_nBlockSize - 1;
            for (int i = m_nBlockSize - 1; i >= 0; i--, pNode--) {
                pNode->pNext = m_pNodeFree;
                m_pNodeFree = pNode;
            }
        }
        CNode* pNode = m_pNodeFree;
        m_pNodeFree = m_pNodeFree->pNext;
        pNode->pPrev = pPrev;
        pNode->pNext = pNext;
        m_nCount++;
        memset(&pNode->data, 0, sizeof(TYPE));  // ConstructElements
        return pNode;
    }
    void FreeNode(CNode* pNode)
    {
        pNode->pNext = m_pNodeFree;
        m_pNodeFree = pNode;
        m_nCount--;
        if (m_nCount == 0)
            RemoveAll();
    }
    POSITION AddTail(ARG_TYPE newElement)
    {
        CNode* pNewNode = NewNode(m_pNodeTail, NULL);
        pNewNode->data = newElement;
        if (m_pNodeTail != NULL)
            m_pNodeTail->pNext = pNewNode;
        else
            m_pNodeHead = pNewNode;
        m_pNodeTail = pNewNode;
        return (POSITION)pNewNode;
    }
    TYPE RemoveHead()
    {
        CNode* pOldNode = m_pNodeHead;
        TYPE returnValue = pOldNode->data;
        m_pNodeHead = pOldNode->pNext;
        if (m_pNodeHead != NULL)
            m_pNodeHead->pPrev = NULL;
        else
            m_pNodeTail = NULL;
        FreeNode(pOldNode);
        return returnValue;
    }
    void RemoveAt(POSITION position)
    {
        CNode* pOldNode = (CNode*)position;
        if (pOldNode == m_pNodeHead)
            m_pNodeHead = pOldNode->pNext;
        else
            pOldNode->pPrev->pNext = pOldNode->pNext;
        if (pOldNode == m_pNodeTail)
            m_pNodeTail = pOldNode->pPrev;
        else
            pOldNode->pNext->pPrev = pOldNode->pPrev;
        FreeNode(pOldNode);
    }
};

// ---- CPtrList (afxcoll.h; EcologyKit, AgentSchema): out-of-line members are MFC42.DLL imports, the position
// walk is afxcoll.inl inline. Layout as CList: vptr, m_pNodeHead +0x04, m_pNodeTail +0x08, m_nCount +0x0c,
// m_pNodeFree +0x10, m_pBlocks +0x14, m_nBlockSize +0x18; nodes {pNext, pPrev, data}.
class CPtrList : public CObject {
public:
    struct CNode {
        CNode* pNext;
        CNode* pPrev;
        void* data;
    };
    CNode* m_pNodeHead;
    CNode* m_pNodeTail;
    int m_nCount;
    CNode* m_pNodeFree;
    CPlex* m_pBlocks;
    int m_nBlockSize;

    CPtrList(int nBlockSize = 10);         // ordinal 501
    virtual ~CPtrList();                   // ordinal 773
    void* RemoveHead();                    // ordinal 5621
    POSITION AddTail(void* newElement);    // ordinal 1083
    void RemoveAt(POSITION position);      // ordinal 5607
    POSITION FindIndex(int nIndex) const;  // ordinal 2776
    // afxcoll.inl inlines
    int GetCount() const { return m_nCount; }
    BOOL IsEmpty() const { return m_nCount == 0; }
    POSITION GetHeadPosition() const { return (POSITION)m_pNodeHead; }
    void*& GetNext(POSITION& rPosition) { CNode* p = (CNode*)rPosition; rPosition = (POSITION)p->pNext; return p->data; }
    void*& GetAt(POSITION position) { return ((CNode*)position)->data; }
};

// CTypedPtrList (afxtempl.h): type-safe inline wrappers over the base list; its constructor is inline (base
// constructor + the template's own vtable), its implicit destructor an out-of-line jump to the base destructor.
template <class BASE_CLASS, class TYPE>
class CTypedPtrList : public BASE_CLASS {
public:
    CTypedPtrList(int nBlockSize = 10) : BASE_CLASS(nBlockSize) {}
    TYPE RemoveHead() { return (TYPE)BASE_CLASS::RemoveHead(); }
    POSITION AddTail(TYPE newElement) { return BASE_CLASS::AddTail(newElement); }
    TYPE& GetNext(POSITION& rPosition) { return (TYPE&)BASE_CLASS::GetNext(rPosition); }
    TYPE& GetAt(POSITION position) { return (TYPE&)BASE_CLASS::GetAt(position); }
};
