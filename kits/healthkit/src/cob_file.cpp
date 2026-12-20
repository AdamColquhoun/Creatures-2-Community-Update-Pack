// HealthKit.exe COB files (the same code as BreedersKit.exe's): one "cob2" (Creatures 2 object) file of the medicine
// directory, read whole by its constructor into Medicines ("agnt" blocks) and CobAttachments ("file" blocks). Class
// declarations: src/medicine.h.
// Compiler-generated neighbours (compiler_generated.txt): the catch funclets 0x004064ad / 0x004064fd / 0x00406549 of
// the constructor and the CArray template members.
#include <windows.h>
#include <string.h>
#include "medicine.h"
#include "kit.h"

// RE_CLASS(CobFile)
// RE_HOOK(CobFile, 0x00406100)
// RE_HOOK(AddAttachment, 0x004065f0)
// RE_HOOK(~CobFile, 0x00406800)
// CobAttachment::Init 0x00406fd0 (defined here; a member of another class)

enum {
    IDS_ERROR_READING_FILE = 0x18c8,       // "Error reading from file "%s""
    IDS_ERROR_ALLOCATING_MEMORY = 0x18ca,  // "Error allocating memory"
    IDS_UNEXPECTED_END_OF_FILE = 0x18cb,   // "Error: Unexpected end of file while reading "%s""
    IDS_NOT_A_COB_FILE = 0x18fd,           // "Error: "%s" is not a Creatures 2 Cob file"
};

// Reads a whole COB file; throws CKitException when it is unreadable or not a COB file.
// 0x00406100: reads every block; the buffer for the block data grows to the largest block
CobFile::CobFile(LPCSTR path)
{
    BYTE* data = NULL;
    UINT capacity = 0;
    Medicine* medicine = NULL;
    try
    {
        CFile file(path, CFile::modeRead);
        m_path = path;

        DWORD signature;
        file.Read(&signature, sizeof(signature));
        if (signature != kCobSignature)
        {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_NOT_A_COB_FILE, path));
        }

        CobBlockHeader header;
        while (file.Read(&header, sizeof(header)) != 0)
        {
            DWORD blockOffset = file.GetPosition() - sizeof(header);
            if (data != NULL && capacity < header.size)
            {
                delete[] data;
                data = NULL;
            }
            if (data == NULL)
            {
                data = new BYTE[header.size];
                capacity = header.size;
            }
            if (file.Read(data, header.size) != header.size)
            {
                char buffer[512];
                throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_UNEXPECTED_END_OF_FILE, path));
            }

            if (header.type == kCobFileBlock)
                AddAttachment(data, header.size, blockOffset);
            else if (header.type == kCobAgentBlock)
            {
                medicine = new Medicine;
                medicine->Load(data, header.size, this, blockOffset);
                m_medicines.Add(medicine);
                medicine = NULL;
            }
            else
            {
                // ORIGINAL BUG: the block was already read: skipping it again jumps over the data that follows it
                file.Seek(header.size, CFile::current);
            }
        }
        if (data != NULL)
            delete[] data;
    }
    catch (CFileException* e)
    {
        if (data != NULL)
            delete[] data;
        e->Delete();
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
    }
    // ORIGINAL BUG: a medicine whose Add ran out of memory leaks (only the CKitException handler deletes it)
    catch (CMemoryException* e)
    {
        if (data != NULL)
            delete[] data;
        e->Delete();
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_ALLOCATING_MEMORY));
    }
    catch (CKitException)
    {
        if (data != NULL)
            delete[] data;
        delete medicine;
        throw;
    }
}

// Records an attached file ("file" block); its contents stay in the COB file.
// 0x004065f0: a "file" block: CobFileHeader, the file's name, then its contents (not read)
// ORIGINAL QUIRK: the block size is not used (the name and the contents are not checked against it)
void CobFile::AddAttachment(const BYTE* data, UINT size, DWORD blockOffset)
{
    CString name;
    const CobFileHeader* header = (const CobFileHeader*)data;
    WORD type = header->type;
    DWORD fileSize = header->size;
    name = (LPCSTR)(data + sizeof(CobFileHeader));
    DWORD dataOffset = blockOffset + sizeof(CobBlockHeader) + sizeof(CobFileHeader) + strlen(name) + 1;

    CobAttachment* attachment = new CobAttachment;
    attachment->Init(this, dataOffset, name, type, fileSize);
    m_attachments.Add(attachment);
}

// Deletes the file's medicines and attachments.
// 0x00406800
CobFile::~CobFile()
{
    for (int i = 0; i < m_medicines.GetSize(); i++)
        delete m_medicines[i];
    m_medicines.RemoveAll();

    for (int i = 0; i < m_attachments.GetSize(); i++)
        delete m_attachments[i];
    m_attachments.RemoveAll();
}

// Fills in an attachment record.
// 0x00406fd0
void CobAttachment::Init(CobFile* cob, DWORD dataOffset, LPCSTR name, WORD type, DWORD size)
{
    m_name = name;
    m_type = type;
    m_size = size;
    m_dataOffset = dataOffset;
    m_cob = cob;
}
