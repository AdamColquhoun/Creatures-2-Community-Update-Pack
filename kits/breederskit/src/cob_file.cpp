// BreedersKit.exe COB files (shared with HealthKit.exe): one "cob2" file of the aphrodisiac directory, read whole by its
// constructor into Medicines ("agnt" blocks) and CobAttachments ("file" blocks). Class declarations: src/medicine.h.
// Compiler-generated neighbours (compiler_generated.txt): the catch funclets 0x00406c0d / 0x00406c5d / 0x00406ca9 of
// the constructor and the CArray template members.
#include <windows.h>
#include <string.h>
#include "medicine.h"
#include "kit.h"

// RE_CLASS(CobFile)
// RE_HOOK(CobFile, 0x00406860)
// RE_HOOK(AddAttachment, 0x00406d50)
// RE_HOOK(~CobFile, 0x00406f60)
// CobAttachment::Init 0x00407700 (defined here; a member of another class)

enum {
    IDS_ERROR_READING_FILE = 0x18c8,       // "Error reading from file "%s""
    IDS_ERROR_ALLOCATING_MEMORY = 0x18ca,  // "Error allocating memory"
    IDS_UNEXPECTED_END_OF_FILE = 0x18cb,   // "Error: Unexpected end of file while reading "%s""
    IDS_NOT_A_COB_FILE = 0x18fd,           // "Error: "%s" is not a Creatures 2 Cob file"
};

// Reads a whole COB file; throws CKitException when it is unreadable or not a COB file.
// 0x00406860: reads every block; the buffer for the block data grows to the largest block
CobFile::CobFile(LPCSTR path)
{
    BYTE* data = NULL;
    UINT capacity = 0;
    Medicine* medicine = NULL;
    auto cleanupLoaded = [&]() {
        for (int i = 0; i < m_medicines.GetSize(); i++)
            delete m_medicines[i];
        m_medicines.RemoveAll();
        for (int i = 0; i < m_attachments.GetSize(); i++)
            delete m_attachments[i];
        m_attachments.RemoveAll();
    };
    try
    {
        CFile file(path, CFile::modeRead);
        DWORD fileLength = file.GetLength();
        m_path = path;

        DWORD signature = 0;
        if (file.Read(&signature, sizeof(signature)) != sizeof(signature) || signature != kCobSignature)
        {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_NOT_A_COB_FILE, path));
        }

        CobBlockHeader header;
        UINT headerBytes;
        while ((headerBytes = file.Read(&header, sizeof(header))) != 0)
        {
            if (headerBytes != sizeof(header))
            {
                char buffer[512];
                throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_UNEXPECTED_END_OF_FILE, path));
            }
            DWORD currentPos = file.GetPosition();
            if (currentPos > fileLength || header.size > fileLength - currentPos)
            {
                char buffer[512];
                throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_UNEXPECTED_END_OF_FILE, path));
            }
            DWORD blockOffset = currentPos - sizeof(header);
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
                // FIXED (was ORIGINAL BUG): the block payload was already read above, so do not seek past it a second time
            }
        }
        if (data != NULL)
            delete[] data;
    }
    catch (CFileException* e)
    {
        if (data != NULL)
            delete[] data;
        delete medicine;
        cleanupLoaded();
        e->Delete();
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
    }
    // FIXED (was ORIGINAL BUG): also delete any in-flight medicine on OOM (e.g., if m_medicines.Add throws)
    catch (CMemoryException* e)
    {
        if (data != NULL)
            delete[] data;
        delete medicine;
        cleanupLoaded();
        e->Delete();
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_ALLOCATING_MEMORY));
    }
    catch (CKitException)
    {
        if (data != NULL)
            delete[] data;
        delete medicine;
        cleanupLoaded();
        throw;
    }
}

// Records an attached file ("file" block); its contents stay in the COB file.
// 0x00406d50: a "file" block: CobFileHeader, the file's name, then its contents (not read)
// FIXED (was ORIGINAL QUIRK): validate header, NUL-terminated name and payload size against the block size
void CobFile::AddAttachment(const BYTE* data, UINT size, DWORD blockOffset)
{
    if (size < sizeof(CobFileHeader))
    {
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_UNEXPECTED_END_OF_FILE, (LPCSTR)m_path));
    }

    const CobFileHeader* header = (const CobFileHeader*)data;
    WORD type = header->type;
    DWORD fileSize = header->size;

    const char* nameStart = (const char*)(data + sizeof(CobFileHeader));
    UINT remaining = size - sizeof(CobFileHeader);
    const char* nameEnd = (const char*)memchr(nameStart, '\0', remaining);
    if (nameEnd == NULL)
    {
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_UNEXPECTED_END_OF_FILE, (LPCSTR)m_path));
    }
    UINT nameLen = (UINT)(nameEnd - nameStart);
    if (fileSize > remaining - (nameLen + 1))
    {
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_UNEXPECTED_END_OF_FILE, (LPCSTR)m_path));
    }

    CString name(nameStart);
    DWORD dataOffset = blockOffset + sizeof(CobBlockHeader) + sizeof(CobFileHeader) + nameLen + 1;

    CobAttachment* attachment = new CobAttachment;
    attachment->Init(this, dataOffset, name, type, fileSize);
    try
    {
        m_attachments.Add(attachment);
    }
    catch (...)
    {
        delete attachment;
        throw;
    }
}

// Deletes the file's medicines and attachments.
// 0x00406f60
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
// 0x00407700
void CobAttachment::Init(CobFile* cob, DWORD dataOffset, LPCSTR name, WORD type, DWORD size)
{
    m_name = name;
    m_type = type;
    m_size = size;
    m_dataOffset = dataOffset;
    m_cob = cob;
}

