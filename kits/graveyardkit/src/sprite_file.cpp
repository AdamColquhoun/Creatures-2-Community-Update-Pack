// GraveyardKit.exe: a Creatures .s16 sprite file (shared kit code from OwnerKit.exe). Class declaration: src/sprite_file.h.
// File layout: DWORD flags (bit 0: RGB565), WORD count, then count entries of
// { DWORD offset; WORD width; WORD height; }, pixel data at the given offsets.
#include <windows.h>
#include "sprite_file.h"
#include "kit.h"

// RE_CLASS(SpriteFile)
// RE_HOOK(~SpriteFile, 0x00409b40)
// RE_HOOK(Clear, 0x00409ba0)
// (not paired in GraveyardKit.exe: RemoveAt, OwnerKit.exe 0x0040b8b0)
// RE_HOOK(Load, 0x00409bf0)
// (not paired in GraveyardKit.exe: Save, OwnerKit.exe 0x0040bd00)

// Frees every image.
// 0x00409b40
SpriteFile::~SpriteFile()
{
    Clear();
}

// Deletes every image and empties the list.
// 0x00409ba0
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

// Reads a whole .s16 file and builds one Sprite per image; every error becomes a CKitException.
// 0x00409bf0
void SpriteFile::Load(LPCSTR path)
{
    Clear();
    BYTE* buffer = NULL;
    char text[512];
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
        // FIXED (was ORIGINAL BUG): validate header, entry table, and each sprite's offset and pixel size against fileSize before reading.
        DWORD tableSize = sizeof(S16Header) + (DWORD)count * sizeof(S16Entry);
        if (tableSize > fileSize)
            throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));

        const S16Entry* entries = (const S16Entry*)(buffer + sizeof(S16Header));
        for (int i = 0; i < count; i++) {
            DWORD offset = entries[i].offset;
            ULONGLONG pixelBytes = (ULONGLONG)entries[i].width * (ULONGLONG)entries[i].height * sizeof(WORD);
            if (offset > fileSize || pixelBytes > (ULONGLONG)(fileSize - offset))
                throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));
        }

        images.SetSize(count);
        for (int i = 0; i < count; i++) {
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
