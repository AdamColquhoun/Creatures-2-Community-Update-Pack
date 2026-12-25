// BreedersKit.exe .s16 sprite file (shared kit code, ported from Hatchery.exe). Class declaration: src/sprite_file.h.
// File layout: DWORD flags (bit 0: RGB565), WORD count, then count entries of
// { DWORD offset; WORD width; WORD height; }, pixel data at the given offsets.
#include <windows.h>
#include "sprite_file.h"
#include "kit.h"

// RE_CLASS(SpriteFile)
// RE_HOOK(~SpriteFile, 0x0040c550)
// RE_HOOK(Clear, 0x0040c5b0)
// RE_HOOK(Load, 0x0040c600)  // from Hatchery.exe

// Deletes all images.
// 0x0040c550
SpriteFile::~SpriteFile()
{
    Clear();
}

// Deletes all images and empties the list.
// 0x0040c5b0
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
// 0x0040c600
void SpriteFile::Load(LPCSTR path)
{
    BYTE* buffer = NULL;
    char text[512];
    Clear();
    try {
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
        DWORD tableSize = (DWORD)sizeof(S16Header) + (DWORD)count * (DWORD)sizeof(S16Entry);
        if (fileSize < tableSize)
            throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));

        const S16Entry* entries = (const S16Entry*)(buffer + sizeof(S16Header));

        images.SetSize(count);
        for (int i = 0; i < count; i++) {
            // FIXED (was ORIGINAL BUG): validate entry offset and pixel size against fileSize and attach sprite to
            // images[i] before Create so any exception cleans it up via Clear()
            DWORD offset = entries[i].offset;
            DWORD width = entries[i].width;
            DWORD height = entries[i].height;
            if (offset > fileSize)
                throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));
            DWORD availBytes = fileSize - offset;
            if (height != 0 && width > availBytes / sizeof(WORD) / height)
                throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));

            Sprite* sprite = new Sprite;
            images[i] = sprite;
            sprite->Create((const WORD*)(buffer + offset), (int)width, (int)height,
                           header->flags & 1, TRUE);
        }

        delete[] buffer;
    }
    catch (CFileException* e) {
        delete[] buffer;
        Clear();
        e->Delete();
        throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));
    }
    catch (CMemoryException* e) {
        delete[] buffer;
        Clear();
        e->Delete();
        throw CKitException(*(CKitException*)FormatString(text, "Error allocating memory"));
    }
    catch (CKitException e) {
        delete[] buffer;
        Clear();
        throw e;
    }
}

