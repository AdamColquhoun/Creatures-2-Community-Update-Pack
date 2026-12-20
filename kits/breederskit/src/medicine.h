// BreedersKit.exe medicines (shared with HealthKit.exe, where they are the doctor's page's medicines; here they are the
// aphrodisiacs). The aphrodisiac page fills a MedicineCabinet from the COB files ("cob2" Creatures 2 object files) of its
// directory: each file holds "agnt" blocks (one Medicine each: the agent's header, name, description, install / remove
// scripts, event scripts, dependencies and thumbnail) and "file" blocks (a CobAttachment each: an attached file, only
// recorded). Giving a medicine (Medicine::Use) sends its event scripts and install script to the game; a dose taken
// restarts its wait and counts one dose less, and both are written back into the COB file (Medicine::Save).
// Ported from HealthKit.exe 0x00405b10..0x00407040.
// Definitions: src/medicine.cpp (Medicine), src/cob_file.cpp (CobFile, CobAttachment::Init), src/medicine_cabinet.cpp
// (MedicineCabinet). No class has a vtable of its own; the three pointer arrays are CArray instantiations (vtables
// 0x0040f834 CobFile*, 0x0040f85c Medicine*, 0x0040ffec CobAttachment*; their SetSize is the folded out-of-line
// 0x00407750 or inlined, their destructors 0x004016a0 / 0x00401700 / 0x004078b0 are compiler-generated).
#pragma once
#include "mfc_app.h"
#include "sprite.h"
#include "layout_check.h"

class GameLink;
class CobFile;

// ---- the COB2 file format (as read by CobFile::CobFile, Medicine::Load, CobFile::AddAttachment) ----------------
// The file starts with the signature, then blocks: a block header followed by `size` bytes of block data.
enum : DWORD {
    kCobSignature = 0x32626f63,  // "cob2"
    kCobAgentBlock = 0x746e6761, // "agnt": a Medicine
    kCobFileBlock = 0x656c6966,  // "file": a CobAttachment
};
struct CobBlockHeader {
    DWORD type;  // kCobAgentBlock, kCobFileBlock, anything else is skipped
    DWORD size;  // bytes of block data after this header
};
VALIDATE_SIZE(CobBlockHeader, 0x8);
VALIDATE_OFFSET(CobBlockHeader, type, 0x0);
VALIDATE_OFFSET(CobBlockHeader, size, 0x4);
#pragma pack(push, 1)
// Start of an "agnt" block's data; the agent's strings follow it
struct CobAgentHeader {
    WORD dosesLeft;        // +0x00 0 = used up, 0xffff = unlimited
    DWORD lastUsed;        // +0x02 time_t of the last dose
    DWORD reuseInterval;   // +0x06 seconds before it can be given again
    BYTE useByDay;         // +0x0a
    BYTE useByMonth;       // +0x0b
    WORD useByYear;        // +0x0c
    DWORD reserved1;       // +0x0e
    DWORD reserved2;       // +0x12
    WORD reserved3;        // +0x16
    WORD reserved4;        // +0x18
};
// Start of a "file" block's data; the file name follows it, then the file's contents
struct CobFileHeader {
    WORD type;             // +0x00
    DWORD reserved;        // +0x02
    DWORD size;            // +0x06 bytes of file contents
};
#pragma pack(pop)
VALIDATE_SIZE(CobAgentHeader, 0x1a);
VALIDATE_SIZE(CobFileHeader, 0x0a);

// A file a medicine needs (a dependency of its agent: a sprite or sound file)
struct MedicineDependency {
    WORD m_type;     // +0x00
    CString m_name;  // +0x04
};
VALIDATE_SIZE(MedicineDependency, 0x8);

class Medicine {  // 0x468 bytes (operator new in CobFile::CobFile)
public:
    enum { kMaxDependencies = 128 };

    CobFile* m_cob;                  // +0x00 the file it was read from (NULL: never saved)
    DWORD m_blockOffset;             // +0x04 file offset of its "agnt" block header
    BOOL m_changed;                  // +0x08 set by Use when a dose is taken (nothing reads it)
    WORD m_dosesLeft;                // +0x0c 0 = used up, 0xffff = unlimited
    CTime m_lastUsed;                // +0x10
    CTimeSpan m_reuseInterval;       // +0x14
    BYTE m_useByDay;                 // +0x18 the use-by date (read, not used)
    BYTE m_useByMonth;               // +0x19
    WORD m_useByYear;                // +0x1a
    DWORD m_reserved1;               // +0x1c
    DWORD m_reserved2;               // +0x20
    WORD m_reserved3;                // +0x24
    WORD m_reserved4;                // +0x26
    CString m_name;                  // +0x28 shown by CAphrodisiacPage::OnMedicineSelected (HealthKit's CDoctorsPage: "%s - %s" with the description)
    CString m_description;           // +0x2c
    CString m_installScript;         // +0x30 sent after the event scripts
    CString m_removeScript;          // +0x34 (read, not used)
    WORD m_eventScriptCount;         // +0x38
    CStringArray m_eventScripts;     // +0x3c
    WORD m_dependencyCount;          // +0x50
    MedicineDependency m_dependencies[kMaxDependencies];  // +0x54
    Sprite m_sprite;                 // +0x454 its picture on the shelves (the agent's thumbnail)

    Medicine();                      // 0x00407110
    ~Medicine();                     // 0x00407070
    BOOL IsAvailable();              // 0x004071d0 a dose is left and it is ready again (no time remaining)
    void Load(const BYTE* data, UINT size, CobFile* cob, DWORD blockOffset);  // 0x00407210 an "agnt" block's data
    CTimeSpan GetTimeRemaining();    // 0x004074a0 until it is ready again, never negative
    void Use(GameLink* game, BOOL takeDose);  // 0x00407500 sends its macros; takeDose: only when available, counts it
    LPCSTR GetEventScript(int index);  // 0x00407590
    void Save();                     // 0x004075c0 writes the doses left and the time of the last dose back
};
VALIDATE_SIZE(Medicine, 0x468);
VALIDATE_OFFSET(Medicine, m_cob, 0x0);
VALIDATE_OFFSET(Medicine, m_blockOffset, 0x4);
VALIDATE_OFFSET(Medicine, m_changed, 0x8);
VALIDATE_OFFSET(Medicine, m_dosesLeft, 0xc);
VALIDATE_OFFSET(Medicine, m_lastUsed, 0x10);
VALIDATE_OFFSET(Medicine, m_reuseInterval, 0x14);
VALIDATE_OFFSET(Medicine, m_useByDay, 0x18);
VALIDATE_OFFSET(Medicine, m_useByMonth, 0x19);
VALIDATE_OFFSET(Medicine, m_useByYear, 0x1a);
VALIDATE_OFFSET(Medicine, m_reserved1, 0x1c);
VALIDATE_OFFSET(Medicine, m_reserved2, 0x20);
VALIDATE_OFFSET(Medicine, m_reserved3, 0x24);
VALIDATE_OFFSET(Medicine, m_reserved4, 0x26);
VALIDATE_OFFSET(Medicine, m_name, 0x28);
VALIDATE_OFFSET(Medicine, m_description, 0x2c);
VALIDATE_OFFSET(Medicine, m_installScript, 0x30);
VALIDATE_OFFSET(Medicine, m_removeScript, 0x34);
VALIDATE_OFFSET(Medicine, m_eventScriptCount, 0x38);
VALIDATE_OFFSET(Medicine, m_eventScripts, 0x3c);
VALIDATE_OFFSET(Medicine, m_dependencyCount, 0x50);
VALIDATE_OFFSET(Medicine, m_dependencies, 0x54);
VALIDATE_OFFSET(Medicine, m_sprite, 0x454);

// A "file" block of a COB file (operator new(0x14) in CobFile::AddAttachment; inline constructor)
class CobAttachment {
public:
    CobFile* m_cob;        // +0x00
    DWORD m_dataOffset;    // +0x04 file offset of the attached file's contents
    CString m_name;        // +0x08
    DWORD m_size;          // +0x0c
    UINT m_type;           // +0x10

    CobAttachment() { m_cob = NULL; }
    void Init(CobFile* cob, DWORD dataOffset, LPCSTR name, WORD type, DWORD size);  // 0x00407700
};
VALIDATE_SIZE(CobAttachment, 0x14);
VALIDATE_OFFSET(CobAttachment, m_cob, 0x0);
VALIDATE_OFFSET(CobAttachment, m_dataOffset, 0x4);
VALIDATE_OFFSET(CobAttachment, m_name, 0x8);
VALIDATE_OFFSET(CobAttachment, m_size, 0xc);
VALIDATE_OFFSET(CobAttachment, m_type, 0x10);

// One COB file: read whole by the constructor (operator new(0x2c) in MedicineCabinet::AddFile)
class CobFile {
public:
    CString m_path;                                     // +0x00 (Medicine::Save reopens it)
    CArray<Medicine*, Medicine*> m_medicines;           // +0x04 its "agnt" blocks (owned)
    CArray<CobAttachment*, CobAttachment*> m_attachments;  // +0x18 its "file" blocks (owned)

    CobFile(LPCSTR path);   // 0x00406860 throws CKitException when the file cannot be read
    ~CobFile();             // 0x00406f60
    void AddAttachment(const BYTE* data, UINT size, DWORD blockOffset);  // 0x00406d50 a "file" block's data
};
VALIDATE_SIZE(CobFile, 0x2c);
VALIDATE_OFFSET(CobFile, m_path, 0x0);
VALIDATE_OFFSET(CobFile, m_medicines, 0x4);
VALIDATE_OFFSET(CobFile, m_attachments, 0x18);

// Every medicine of every COB file of a directory (CAphrodisiacPage +0x40c; HealthKit's CDoctorsPage +0x140)
class MedicineCabinet {  // no vtable (the store at +0x00 is the CArray member's)
public:
    CArray<CobFile*, CobFile*> m_cobFiles;        // +0x00 vtable 0x0040f834 (owned)
    CArray<Medicine*, Medicine*> m_medicines;     // +0x14 all their medicines, in file order (the files own them)

    MedicineCabinet();                            // 0x00406270
    ~MedicineCabinet() { RemoveAll(); }           // inline: BreedersKit.exe has no out-of-line copy (CAphrodisiacPage's
                                                  // destructor 0x00401170 inlines it; HealthKit.exe's 0x00407b50 is one)
    void AddFile(LPCSTR path);                    // 0x00406300
    void LoadDirectory(LPCSTR directory, int unused);  // 0x00406580 every *.cob file of the directory
    void RemoveAll();                             // 0x00406800
};
VALIDATE_SIZE(MedicineCabinet, 0x28);
VALIDATE_OFFSET(MedicineCabinet, m_cobFiles, 0x0);
VALIDATE_OFFSET(MedicineCabinet, m_medicines, 0x14);
