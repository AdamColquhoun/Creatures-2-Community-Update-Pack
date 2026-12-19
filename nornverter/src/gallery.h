// NornVerter.exe's version of the Creatures2.exe gallery (a sprite file's set of frames): a 0x18 byte saved object, a reference counted
// array of frames identified by a tag and an argument. NornVerter.exe only creates, saves, loads and releases galleries
// (no g_galleries registration, no S16 files: the free declarations after the class are Creatures2.exe module
// interfaces other headers still name). Members are in src/gallery.cpp; the DECLARE_SERIAL members are written out.
// (map_data.h and weather_effect.h call the gallery CBacking.)
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "image.h"

class CGallery : public CObject {  // vtable 0x00417044 (GetRuntimeClass, 0x0040dea0, Serialize), CRuntimeClass 0x0041ad38
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040f9f0
    static const CRuntimeClass classCGallery;         // 0x0041ad38 (schema 0x80000002; its _GetBaseClass, Creatures2.exe 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040fa50

    CImage* m_images;  // +0x04  the frames: an array of CImage (0x18 bytes each in NornVerter.exe) made by loading
    int m_size;        // +0x08
    // Creatures2.exe 0x004123d0 (emitted out of line in creature.obj) the frame clamped to the last one
    int ClampFrame(int frame) { if (m_size <= frame) frame = m_size - 1; return frame; }
    int m_tag;         // +0x0c  four character tag
    int m_arg;         // +0x10
    int m_refs;        // +0x14  reference count

    CGallery();                                       // 0x0040fbf0 (Creatures2.exe also registers it in g_galleries)
    // the destructor is implicit (NornVerter.exe's vtable +0x04 is the shared deleting destructor 0x0040dea0: the frames are
    // not freed)
    // 0x0040fc30, vtable +0x08: the four fields, then each frame (loading makes the frames with new CImage[m_size] first;
    // Creatures2.exe also re-reads their offsets from the gallery's S16 file)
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

extern CPtrArray g_galleries;  // Creatures2.exe 0x00482c68 every live gallery (m_pData Creatures2.exe 0x00482c6c, m_nSize Creatures2.exe 0x00482c70)

CGallery* __cdecl AcquireBacking(int tag, int arg, UINT size, int flag);  // Creatures2.exe 0x00459ea0
void __fastcall ReleaseBacking(CGallery* gallery);                       // 0x0040fc10 (drops a reference, deletes at 0)
// Creatures2.exe 0x0045ab60 the image cache counters (g_galleryFileStamp, g_imageStamp, g_imageCount, g_imagePixels) zeroed, then
// LoadFont (src/image.cpp)
void __cdecl ResetImageCache();
void __cdecl FreeImageCache();  // Creatures2.exe 0x0045ab80 CloseGalleryFiles, then the font glyphs freed (src/image.cpp)
void __cdecl LoadFont();        // Creatures2.exe 0x0045aa20 g_fontGlyphs / g_fontWidths read from the images directory's EUROCHARSET.DTA
// the gallery file cache: 256 open S16 files, the least recently used one replaced
struct GalleryFile {
    DWORD tag;     // +0x00
    CFile* file;   // +0x04
    DWORD stamp;   // +0x08 g_galleryFileStamp when last returned
};
extern GalleryFile g_galleryFiles[256];  // Creatures2.exe 0x00481e60
extern DWORD g_galleryFileStamp;         // Creatures2.exe 0x00482c88
// Creatures2.exe 0x004598f0 the gallery's open S16 file: a cached one (stamped), else the least recently stamped entry (the last of
// equals) is closed and deleted and a new CFile opened in its place (NULL when operator new fails; a CFileException is
// recorded as a render error and leaves NULL); the entry is stamped either way
CFile* __cdecl OpenGalleryFile(DWORD tag);
void __cdecl CloseGalleryFiles();  // Creatures2.exe 0x00459aa0 every cached file closed, deleted and cleared
CArchive& __stdcall operator>>(CArchive& ar, CGallery*& pOb);  // 0x0040fa80 ReadObject(RUNTIME_CLASS(CGallery))
