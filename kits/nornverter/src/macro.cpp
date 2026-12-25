// NornVerter.exe's version of the Creatures2.exe macro (a running CAOS script and its interpreter state), loaded and
// saved with the objects that own one. Class declaration: src/macro.h.
// Expanded from IMPLEMENT_SERIAL(Macro, CObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x00408710 scalar deleting destructor.
// NornVerter.exe links only these members (Creatures2.exe's macro list, interpreter and commands are not linked).
#include <windows.h>
#include <string.h>
#include "macro.h"
#include "object.h"

// RE_CLASS(Macro)
// RE_HOOK(CreateObject, 0x00408050)
// RE_HOOK(GetRuntimeClass, 0x004080b0)
// RE_HOOK(Serialize, 0x00408180)
// RE_HOOK(Macro, 0x004086d0)
// RE_HOOK(~Macro, 0x00408730)

static CRuntimeClass* __stdcall Macro_GetBaseClass()
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass Macro::classMacro = {
    "Macro", sizeof(Macro), 0x80000002, &Macro::CreateObject, &Macro_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Macro(RUNTIME_CLASS(Macro));

// MFC factory used when a macro is read from an archive.
// 0x00408050
CObject* __stdcall Macro::CreateObject()
{
    return new Macro;
}

// Returns the Macro runtime class.
// 0x004080b0
CRuntimeClass* Macro::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Macro::classMacro;
}

// Saves or loads the macro's script and interpreter state.
// 0x00408180
// the flags and the script (with the read position), the words and the cursor into them, the slots, the five objects and
// the rest; positions in the script are saved as offsets. Loading allocates the script m_field14 + 4 bytes and reads
// m_field22c / m_field230 only from a schema 2 object. (Creatures2.exe also saves m_field228 / m_field23c and loads 10
// slots from files older than version 2.)
void Macro::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar << m_deleteFlag << m_field08;
        ar << m_field14;
        CString script(m_buffer != NULL ? m_buffer : "");
        ar << script;
        ar << ((m_buffer != NULL && m_field10 != NULL) ? (DWORD)(m_field10 - m_buffer) : 0u);
        for (int i = 0; i < NUM_WORDS; i++) {
            ar << m_words[i];
        }
        ar << (m_cursor != NULL ? (DWORD)(m_cursor - m_words) : 0u);
        for (int i = 0; i < NUM_SLOTS; i++) {
            ar << m_slots[i];
        }
        ar << m_target;
        ar << m_field200;
        ar << m_field204;
        ar << m_field20c;
        ar << m_field208;
        ar << m_field210;
        ar << m_field214;
        ar << ((m_buffer != NULL && m_field218 != NULL) ? (DWORD)(m_field218 - m_buffer) : 0u);
        ar << m_field21c;
        ar << m_field22c;
        ar << m_field230;
        return;
    }

    ar >> m_deleteFlag;
    ar >> m_field08;
    ar >> m_field14;
    CString script;
    ar >> script;
    // FIXED (was ORIGINAL BUG): ensure m_field14 is at least script's length (and cannot wrap on + BUFFER_SLACK)
    // before allocating m_buffer and copying the script.
    DWORD scriptLen = (DWORD)script.GetLength();
    if (m_field14 < scriptLen || m_field14 > 0x7ffffff0u) {
        m_field14 = scriptLen;
    }
    if (m_buffer != NULL) {
        operator delete(m_buffer);
    }
    m_buffer = (char*)operator new(m_field14 + BUFFER_SLACK);
    memcpy(m_buffer, (LPCSTR)script, scriptLen + 1);
    DWORD offset;
    ar >> offset;
    if (offset > m_field14) {
        offset = m_field14;
    }
    m_field10 = m_buffer + offset;
    for (int i = 0; i < NUM_WORDS; i++) {
        ar >> m_words[i];
    }
    DWORD index;
    ar >> index;
    if (index > NUM_WORDS) {
        index = NUM_WORDS;
    }
    m_cursor = m_words + index;
    for (int i = 0; i < NUM_SLOTS; i++) {
        ar >> m_slots[i];
    }
    ar >> m_target >> m_field200 >> m_field204 >> m_field20c >> m_field208;
    ar >> m_field210;
    ar >> m_field214;
    ar >> offset;
    if (offset > m_field14) {
        offset = m_field14;
    }
    m_field218 = m_buffer + offset;
    ar >> m_field21c;
    if (ar.GetObjectSchema() == 2) {
        ar >> m_field22c;
        ar >> m_field230;
    }
}

// An empty macro with no script.
// 0x004086d0
// (Creatures2.exe also takes m_target from g_macroTarget and runs Init)
Macro::Macro()
{
    m_field238 = 0;
    m_buffer = NULL;
    m_field10 = NULL;
    m_field14 = 0;
    m_cursor = m_words;
    m_field218 = NULL;
    m_deleteFlag = 0;
    m_field200 = NULL;
    m_field204 = g_macroInitial204;
    m_field22c = 0;
    m_field230 = 0;
}

// Frees the script buffer.
// 0x00408730
Macro::~Macro()
{
    operator delete(m_buffer);
}
