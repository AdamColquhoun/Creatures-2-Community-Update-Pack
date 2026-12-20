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
// ORIGINAL BUG: the header's count, offsets and sizes are trusted, so a truncated or corrupt file reads past the buffer.
// 0x00407880
void SpriteFile::Load(LPCSTR path)
{
    BYTE* buffer = NULL;
    char text[512];
    try {
        CFile file(path, CFile::modeRead);  // inside the try: open failures reach the CFileException handler
        CFileStatus status;

        if (!file.GetStatus(status)) {
            CKitException ex1 = *(CKitException*)FormatString(text, "Error reading file \"%s\"", path);
            throw ex1;
        }

        buffer = (BYTE*)operator new(status.m_size);
        // (the compiler's signed/unsigned warning here is harmless: file sizes are never negative)
        if (file.Read(buffer, status.m_size) != status.m_size) {
            CKitException ex2 = *(CKitException*)FormatString(text, "Error reading file \"%s\"", path);
            throw ex2;
        }
        file.Close();

        DWORD flags = *(DWORD*)buffer;
        int count = *(WORD*)(buffer + 4);
        const BYTE* entry = buffer + 6;

        // RECONSTRUCTION NOTE: written out because the compiler inlined it.
        // LOGIC NOTE: existing Sprites are not deleted here, so loading into a non-empty SpriteFile would leak them; callers Clear first or load once.
        // Inlined CArray<Sprite*, Sprite*>::SetSize(count, -1)
        if (count == 0) {
            if (images.m_pData != NULL) {
                operator delete(images.m_pData);
                images.m_pData = NULL;
            }
            images.m_nMaxSize = 0;
            images.m_nSize = 0;
        } else {
            if (images.m_pData == NULL) {
                images.m_pData = (Sprite**)operator new(count * sizeof(Sprite*));
                Sprite** p = images.m_pData;
                for (int n = count; n != 0; n--) {
                    *p = NULL;
                    p++;
                }
                images.m_nMaxSize = count;
            } else if (images.m_nMaxSize < count) {
                int nGrowBy = images.m_nGrowBy;
                if (nGrowBy == 0) {
                    nGrowBy = images.m_nSize / 8;
                    if (nGrowBy < 4) {
                        nGrowBy = 4;
                    } else if (nGrowBy > 1024) {
                        nGrowBy = 1024;
                    }
                }
                int nNewMax = images.m_nMaxSize + nGrowBy;
                if (nNewMax <= count) {
                    nNewMax = count;
                }
                Sprite** pNewData = (Sprite**)operator new(nNewMax * sizeof(Sprite*));
                Sprite** src = images.m_pData;
                Sprite** dst = pNewData;
                for (UINT n = images.m_nSize & 0x3fffffff; n != 0; n--) {
                    *dst = *src;
                    src++;
                    dst++;
                }
                Sprite** p = pNewData + images.m_nSize;
                for (int n = count - images.m_nSize; n != 0; n--) {
                    *p = NULL;
                    p++;
                }
                operator delete(images.m_pData);
                images.m_pData = pNewData;
                images.m_nSize = count;
                images.m_nMaxSize = nNewMax;
                goto sizeDone;
            } else if (images.m_nSize < count) {
                Sprite** p = images.m_pData + images.m_nSize;
                for (int n = count - images.m_nSize; n != 0; n--) {
                    *p = NULL;
                    p++;
                }
            } else if (count < images.m_nSize) {
                // shrink: element destructor loop is a no-op for pointers
            }
            images.m_nSize = count;
        }
sizeDone:

        for (int i = 0; i < count; i++) {
            DWORD offset = *(DWORD*)entry;
            WORD width = *(WORD*)(entry + 4);
            WORD height = *(WORD*)(entry + 6);
            entry += 8;

            Sprite* sprite = new Sprite;
            sprite->Create((const WORD*)(buffer + offset), width, height, flags & 1, TRUE);
            images.m_pData[i] = sprite;
        }

        operator delete(buffer);
    }
    catch (CFileException* e) {
        if (buffer != NULL)
            operator delete(buffer);
        e->Delete();
        CKitException ex3 = *(CKitException*)FormatString(text, "Error reading file \"%s\"", path);
        throw ex3;
    }
    catch (CMemoryException* e) {
        if (buffer != NULL)
            operator delete(buffer);
        e->Delete();
        CKitException ex4 = *(CKitException*)FormatString(text, "Error allocating memory");
        throw ex4;
    }
    catch (CKitException e) {
        if (buffer != NULL)
            operator delete(buffer);
        throw e;
    }
}
