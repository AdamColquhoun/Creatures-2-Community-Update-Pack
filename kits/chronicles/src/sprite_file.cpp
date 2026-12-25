// ChroniclesKit.exe .s16 sprite file: reads a whole Creatures sprite file and builds one Sprite per image.
// Byte-identical to Hatchery.exe. Class declaration: src/sprite_file.h.
// File layout: DWORD flags (bit 0: RGB565), WORD count, then count entries of
// { DWORD offset; WORD width; WORD height; }, pixel data at the given offsets.
#include <windows.h>
#include "sprite_file.h"
#include "kit.h"

// RE_CLASS(SpriteFile)
// RE_HOOK(~SpriteFile, 0x004077d0)
// RE_HOOK(Clear, 0x00407830)
// RE_HOOK(Load, 0x00407880)

// Frees every image.
// 0x004077d0
SpriteFile::~SpriteFile()
{
    Clear();
}

// Deletes every Sprite and empties the list.
// 0x00407830
void SpriteFile::Clear()
{
    int i = 0;
    if (0 < images.m_nSize) {
        do {
            Sprite* sprite = images.m_pData[i];
            if (sprite != NULL) {
                sprite->~Sprite();
                operator delete(sprite);
            }
            i = i + 1;
        } while (i < images.m_nSize);
    }
    if (images.m_pData != NULL) {
        operator delete(images.m_pData);
        images.m_pData = NULL;
    }
    images.m_nMaxSize = 0;
    images.m_nSize = 0;
}

// Loads all images of an .s16 file. Any file or memory error becomes a CKitException with a readable message.
// FIXED (was ORIGINAL BUG): validate header size, entry table size, per-entry offset and pixel dimensions against file size,
// clear existing sprites first, and clean up partially loaded sprites on exception
// 0x00407880
void SpriteFile::Load(LPCSTR path)
{
    BYTE* buffer = NULL;
    char text[512];
    Clear();
    try {
        CFile file(path, CFile::modeRead);  // inside the try: open failures reach the CFileException handler
        CFileStatus status;

        if (!file.GetStatus(status) || status.m_size < 6) {
            CKitException ex1 = *(CKitException*)FormatString(text, "Error reading file \"%s\"", path);
            throw ex1;
        }

        DWORD fileSize = (DWORD)status.m_size;
        buffer = new BYTE[fileSize];
        if (file.Read(buffer, fileSize) != fileSize) {
            CKitException ex2 = *(CKitException*)FormatString(text, "Error reading file \"%s\"", path);
            throw ex2;
        }
        file.Close();

        DWORD flags = *(DWORD*)buffer;
        int count = *(WORD*)(buffer + 4);
        DWORD tableSize = 6U + (DWORD)count * 8U;
        if (fileSize < tableSize) {
            CKitException exTable = *(CKitException*)FormatString(text, "Error reading file \"%s\"", path);
            throw exTable;
        }
        const BYTE* entry = buffer + 6;

        images.SetSize(count);

        for (int i = 0; i < count; i++) {
            DWORD offset = *(DWORD*)entry;
            WORD width = *(WORD*)(entry + 4);
            WORD height = *(WORD*)(entry + 6);
            entry += 8;

            if (offset > fileSize) {
                CKitException exBounds = *(CKitException*)FormatString(text, "Error reading file \"%s\"", path);
                throw exBounds;
            }
            DWORD availBytes = fileSize - offset;
            if (height != 0 && (DWORD)width > availBytes / sizeof(WORD) / (DWORD)height) {
                CKitException exBounds = *(CKitException*)FormatString(text, "Error reading file \"%s\"", path);
                throw exBounds;
            }

            Sprite* sprite = new Sprite;
            images.m_pData[i] = sprite;
            sprite->Create((const WORD*)(buffer + offset), width, height, flags & 1, TRUE);
        }

        delete[] buffer;
    }
    catch (CFileException* e) {
        delete[] buffer;
        Clear();
        e->Delete();
        CKitException ex3 = *(CKitException*)FormatString(text, "Error reading file \"%s\"", path);
        throw ex3;
    }
    catch (CMemoryException* e) {
        delete[] buffer;
        Clear();
        e->Delete();
        CKitException ex4 = *(CKitException*)FormatString(text, "Error allocating memory");
        throw ex4;
    }
    catch (CKitException e) {
        delete[] buffer;
        Clear();
        throw e;
    }
}
