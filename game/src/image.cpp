// Creatures 2 image (one sprite frame), the image cache, the pixel blitters and the game's bitmap font.
//
// An image's pixels are loaded from its gallery's file the first time it is locked (drawn), and the cache unloads
// the least recently used images to stay within about four million pixels. The blitters copy a block of 16-bit
// pixels into a render target, clipped to the view and allowing for the world wrapping round horizontally.
// The font (EUROCHARSET.DTA) is used to write text into images, for example on the blackboards.
//
// Class declaration and field notes: src/image.h. Related: src/gallery.cpp (sprite files),
// src/render_target.cpp (where pixels are drawn), src/cursor_sprite.cpp (an inlined copy of Lock).
// Expanded from IMPLEMENT_SERIAL(CImage, CObject, VERSIONABLE_SCHEMA | 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x00459dc0 scalar and vector deleting destructor.
#include <windows.h>
#include <mbstring.h>
#include "image.h"
#include "gallery.h"
#include "file_path.h"
#include "render_target.h"

// RE_CLASS(CImage)
// RE_HOOK(CreateObject, 0x004597b0)
// RE_HOOK(GetRuntimeClass, 0x00459810)
// RE_HOOK(CImage, 0x0045a320)
// RE_HOOK(~CImage, 0x0045a370)
// RE_HOOK(Release, 0x0045a3e0)
// RE_HOOK(Unload, 0x0045a9d0)
// RE_HOOK(Serialize, 0x0045a410)
// RE_HOOK(Lock, 0x0041cb30)
// RE_HOOK(DrawMasked, 0x0041c210)
// RE_HOOK(Draw, 0x0041c5a0)
// RE_HOOK(DrawMaskedAt, 0x0041c860)
// RE_HOOK(DrawPixelsMasked, 0x0041bef0)
// RE_HOOK(DrawPixelsAt, 0x0041c080)
// RE_HOOK(ReadPixels, 0x0041c4d0)
// RE_HOOK(DrawText, 0x0045a5c0)
// RE_HOOK(Recolour, 0x0045a7e0)
// RE_HOOK(TextWidth, 0x0045ab20)
// RE_HOOK(FreeImageMemory, 0x0045a950)
// RE_HOOK(LoadFont, 0x0045aa20)
// RE_HOOK(ResetImageCache, 0x0045ab60)
// RE_HOOK(FreeImageCache, 0x0045ab80)

// MFC run-time class plumbing: CImage's base class is CObject.
static CRuntimeClass* __stdcall CImage_GetBaseClass()  // 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CImage::classCImage = {
    "CImage", sizeof(CImage), 0x80000001, &CImage::CreateObject, &CImage_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CImage(RUNTIME_CLASS(CImage));

// Makes an empty CImage when one is read from a saved file (MFC serialisation).
// 0x004597b0
CObject* __stdcall CImage::CreateObject()
{
    return new CImage;
}

// MFC run-time type information.
// 0x00459810
CRuntimeClass* CImage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CImage::classCImage;
}

// An empty image: no gallery, no size, no pixels.
// 0x0045a320
CImage::CImage()
{
    m_data = NULL;
    m_flags = 0;
    m_dim10 = 0;
    m_dim12 = 0;
    m_field18 = 0;
    m_field14 = 0;
    m_gallery = NULL;
}

// Frees the pixels, keeping the cache counters right.
// 0x0045a370
CImage::~CImage()
{
    Release();
    if (m_data != NULL) {
        operator delete(m_data);
        m_data = NULL;
    }
}

// Frees the pixels: a plain buffer is just deleted, a cached image is unloaded (so the cache counters drop).
// 0x0045a3e0
void CImage::Release()
{
    if ((m_flags & 2) == 0) {
        if ((m_flags & 1) != 0) {
            Unload();
        }
    }
    else if (m_data != NULL) {
        operator delete(m_data);
        m_data = NULL;
        return;
    }
    return;
}

// Drops a cached image's pixels, if loaded, and takes it off the cache counters. It is read again on the next Lock.
// 0x0045a9d0
void CImage::Unload()
{
    if ((m_flags & 1) != 0) {
        m_flags = m_flags & 0xfe;
        g_imagePixels = g_imagePixels - m_dim12 * m_dim10;
        if (m_data != NULL) {
            operator delete(m_data);
            m_data = NULL;
        }
        g_imageCount = g_imageCount - 1;
    }
}

// Saves or loads the image's description (not its pixels, which stay in the gallery's file). See image.h for the
// field layout on disk.
// RECONSTRUCTION NOTE: the buffer checks below are MFC's inline CArchive operator<< / operator>> expanded by the
// compiler; they are written out to match the original's instruction order.
// 0x0045a410
void CImage::Serialize(CArchive& ar)
{
    if (!ar.IsLoading())
    {
        ar.WriteObject((CObject*)m_gallery);

        BYTE flags = m_flags;
        if (ar.m_lpBufMax < ar.m_lpBufCur + 1)
            ar.Flush();
        *ar.m_lpBufCur = flags;
        BYTE* cur = ar.m_lpBufCur;
        ar.m_lpBufCur = cur + 1;

        WORD dim10 = m_dim10;
        if (ar.m_lpBufMax < cur + 5)
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = (DWORD)dim10;
        cur = ar.m_lpBufCur;
        ar.m_lpBufCur = cur + 4;

        WORD dim12 = m_dim12;
        if (ar.m_lpBufMax < cur + 8)
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = (DWORD)dim12;
        cur = ar.m_lpBufCur;
        ar.m_lpBufCur = cur + 4;

        DWORD field14 = m_field14;
        if (ar.m_lpBufMax < cur + 8)
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = field14;
        ar.m_lpBufCur = ar.m_lpBufCur + 4;
        return;
    }

    CArchive& in = operator>>(ar, m_gallery);

    if (in.m_lpBufMax < in.m_lpBufCur + 1)
        in.FillBuffer((UINT)(in.m_lpBufCur - in.m_lpBufMax) + 1);
    m_flags = *in.m_lpBufCur;
    BYTE* cur = in.m_lpBufCur;
    BYTE* next = cur + 1;
    in.m_lpBufCur = next;

    if (in.m_lpBufMax < cur + 5)
        in.FillBuffer((UINT)(next - in.m_lpBufMax) + 4);
    *reinterpret_cast<DWORD*>(&m_dim10) = *(DWORD*)in.m_lpBufCur;
    cur = in.m_lpBufCur;
    next = cur + 4;
    in.m_lpBufCur = next;

    if (in.m_lpBufMax < cur + 8)
        in.FillBuffer((UINT)(next - in.m_lpBufMax) + 4);
    *reinterpret_cast<DWORD*>(&m_dim12) = *(DWORD*)in.m_lpBufCur;
    cur = in.m_lpBufCur;
    next = cur + 4;
    in.m_lpBufCur = next;

    if (in.m_lpBufMax < cur + 8)
        in.FillBuffer((UINT)(next - in.m_lpBufMax) + 4);
    m_field14 = *(DWORD*)in.m_lpBufCur;
    in.m_lpBufCur = in.m_lpBufCur + 4;

    // A loaded image starts unloaded and unused; a plain-buffer image gets a fresh (uninitialised) buffer.
    BYTE flags = m_flags;
    m_field18 = 0;
    m_flags = flags & 0xfe;
    if (flags & 2)
    {
        m_data = operator new((UINT)m_dim10 * (UINT)m_dim12 * 2);
    }
}

// RenderSystem.h's inlines, emitted out of line in view_camera.obj (0x0041bef0..0x0041cb30)
extern int g_defaultEntityField10;  // 0x004805a4 the world width
extern long g_renderResult;         // 0x00480448
extern int g_renderErrorLine;       // 0x0048044c
extern char g_renderErrorFile[];    // 0x00480238
DWORD g_imageStamp;                 // 0x00482c8c bumped by every Lock; the image keeps it (m_field18) for FreeImageMemory
// FreeImageMemory (0x0045a950): the loaded, unpinned image (m_flags bit 0 set, bit 2 clear) with the oldest stamp is unloaded
void __fastcall FreeImageMemory();

static const UINT IMAGE_CACHE_PIXELS = 0x400000;  // the loaded images' pixel budget
static const long RENDER_ERROR_READ = 0x8aaa0005;  // the render error recorded for a failed pixel read

// The blit the drawers inline (see DrawPixelsMasked in image.h); the source rows are width pixels apart.
// Copies a width x height block of pixels at world (x, y) into the target, relative to the view's top-left corner
// and moved by (dx, dy). When `masked` is set, black (0) pixels are transparent.
// ORIGINAL QUIRK: the clip stops one short of the view's right and bottom edges (lastX / lastY), so the last column
// and row of the view are never drawn into.
static void Blit(const WORD* pixels, int width, int height, RenderTarget* target, int x, int y, const RECT* view, int dx,
                 int dy, BOOL masked)
{
    int skipX = 0;
    int skipY = 0;
    x -= view->left;
    y -= view->top;
    // The world wraps round horizontally: an image more than half a world away is drawn from the other side.
    if (x > g_defaultEntityField10 / 2) {
        x -= g_defaultEntityField10;
    } else if (x < -(g_defaultEntityField10 / 2)) {
        x += g_defaultEntityField10;
    }
    int endX = x + width;
    int endY = y + height;
    int lastX = view->right - view->left - 1;
    int lastY = view->bottom - view->top - 1;
    if (lastX <= 0 || lastY <= 0 || x > lastX || y > lastY || endX < 0 || endY < 0) {
        return;
    }
    if (x < 0) {
        skipX = -x;
        x = 0;
    }
    if (y < 0) {
        skipY = -y;
        y = 0;
    }
    int columns = width;
    int rows = height;
    if (endX > lastX) {
        columns = lastX - endX + width;
    }
    if (endY > lastY) {
        rows = lastY - endY + height;
    }
    const WORD* from = pixels + skipY * width + skipX;
    int pitch = target->m_pitch;
    WORD* to = target->m_bits + (y + dy) * pitch + x + dx;
    columns -= skipX;
    rows -= skipY;
    for (; rows != 0; rows--) {
        for (int n = columns; n != 0; n--) {
            WORD pixel = *from++;
            if (!masked || pixel != 0) {
                *to = pixel;
            }
            to++;
        }
        from += width - columns;
        to += pitch - columns;
    }
}

// Reads an image's pixels from its gallery file.
// LOGIC NOTE: a short read still counts as success, leaving the rest of the buffer uninitialised.
// 0x0041c4d0
BOOL ReadPixels(void** pixels, CFile* file, int width, int height)
{
    // The width x height pixels from the file (TRUE when anything was read). A file exception is recorded as render error
    // 0x8aaa0005 at RenderSystem.h line 160 (its message is fetched and unused; the exception is not deleted) and FALSE.
    try {
        return file->Read(*pixels, width * height * 2) != 0;
    } catch (CFileException* e) {
        char message[256];
        e->GetErrorMessage(message, sizeof message, NULL);
        g_renderResult = RENDER_ERROR_READ;
        g_renderErrorLine = 160;  // RenderSystem.h
        strcpy(g_renderErrorFile, "C:\\C2Dev\\Small Furries\\RenderSystem.h");
        // ORIGINAL BUG: the exception is never deleted (leaked)
        return FALSE;
    }
}

// Lock's body (Lock and the CImage drawers)
// ORIGINAL BUG: when ReadPixels fails, the new buffer is left in m_data and counted in g_imagePixels and g_imageCount,
// but the loaded bit is not set. Unload therefore never takes it off the counters, and the next Lock allocates a new
// buffer over the old pointer, leaking it. The cache's idea of its size grows with every failed read.
// ORIGINAL QUIRK: under MFC, operator new throws on failure rather than returning NULL, so the retry loop after it
// is never used. An image larger than the whole budget would loop for ever (FreeImageMemory has nothing to free).
static BOOL LockImage(CImage* image)
{
    if (image->m_dim10 == 0 || image->m_dim12 == 0 || image->m_field14 == 0) {
        return FALSE;
    }
    image->m_field18 = ++g_imageStamp;
    if (image->m_flags & 3) {
        return TRUE;
    }
    CFile* file = OpenGalleryFile(image->m_gallery->m_tag);
    if (file != NULL) {
        file->Seek(image->m_field14, CFile::begin);
        int count = image->m_dim12 * image->m_dim10;
        while ((UINT)(g_imagePixels + count) > IMAGE_CACHE_PIXELS) {
            FreeImageMemory();
        }
        image->m_data = operator new(image->m_dim10 * image->m_dim12 * 2);
        while (image->m_data == NULL) {
            FreeImageMemory();
            image->m_data = operator new(image->m_dim10 * image->m_dim12 * 2);
        }
        g_imagePixels += count;
        g_imageCount++;
        if (ReadPixels(&image->m_data, file, image->m_dim10, image->m_dim12)) {
            image->m_flags |= 1;
            return TRUE;
        }
    }
    ThrowLastError();
    return FALSE;
}

// Makes sure the pixels are in memory before they are used; see the notes inside.
// 0x0041cb30
BOOL CImage::Lock()
{
    // Stamped with the next use count; an image not loaded (bits 0 and 1 clear) is read from its gallery's file at
    // m_field14, after unloading the least recently used images while the cache would pass 0x400000 pixels (and while the
    // allocation fails). FALSE for an image with no size or file offset, and (after ThrowLastError) when it cannot be read.
    return LockImage(this);
}

// Draws the image with black transparent.
// 0x0041c210
void CImage::DrawMasked(RenderTarget* target, int x, int y, const RECT* view)
{
    if (LockImage(this)) {
        Blit((const WORD*)m_data, m_dim10, m_dim12, target, x, y, view, 0, 0, TRUE);
    }
}

// Draws the image opaque (every pixel copied).
// 0x0041c5a0
void CImage::Draw(RenderTarget* target, int x, int y, const RECT* view)
{
    if (LockImage(this)) {
        Blit((const WORD*)m_data, m_dim10, m_dim12, target, x, y, view, 0, 0, FALSE);
    }
}

// Draws the image with black transparent, moved (dx, dy) further into the target.
// 0x0041c860
void CImage::DrawMaskedAt(RenderTarget* target, int x, int y, const RECT* view, int dx, int dy)
{
    if (LockImage(this)) {
        Blit((const WORD*)m_data, m_dim10, m_dim12, target, x, y, view, dx, dy, TRUE);
    }
}

// Draws a raw pixel block with black transparent.
// 0x0041bef0
void DrawPixelsMasked(void** pixels, RenderTarget* target, int x, int y, int width, int height, const RECT* view)
{
    Blit((const WORD*)*pixels, width, height, target, x, y, view, 0, 0, TRUE);
}

// Draws a raw pixel block opaque, moved (dx, dy) further into the target.
// 0x0041c080
void DrawPixelsAt(void** pixels, RenderTarget* target, int x, int y, int width, int height, const RECT* view, int dx, int dy)
{
    Blit((const WORD*)*pixels, width, height, target, x, y, view, dx, dy, FALSE);
}

// EUROCHARSET.DTA: 256 glyphs of 6 x 12 colour indices (0 paper, 1 ink, 2 shade), then 256 WORD widths
static const int GLYPH_WIDTH = 6;
static const int GLYPH_HEIGHT = 12;
static const int GLYPH_SIZE = GLYPH_WIDTH * GLYPH_HEIGHT;
static const UINT FONT_GLYPHS_SIZE = 256 * GLYPH_SIZE;
// The application object's directory table (see MakeFilePath): entry 2 is the Images directory.
static const int DIR_TABLE_OFFSET = 0x120;
static const int DIR_ENTRY_SIZE = 0x104;
static const int DIR_IMAGES = 2;

BYTE* g_fontGlyphs;     // 0x00482c60
WORD g_fontWidths[256];  // 0x00482a60

// Writes text into the image's own pixels with the game's bitmap font (used, for example, by the blackboards).
// Each glyph's full 6 x 12 cell is painted, paper included; see the ORIGINAL BUG note in image.h about clipping.
// LOGIC NOTE: unlike TextWidth, this does not stop at '|' and steps one byte at a time rather than with _mbsinc.
// 0x0045a5c0
void CImage::DrawText(int x, int y, const BYTE* text, WORD paper, WORD ink, WORD shade)
{
    if (!LockImage(this)) {
        return;
    }
    WORD* pixels = (WORD*)m_data;
    WORD colours[3];
    colours[0] = paper;
    colours[1] = ink;
    colours[2] = shade;
    int left = x;
    for (; *text != '\0'; text++) {
        BYTE c = *text;
        if (c == '\n') {
            y += GLYPH_HEIGHT;
            x = left;
            continue;
        }
        const BYTE* glyph = g_fontGlyphs + c * GLYPH_SIZE;
        WORD* row = pixels + m_dim10 * y + x;
        for (int rows = GLYPH_HEIGHT; rows != 0; rows--) {
            for (int k = 0; k < GLYPH_WIDTH; k++) {
                row[k] = colours[*glyph++];
            }
            row += m_dim10;
        }
        x += g_fontWidths[c] + 1;
    }
}

// Replaces every pixel by its entry in a colour table (used to tint a creature's sprites). The table is indexed by
// the 16-bit pixel value, so it must have 65536 entries.
// 0x0045a7e0
void CImage::Recolour(const WORD* lut)
{
    if (!LockImage(this)) {
        return;
    }
    WORD* pixel = (WORD*)m_data;
    for (int count = m_dim10 * m_dim12; count != 0; count--) {
        *pixel = lut[*pixel];
        pixel++;
    }
}

// Measures text in pixels up to its end or the first '|' (which callers appear to use as a line or field break).
// 0x0045ab20
short __cdecl TextWidth(const BYTE* text)
{
    short width = 0;
    for (; *text != 0 && *text != '|'; text = _mbsinc(text)) {
        width += g_fontWidths[*text] + 1;
    }
    return width;
}

// Makes room in the image cache by unloading the least recently used image that is loaded and not pinned.
// 0x0045a950
void __fastcall FreeImageMemory()
{
    if (g_imageCount == 0) {
        return;
    }
    // ORIGINAL BUG: with no candidate `oldest` is never set: the original calls Unload on whatever ECX held.
    // That happens when every loaded image is pinned (bit 2) or was stamped by the current Lock; the game then
    // calls Unload on a garbage pointer (NULL in this reconstruction) and is likely to crash.
    CImage* oldest = NULL;
    DWORD stamp = g_imageStamp;
    for (int i = 0; i < g_galleries.m_nSize; i++) {
        CGallery* gallery = (CGallery*)g_galleries.m_pData[i];
        CImage* image = gallery->m_images;
        for (int k = 0; k < gallery->m_size; k++) {
            if ((image->m_flags & 1) != 0 && (image->m_flags & 4) == 0 && image->m_field18 < stamp) {
                oldest = image;
                stamp = image->m_field18;
            }
            image++;
        }
    }
    oldest->Unload();
}

// Loads the game's bitmap font, EUROCHARSET.DTA, from the Images directory.
// ORIGINAL BUG: `path` holds 128 bytes but the directory entry can be up to 0x104 (260) bytes long. An Images
// directory path longer than 112 characters overflows the stack buffer when the file name is added.
// ORIGINAL QUIRK: the two Read results are not checked; a short font file leaves the rest of the tables as they were.
// 0x0045aa20
void __cdecl LoadFont()
{
    char path[128];
    strcpy(path, (const char*)(g_app + DIR_TABLE_OFFSET + DIR_IMAGES * DIR_ENTRY_SIZE));
    strcat(path, "EUROCHARSET.DTA");
    CFile file(path, CFile::modeRead | CFile::shareDenyNone);
    g_fontGlyphs = (BYTE*)operator new(FONT_GLYPHS_SIZE);
    file.Read(g_fontGlyphs, FONT_GLYPHS_SIZE);
    file.Read(g_fontWidths, sizeof g_fontWidths);
}

// Resets the cache counters and use stamps to zero and loads the font. Called by SFCDoc when a new world is made or
// a saved world opened (src/sfc_doc.cpp), after the old world's images were freed.
// 0x0045ab60
void __cdecl ResetImageCache()
{
    g_galleryFileStamp = 0;
    g_imageStamp = 0;
    g_imageCount = 0;
    g_imagePixels = 0;
    LoadFont();
}

// Closes the open gallery files and frees the font. Called from SFCDoc::DeleteContents, when a world is closed.
// ORIGINAL BUG: g_fontGlyphs is left pointing at the freed memory. Normally ResetImageCache loads a new font straight
// after, but if opening a world fails after MFC has called DeleteContents, ResetImageCache is skipped: text drawing
// then reads freed memory and the next DeleteContents frees the same block a second time.
// 0x0045ab80
void __cdecl FreeImageCache()
{
    CloseGalleryFiles();
    operator delete(g_fontGlyphs);
}
