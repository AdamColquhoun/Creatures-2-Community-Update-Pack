// OwnerKit.exe .s16 sprite file (shared kit code, byte-identical to Hatchery.exe's, plus OwnerKit's RemoveAt and Save):
// here a creature's photo album. Class declaration: src/sprite_file.h.
// File layout: DWORD flags (bit 0: RGB565), WORD count, then count entries of
// { DWORD offset; WORD width; WORD height; }, pixel data at the given offsets.
#include <windows.h>
#include "sprite_file.h"
#include "kit.h"

// RE_CLASS(SpriteFile)
// RE_HOOK(~SpriteFile, 0x0040b800)
// RE_HOOK(Clear, 0x0040b860)
// RE_HOOK(RemoveAt, 0x0040b8b0)
// RE_HOOK(Load, 0x0040b910)  // from Hatchery.exe
// RE_HOOK(Save, 0x0040bd00)

// Frees every image.
// 0x0040b800
SpriteFile::~SpriteFile()
{
    Clear();
}

// Deletes every image and empties the list.
// 0x0040b860
void SpriteFile::Clear()
{
    for (int i = 0; i < images.GetSize(); i++)
        delete images[i];
    images.RemoveAll();
}

// Removes one photo from the album.
// 0x0040b8b0: deletes image `index` and closes the gap (no bounds check)
void SpriteFile::RemoveAt(int index)
{
    if (index < 0 || index >= images.GetSize())
        return;
    delete images[index];
    images.RemoveAt(index);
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
// 0x0040b910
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

static const DWORD S16_FLAG_RGB565 = 1;  // S16Header::flags bit 0

// Writes the album back to disk (after a photo was deleted).
// 0x0040bd00: writes every image as a .s16 file; the RGB565 flag is the first image's (RGB555 when there is none)
void SpriteFile::Save(LPCSTR path)
{
    char text[512];
    try {
        CFile file(path, CFile::modeCreate | CFile::modeWrite);
        DWORD flags = 0;
        if (images.GetSize() > 0 && images[0] != NULL && images[0]->rgb565 == TRUE)
            flags = S16_FLAG_RGB565;
        file.Write(&flags, sizeof(flags));
        WORD count = (WORD)images.GetSize();
        file.Write(&count, sizeof(count));

        DWORD offset = sizeof(S16Header) + images.GetSize() * sizeof(S16Entry);
        for (int i = 0; i < images.GetSize(); i++) {
            WORD imageWidth = (images[i] != NULL && images[i]->pixels != NULL && images[i]->width > 0) ? (WORD)images[i]->width : 0;
            WORD imageHeight = (images[i] != NULL && images[i]->pixels != NULL && images[i]->height > 0) ? (WORD)images[i]->height : 0;
            file.Write(&offset, sizeof(offset));
            file.Write(&imageWidth, sizeof(imageWidth));
            file.Write(&imageHeight, sizeof(imageHeight));
            offset += (DWORD)imageWidth * (DWORD)imageHeight * sizeof(WORD);
        }
        for (int i = 0; i < images.GetSize(); i++) {
            if (images[i] != NULL && images[i]->pixels != NULL && images[i]->width > 0 && images[i]->height > 0)
                file.Write(images[i]->pixels, (UINT)images[i]->width * (UINT)images[i]->height * sizeof(WORD));
        }
    }
    catch (CFileException* e) {
        e->Delete();
        throw CKitException(*(CKitException*)FormatString(text, "Error writing file \"%s\"", path));
    }
}
