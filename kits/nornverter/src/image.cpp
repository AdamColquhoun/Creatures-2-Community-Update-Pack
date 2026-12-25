// NornVerter.exe's version of the Creatures2.exe image: one frame of a sprite gallery, here only its size and flags
// (no pixels), saved and loaded with a creature's body parts. Class declaration: src/image.h.
// Expanded from IMPLEMENT_SERIAL(CImage, CObject, VERSIONABLE_SCHEMA | 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x0040fe40 scalar and vector deleting destructor, 0x0040dec0 the implicit destructor (shared).
#include <windows.h>
#include "image.h"
#include "gallery.h"

// RE_CLASS(CImage)
// RE_HOOK(CreateObject, 0x0040faa0)
// RE_HOOK(GetRuntimeClass, 0x0040fb00)
// RE_HOOK(CImage, 0x0040fea0)
// RE_HOOK(Serialize, 0x0040fec0)
// (NornVerter.exe links none of Creatures2.exe's drawing, caching and font members)

static CRuntimeClass* __stdcall CImage_GetBaseClass()
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CImage::classCImage = {
    "CImage", sizeof(CImage), 0x80000001, &CImage::CreateObject, &CImage_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CImage(RUNTIME_CLASS(CImage));

// MFC factory used when an image is read from an archive.
// 0x0040faa0
CObject* __stdcall CImage::CreateObject()
{
    return new CImage;
}

// Returns the CImage runtime class.
// 0x0040fb00
CRuntimeClass* CImage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CImage::classCImage;
}

// An empty frame with no gallery and no size.
// 0x0040fea0
CImage::CImage()
{
    m_flags = 0;
    m_dim10 = 0;
    m_dim12 = 0;
    m_field18 = 0;
    m_field14 = 0;
    m_gallery = NULL;
}

// Saves or loads the frame's gallery, flags, size and m_field14; a loaded frame is marked as not yet loaded.
// 0x0040fec0
// (Creatures2.exe also allocates the pixels of a frame whose bit 1 is set)
void CImage::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar << m_gallery;
        ar << m_flags;
        ar << (DWORD)m_dim10;
        ar << (DWORD)m_dim12;
        ar << m_field14;
        return;
    }
    ar >> m_gallery;
    ar >> m_flags;
    // FIXED (was ORIGINAL QUIRK): read DWORDs into temporaries and assign to the WORD fields instead of type-punning
    // *(DWORD*)&m_dim10, avoiding strict-aliasing UB and out-of-field overwrites.
    DWORD dim10, dim12;
    ar >> dim10;
    ar >> dim12;
    m_dim10 = (WORD)dim10;
    m_dim12 = (WORD)dim12;
    ar >> m_field14;
    m_field18 = 0;
    m_flags &= ~LOADED;
}
