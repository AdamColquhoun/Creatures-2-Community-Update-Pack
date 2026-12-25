// NornVerter.exe's version of the Creatures2.exe gallery: a sprite file's set of frames, here only created, saved,
// loaded and released with a creature's body parts. Class declaration: src/gallery.h.
// Expanded from IMPLEMENT_SERIAL(CGallery, CObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit), the shared
// deleting destructor 0x0040dea0 (the destructor is implicit), the exception frames; g_galleries (0x004207a0, a
// CTypedPtrArray<CPtrArray, CGallery*> no linked code uses) with its initializer 0x0040fb30 / 0x0040fb40, constructor
// 0x0040fb80, atexit registration 0x0040fb50 and destructors 0x0040fb70 / 0x0040fba0; the gallery file table's
// initializer 0x0040fbd0.
#include <windows.h>
#include "gallery.h"

// RE_CLASS(CGallery)
// RE_HOOK(CreateObject, 0x0040f9f0)
// RE_HOOK(GetRuntimeClass, 0x0040fa50)
// RE_HOOK(CGallery, 0x0040fbf0)
// (not linked into NornVerter.exe: CGallery, Creatures2.exe 0x00459b60)
// (not linked into NornVerter.exe: ~CGallery, Creatures2.exe 0x00459e20)
// (not linked into NornVerter.exe: AcquireBacking, Creatures2.exe 0x00459ea0)
// RE_HOOK(ReleaseBacking, 0x0040fc10)
// RE_HOOK(Serialize, 0x0040fc30)
// (not linked into NornVerter.exe: OpenGalleryFile, Creatures2.exe 0x004598f0)
// (not linked into NornVerter.exe: CloseGalleryFiles, Creatures2.exe 0x00459aa0)
// RE_HOOK(operator>>, 0x0040fa80)

static CRuntimeClass* __stdcall CGallery_GetBaseClass()
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CGallery::classCGallery = {
    "CGallery", sizeof(CGallery), 0x80000002, &CGallery::CreateObject, &CGallery_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CGallery(RUNTIME_CLASS(CGallery));

// MFC factory used when a gallery is read from an archive.
// 0x0040f9f0
CObject* __stdcall CGallery::CreateObject()
{
    return new CGallery;
}

// Returns the CGallery runtime class.
// 0x0040fa50
CRuntimeClass* CGallery::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CGallery::classCGallery;
}

// An empty gallery with no frames and no references.
// 0x0040fbf0
// (Creatures2.exe also adds the gallery to g_galleries)
CGallery::CGallery()
{
    m_images = NULL;
    m_size = 0;
    m_tag = 0;
    m_arg = 0;
    m_refs = 0;
}

// Frees the frames owned by this gallery.
// FIXED (was ORIGINAL BUG): explicitly free m_images in ~CGallery so deleted galleries do not leak their frames.
CGallery::~CGallery()
{
    delete[] m_images;
    m_images = NULL;
}

// Drops one reference and deletes the gallery when none are left.
// FIXED (was ORIGINAL QUIRK): check gallery == NULL before accessing gallery->m_refs.
// 0x0040fc10
void __fastcall ReleaseBacking(CGallery* gallery)
{
    if (gallery == NULL) {
        return;
    }
    int refs = gallery->m_refs - 1;
    gallery->m_refs = refs;
    if (refs <= 0) {
        delete gallery;
    }
}
// Loads a CGallery pointer from an archive (MFC's standard extraction operator).
// 0x0040fa80 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, CGallery*& pOb)
{
    pOb = (CGallery*)ar.ReadObject(RUNTIME_CLASS(CGallery));
    return ar;
}

// Saves or loads the gallery and its frames.
// 0x0040fc30
// the frame count, tag, argument and reference count, then each frame; loading makes the frames first (Creatures2.exe also
// re-reads the frames' file offsets from the gallery's S16 file)
void CGallery::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar << m_size << m_tag << m_arg << m_refs;
        for (int i = 0; i < m_size; i++) {
            m_images[i].Serialize(ar);
        }
        return;
    }
    ar >> m_size >> m_tag >> m_arg >> m_refs;
    delete[] m_images;
    m_images = NULL;
    if (m_size < 0)
        m_size = 0;
    if (m_size > 0) {
        m_images = new CImage[m_size];
        for (int i = 0; i < m_size; i++) {
            m_images[i].Serialize(ar);
        }
    }
}
