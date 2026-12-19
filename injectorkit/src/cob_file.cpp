// InjectorKit.exe COB files (the same code as BreedersKit.exe's, plus the InjectorKit-only Extract): one "cob2" agent file
// of the game's Objects directory, read whole by its
// constructor into Medicines ("agnt" blocks) and CobAttachments ("file" blocks). Class declarations: src/medicine.h.
// Compiler-generated neighbours: the catch funclets 0x00405a6d / 0x00405abd / 0x00405b09 of
// the constructor and the CArray template members.
#include <windows.h>
#include <string.h>
#include "medicine.h"
#include "kit.h"

// RE_CLASS(CobFile)
// RE_HOOK(CobFile, 0x004056c0)
// RE_HOOK(AddAttachment, 0x00405bb0)
// RE_HOOK(~CobFile, 0x00405dc0)
// CobAttachment::Init 0x00406990 (defined here; a member of another class)
// CobAttachment::Extract 0x004069d0 (InjectorKit.exe only; defined here, a member of another class)

enum {
    IDS_ERROR_READING_FILE = 0x18c8,       // "Error reading from file "%s""
    IDS_ERROR_ALLOCATING_MEMORY = 0x18ca,  // "Error allocating memory"
    IDS_UNEXPECTED_END_OF_FILE = 0x18cb,   // "Error: Unexpected end of file while reading "%s""
    IDS_NOT_A_COB_FILE = 0x18fd,           // "Error: "%s" is not a Creatures 2 Cob file"
};

// Opens and reads a whole COB file into its agents and attached files; throws CKitException on any error.
// 0x004056c0: reads every block; the buffer for the block data grows to the largest block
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

// Records one attached file (a sprite or sound the agents need) and where its bytes lie in the COB file.
// 0x00405bb0: a "file" block: CobFileHeader, the file's name, then its contents (not read)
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

// Frees the file's agents and attachments.
// 0x00405dc0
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
// 0x00406990
void CobAttachment::Init(CobFile* cob, DWORD dataOffset, LPCSTR name, WORD type, DWORD size)
{
    m_name = name;
    m_type = type;
    m_size = size;
    m_dataOffset = dataOffset;
    m_cob = cob;
}

// Copies an attached file out of the COB file into the game's Images or Sounds directory.
// 0x004069d0
// The attached file's bytes are read from the COB file and written to <directory><name> (created or truncated).
void CobAttachment::Extract(LPCSTR imagesDirectory, LPCSTR soundsDirectory)
{
    CString directory;
    BYTE* data = NULL;
    try
    {
        directory = m_type == 0 ? imagesDirectory : soundsDirectory;
        data = new BYTE[m_size];
        CFile cob(m_cob->m_path, CFile::modeRead);
        cob.Seek(m_dataOffset, CFile::begin);
        // ORIGINAL QUIRK: the count read is not checked (a short COB file writes the buffer's unread bytes)
        cob.Read(data, m_size);
        cob.Close();
        CFile file(directory + m_name, CFile::modeCreate | CFile::modeWrite);
        file.Write(data, m_size);
        file.Close();
        delete[] data;
    }
    // ORIGINAL QUIRK: a failure to create or write the extracted file is reported as an error reading the COB file
    catch (CFileException* e)
    {
        if (data != NULL)
            delete[] data;
        e->Delete();
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, (LPCSTR)m_cob->m_path));
    }
    catch (CMemoryException* e)
    {
        if (data != NULL)
            delete[] data;
        e->Delete();
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_ALLOCATING_MEMORY));
    }
}
