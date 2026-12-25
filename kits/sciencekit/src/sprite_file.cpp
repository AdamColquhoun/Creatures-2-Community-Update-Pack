// ScienceKit.exe .s16 sprite file (shared kit code, as in Hatchery.exe). Class declaration: src/sprite_file.h.
// File layout: DWORD flags (bit 0: RGB565), WORD count, then count entries of
// { DWORD offset; WORD width; WORD height; }, pixel data at the given offsets.
#include <windows.h>
#include "sprite_file.h"
#include "kit.h"

// RE_CLASS(SpriteFile)
// RE_HOOK(~SpriteFile, 0x0040f8b0)
// RE_HOOK(Clear, 0x0040f910)
// RE_HOOK(Load, 0x0040f960)

// Frees all the images.
// 0x0040f8b0
SpriteFile::~SpriteFile()
{
    Clear();
}

// Deletes all images and empties the list.
// 0x0040f910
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
// 0x0040f960
// Same source as Hatchery.exe's 0x00406090: the two builds differ only in which stack slots hold two locals of the inlined
// CArray::SetSize (ScienceKit [ebp-0x14] / [ebp-0x1c] where Hatchery has them swapped), a register-allocation difference.
// Reads a .s16 sprite file: header, image table, then one Sprite per image (pixels RGB565 when flags bit 0 is set).
void SpriteFile::Load(LPCSTR path)
{
    BYTE* buffer = NULL;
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
        const S16Entry* entries = (const S16Entry*)(buffer + sizeof(S16Header));
        int count = header->count;

        // FIXED (was ORIGINAL BUG): validate table and per-sprite pixel bounds against fileSize, and store each
        // Sprite before calling Create (clearing all on error) so a throwing Create never leaks a Sprite.
        if ((ULONGLONG)sizeof(S16Header) + (ULONGLONG)count * sizeof(S16Entry) > (ULONGLONG)fileSize)
            throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));

        images.SetSize(count);
        for (int i = 0; i < count; i++)
            images[i] = NULL;

        for (int i = 0; i < count; i++) {
            ULONGLONG pixelBytes = (ULONGLONG)entries[i].width * (ULONGLONG)entries[i].height * sizeof(WORD);
            if ((ULONGLONG)entries[i].offset + pixelBytes > (ULONGLONG)fileSize)
                throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));

            Sprite* sprite = new Sprite;
            images[i] = sprite;
            sprite->Create((const WORD*)(buffer + entries[i].offset), entries[i].width, entries[i].height,
                           header->flags & 1, TRUE);
        }

        delete[] buffer;
    }
    catch (CFileException* e) {
        Clear();
        delete[] buffer;
        e->Delete();
        throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));
    }
    catch (CMemoryException* e) {
        Clear();
        delete[] buffer;
        e->Delete();
        throw CKitException(*(CKitException*)FormatString(text, "Error allocating memory"));
    }
    catch (CKitException e) {
        Clear();
        delete[] buffer;
        throw e;
    }
}

