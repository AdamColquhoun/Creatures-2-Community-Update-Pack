// Hatchery.exe .s16 sprite file: loads every image of a Creatures sprite file (Omelette.s16 holds the eggs, shadow,
// scenery and icons). Declaration: sprite_file.h.
// File layout: DWORD flags (bit 0: RGB565), WORD count, then count entries of
// { DWORD offset; WORD width; WORD height; }, pixel data at the given offsets.
#include <windows.h>
#include "sprite_file.h"
#include "kit.h"

// RE_CLASS(SpriteFile)
// RE_HOOK(~SpriteFile, 0x00405fe0)
// RE_HOOK(Clear, 0x00406040)
// RE_HOOK(Load, 0x00406090)

// Frees every image.
// 0x00405fe0
SpriteFile::~SpriteFile()
{
    Clear();
}

// Deletes the images and empties the list.
// 0x00406040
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

// Reads the whole file into memory and builds one masked Sprite per image; failures throw a CKitException.
// 0x00406090
void SpriteFile::Load(LPCSTR path)
{
    BYTE* buffer = NULL;
    char text[512];
    if (path == NULL)
        throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"\""));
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
        const S16Entry* entries = (const S16Entry*)(buffer + sizeof(S16Header));
        int count = header->count;

        // FIXED (was ORIGINAL BUG): validate header table size and each entry's offset and pixel byte size against
        // fileSize so a truncated or corrupt .s16 file cannot make Create read past the end of buffer.
        if (sizeof(S16Header) + (ULONGLONG)count * sizeof(S16Entry) > fileSize)
            throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));

        for (int i = 0; i < count; i++) {
            ULONGLONG pixelBytes = (ULONGLONG)entries[i].width * (ULONGLONG)entries[i].height * sizeof(WORD);
            if (entries[i].offset > fileSize || pixelBytes > (ULONGLONG)(fileSize - entries[i].offset))
                throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));
        }

        Clear();
        images.SetSize(count);
        for (int i = 0; i < count; i++)
            images[i] = NULL;
        for (int i = 0; i < count; i++) {
            Sprite* sprite = new Sprite;
            images[i] = sprite;
            sprite->Create((const WORD*)(buffer + entries[i].offset), entries[i].width, entries[i].height,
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
