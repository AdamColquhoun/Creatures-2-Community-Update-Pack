// Creatures2.exe gallery: a set of sprite frames loaded from one .S16 image file, shared between the objects that use it.
//
// Every sprite in the game (objects, creatures' body parts, the room backdrop, speech bubbles) draws its frames from a
// gallery. A gallery is identified by the S16 file's four-character tag and the first frame it starts at (m_arg).
// It is reference counted: AcquireBacking finds a matching gallery that is already loaded (or loads a new one) and
// ReleaseBacking drops a reference, deleting the gallery at zero. Every live gallery is in the global list g_galleries.
// A gallery is also a 0x18 byte saved object; saved worlds re-read the frame headers from the S16 file.
//
// This file also declares the cache of open S16 files (g_galleryFiles), from which the frames' pixels are read on
// demand (src/image.cpp).
//
// Related files: src/image.h (CImage, one frame), src/file_path.h (MakeFilePath), src/entity.h.
// Members are in src/gallery.cpp; the DECLARE_SERIAL members are written out. (map_data.h and weather_effect.h call
// the gallery CBacking.)
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "image.h"

// A reference counted set of frames from one S16 file.
class CGallery : public CObject {  // vtable 0x00466c7c, CRuntimeClass 0x00474e60
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00459700
    static const CRuntimeClass classCGallery;         // 0x00474e60 (schema 0x80000002; its _GetBaseClass, 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00459760

    CImage* m_images;  // +0x04  the frames: an owned array of CImage (0x1c bytes each), released with delete[]
    int m_size;        // +0x08  the number of frames in m_images
    // 0x004123d0 (emitted out of line in creature.obj) the frame clamped to the last one
    int ClampFrame(int frame) { if (m_size <= frame) frame = m_size - 1; return frame; }
    int m_tag;         // +0x0c  four character tag
    int m_arg;         // +0x10  the first frame of the S16 file this gallery holds
    int m_refs;        // +0x14  reference count

    CGallery();                                       // 0x00459ae0 registers the new gallery in g_galleries
    // 0x00459b60 loads size frames (from frame arg) of the tag's S16 file: *ok FALSE (and no frames) when the file does
    // not open; a request past the file's frame count is cut to count - arg; flag marks every frame (m_flags bit 4);
    // the gallery is registered in g_galleries
    CGallery(int tag, int arg, UINT size, int flag, BYTE* ok);
    virtual ~CGallery();                              // vtable +0x04 (scalar deleting 0x00459b40), body 0x00459e20
    // 0x00459fa0, vtable +0x08: the four fields and the frames; when loading (unless an old schema 2 save loads before
    // CheckLoadingFlags ran) the frames' file offsets and sizes are re-read from the gallery's S16 file ('Back' files
    // carry their own frame count and start at frame 0)
    virtual void Serialize(CArchive& ar);
    // inline: frame i, the last for i past the end
    CImage& Image(int i) { return m_images[i < m_size ? i : m_size - 1]; }
};
VALIDATE_SIZE(CGallery, 0x18);
VALIDATE_OFFSET(CGallery, m_images, 0x04);
VALIDATE_OFFSET(CGallery, m_size, 0x08);
VALIDATE_OFFSET(CGallery, m_tag, 0x0c);
VALIDATE_OFFSET(CGallery, m_arg, 0x10);
VALIDATE_OFFSET(CGallery, m_refs, 0x14);

typedef CGallery CBacking;

extern CPtrArray g_galleries;  // 0x00482c68 every live gallery (m_pData 0x00482c6c, m_nSize 0x00482c70)

CGallery* __cdecl AcquireBacking(int tag, int arg, UINT size, int flag);  // 0x00459ea0
void __fastcall ReleaseBacking(CGallery* gallery);                       // 0x00459f80 (drops a reference, deletes at 0)
// 0x0045ab60 the image cache counters (g_galleryFileStamp, g_imageStamp, g_imageCount, g_imagePixels) zeroed, then
// LoadFont (src/image.cpp)
void __cdecl ResetImageCache();
void __cdecl FreeImageCache();  // 0x0045ab80 CloseGalleryFiles, then the font glyphs freed (src/image.cpp)
void __cdecl LoadFont();        // 0x0045aa20 g_fontGlyphs / g_fontWidths read from the images directory's EUROCHARSET.DTA
// the gallery file cache: 256 open S16 files, the least recently used one replaced
struct GalleryFile {
    DWORD tag;     // +0x00
    CFile* file;   // +0x04
    DWORD stamp;   // +0x08 g_galleryFileStamp when last returned
};
extern GalleryFile g_galleryFiles[256];  // 0x00481e60; a slot is free while its file is NULL
extern DWORD g_galleryFileStamp;         // 0x00482c88
// 0x004598f0 the gallery's open S16 file: a cached one (stamped), else the least recently stamped entry (the last of
// equals) is closed and deleted and a new CFile opened in its place (NULL when operator new fails; a CFileException is
// recorded as a render error and leaves NULL); the entry is stamped either way
CFile* __cdecl OpenGalleryFile(DWORD tag);
void __cdecl CloseGalleryFiles();  // 0x00459aa0 every cached file closed, deleted and cleared
CArchive& __stdcall operator>>(CArchive& ar, CGallery*& pOb);  // 0x00459790 ReadObject(RUNTIME_CLASS(CGallery))
