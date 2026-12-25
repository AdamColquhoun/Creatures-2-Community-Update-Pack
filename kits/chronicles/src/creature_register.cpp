// ChroniclesKit.exe creature register: creating, saving and loading one creature's life record.
// Class declaration: src/creature_register.h.
// Expanded from IMPLEMENT_SERIAL(CCreatureRegister, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00403fa0 scalar deleting destructor,
// 0x00403fc0 CCreatureRegisterBase scalar deleting destructor, 0x00403e70 dynamic initializer of
// _init_CCreatureRegister (AFX_CLASSINIT -> AfxClassInit). Library code (afx.inl): 0x00404f80 / 0x00404fb0
// out-of-line copies of CArchive::operator<<(LONG) / operator>>(LONG&).
// The class record's base-class function is CGameLog::_GetBaseClass (0x004046b0, src/game_log.cpp):
// identical-code folding merged the two _GetBaseClass functions (both return RUNTIME_CLASS(CObject)).
#include <windows.h>
#include <string.h>
#include "creature_register.h"
#include "game_log.h"

// RE_CLASS(CCreatureRegister)
// RE_HOOK(CreateObject, 0x00403df0)
// RE_HOOK(GetRuntimeClass, 0x00403e50)
// RE_HOOK(CCreatureRegister, 0x00403e80)
// RE_HOOK(~CCreatureRegister, 0x00403fe0)
// RE_HOOK(Serialize, 0x004040a0)

const CRuntimeClass CCreatureRegister::classCCreatureRegister = {
    "CCreatureRegister", sizeof(CCreatureRegister), 1, &CCreatureRegister::CreateObject, &CGameLog::_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CCreatureRegister(RUNTIME_CLASS(CCreatureRegister));

// The record ends with nine reserved DWORDs: written as zero, read and discarded.
static const int kReservedDwords = 9;

// MFC factory used when a record is loaded from an archive.
// 0x00403df0
CObject* __stdcall CCreatureRegister::CreateObject()
{
    return new CCreatureRegister;
}

// Returns the class record for MFC run-time type checks.
// 0x00403e50
CRuntimeClass* CCreatureRegister::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CCreatureRegister);
}

// A new record: born now, alive. Other fields are filled in by the caller or by Serialize.
// 0x00403e80
CCreatureRegister::CCreatureRegister()
{
    m_value04 = 0;
    m_value0c = 0;
    m_value14 = 0;
    m_state = 0;
    m_sex = 0;
    m_value3c = 0;
    m_value44 = -1;
    m_time48.m_time = 0;
    m_birthTime = CTime::GetCurrentTime();
    m_birthText = m_birthTime.Format("%H:%M %b %d %Y");
    m_time50.m_time = 0;
    m_value54 = 0;
    m_genus = 0;
    m_lifeStage = 0;
    memset(m_bytes, 0, sizeof(m_bytes));
}

// Nothing to free beyond the CString members (compiler-generated).
// 0x00403fe0
CCreatureRegister::~CCreatureRegister()
{
}

// Saves or loads the record; the field order is the file format and must not change.
// 0x004040a0
void CCreatureRegister::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar << m_value04 << m_name << m_value0c << m_mother << m_value14 << m_father;
        ar << m_birthText << m_text20 << m_text24 << m_text28 << m_text2c << m_text30;
        ar << m_state << m_sex << m_value3c << m_text40 << m_value44;
        ar << m_time48 << m_birthTime << m_time50;
        ar << m_value54 << m_genus << m_lifeStage;
        for (int i = 0; i < (int)sizeof(m_bytes); i++)
            ar << m_bytes[i];
        for (int i = 0; i < kReservedDwords; i++)
            ar << (DWORD)0;
    } else {
        ar >> m_value04 >> m_name >> m_value0c >> m_mother >> m_value14 >> m_father;
        ar >> m_birthText >> m_text20 >> m_text24 >> m_text28 >> m_text2c >> m_text30;
        ar >> m_state >> m_sex >> m_value3c >> m_text40 >> m_value44;
        ar >> m_time48 >> m_birthTime >> m_time50;
        ar >> m_value54 >> m_genus >> m_lifeStage;
        for (int i = 0; i < (int)sizeof(m_bytes); i++)
            ar >> m_bytes[i];
        DWORD reserved;
        for (int i = 0; i < kReservedDwords; i++)
            ar >> reserved;
    }
}
