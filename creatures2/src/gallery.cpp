// Creatures2.exe gallery: a shared, reference counted set of sprite frames from one S16 file, and the cache of open
// S16 files. Class declaration and overview: src/gallery.h.
//
// An S16 file is a DWORD pixel format (0 = 555, 1 = 565), a WORD frame count, then 8 bytes per frame (the offset of its
// pixels, its width and its height), then the pixels. A gallery reads only the per-frame headers when it is made; the
// pixels are read later through OpenGalleryFile.
//
// Expanded from IMPLEMENT_SERIAL(CGallery, CObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x00459b40 scalar deleting destructor, the exception frames.
#include <windows.h>
#include "gallery.h"
#include "file_path.h"

// RE_CLASS(CGallery)
// RE_HOOK(CreateObject, 0x00459700)
// RE_HOOK(GetRuntimeClass, 0x00459760)
// RE_HOOK(CGallery, 0x00459ae0)
// RE_HOOK(CGallery, 0x00459b60)
// RE_HOOK(~CGallery, 0x00459e20)
// RE_HOOK(AcquireBacking, 0x00459ea0)
// RE_HOOK(ReleaseBacking, 0x00459f80)
// RE_HOOK(Serialize, 0x00459fa0)
// RE_HOOK(OpenGalleryFile, 0x004598f0)
// RE_HOOK(CloseGalleryFiles, 0x00459aa0)
// RE_HOOK(operator>>, 0x00459790)

// MFC class record: CGallery derives from CObject. Schema 2, versionable (older saves are accepted).
static CRuntimeClass* __stdcall CGallery_GetBaseClass()  // 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CGallery::classCGallery = {
    "CGallery", sizeof(CGallery), 0x80000002, &CGallery::CreateObject, &CGallery_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CGallery(RUNTIME_CLASS(CGallery));

static const LONG S16_HEADER_SIZE = 6;       // the format DWORD and the WORD image count
static const LONG S16_ENTRY_SIZE = 8;        // per image: the pixel offset, the width and the height
static const UINT IDS_TOO_FEW_IMAGES = 0x86;  // "%4.4s" has fewer images than asked for
static const int CACHED_FILE_COUNT = 256;    // g_galleryFiles
static const int BACKGROUND_TAG = 0x6b636142;  // 'Back' (the room backdrop gallery)
static const int SCHEMA_CURRENT = 2;

// MFC factory used when a saved world is loaded.
// 0x00459700
CObject* __stdcall CGallery::CreateObject()
{
    return new CGallery;
}

// MFC run-time type information.
// 0x00459760
CRuntimeClass* CGallery::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CGallery::classCGallery;
}

// An empty gallery (for loading), added to the list of live galleries.
// 0x00459ae0
CGallery::CGallery()
{
    m_images = NULL;
    m_size = 0;
    m_tag = 0;
    m_arg = 0;
    m_refs = 0;
    g_galleries.SetAtGrow(g_galleries.m_nSize, this);
}

// Loads the headers of size frames, starting at frame arg, from the tag's S16 file. *ok is FALSE when the file will
// not open; the caller (AcquireBacking) then deletes the half-made gallery. flag marks every frame with bit 4 (see
// CImage::m_flags).
// 0x00459b60
CGallery::CGallery(int tag, int arg, UINT size, int flag, BYTE* ok)
{
    *ok = TRUE;
    m_tag = tag;
    m_arg = arg;
    m_refs = 1;
    DWORD format = 0;
    int count = 0;
    char path[260];
    strcpy(path, MakeFilePath(tag, "S16", 2));
    CFile file;
    if (!file.Open(path, CFile::modeRead | CFile::shareDenyNone, NULL)) {
        *ok = FALSE;
        // ORIGINAL QUIRK: m_size is left uninitialised and the gallery is not registered. Harmless, because the only
        // caller deletes it at once and the destructor does not look at m_size.
        m_images = NULL;  // (m_size stays unset)
        return;
    }
    file.Read(&format, sizeof format);
    file.Read(&count, 2);
    // ORIGINAL BUG: the check compares the frame count with size alone, not with arg + size. A request that starts
    // at arg > 0 and runs past the end of the file is not cut, and the loop below reads pixel data as frame headers
    // (giving nonsense frame sizes). When the check does fire with arg > count, size becomes negative and, as a UINT,
    // a huge array size for new[].
    if ((int)size > (short)count) {
        // fewer frames in the file than asked for: the message is formatted and not used
        // ORIGINAL QUIRK: the warning text is built and then thrown away; nothing is shown or logged.
        CString message;
        message.Format(IDS_TOO_FEW_IMAGES, &m_tag);
        size = (short)count - m_arg;
        m_arg = (short)count - size;  // (gives back m_arg itself) ORIGINAL QUIRK: a no-op assignment
    }
    file.Seek(arg * S16_ENTRY_SIZE + S16_HEADER_SIZE, CFile::begin);  // to frame arg's 8-byte header
    m_size = size;
    m_images = new CImage[size];
    for (int i = 0; i < (int)size; i++) {
        CImage* image = &m_images[i];
        file.Read(&image->m_field14, 4);  // the offset of the frame's pixels in the file
        file.Read(&image->m_dim10, 2);    // width
        file.Read(&image->m_dim12, 2);    // height
        image->m_gallery = this;
        if (flag) {
            image->m_flags |= 4;
        }
    }
    file.Close();
    g_galleries.SetAtGrow(g_galleries.m_nSize, this);
}

// Removes the gallery from the list of live galleries and frees its frames.
// 0x00459e20
CGallery::~CGallery()
{
    int i = g_galleries.m_nSize;
    while (--i >= 0) {
        if (g_galleries.m_pData[i] == this) {
            g_galleries.RemoveAt(i, 1);
        }
    }
    if (m_images != NULL) {
        delete[] m_images;
    }
    m_images = NULL;
}

// Returns a gallery of size frames of the tag's S16 file starting at frame arg, with one more reference; NULL when the
// file will not open. With flag 0 an already loaded gallery with the same tag and arg and enough frames is shared;
// with a non-zero flag a private copy is always loaded (its frames get bit 4).
// LOGIC NOTE: the search for a shared gallery does not skip private (flagged) galleries, so a later flag-0 request
// can end up sharing one of them.
// 0x00459ea0
CGallery* __cdecl AcquireBacking(int tag, int arg, UINT size, int flag)
{
    if (flag == 0) {  // a shared gallery: an open one with enough images is reused
        for (int i = 0; i < g_galleries.m_nSize; i++) {
            CGallery* g = (CGallery*)g_galleries.m_pData[i];
            if (g->m_tag == tag && g->m_arg == arg && (int)size <= g->m_size) {
                g->m_refs++;
                return g;
            }
        }
    }

    BYTE ok = 0;
    CGallery* g = new CGallery(tag, arg, size, flag, &ok);
    if (ok == 0) {
        if (g != NULL) {
            delete g;
        }
        g = NULL;
    }
    return g;
}

// Drops one reference to a gallery and deletes it when none are left.
// 0x00459f80
void __fastcall ReleaseBacking(CGallery* gallery)
{
    // ORIGINAL QUIRK: the NULL test comes after gallery has already been used, so it can never prevent a crash.
    if (--gallery->m_refs == 0 && gallery != NULL) {  // (the NULL check after the use, as in the binary)
        delete gallery;
    }
}

extern int g_value482c98;         // 0x00482c98 (sfc_doc.h) 1 once CheckLoadingFlags has run
extern long g_renderResult;        // 0x00480448 (src/render_target.cpp)
extern int g_renderErrorLine;      // 0x0048044c
extern char g_renderErrorFile[];   // 0x00480238
GalleryFile g_galleryFiles[256];  // 0x00481e60
DWORD g_galleryFileStamp;         // 0x00482c88

// Saves or loads the gallery: the frame count, tag, first frame and reference count, then each frame. After loading,
// the frame headers are refreshed from the S16 file when the world's files may have changed (g_value482c98) or the
// save is from an older schema, because the frame offsets saved in the world may no longer match the file. The room
// backdrop ('Back') instead takes every frame the file now has.
// 0x00459fa0
void CGallery::Serialize(CArchive& ar)
{
    int i;

    if (ar.IsStoring()) {
        ar << m_size;
        ar << m_tag;
        ar << m_arg;
        ar << m_refs;
        for (i = 0; i < m_size; i++) {
            m_images[i].Serialize(ar);
        }
        return;
    }

    ar >> m_size;
    ar >> m_tag;
    ar >> m_arg;
    ar >> m_refs;
    m_images = new CImage[m_size];
    for (i = 0; i < m_size; i++) {
        m_images[i].Serialize(ar);
    }

    // the image headers re-read from the S16 file after a loading-flags check or from an older schema
    if (g_value482c98 != 0 || ar.GetObjectSchema() != SCHEMA_CURRENT) {
        try {
            CFile file(MakeFilePath(m_tag, "S16", 2), CFile::modeRead | CFile::shareDenyNone);
            if (m_tag == BACKGROUND_TAG) {
                // the backdrop: every image in the file (only m_size's low word is read)
                DWORD format;
                file.Read(&format, sizeof format);
                // LOGIC NOTE: the frame count is a WORD in the file but goes into an int; its upper half keeps the old
                // value (zero in practice, as a gallery never has 65536 frames).
                file.Read(&m_size, 2);
                delete[] m_images;
                m_images = new CImage[m_size];
                m_arg = 0;
            }
            file.Seek(m_arg * S16_ENTRY_SIZE + S16_HEADER_SIZE, CFile::begin);
            for (i = 0; i < m_size; i++) {
                m_images[i].m_gallery = this;
                file.Read(&m_images[i].m_field14, 4);
                file.Read(&m_images[i].m_dim10, 2);
                file.Read(&m_images[i].m_dim12, 2);
            }
            file.Close();
        } catch (CException*) {
            // ORIGINAL BUG: a missing S16 file is ignored and its exception never deleted (leaked)
        }
    }
}

// Returns the open CFile for an S16 file, keeping up to 256 files open at once. A file already open is returned at
// once; otherwise the least recently used slot is closed and reused. NULL when the file will not open (the error is
// recorded for the render error report).
// 0x004598f0
CFile* __cdecl OpenGalleryFile(DWORD tag)
{
    for (int i = 0; i < CACHED_FILE_COUNT; i++) {
        GalleryFile* entry = &g_galleryFiles[i];
        if (entry->tag == tag && entry->file != NULL) {
            entry->stamp = ++g_galleryFileStamp;
            return entry->file;
        }
    }
    // not open: the least recently used entry (the last of equals) reopened for it
    DWORD oldest = 0xffffffff;
    GalleryFile* slot = NULL;
    for (int i = 0; i < CACHED_FILE_COUNT; i++) {
        if (g_galleryFiles[i].stamp <= oldest) {
            slot = &g_galleryFiles[i];
            oldest = slot->stamp;
        }
    }
    if (slot->file != NULL) {
        slot->file->Close();
        delete slot->file;
    }
    slot->tag = tag;
    try {
        slot->file = new CFile(MakeFilePath(tag, "S16", 2), CFile::modeRead | CFile::shareDenyNone);
    } catch (CFileException* e) {
        // recorded as render error 0x8aaa0005 at Sprites.cpp line 109, the message appended to the last path
        // ORIGINAL BUG: the exception is never deleted (leaked)
        slot->file = NULL;
        char message[256];
        e->GetErrorMessage(message, 256, NULL);
        g_renderResult = 0x8aaa0005;
        g_renderErrorLine = 109;
        strcat(g_lastFilePath, message);
        strcpy(g_renderErrorFile, "C:\\C2Dev\\Small Furries\\Sprites.cpp");
    }
    slot->stamp = ++g_galleryFileStamp;
    return slot->file;
}

// Closes every cached S16 file (before Skeleton::Express rewrites a creature's S16 file, and at shutdown).
// 0x00459aa0
void __cdecl CloseGalleryFiles()
{
    for (int i = 0; i < CACHED_FILE_COUNT; i++) {
        if (g_galleryFiles[i].file != NULL) {
            g_galleryFiles[i].file->Close();
            delete g_galleryFiles[i].file;
            g_galleryFiles[i].file = NULL;
        }
    }
}

// Reads a CGallery pointer from an archive (part of IMPLEMENT_SERIAL).
// 0x00459790 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, CGallery*& pOb)
{
    pOb = (CGallery*)ar.ReadObject(RUNTIME_CLASS(CGallery));
    return ar;
}
