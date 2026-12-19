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
            // ORIGINAL BUG: the offsets and sizes in the table are not checked against the file size (a damaged file
            // is read past the buffer), and a sprite whose Create throws is leaked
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

