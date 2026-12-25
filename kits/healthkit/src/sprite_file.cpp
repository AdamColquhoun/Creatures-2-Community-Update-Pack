// HealthKit.exe .s16 sprite file (shared kit code, as in Hatchery.exe): all the images of one sprite file. Class
// declaration: src/sprite_file.h.
// File layout: DWORD flags (bit 0: RGB565), WORD count, then count entries of
// { DWORD offset; WORD width; WORD height; }, pixel data at the given offsets.
#include <windows.h>
#include "sprite_file.h"
#include "kit.h"

// RE_CLASS(SpriteFile)
// RE_HOOK(~SpriteFile, 0x0040d340)
// RE_HOOK(Clear, 0x0040d3a0)
// RE_HOOK(Load, 0x0040d3f0)  // from Hatchery.exe

// Deletes all images.
// 0x0040d340
SpriteFile::~SpriteFile()
{
    Clear();
}

// Deletes all images and empties the list.
// 0x0040d3a0
void SpriteFile::Clear()
{
    for (int i = 0; i < images.GetSize(); i++)
        delete images[i];
    images.RemoveAll();
}

// .s16 file header and image table (the header is 6 bytes, so the entries are not DWORD-aligned).
#pragma pack(push, 2)
struct S16Header {
    DWORD flags;  // bit 0: RGB565, else RGB555
    WORD count;   // number of images
};
#pragma pack(pop)

struct S16Entry {
    DWORD offset;  // file offset of the pixel data
    WORD width;
    WORD height;
};

// Reads every image of an .s16 file; throws CKitException when it cannot be read.
// 0x0040d3f0
void SpriteFile::Load(LPCSTR path)
{
    BYTE* buffer = NULL;
    Sprite* sprite = NULL;
    char text[512];
    try {
        Clear();
        CFile file(path, CFile::modeRead);  // inside the try: open failures reach the CFileException handler
        CFileStatus status;

        if (!file.GetStatus(status) || status.m_size < (LONG)sizeof(S16Header))
            throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));

        DWORD fileSize = (DWORD)status.m_size;
        buffer = new BYTE[fileSize];
        if (file.Read(buffer, fileSize) != fileSize)
            throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));
        file.Close();

        const S16Header* header = (const S16Header*)buffer;
        int count = header->count;
        if (sizeof(S16Header) + (size_t)count * sizeof(S16Entry) > fileSize)
            throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));
        const S16Entry* entries = (const S16Entry*)(buffer + sizeof(S16Header));

        images.SetSize(count);
        for (int i = 0; i < count; i++) {
            // FIXED (was ORIGINAL BUG): validate entry offsets/sizes against fileSize and clean up sprite on error
            size_t pixelBytes = (size_t)entries[i].width * (size_t)entries[i].height * sizeof(WORD);
            if (entries[i].offset > fileSize ||
                (entries[i].width != 0 && pixelBytes / sizeof(WORD) / (size_t)entries[i].width != (size_t)entries[i].height) ||
                pixelBytes > (size_t)(fileSize - entries[i].offset)) {
                throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));
            }
            sprite = new Sprite;
            sprite->Create((const WORD*)(buffer + entries[i].offset), entries[i].width, entries[i].height,
                           header->flags & 1, TRUE);
            images[i] = sprite;
            sprite = NULL;
        }

        delete[] buffer;
    }
    catch (CFileException* e) {
        delete sprite;
        delete[] buffer;
        Clear();
        e->Delete();
        throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));
    }
    catch (CMemoryException* e) {
        delete sprite;
        delete[] buffer;
        Clear();
        e->Delete();
        throw CKitException(*(CKitException*)FormatString(text, "Error allocating memory"));
    }
    catch (CKitException e) {
        delete sprite;
        delete[] buffer;
        Clear();
        throw e;
    }
}

