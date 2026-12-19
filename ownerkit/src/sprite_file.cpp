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
    BYTE* buffer = NULL;
    char text[512];
    try {
        CFile file(path, CFile::modeRead);  // inside the try: open failures reach the CFileException handler
        CFileStatus status;

        if (!file.GetStatus(status))
            throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));

        buffer = new BYTE[status.m_size];
        if (file.Read(buffer, status.m_size) != (UINT)status.m_size)
            throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));
        file.Close();

        const S16Header* header = (const S16Header*)buffer;
        const S16Entry* entries = (const S16Entry*)(buffer + sizeof(S16Header));
        int count = header->count;

        images.SetSize(count);
        for (int i = 0; i < count; i++) {
            // ORIGINAL BUG: the image count, offsets and sizes are not checked against the file size, so a
            // truncated or corrupt album reads past the end of `buffer` (garbage photos or a crash).
            Sprite* sprite = new Sprite;
            sprite->Create((const WORD*)(buffer + entries[i].offset), entries[i].width, entries[i].height,
                           header->flags & 1, TRUE);
            images[i] = sprite;
        }

        delete[] buffer;
    }
    catch (CFileException* e) {
        delete[] buffer;
        e->Delete();
        throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));
    }
    catch (CMemoryException* e) {
        delete[] buffer;
        e->Delete();
        throw CKitException(*(CKitException*)FormatString(text, "Error allocating memory"));
    }
    catch (CKitException e) {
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
        if (images.GetSize() > 0 && images[0]->rgb565 == TRUE)
            flags = S16_FLAG_RGB565;
        file.Write(&flags, sizeof(flags));
        WORD count = (WORD)images.GetSize();
        file.Write(&count, sizeof(count));

        DWORD offset = sizeof(S16Header) + images.GetSize() * sizeof(S16Entry);
        for (int i = 0; i < images.GetSize(); i++) {
            WORD imageWidth = (WORD)images[i]->width;
            WORD imageHeight = (WORD)images[i]->height;
            file.Write(&offset, sizeof(offset));
            file.Write(&imageWidth, sizeof(imageWidth));
            file.Write(&imageHeight, sizeof(imageHeight));
            offset += imageWidth * imageHeight * sizeof(WORD);
        }
        for (int i = 0; i < images.GetSize(); i++)
            file.Write(images[i]->pixels, images[i]->width * images[i]->height * sizeof(WORD));
    }
    catch (CFileException* e) {
        e->Delete();
        throw CKitException(*(CKitException*)FormatString(text, "Error writing file \"%s\"", path));
    }
}
