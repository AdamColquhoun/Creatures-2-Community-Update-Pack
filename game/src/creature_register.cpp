// Creatures2.exe creature register: one creature's family-history record. Class declaration and overview:
// src/creature_register.h.
//
// Expanded from IMPLEMENT_SERIAL(CCreatureRegister, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040cd90 scalar deleting destructor. The class record's
// base-class function is 0x0044b0d0 (returns RUNTIME_CLASS(CObject)), shared by every class of the executable.
#include <windows.h>
#include <string.h>
#include "creature_register.h"

// RE_CLASS(CCreatureRegister)
// RE_HOOK(CreateObject, 0x0040cbe0)
// RE_HOOK(GetRuntimeClass, 0x0040cc40)
// RE_HOOK(CCreatureRegister, 0x0040cc70)
// RE_HOOK(~CCreatureRegister, 0x0040cdb0)
// RE_HOOK(Serialize, 0x0040ce70)
// RE_HOOK(ParseRecord, 0x0040d510)
// RE_HOOK(FormatRecord, 0x0040d420)
// RE_HOOK(WriteRecord, 0x0040d480)

// MFC class record: CCreatureRegister names CObject as its base.
static CRuntimeClass* __stdcall CCreatureRegister_GetBaseClass()  // 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CCreatureRegister::classCCreatureRegister = {
    "CCreatureRegister", sizeof(CCreatureRegister), 1, &CCreatureRegister::CreateObject, &CCreatureRegister_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CCreatureRegister(RUNTIME_CLASS(CCreatureRegister));

// MFC factory used when a record is loaded.
// 0x0040cbe0
CObject* __stdcall CCreatureRegister::CreateObject()
{
    return new CCreatureRegister;
}

// MFC run-time type information.
// 0x0040cc40
CRuntimeClass* CCreatureRegister::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CCreatureRegister::classCCreatureRegister;
}

// A new record: born now, alive. The other numbers and strings are filled in by Creature::InitRegister.
// 0x0040cc70
CCreatureRegister::CCreatureRegister()
{
    m_value04 = 0;
    m_value0c = 0;
    m_value14 = 0;
    m_birthTime = CTime::GetCurrentTime();
    m_birthText = m_birthTime.Format("%H:%M %b %d %Y");
    m_state = 0;
    m_sex = 0;
    m_value3c = 0;
    m_value44 = -1;
    m_value54 = 0;
    m_genus = 0;
    m_lifeStage = 0;
    memset(m_bytes, 0, sizeof(m_bytes));
}

// Nothing to do: the CString and CTime members clean themselves up.
// 0x0040cdb0
CCreatureRegister::~CCreatureRegister()
{
}

// zero DWORDs reserved at the end of a stored register record
static const int kReservedDwords = 9;

// Saves or loads every field in declaration order, then 9 reserved zero DWORDs (read and thrown away when loading).
// m_bytes goes out one byte at a time.
// 0x0040ce70
void CCreatureRegister::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar << m_value04;
        ar << m_name;
        ar << m_value0c;
        ar << m_mother;
        ar << m_value14;
        ar << m_father;
        ar << m_birthText;
        ar << m_text20;
        ar << m_text24;
        ar << m_text28;
        ar << m_text2c;
        ar << m_text30;
        ar << m_state;
        ar << m_sex;
        ar << m_value3c;
        ar << m_text40;
        ar << m_value44;
        ar << m_time48;
        ar << m_birthTime;
        ar << m_time50;
        ar << m_value54;
        ar << m_genus;
        ar << m_lifeStage;
        for (int i = 0; i < (int)sizeof(m_bytes); i++) {
            ar << m_bytes[i];
        }
        for (int i = 0; i < kReservedDwords; i++) {
            ar << (DWORD)0;
        }
        return;
    }

    DWORD discard;
    ar >> m_value04;
    ar >> m_name;
    ar >> m_value0c;
    ar >> m_mother;
    ar >> m_value14;
    ar >> m_father;
    ar >> m_birthText;
    ar >> m_text20;
    ar >> m_text24;
    ar >> m_text28;
    ar >> m_text2c;
    ar >> m_text30;
    ar >> m_state;
    ar >> m_sex;
    ar >> m_value3c;
    ar >> m_text40;
    ar >> m_value44;
    ar >> m_time48;
    ar >> m_birthTime;
    ar >> m_time50;
    ar >> m_value54;
    ar >> m_genus;
    ar >> m_lifeStage;
    for (int i = 0; i < (int)sizeof(m_bytes); i++) {
        ar >> m_bytes[i];
    }
    for (int i = 0; i < kReservedDwords; i++) {
        ar >> discard;
    }
}

// Fills the first fifteen fields from the text form FormatRecord writes: the monikers as numbers, then the names and
// texts, then state, sex and m_value3c. Missing fields read as empty (or 0).
// 0x0040d510
void CCreatureRegister::ParseRecord(LPCSTR text)
{
    if (text == NULL) {
        return;
    }
    m_value04 = strtoul(ReadRecordField(&text), NULL, 10);
    m_name = ReadRecordField(&text);
    m_value0c = strtoul(ReadRecordField(&text), NULL, 10);
    m_mother = ReadRecordField(&text);
    m_value14 = strtoul(ReadRecordField(&text), NULL, 10);
    m_father = ReadRecordField(&text);
    m_birthText = ReadRecordField(&text);
    m_text20 = ReadRecordField(&text);
    m_text24 = ReadRecordField(&text);
    m_text28 = ReadRecordField(&text);
    m_text2c = ReadRecordField(&text);
    m_text30 = ReadRecordField(&text);
    m_state = atoi(ReadRecordField(&text));
    m_sex = atoi(ReadRecordField(&text));
    m_value3c = atoi(ReadRecordField(&text));
}

// Writes the first fifteen fields as one '|' separated line (each field followed by '|') and returns its length.
// 0x0040d420
int CCreatureRegister::FormatRecord(CString& text)
{
    text.Format("%d|%s|%d|%s|%d|%s|%s|%s|%s|%s|%s|%s|%d|%d|%d|", m_value04, (LPCSTR)m_name, m_value0c, (LPCSTR)m_mother, m_value14,
                (LPCSTR)m_father, (LPCSTR)m_birthText, (LPCSTR)m_text20, (LPCSTR)m_text24, (LPCSTR)m_text28, (LPCSTR)m_text2c,
                (LPCSTR)m_text30, m_state, m_sex, m_value3c);
    return text.GetLength();
}

// Writes the text form into the caller's buffer and returns its length (not counting the NUL).
// Bounded to 4096 bytes (MACRO_OUTPUT_SIZE) so an oversized record cannot overflow the macro output buffer.
// 0x0040d480
int CCreatureRegister::WriteRecord(char* out)
{
    if (out == NULL) {
        return 0;
    }
    static const int kWriteRecordMax = 0x1000;
    CString text;
    FormatRecord(text);
    lstrcpynA(out, (LPCSTR)text, kWriteRecordMax);
    return (int)strlen(out);
}
