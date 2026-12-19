// CAOS macro interpreter for Creatures2.exe: the Macro class. Creatures 2 drives its objects and creatures with
// scripts in the CAOS language. A script is plain text made of four-letter tokens, each followed by one separator
// character, e.g. "setv var0 5,doif var0 gt 3,...,endi,endm". The interpreter reads it in place: a token is taken
// as a DWORD (first letter in the low byte) and the read position moves on five bytes. Numbers are decimal.
// Contents: the MFC serial plumbing and Serialize; construction and the macro list (Init, Release, Unlink,
// Register); FireScript, which runs an object's script for an event; ReadValue (the rvalues) and SetValue (the
// lvalues); Execute (the instruction loop); and the command families dde: (answers for kits and the DDE link),
// sys:, new:, app:, bbd:, with the error boxes.
// Most scripts are trusted game data, so very little is checked: indexes and object types taken from a script are
// mostly used as they are. Only the crashes and wrong results that a normal script could reach are tagged below.
// Class declaration: src/macro.h. Script table: src/macro_scripts.cpp. Outside callers: src/macro_holder.cpp.
// Expanded from IMPLEMENT_SERIAL(Macro, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x00422a70 scalar deleting destructor.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "macro.h"
#include "object.h"
#include "sfc_app.h"
#include "file_path.h"
#include "blackboard.h"
#include "render_target.h"
#include "gallery.h"
#include "entity.h"
#include "genome.h"
#include "creature.h"
#include "compound_object.h"
#include "compound_bubble.h"
#include "scenery.h"
#include "simple_object.h"
#include "vehicle.h"
#include "lift.h"
#include "call_button.h"
#include "rain_cloud.h"
#include "better_tool_bar.h"  // IsVersion2File
#include "pointer_tool.h"  // g_doc
#include "room.h"
#include "map_data.h"
#include "music_manager.h"
#include "main_frame.h"
#include "sfc_view.h"
#include "sfc_doc.h"
#include "world_geometry.h"
#include "sound_manager.h"
#include "bacterium.h"
#include "random.h"
#include "eye_view.h"
#include "event_status_bar.h"
#include "kits.h"
#include "image.h"
#include "skeleton.h"
#include "weather_effect.h"
#include "receptor.h"
#include "organ.h"
#include "biochemistry.h"
#include "brain.h"

#ifndef ID_APP_EXIT
#define ID_APP_EXIT 0xE141  // afxres.h (MFC): the File / Exit command
#endif

class MainFrame;
extern MainFrame* g_mainFrame;  // 0x00481e08 (src/creature.h)  // the main window (CMainFrame)

// RE_CLASS(Macro)
// RE_HOOK(CreateObject, 0x00421e70)
// RE_HOOK(GetRuntimeClass, 0x00421ed0)
// RE_HOOK(Serialize, 0x00421fc0)
// RE_HOOK(Macro, 0x004229f0)
// RE_HOOK(~Macro, 0x00422b20)
// RE_HOOK(Init, 0x00422b70)
// RE_HOOK(Release, 0x00422c20)
// RE_HOOK(Unlink, 0x00422de0)
// Also here, named by their Ghidra names (not RE_HOOK: the file's RE_CLASS is Macro): FireScript 0x00422720,
// CClassifier::GenusWildcard 0x00422900, CClassifier::FamilyWildcard 0x00422930
// RE_HOOK(SetScript, 0x00422c30)
// RE_HOOK(Restart, 0x00422d00)
// RE_HOOK(Run, 0x00422960)
// RE_HOOK(Macro, 0x00422a90)
// RE_HOOK(Register, 0x00422d20)
// RE_HOOK(RefersTo, 0x0042d690)
// RE_HOOK(Forget, 0x0042d700)
// RE_HOOK(Stop, 0x0042d760)
// RE_HOOK(ReadBracketed, 0x00426d20)
// RE_HOOK(ReportMissingSprite, 0x00429b40)
// RE_HOOK(ReportSyntaxError, 0x00429cb0)
// RE_HOOK(ReportException, 0x0042d550)
// RE_HOOK(RunAppCommand, 0x00429250)
// RE_HOOK(RunBlackboardCommand, 0x004299c0)
// RE_HOOK(RunSystemCommand, 0x00428de0)
// RE_HOOK(RunNewCommand, 0x00429280)
// RE_HOOK(ReadValue, 0x004233d0)
// RE_HOOK(SetValue, 0x004258a0)
// RE_HOOK(RunDdeCommand, 0x00426d50)
// RE_HOOK(Execute, 0x00429de0)

// MFC run-time class plumbing: the base class is CObject; schema VERSIONABLE_SCHEMA | 2.
static CRuntimeClass* __stdcall Macro_GetBaseClass()
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass Macro::classMacro = {  // schema: the original's (VERSIONABLE_SCHEMA | 2); was 1 (linking)
    "Macro", sizeof(Macro), 0x80000002, &Macro::CreateObject, &Macro_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Macro(RUNTIME_CLASS(Macro));

// MFC's dynamic creation, used when a saved macro is loaded.
// 0x00421e70
CObject* __stdcall Macro::CreateObject()
{
    return new Macro;
}

// MFC run-time type information for Macro.
// 0x00421ed0
CRuntimeClass* Macro::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Macro::classMacro;
}

// Saves or loads a running macro with the world, so scripts carry on where they were after a reload. Pointers into
// the script (read position, "subr" cache) are saved as offsets; the loop stack pointer as a word index.
// 0x00421fc0
// (class 250) stores m_deleteFlag, m_field08, m_field14, the script (a CString of m_buffer), the read position
// (m_field10 - m_buffer), the 20 words of m_gap18, the cursor (its word index in m_gap18), the 100 slots, the five objects
// (WriteObject: m_target, m_field200, m_field204, m_field20c, m_field208), m_field210, m_field214, m_field218 - m_buffer,
// m_field21c, m_field22c, m_field230, m_field228 and m_field23c. Loading reads the same into a new buffer of m_field14 + 4
// bytes (the slots: 10 words only unless the file is a version 2 one; the last four words only when the object schema is 2)
void Macro::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar << m_deleteFlag << m_field08;
        ar << m_field14;
        CString script((const char*)m_buffer);
        ar << script;
        ar << (DWORD)((char*)m_field10 - (char*)m_buffer);
        DWORD* words = (DWORD*)m_gap18;
        for (int k = 0; k < 20; k++) {
            ar << words[k];
        }
        ar << (DWORD)((DWORD*)m_cursor - words);
        for (int k = 0; k < 100; k++) {
            ar << m_slots[k];
        }
        ar << (CObject*)m_target;
        ar << (CObject*)m_field200;
        ar << (CObject*)(UINT_PTR)m_field204;
        ar << (CObject*)m_field20c;
        ar << (CObject*)m_field208;
        ar << m_field210;
        ar << m_field214;
        ar << (DWORD)(m_field218 - (DWORD)(UINT_PTR)m_buffer);
        ar << m_field21c;
        ar << m_field22c;
        ar << m_field230;
        ar << m_field228;
        ar << m_field23c;
        return;
    }
    ar >> m_deleteFlag;
    ar >> m_field08;
    ar >> m_field14;
    CString script;
    ar >> script;
    // LOGIC NOTE: the four spare bytes match SetScript's allocation.
    m_buffer = new char[m_field14 + 4];
    strcpy((char*)m_buffer, script);
    DWORD offset;
    ar >> offset;
    m_field10 = (char*)m_buffer + offset;
    DWORD* words = (DWORD*)m_gap18;
    for (int k = 0; k < 20; k++) {
        ar >> words[k];
    }
    DWORD index;
    ar >> index;
    m_cursor = words + index;
    int count = 100;
    if (!IsVersion2File()) {
        count = 10;
    }
    for (int k = 0; k < count; k++) {
        ar >> m_slots[k];
    }
    Object* object204;
    ar >> (Object*&)m_target >> (Object*&)m_field200 >> object204 >> (Object*&)m_field20c >> (Object*&)m_field208;
    m_field204 = (DWORD)(UINT_PTR)object204;
    ar >> m_field210;
    ar >> m_field214;
    ar >> offset;
    m_field218 = (DWORD)(UINT_PTR)m_buffer + offset;
    ar >> m_field21c;
    if (ar.GetObjectSchema() == 2) {
        ar >> m_field22c;
        ar >> m_field230;
        ar >> m_field228;
        ar >> m_field23c;
    }
}

// A blank macro owned by the currently selected creature (g_macroTarget). m_deleteFlag 0: Release still deletes it,
// but an ordinary Unlink (the script ending) keeps it.
// 0x004229f0
Macro::Macro()
{
    m_field238 = 0;
    m_buffer = NULL;
    m_field14 = 0;
    m_deleteFlag = 0;
    m_field200 = 0;
    m_target = g_macroTarget;
    m_field204 = g_macroInitial204;
    m_field22c = 0;
    m_field230 = 0;
    Init();
}

// Frees the script text.
// 0x00422b20
Macro::~Macro()
{
    operator delete(m_buffer);
}

// Resets the macro to the start of its script: read position, loop stack, variables, "wait" counter, "subr" cache,
// and the target (back to the owner).
// m_field208 becomes the object the owner is paying attention to ("_it_"): MacroTarget::m_handle appears to be a
// creature's attention handle, and m_kind 4 marks a creature. A handle that no longer exists is cleared on the owner.
// 0x00422b70
void Macro::Init()
{
    MacroTarget* target = m_target;
    m_field10 = m_buffer;
    m_cursor = m_gap18;
    m_field21c = 0;
    m_field20c = target;
    if (target == NULL) {
        m_field208 = NULL;
    } else if (target->m_kind != 4) {
        m_field208 = NULL;
    } else {
        void* found;
        if (target->m_handle == 0) {
            found = NULL;
        } else {
            found = FindByHandle(target->m_handle);
            if (found == NULL) {
                target->m_handle = 0;
                found = NULL;
            }
        }
        m_field208 = found;
    }
    m_field210 = 0;
    m_field214 = 0;
    for (int i = 100; i != 0; i--) {
        m_slots[100 - i] = 0;
    }
    m_field220 = 0;
    m_field224 = 0;
    m_field08 = 0;
    m_field228 = 1;  // unlocked
    m_field234 = 0;
    m_field23c = 0;
}

// Marks the macro for deletion and unlinks it, so it is deleted. Do not touch it afterwards.
// 0x00422c20
void Macro::Release()
{
    m_deleteFlag = 1;
    Unlink();
}

// Takes the macro out of g_macros (when it is there) and deletes it when m_deleteFlag is set. Used when a script
// ends ("stop", "endm"), so the caller must not use the macro after this returns.
// 0x00422de0
void Macro::Unlink()
{
    Macro** p = g_macros;
    int i = 0;
    do {
        if (*p == this) {
            g_macros[i] = NULL;
            g_macroCount = g_macroCount - 1;
            break;
        }
        p++;
        i++;
    } while (p < g_macros + 320);
    // ORIGINAL QUIRK: this can never be NULL here; the compiler kept the test.
    if (m_deleteFlag != 0 && this != NULL) {
        delete this;
    }
}

static const int kMaxMacros = (int)(sizeof(g_macros) / sizeof(g_macros[0]));  // 320
static const WORD kTimerEvent = 9;           // never interrupts a running macro
static const WORD kInterruptEvent = 0xff;    // the one event that interrupts a macro whose m_field228 is 0

// Runs an object's script for an event, e.g. when a creature pushes a toy or a timer fires. Finds the script
// (exact match, else the last genus-wide or family-wide script), then restarts the owner's running macro with it, or
// a new macro when the owner has none or forceNew is set. Returns FALSE when no script exists.
// LOGIC NOTE: a timer event (9) never interrupts a running macro, and a "lock"ed macro only yields to event 0xff.
// Reusing a macro throws away the rest of the script it was running.
// 0x00422720
BOOL __cdecl FireScript(Object* owner, Object* from, CClassifier script, BOOL forceNew, int param1, int param2)
{
    // the exact script, else the last one for the genus, else the last one for the family
    int genus = -1;
    int family = -1;
    int index;
    for (index = 0; index < g_scriptCount; index++) {
        if (g_scripts[index].m_classifier.IsEqual(script))
            break;
        if (g_scripts[index].m_classifier.IsEqual(script.GenusWildcard()))
            genus = index;
        if (g_scripts[index].m_classifier.IsEqual(script.FamilyWildcard()))
            family = index;
    }
    if (index >= g_scriptCount) {
        index = genus >= 0 ? genus : family;
        if (index < 0)
            return FALSE;
    }

    // the owner's running macro, unless a new one is wanted
    Macro* macro = NULL;
    if (!forceNew) {
        for (int i = 0; i < kMaxMacros; i++) {
            Macro* running = g_macros[i];
            if (running != NULL && (void*)running->m_target == (void*)owner) {
                macro = running;
                if ((WORD)script.m_codes == kTimerEvent)
                    return TRUE;
                if (macro->m_field228 == 0 && (WORD)script.m_codes != kInterruptEvent)
                    return TRUE;
                break;
            }
        }
    }

    if (macro == NULL)
        macro = new Macro(1);

    macro->m_target = reinterpret_cast<MacroTarget*>(owner);
    if (owner == NULL)
        macro->m_target = g_macroTarget;
    macro->m_field200 = from;
    macro->m_field22c = param1;
    macro->m_field230 = param2;
    macro->SetScript(g_scripts[index].m_text);
    macro->Restart();
    return TRUE;
}

// The same classifier with species 0: a script for every species of the genus. The event is kept.
// 0x00422900
CClassifier CClassifier::GenusWildcard() const
{
    return CClassifier(HIBYTE(m_ids), LOBYTE(m_ids), 0, (WORD)m_codes);
}

// The same classifier with genus and species 0: a script for the whole family. The event is kept.
// 0x00422930
CClassifier CClassifier::FamilyWildcard() const
{
    return CClassifier(HIBYTE(m_ids), 0, 0, (WORD)m_codes);
}

// Copies a script into the macro's own buffer (grown when too small) and makes sure it ends with "endm", so the
// interpreter always finds an end. An empty script becomes just "endm".
// 0x00422c30
void Macro::SetScript(const char* text)
{
    int length = (int)strlen(text);
    int needed = length + (int)sizeof(",endm");
    if ((int)m_field14 < needed) {
        operator delete(m_buffer);
        m_buffer = m_field10 = operator new(needed + 4);  // four bytes to spare
        m_field14 = needed;
    }
    char* buffer = (char*)m_buffer;
    strcpy(buffer, text);
    if (buffer[0] == '\0') {
        strcpy(buffer, "endm");
        return;
    }
    // ORIGINAL BUG: a script of 1 .. 3 characters compares the bytes before the buffer with "endm"
    if (memcmp(buffer + length - 4, "endm", 4) != 0) {
        strcat(buffer, ",endm");
    }
}

// Starts the script from the top: resets, puts the macro in the live list and runs its first time slice now.
// 0x00422d00
void Macro::Restart()
{
    Init();
    if (Register()) {
        Execute();
    }
}

// Runs the script once, to the end, for an outside caller (a kit or the DDE link) and returns the reply written to
// out by the "dde:" commands, or "0000" when the macro had to stop. Returns the reply's length including the NUL.
// LOGIC NOTE: adding 0x10000 to m_field08 acts like an open "inst" block, so the script does not yield between
// instructions. m_deleteFlag 0 keeps the macro alive when the script's "endm" unlinks it.
// 0x00422960
int Macro::Run(char* out)
{
    Init();
    m_field220 = out;
    m_field08 += 0x10000;
    m_deleteFlag = 0;
    Execute();
    if (m_field234 != 0) {
        strcpy(out, "0000");
        m_field224 = sizeof("0000");  // 5: the text and its NUL
    }
    if ((int)m_field224 < 1) {
        return 0;
    }
    // LOGIC NOTE: most "|"-ended replies count their text without a NUL, so this replaces the final '|' with the NUL;
    // replies counted with strlen + 1 just get their NUL written again.
    out[m_field224 - 1] = 0;
    return m_field224;
}

// As Macro, with the delete flag given. FireScript uses 1: the macro is deleted when its script ends.
// 0x00422a90
Macro::Macro(DWORD deleteFlag)
{
    m_field238 = 0;
    m_buffer = NULL;
    m_field14 = 0;
    m_deleteFlag = deleteFlag;
    m_target = g_macroTarget;
    m_field200 = 0;
    m_field204 = g_macroInitial204;
    m_field22c = 0;
    m_field230 = 0;
    Init();
}

// Puts the macro in the live list g_macros so RunMacros runs it every tick. TRUE when it is (or already was) there;
// when all 320 entries are taken, shows a "too many macros" box (string 0xef33) and returns FALSE.
// 0x00422d20
BOOL Macro::Register()
{
    for (Macro** p = g_macros; p < g_macros + 320; p++) {
        if (*p == this) {
            return TRUE;
        }
    }
    for (int i = 0; i < 320; i++) {
        if (g_macros[i] == NULL) {
            g_macros[i] = this;
            g_macroCount++;
            return TRUE;
        }
    }
    CString message;
    message.LoadString(0xef33);
    AfxMessageBox(message, 0, 0);
    return FALSE;
}

// Whether the macro holds a pointer to the object in any of its object fields.
// 0x0042d690
BOOL Macro::RefersTo(void* object)
{
    if (m_target == object
        || (void*)m_field200 == object
        || m_field204 == (DWORD)(UINT_PTR)object
        || m_field208 == object
        || m_field20c == object) {
        return TRUE;
    }
    return FALSE;
}

// Clears every pointer to an object that is about to be deleted.
// LOGIC NOTE: the POSITION saved by an open "enum" loop on the loop stack is not cleared; see "next" in Execute.
// 0x0042d700
void Macro::Forget(void* object)
{
    if (m_field200 == object) {
        m_field200 = NULL;
    }
    if (m_field204 == (DWORD)(UINT_PTR)object) {
        m_field204 = 0;
    }
    if (m_field208 == object) {
        m_field208 = NULL;
    }
    if (m_field20c == object) {
        m_field20c = NULL;
    }
    if (m_target == object) {
        m_target = NULL;
    }
}

// Stops the macro because an object it needed is missing (m_field234 set). Without an owner, the macro is unlinked
// (but not deleted). With one, the owner's script for event 0xff is fired and m_field238 makes Execute release this macro.
// LOGIC NOTE: FireScript is given owner NULL, so the event 0xff script gets g_macroTarget (the selected creature) as
// its owner rather than this macro's owner, and it may reuse any running macro that has no owner. This looks
// unintended, but it is what the original does.
// 0x0042d760
void Macro::Stop()
{
    if (m_target == NULL) {
        m_deleteFlag = 0;
        Unlink();
        return;
    }
    CClassifier script = ((Object*)m_target)->GetClassifier();
    m_field238 = 1;
    script.SetEvent(0xff);
    FireScript(NULL, NULL, script, FALSE, 0, 0);
}

// Reads the next value (an "rvalue") from the script: a number, a variable, or one of about 150 four-letter
// queries about the target, the owner, rooms, the world and the game.
// 0x004233d0
// (class 253) the next value of the script at the cursor: a number (digits, or '-' and digits; the cursor ends past the
// character after them), varN / vaNN (m_slots), obvN / ovNN (the m_field20c object's m_vars), or an rvalue token (four
// characters and a separator): object fields of m_field20c (the target) and m_target, the properties of the room at the
// target's Slota0 / Slota4 or of a room slot, doors, the world's time / season / year / size, the camera, the music, the
// game settings, counts of creatures / objects, handles of related objects, ... A missing object sets m_field234 (0); an
// unknown token is a syntax error ("Rvalue", 0)
UINT Macro::ReadValue()
{
    char*& cursor = reinterpret_cast<char*&>(m_field10);
    char c = *cursor;
    // ORIGINAL QUIRK: any character up to '9' starts a number, and the digit loop accepts any character from '0' up
    // (letters too), so a malformed number is read as digits without complaint. The read position ends one past the
    // separator.
    if (c <= '9') {
        if (c == '-') {
            cursor++;
            int value = '0' - *cursor++;  // built up negative
            while ((c = *cursor++) >= '0') {
                value = value * 10 - (c - '0');
            }
            return value;
        }
        cursor++;
        int value = c - '0';
        while ((c = *cursor++) >= '0') {
            value = value * 10 + (c - '0');
        }
        return value;
    }
    DWORD name = *(DWORD*)m_field10;
    m_field10 = (char*)m_field10 + 5;
    if ((name & 0xffffff) == 0x726176) {  // "var" and a digit
        return m_slots[(name >> 24) - '0'];
    }
    if ((name & 0xffff) == 0x6176) {  // "va" and two digits
        // (tens digit - '0') * 10 + (units digit - '0')
        return m_slots[((name >> 16) & 0xff) * 10 + (name >> 24) - '0' * 11];
    }
    if ((name & 0xffffff) == 0x76626f) {  // "obv" and a digit
        if (m_field20c == NULL) {
            m_field234 = 1;
            return 0;
        }
        return ((Object*)m_field20c)->m_vars[(name >> 24) - '0'];
    }
    if ((name & 0xffff) == 0x766f) {  // "ov" and two digits
        if (m_field20c == NULL) {
            m_field234 = 1;
            return 0;
        }
        return ((Object*)m_field20c)->m_vars[((name >> 16) & 0xff) * 10 + (name >> 24) - '0' * 11];
    }
    Object* target = (Object*)m_field20c;
    Creature* creature = (Creature*)m_field20c;
    SFCDoc* doc = (SFCDoc*)g_doc;
    // the room at the target's Slota0 / Slota4
    // RECONSTRUCTION NOTE: a lambda for readability; the original repeats these three calls in every room query.
    // LOGIC NOTE: in the queries below, m_kind 4 marks a creature. Many queries cast the target to a particular class
    // (Lift, Vehicle, Creature, ...) without checking it is one; a script that asks the wrong kind of object reads
    // unrelated memory. Indexes from the script (drive, chemical, point, room slot, ...) are not range checked either.
    auto targetRoom = [&]() -> CRoom* {
        int y = target->Slota4();
        int x = target->Slota0();
        return g_map->RoomAt(x, y);
    };
    CRoom* room;
    Object* object;
    switch ((int)name) {
    // ---- the target's fields -------------------------------------------------------------------------------------
    case 0x6e7a7266:  // "frzn"  // bit 0 and bit 1 of m_value1f5 both set
        if (target == NULL) { m_field234 = 1; return 0; }
        return (target->m_value1f5 & 1) != 0 && (target->m_value1f5 & 2) != 0 ? 1 : 0;
    case 0x6263616c:  // "lacb"
        if (target == NULL) { m_field234 = 1; return 0; }
        return ((Lift*)target)->m_value378 != 0;
    case 0x626d696c:  // "limb"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->m_value28;
    case 0x63657678:  // "xvec"
        if (target == NULL) { m_field234 = 1; return 0; }
        return ((Vehicle*)target)->m_speedX;
    case 0x63657679:  // "yvec"
        if (target == NULL) { m_field234 = 1; return 0; }
        return ((Vehicle*)target)->m_speedY;
    case 0x65676e72:  // "rnge"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->m_value1e8;
    case 0x657a6973:  // "size"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->m_value1e4;
    case 0x67636361:  // "accg"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->m_value1f8;
    case 0x6b636974:  // "tick"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->m_value1dc;
    case 0x6b6e6f6d:  // "monk"
        if (target == NULL) { m_field234 = 1; return 0; }
        return ((Skeleton*)target)->m_value218;
    case 0x6c6c6177:  // "wall"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->m_value20c;
    case 0x6c6d696c:  // "liml"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->m_value1c;
    case 0x726d696c:  // "limr"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->m_value24;
    case 0x746d696c:  // "limt"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->m_value20;
    case 0x6f726561:  // "aero"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->m_value208;
    case 0x72747461:  // "attr"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->m_flags;
    case 0x76746361:  // "actv"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->m_value34;
    case 0x74736572:  // "rest"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->m_value204;
    case 0x73766f6d:  // "movs"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->m_value14;
    case 0x74726874:  // "thrt"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->m_value1f4;
    case 0x76617267:  // "grav"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->m_updateIndex != -1;
    case 0x786c6576:  // "velx"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->m_velocity.x;
    case 0x796c6576:  // "vely"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->m_velocity.y;
    case 0x79626162:  // "baby"
        if (target == NULL) { m_field234 = 1; return 0; }
        return creature->m_value44e0;
    case 0x64616564:  // "dead"
        if (target == NULL) { m_field234 = 1; return 0; }
        return creature->m_value44e4;
    case 0x65676163:  // "cage"
        if (target == NULL) { m_field234 = 1; return 0; }
        return creature->m_lifeStage;
    case 0x6e726964:  // "dirn"
        if (target == NULL) { m_field234 = 1; return 0; }
        return ((Skeleton*)target)->m_bodyPlane;
    case 0x706d7562:  // "bump"
        if (target == NULL) { m_field234 = 1; return 0; }
        return ((Skeleton*)target)->m_value34c;
    case 0x706c7361:  // "aslp"
        if (target == NULL) { m_field234 = 1; return 0; }
        return ((Skeleton*)target)->m_value352;
    case 0x73636e75:  // "uncs"
        if (target == NULL) { m_field234 = 1; return 0; }
        return ((Skeleton*)target)->m_value354;
    case 0x6e6d6163:  // "camn"
        if (target == NULL) { m_field234 = 1; return 0; }
        return creature->m_value1a94 / 600;  // the age in minutes (600 ticks a minute)
    case 0x23736e69:  // "ins#"
        if (target == NULL) { m_field234 = 1; return 0; }
        if (creature->m_value44e4 == 0) {
            return creature->m_objectCount;
        }
        return 0;
    case 0x21767264: {  // "drv!": the strongest drive
        if (target == NULL) { m_field234 = 1; return 0; }
        if (m_field20c->m_kind != 4) {
            return 0;
        }
        int best = -1;
        int index = 0;
        for (int k = 0; k < 17; k++) {
            if (best < creature->m_drives[k]) {
                index = k;
                best = creature->m_drives[k];
            }
        }
        return index;
    }
    case 0x76697264: {  // "driv"
        if (target == NULL) { m_field234 = 1; return 0; }
        UINT k = ReadValue();
        if (m_field20c->m_kind == 4) {
            return creature->m_drives[k];
        }
        return 0;
    }
    case 0x6d656863: {  // "chem"
        if (target == NULL) { m_field234 = 1; return 0; }
        UINT k = ReadValue();
        if (m_field20c->m_kind == 4) {
            return creature->m_biochemistry->m_chemicals[k].concentration;
        }
        return 0;
    }
    case 0x6e67726f:  // "orgn"
        if (target == NULL) { m_field234 = 1; return 0; }
        if (m_field20c->m_kind == 4) {
            return creature->m_biochemistry->m_organCount;
        }
        return 0;
    case 0x7375636c: {  // "lcus"
        if (target == NULL) { m_field234 = 1; return 0; }
        UINT type = ReadValue();
        UINT organ = ReadValue();
        UINT tissue = ReadValue();
        UINT locus = ReadValue();
        if (m_field20c->m_kind != 4) {
            return 0;
        }
        return *creature->m_biochemistry->FindLocusAddress(type, (BYTE)organ, (BYTE)tissue, (BYTE)locus);
    }
    case 0x6c687570: {  // "puhl"
        if (target == NULL) { m_field234 = 1; return 0; }
        UINT index = ReadValue();
        UINT axis = ReadValue();
        CPoint* points = ((SimpleObject*)target)->m_outlineA.m_pData;
        return axis == 0 ? points[index + 1].x : points[index + 1].y;
    }
    case 0x74707570: {  // "pupt"
        if (target == NULL) { m_field234 = 1; return 0; }
        UINT index = ReadValue();
        UINT axis = ReadValue();
        CPoint* points = ((SimpleObject*)target)->m_outlineB.m_pData;
        return axis == 0 ? points[index + 1].x : points[index + 1].y;
    }
    case 0x6e696172: {  // "rain"
        if (target == NULL) { m_field234 = 1; return 0; }
        CWeatherEffect* effect;
        if (!target->IsKindOf(RUNTIME_CLASS(RainCloud)) || (effect = ((RainCloud*)target)->m_effect) == NULL) {
            return (UINT)-1;
        }
        switch (ReadValue()) {
        case 0: return effect->m_x - target->Slota0();
        case 1: return effect->m_y - target->Slota4();
        case 2: return effect->m_width;
        case 3: return effect->m_height;
        case 4: return effect->m_slant;
        case 5: return effect->m_field24;
        case 6: return effect->m_field28;
        case 7: return effect->m_kind;
        }
        return (UINT)-1;
    }
    // ---- the target's virtual members and classifier ----------------------------------------------------------------
    case 0x6c736f70:  // "posl"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->Slota0();
    case 0x74736f70:  // "post"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->Slota4();
    case 0x72736f70: {  // "posr"
        if (target == NULL) { m_field234 = 1; return 0; }
        int width = target->Slota8();
        return target->Slota0() + width;
    }
    case 0x62736f70: {  // "posb"
        if (target == NULL) { m_field234 = 1; return 0; }
        int height = target->Slotac();
        return target->Slota4() + height;
    }
    case 0x68746477:  // "wdth"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->Slota8();
    case 0x74686768:  // "hght"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->Slotac();
    case 0x65736f70:  // "pose"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->Slotcc(m_field210);
    case 0x78736f70:  // "posx"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->GetCentre().x;
    case 0x79736f70:  // "posy"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->GetCentre().y;
    case 0x786c6572:  // "relx"
        if (target == NULL) { m_field234 = 1; return 0; }
        if (m_target == NULL) { m_field234 = 1; return 0; }
        return target->GetCentre().x - ((Object*)m_target)->GetCentre().x;
    case 0x796c6572:  // "rely"
        if (target == NULL) { m_field234 = 1; return 0; }
        if (m_target == NULL) { m_field234 = 1; return 0; }
        return target->GetCentre().y - ((Object*)m_target)->GetCentre().y;
    case 0x796c6d66:  // "fmly"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->GetClassifier().m_ids >> 8;
    case 0x73756e67:  // "gnus"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->GetClassifier().m_ids & 0xff;
    case 0x73637073:  // "spcs"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->GetClassifier().m_codes >> 16;
    case 0x73616c63: {  // "clas": family, genus, species packed
        if (target == NULL) { m_field234 = 1; return 0; }
        CClassifier classifier = target->GetClassifier();
        return classifier.m_codes >> 16 | (UINT)classifier.m_ids << 16;
    }
    case 0x6469656e:  // "neid"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->GetGenusIndex();
    case 0x64696e75:  // "unid"
        if (target == NULL) { m_field234 = 1; return 0; }
        return target->m_handle;
    case 0x7464626f:    // "obdt": the distance to a side of the room (the room's edge when there is no door there)
    case 0x7473626f:    // "obst": the distance to a wall the target cannot pass on that side (0x7fffffff: none)
    case 0x7673626f: {  // "obsv": the permeability on that side
        if (target == NULL) { m_field234 = 1; return 0; }
        UINT side = ReadValue();
        if (target->m_value14 == 3) {
            if (name == 0x7673626f) {
                return 0;
            }
            RECT bound;
            target->GetBound(&bound);
            switch (side) {
            case 0: return bound.left - target->m_value1c;
            case 1: return target->m_value24 - bound.right;
            case 2: return bound.top - target->m_value20;
            case 3: return target->m_value28 - bound.bottom;
            }
            return 0;
        }
        if (target->m_value1ec == NULL && target->m_value14 != 3) {
            target->UpdateLimits();
        }
        room = target->m_value1ec;
        if (room == NULL) {
            return 0;
        }
        BOOL found;
        if (name == 0x7673626f) {
            BYTE permeability;
            CPoint centre = target->GetCentre();
            room->GetEdgePermeability(centre.x, centre.y, side, &permeability, NULL);
            return permeability;
        }
        int edge;
        if (name == 0x7464626f) {
            CPoint centre = target->GetCentre();
            edge = room->GetEdge(centre.x, centre.y, side, &found);
        } else {
            BYTE permeability;
            found = target->m_value1e4;
            CPoint centre = target->GetCentre();
            edge = room->FindWall(centre.x, centre.y, side, target->m_value1e4, &permeability, &found);
        }
        if (!found && edge != -1) {
            switch (side) {
            case 0: edge = room->GetRect()->left; break;
            case 1: edge = room->GetRect()->right; break;
            case 2: edge = room->GetRect()->top; break;
            case 3: edge = room->GetRect()->bottom; break;
            }
        }
        if (name == 0x7473626f && edge < 0) {
            return 0x7fffffff;
        }
        return CRoom::EdgeDistance(side, target, edge);
    }
    // ---- the room at the target --------------------------------------------------------------------------------------
    case 0x63727368:  // "hsrc"
        if (target == NULL) { m_field234 = 1; return 0; }
        room = targetRoom();
        return room != NULL ? *room->GetValue78() : 0;
    case 0x6372736c:  // "lsrc"
        if (target == NULL) { m_field234 = 1; return 0; }
        room = targetRoom();
        return room != NULL ? *room->GetValue90() : 0;
    case 0x63727370:  // "psrc"
        if (target == NULL) { m_field234 = 1; return 0; }
        room = targetRoom();
        return room != NULL ? *room->GetValue88() : 0;
    case 0x63727372:  // "rsrc"
        if (target == NULL) { m_field234 = 1; return 0; }
        room = targetRoom();
        return room != NULL ? *room->GetValue98() : 0;
    case 0x6574696c:  // "lite"
        if (target == NULL) { m_field234 = 1; return 0; }
        room = targetRoom();
        return room != NULL ? *room->GetValue8d() : 0;
    case 0x6e646172:  // "radn"
        if (target == NULL) { m_field234 = 1; return 0; }
        room = targetRoom();
        return room != NULL ? *room->GetValue95() : 0;
    case 0x706d6574:  // "temp"
        if (target == NULL) { m_field234 = 1; return 0; }
        room = targetRoom();
        return room != NULL ? *room->GetValue74() : 0;
    case 0x73657270:  // "pres"
        if (target == NULL) { m_field234 = 1; return 0; }
        room = targetRoom();
        return room != NULL ? *room->GetValue7d() : 0;
    case 0x72746e6f:  // "ontr"
        if (target == NULL) { m_field234 = 1; return 0; }
        room = targetRoom();
        return room != NULL ? *room->GetValue71() : 0;
    case 0x72746e69:  // "intr"
        if (target == NULL) { m_field234 = 1; return 0; }
        room = targetRoom();
        return room != NULL ? *room->GetValue72() : 0;
    // ORIGINAL QUIRK: "wind" is the same as "wndx" (the wind's x part only).
    case 0x646e6977: {  // "wind"
        if (target == NULL) { m_field234 = 1; return 0; }
        room = targetRoom();
        if (room == NULL) return 0;
        POINT wind;
        room->GetPoint80(&wind);
        return wind.x;
    }
    case 0x78646e77: {  // "wndx"
        if (target == NULL) { m_field234 = 1; return 0; }
        room = targetRoom();
        if (room == NULL) return 0;
        POINT wind;
        room->GetPoint80(&wind);
        return wind.x;
    }
    case 0x79646e77: {  // "wndy"
        if (target == NULL) { m_field234 = 1; return 0; }
        room = targetRoom();
        if (room == NULL) return 0;
        POINT wind;
        room->GetPoint80(&wind);
        return wind.y;
    }
    case 0x70797472: {  // "rtyp"
        if (target == NULL) { m_field234 = 1; return 0; }
        CPoint position = target->GetPosition();
        room = g_map->RoomAt(position.x, position.y);
        if (room == NULL) return (UINT)-1;
        return *room->GetType();
    }
    case 0x726f6c66: {  // "flor"
        if (target == NULL) { m_field234 = 1; return 0; }
        CPoint centre = target->GetCentre();
        room = g_map->RoomAt(centre.x, centre.y);
        if (room == NULL) return 0;
        // ORIGINAL BUG: the point passed is CPoint((DWORD)centre.x) (0x00425880): x the low word, y the high word of the x,
        // so y is 0 for any normal x. The floor is looked up from the top of the world rather than from the target, which can
        // give the wrong floor where a room has more than one.
        return room->GetFloorY((short)(centre.x & 0xffff), (short)((DWORD)centre.x >> 16), NULL, NULL);
    }
    case 0x6f6e6d72:  // "rmno"
        if (target == NULL) { m_field234 = 1; return 0; }
        if (target->m_value1ec == NULL) return (UINT)-1;
        return target->m_value1ec->m_id;
    // ---- rooms and doors of the map -----------------------------------------------------------------------------------
    case 0x6d6f6f72: {  // "room": a property of a room slot
        int slot = ReadValue();
        UINT property = ReadValue();
        // ORIGINAL QUIRK: only the top end is checked; a negative slot reads before m_slots.
        if (slot > 299) return 0;
        room = (CRoom*)g_map->m_slots[slot];
        if (room == NULL) return 0;
        POINT point;
        switch (property) {
        case 0: return room->GetRect()->left;
        case 1: return room->GetRect()->top;
        case 2: return room->GetRect()->right;
        case 3: return room->GetRect()->bottom;
        case 4: return *room->GetType();
        case 5: return *room->GetValue70();
        case 6: return *room->GetValue71();
        case 7: return *room->GetValue72();
        case 8: return *room->GetValue74();
        case 9: return *room->GetValue7d();
        case 10: room->GetPoint80(&point); return point.x;
        case 11: room->GetPoint80(&point); return point.y;
        case 12: return *room->GetValue8d();
        case 13: return *room->GetValue95();
        case 14: return *room->GetValue78();
        case 15: return *room->GetValue88();
        case 16: return *room->GetValue90();
        case 17: return *room->GetValue98();
        case 18: return room->IsValue54cSet();
        case 19: return room->m_value568;
        }
        return 0;
    }
    case 0x72617369: {  // "isar"
        UINT slot = ReadValue();
        return g_map->m_slots[slot] != NULL;
    }
    case 0x236e6d72: {  // "rmn#": a room's door count on a side
        UINT slot = ReadValue();
        UINT side = ReadValue();
        room = (CRoom*)g_map->m_slots[slot];
        if (room == NULL) return 0;
        return room->GetDoorCount(side);
    }
    case 0x646e6d72: {  // "rmnd"
        UINT slot = ReadValue();
        UINT side = ReadValue();
        int index = ReadValue();
        room = (CRoom*)g_map->m_slots[slot];
        if (room == NULL) return (UINT)-1;
        // ORIGINAL BUG: GetDoor appends a new door when index is past the end, so reading "rmnd" (and "rmnr") with too big
        // an index adds a blank door to the room.
        return room->GetDoor(side, &index)->m_flags;
    }
    case 0x726e6d72: {  // "rmnr"
        UINT slot = ReadValue();
        UINT side = ReadValue();
        int index = ReadValue();
        room = (CRoom*)g_map->m_slots[slot];
        if (room == NULL) return (UINT)-1;
        return room->GetDoor(side, &index)->m_link;
    }
    case 0x726f6f64: {  // "door"
        UINT side = ReadValue();
        UINT slot = ReadValue();
        UINT link = ReadValue();
        UINT flags = (UINT)-1;
        // ORIGINAL BUG: no check that the room slot is in use; an empty slot crashes in FindDoor (NULL this).
        CDoor* door = ((CRoom*)g_map->m_slots[slot])->FindDoor(side, link);
        if (door != NULL) {
            flags = door->m_flags;
        }
        return flags;
    }
    case 0x646e7267: {  // "grnd"
        UINT x = ReadValue();
        return g_map->FindGroundY(x, NULL);
    }
    case 0x23736d72:  // "rms#"
        return g_map->m_count;
    // ---- the world ------------------------------------------------------------------------------------------------------
    case 0x646f2174:  // "t!od"
    case 0x646f6d74:  // "tmod"
        return g_map->m_timeOfDay;
    case 0x6e612173:  // "s!an"
    case 0x6e616573:  // "sean"
        return g_map->m_day / 4;  // m_day counts days: four to a season, 16 to a year
    case 0x76612173:  // "s!av"
    case 0x76616573:  // "seav"
        return g_map->m_day % 4 * 5 + g_map->m_timeOfDay;  // day within the season * 5 + time of day (five a day)
    case 0x72612179:  // "y!ar"
    case 0x72616579:  // "year"
        return g_map->m_year;
    case 0x77646c77:  // "wldw"
        return g_defaultEntityField10;
    case 0x68646c77:  // "wldh"
        return g_defaultEntityField14;
    case 0x23646e67:  // "gnd#"
        return g_defaultEntityField10 / 32;
    case 0x77646e67:  // "gndw"
        return 32;
    case 0x776e6977:  // "winw"
        return g_mainView->m_camera->m_width;
    case 0x686e6977:  // "winh"
        return g_mainView->m_camera->m_height;
    case 0x78726d63:  // "cmrx"
        return (g_mainView->m_camera->m_view.right + g_mainView->m_camera->m_view.left) / 2;
    case 0x79726d63:  // "cmry"
        return (g_mainView->m_camera->m_view.bottom + g_mainView->m_camera->m_view.top) / 2;
    case 0x73646e73:  // "snds"
        return ((SFCView*)g_mainView)->m_soundsOn + ((SFCView*)g_mainView)->m_activeSounds * 2;
    case 0x72756f68:  // "hour"
        return g_tick / 36000;  // 10 ticks a second
    case 0x736e696d:  // "mins"
        return g_tick / 600 % 60;
    case 0x6b697473:  // "stik"
        return g_tick;
    case 0x73756170:  // "paus"
        return g_value481e34;
    case 0x6e737276:  // "vrsn"
        return g_buildNumber;
    case 0x72646e72:  // "rndr"
        return g_pixelFormat == 2;
    case 0x676e616c:  // "lang"
        return GetUserDefaultLangID() & 0x3ff;
    case 0x2b676e6c:  // "lng+"
        return GetUserDefaultLangID() >> 10;
    case 0x6c676765:  // "eggl"  // appears to be the egg limit: an int of the application object at +0xb48
        return *(int*)(g_app + 0xb48);
    case 0x6c746168:  // "hatl"
        return *(int*)(g_app + 0xb48) * 2 / 3;
    case 0x6373756d:  // "musc"
        switch (ReadValue()) {
        case 0: return FloatToByte(g_musicManager->m_field40);
        case 1: return FloatToByte(g_musicManager->m_field48);
        case 2: return FloatToByte(g_musicManager->m_field50);
        case 3: return doc->m_value1e8 != 0;
        }
        return 0;
    case 0x656d6167: {  // "game"
        UINT what = ReadValue();
        UINT index = ReadValue();
        if (what == 0) return doc->m_tools[index].m_value04;
        if (what == 1) return doc->m_tools[index].m_value08;
        if (what != 2) return (UINT)-1;
        if (index == 0) return doc->m_allNorns;
        if (index == 1) return doc->m_wrapWorld;
        return (UINT)-1;
    }
    case 0x726f6373:  // "scor"
        return doc->m_score.GetCounter(ReadValue());
    // ---- the macro's own values ---------------------------------------------------------------------------------------
    case 0x5f31705f:  // "_p1_"
        return m_field22c;
    case 0x5f32705f:  // "_p2_"
        return m_field230;
    case 0x6e6b6f74: {  // "tokn": the next token itself
        DWORD token = *(DWORD*)m_field10;
        m_field10 = (char*)m_field10 + 5;
        return token;
    }
    // ---- handles of related objects -----------------------------------------------------------------------------------
    case 0x67726174:  // "targ"
        if (target == NULL) return 0;
        return target->m_handle;
    case 0x5f74695f:  // "_it_"
    case 0x6e747461:  // "attn"
        if (m_field208 == NULL) return 0;
        return ((Object*)m_field208)->m_handle;
    case 0x63657865:  // "exec"
        if (m_field204 == 0) return 0;
        return ((Object*)(UINT_PTR)m_field204)->m_handle;
    case 0x6d6f7266:  // "from"
        if (m_field200 == NULL) return 0;
        return ((Object*)m_field200)->m_handle;
    case 0x726e776f:  // "ownr"
        if (m_target == NULL) return 0;
        return ((Object*)m_target)->m_handle;
    case 0x74696465:  // "edit"
        if (g_object4805b0 == NULL) return 0;
        return g_object4805b0->m_handle;
    case 0x706a626f:  // "objp"
        if (m_target == NULL) { m_field234 = 1; return 0; }
        object = ((Object*)m_target)->m_value30;
        if (object == NULL) return 0;
        return object->m_handle;
    case 0x6e726f6e:  // "norn"
        object = (Object*)g_macroTarget;
        break;
    case 0x72746e70:  // "pntr"
        object = g_pointer;
        break;
    case 0x72616374:  // "tcar"
        if (target == NULL) { m_field234 = 1; return 0; }
        object = target->m_value2c;
        break;
    case 0x72726163:  // "carr"
        if (m_target == NULL) { m_field234 = 1; return 0; }
        object = ((Object*)m_target)->m_value2c;
        break;
    case 0x646e6567:  // "gend"  // LOGIC NOTE: of the owner, not of the target
        if (m_target == NULL) { m_field234 = 1; return 0; }
        return ((Creature*)m_target)->m_value44d9;
    case 0x61657263: {  // "crea": the handle of the creature of a moniker
        UINT moniker = ReadValue();
        int k;
        for (k = 0; k < g_creatureList.GetSize(); k++) {
            if (((Skeleton*)g_creatureList[k])->m_value218 == moniker) break;
        }
        if (k >= g_creatureList.GetSize()) return 0;
        if (g_creatureList[k] == NULL) return 0;
        return ((Object*)g_creatureList[k])->m_handle;
    }
    case 0x63756f74: {  // "touc": whether two objects overlap
        UINT first = ReadValue();
        UINT second = ReadValue();
        Object* a = (Object*)FindByHandle(first);
        Object* b = (Object*)FindByHandle(second);
        if (a == NULL || b == NULL) return 0;
        return a->Overlaps(b);
    }
    case 0x74736978: {  // "xist": whether g_objects has a handle
        UINT handle = ReadValue();
        Object* found;
        return g_objects.Lookup(handle, found) ? 1 : 0;
    }
    case 0x6c746f74: {  // "totl": the live objects of a classifier (zero parts are wildcards) with m_value1f5 bit 0
        int family = ReadValue();
        int genus = ReadValue();
        int species = ReadValue();
        UINT count = 0;
        CClassifier wanted((BYTE)family, (BYTE)genus, species, 0);
        typedef CObjectMap::CAssoc Assoc;
        // RECONSTRUCTION NOTE: CMap::GetNextAssoc written out by hand, as the compiler inlined it; (Assoc*)-1 is MFC's
        // BEFORE_START_POSITION. Killed objects are skipped; a NULL value ends the count early.
        Assoc* pos = (Assoc*)-(int)(g_objects.m_nCount != 0);
        while (pos != NULL) {
            do {
                Assoc* assoc = pos;
                UINT bucket;
                if (pos == (Assoc*)-1) {
                    bucket = 0;
                    if (g_objects.m_nHashTableSize != 0) {
                        Assoc** slot = g_objects.m_pHashTable;
                        do {
                            assoc = *slot;
                            if (assoc != NULL) break;
                            bucket++;
                            slot++;
                        } while (bucket < g_objects.m_nHashTableSize);
                    }
                }
                pos = assoc->pNext;
                if (pos == NULL) {
                    bucket = assoc->nHashValue + 1;
                    if (bucket < g_objects.m_nHashTableSize) {
                        Assoc** slot = g_objects.m_pHashTable + bucket;
                        do {
                            pos = *slot;
                            if (pos != NULL) break;
                            bucket++;
                            slot++;
                        } while (bucket < g_objects.m_nHashTableSize);
                    }
                }
                object = assoc->value;
                if (object == NULL) return count;
            } while (object->m_killed != 0 && pos != NULL);
            if (object->m_killed != 0) return count;
            if ((object->GetClassifier().Match(wanted, family != 0, genus != 0, species != 0, FALSE) &
                 object->m_value1f5 & 1 & (object->m_killed == 0)) != 0) {
                count++;
            }
        }
        return count;
    }
    default:
        ReportSyntaxError("Rvalue");
        return 0;
    }
    // "norn" / "pntr" / "tcar" / "carr": the object's handle
    if (object != NULL) {
        return object->m_handle;
    }
    return 0;
}

// Stores a value into an "lvalue" named by the script: a variable, a field of the target, a property of the
// target's room, a door, the music, the season or time, or a game setting. The same unchecked casts and indexes as in
// ReadValue apply.
// 0x004258a0
// (class 251) the lvalue `name` (a four character token, first character in the low byte) set to value: varN /
// vaNN (m_slots), obvN / ovNN (the m_field20c object's m_vars), objp (m_target's m_value30 = the object of handle value),
// object fields of m_field20c, the properties of the room at its Slota0 / Slota4 (byte ones capped at 255), doors of
// g_map's rooms, the music, the world's season / time of day / year and settings of g_doc; a missing object sets
// m_field234; an unknown name is a syntax error ("Lvalue")
void Macro::SetValue(DWORD name, int value)
{
    if ((name & 0xffffff) == 0x726176) {  // "var" and a digit
        m_slots[(name >> 24) - '0'] = value;
        return;
    }
    if ((name & 0xffff) == 0x6176) {  // "va" and two digits
        m_slots[((name >> 16) & 0xff) * 10 + (name >> 24) - '0' * 11] = value;
        return;
    }
    if ((name & 0xffffff) == 0x76626f) {  // "obv" and a digit
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        ((Object*)m_field20c)->m_vars[(name >> 24) - '0'] = value;
        return;
    }
    if ((name & 0xffff) == 0x766f) {  // "ov" and two digits
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        ((Object*)m_field20c)->m_vars[((name >> 16) & 0xff) * 10 + (name >> 24) - '0' * 11] = value;
        return;
    }
    Object* target = (Object*)m_field20c;
    CRoom* room;
    int x, y;
    switch (name) {
    case 0x6263616c:  // "lacb"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        ((Lift*)target)->m_value378 = value;
        return;
    case 0x32736c63: {  // "cls2"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        int genus = ReadValue();
        int species = ReadValue();
        target->m_classifier.Assign(CClassifier((BYTE)value, (BYTE)genus, species, 0));
        return;
    }
    case 0x63657678:  // "xvec"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        ((Vehicle*)target)->m_speedX = value;
        return;
    case 0x63657679:  // "yvec"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        ((Vehicle*)target)->m_speedY = value;
        return;
    case 0x63727368:  // "hsrc"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        y = target->Slota4();
        x = target->Slota0();
        room = g_map->RoomAt(x, y);
        if (room != NULL) {
            *room->GetValue78() = value;
        }
        return;
    case 0x6372736c:  // "lsrc"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        y = target->Slota4();
        x = target->Slota0();
        room = g_map->RoomAt(x, y);
        if (room != NULL) {
            *room->GetValue90() = value;
        }
        return;
    case 0x63727370:  // "psrc"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        y = target->Slota4();
        x = target->Slota0();
        room = g_map->RoomAt(x, y);
        if (room != NULL) {
            *room->GetValue88() = value;
        }
        return;
    case 0x63727372:  // "rsrc"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        y = target->Slota4();
        x = target->Slota0();
        room = g_map->RoomAt(x, y);
        if (room != NULL) {
            *room->GetValue98() = value;
        }
        return;
    case 0x6373756d: {  // "musc"
        UINT what = ReadValue();
        UINT level = ReadValue();
        switch (what) {
        case 0:
            g_musicManager->SetVolume(ByteToFloat((BYTE)level));
            break;
        case 1:
            g_musicManager->UpdateMood(ByteToFloat((BYTE)level), g_musicManager->m_field50);
            break;
        case 2:
            g_musicManager->UpdateMood(g_musicManager->m_field48, ByteToFloat((BYTE)level));
            break;
        case 3:
            ((SFCDoc*)g_doc)->m_value1e8 = level;
            break;
        }
        return;
    }
    case 0x646e6d72: {  // "rmnd"
        int side = ReadValue();
        int index = ReadValue();
        int flags = ReadValue();
        room = (CRoom*)g_map->m_slots[value];
        if (room != NULL) {
            // LOGIC NOTE: an index past the end adds a new door, which is how a script creates doors.
            room->GetDoor(side, &index)->m_flags = (BYTE)flags;
        }
        return;
    }
    case 0x646f2174:  // "t!od"
        g_map->m_timeOfDay = value % 5;
        ((SFCDoc*)g_doc)->UpdateSeasonPanes();
        return;
    case 0x65676e72:  // "rnge"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        target->m_value1e8 = value;
        return;
    case 0x656d6167: {  // "game"
        int index = ReadValue();
        int setting = ReadValue();
        SFCDoc* doc = (SFCDoc*)g_doc;
        switch (value) {
        case 0:
            doc->m_tools[index].m_value04 = setting;
            break;
        case 1:
            doc->m_tools[index].m_value08 = setting;
            break;
        case 2:
            if (index == 0) {
                doc->m_allNorns = setting;
                ((CMainFrame*)g_mainFrame)->UpdateCreatureMenu();
            } else if (index == 1) {
                doc->m_wrapWorld = setting;
                ((SFCView*)g_mainView)->UpdateScrollRanges();
            }
            break;
        }
        return;
    }
    case 0x6574696c:  // "lite"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        y = target->Slota4();
        x = target->Slota0();
        room = g_map->RoomAt(x, y);
        if (room != NULL) {
            // ORIGINAL QUIRK: byte properties are capped at 255, but a negative value is not raised to 0 and wraps.
            *room->GetValue8d() = (BYTE)(value < 0xff ? value : 0xff);
        }
        return;
    case 0x657a6973:  // "size"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        target->m_value1e4 = (BYTE)value;
        return;
    case 0x67636361:  // "accg"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        target->m_value1f8 = value;
        return;
    case 0x686e6977:  // "winh"
        if (value >= g_defaultEntityField14) {
            value = g_defaultEntityField14 - 16;
        }
        g_mainView->m_camera->m_height = value;
        return;
    case 0x6c687570: {  // "puhl"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        int px = ReadValue();
        int py = ReadValue();
        CPoint* points = ((SimpleObject*)target)->m_outlineA.m_pData;
        points[value + 1].x = px;
        points[value + 1].y = py;
        return;
    }
    case 0x6e646172:  // "radn"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        y = target->Slota4();
        x = target->Slota0();
        room = g_map->RoomAt(x, y);
        if (room != NULL) {
            *room->GetValue95() = (BYTE)(value < 0xff ? value : 0xff);
        }
        return;
    case 0x6e612173:  // "s!an"
        g_map->m_day = g_map->m_day % 4 + value % 4 * 4;
        ((SFCDoc*)g_doc)->UpdateSeasonPanes();
        return;
    case 0x6e726f6e:  // "norn"
        ((SFCDoc*)g_doc)->SelectCreature((Creature*)FindByHandle(value), TRUE);
        return;
    case 0x6e7a7266:  // "frzn"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        if (value != 0 && (target->m_value1f5 & 1) != 0) {
            target->m_value1f5 |= 2;
        } else {
            target->m_value1f5 &= ~2;
        }
        return;
    case 0x6f726561:  // "aero"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        target->m_value208 = value;
        return;
    case 0x706a626f:  // "objp"
        if (m_target == NULL) {
            m_field234 = 1;
            return;
        }
        ((Object*)m_target)->m_value30 = (Object*)FindByHandle(value);
        return;
    case 0x706d6574:  // "temp"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        y = target->Slota4();
        x = target->Slota0();
        room = g_map->RoomAt(x, y);
        if (room != NULL) {
            *room->GetValue74() = (BYTE)(value < 0xff ? value : 0xff);
        }
        return;
    case 0x70797472:  // "rtyp"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        y = target->Slota4();
        x = target->Slota0();
        room = g_map->RoomAt(x, y);
        if (room != NULL) {
            *room->GetType() = value;
        }
        return;
    case 0x72612179:  // "y!ar"
        g_map->m_year = value;
        ((SFCDoc*)g_doc)->UpdateSeasonPanes();
        return;
    case 0x726e6d72: {  // "rmnr"
        int side = ReadValue();
        int index = ReadValue();
        int link = ReadValue();
        room = (CRoom*)g_map->m_slots[value];
        if (room != NULL) {
            room->GetDoor(side, &index)->m_link = link;
        }
        return;
    }
    case 0x726f6f64: {  // "door"
        int first = ReadValue();
        int second = ReadValue();
        int flags = ReadValue();
        // Sets the door between two rooms from both sides.
        // ORIGINAL BUG: neither room slot is checked; an empty slot crashes in FindDoor (NULL this).
        CDoor* door = ((CRoom*)g_map->m_slots[first])->FindDoor(value, second);
        if (door != NULL) {
            door->m_flags = (BYTE)flags;
        }
        door = ((CRoom*)g_map->m_slots[second])->FindDoor(CRoom::OppositeSide(value), first);
        if (door != NULL) {
            door->m_flags = (BYTE)flags;
        }
        return;
    }
    case 0x72746e69:  // "intr"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        y = target->Slota4();
        x = target->Slota0();
        room = g_map->RoomAt(x, y);
        if (room != NULL) {
            *room->GetValue72() = (BYTE)(value < 0xff ? value : 0xff);
        }
        return;
    case 0x72746e6f:  // "ontr"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        y = target->Slota4();
        x = target->Slota0();
        room = g_map->RoomAt(x, y);
        if (room != NULL) {
            *room->GetValue71() = (BYTE)(value < 0xff ? value : 0xff);
        }
        return;
    case 0x72747461:  // "attr"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        target->m_flags = value;
        return;
    case 0x73616c63:  // "clas"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        target->m_classifier.Assign(CClassifier((UINT)value));
        target->m_flags |= 0x80;  // bit 0x80: the object may be in g_updateList (see object.h)
        return;
    case 0x73657270:  // "pres"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        y = target->Slota4();
        x = target->Slota0();
        room = g_map->RoomAt(x, y);
        if (room != NULL) {
            *room->GetValue7d() = (BYTE)(value < 0xff ? value : 0xff);
        }
        return;
    case 0x73756170:  // "paus"
        ((SFCDoc*)g_doc)->SetPaused(value);
        return;
    case 0x73766f6d:  // "movs"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        target->m_value14 = (BYTE)value;
        return;
    case 0x74707570: {  // "pupt"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        int px = ReadValue();
        int py = ReadValue();
        CPoint* points = ((SimpleObject*)target)->m_outlineB.m_pData;
        points[value + 1].x = px;
        points[value + 1].y = py;
        return;
    }
    case 0x74726874:  // "thrt"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        target->m_value1f4 = (BYTE)value;
        return;
    case 0x74736572:  // "rest"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        target->m_value204 = value;
        return;
    case 0x76612173: {  // "s!av"
        int season = value % 20;
        g_map->m_day = g_map->m_day / 4 * 4 + season / 5;
        g_map->m_timeOfDay = season % 5;
        ((SFCDoc*)g_doc)->UpdateSeasonPanes();
        return;
    }
    case 0x76617267:  // "grav"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        if (value != 0) {
            target->AddToUpdateList();
        } else {
            target->RemoveFromUpdateList();
        }
        return;
    case 0x76746361:  // "actv"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        target->m_value34 = (BYTE)value;
        return;
    case 0x776e6977:  // "winw"
        if (value >= g_defaultEntityField10) {
            value = g_defaultEntityField10 - 16;
        }
        g_mainView->m_camera->m_width = value;
        return;
    case 0x786c6576:  // "velx"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        target->m_velocity.x = value;
        target->AddToUpdateList();
        return;
    case 0x79626162:  // "baby"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        ((Creature*)target)->m_value44e0 = value;
        return;
    case 0x796c6576:  // "vely"
        if (target == NULL) {
            m_field234 = 1;
            return;
        }
        target->m_velocity.y = value;
        target->AddToUpdateList();
        return;
    }
    ReportSyntaxError("Lvalue");
}

// Copies the text between '[' and ']' at the read position into out, and moves past the ']' and its separator.
// ORIGINAL BUG: there is no length limit and no stop at the end of the script. The callers pass buffers of 32 to 500
// bytes, so a long bracketed text (e.g. "say$", "sndv", "bbt2", "tool" names, "bbd: word") overruns the stack; a
// missing ']' reads on past the script.
// 0x00426d20
void Macro::ReadBracketed(char* out)
{
    char* cursor = (char*)m_field10 + 1;
    while (*cursor != ']') {
        *out++ = *cursor++;
    }
    *out = '\0';
    m_field10 = cursor + 2;
}

// The "dde:" commands. Most of them answer an outside program (a kit or the DDE link, through Run): they append
// '|'-separated text to the reply buffer m_field220 and add its length to m_field224.
// 0x00426d50
// (class 252) the "dde:" command: the token at the cursor (4 characters and a separator) is a score event (live,
// died, hatc, negg), panc (redraw on, the camera jumps to the target), putb (a bracketed text and a second token: "data" the
// creature's record, "cnam" its name), pic2 / pict (the screen around the target saved as a sprite), getb (a second token
// whose answer is written to the output buffer m_field220 / m_field224: objects, rooms, organs, the creatures' status,
// ...), the brain dumps (lobe, dend, cell, lneu, nact), word (a blackboard word), gene (the gene counts of g_macroTarget),
// puts / putv (a text / a value echoed), scrp (a script's text), gids (the classifier ids the scripts use); otherwise a
// syntax error ("'dde:' command"). A missing target sets m_field234
void Macro::RunDdeCommand()
{
    CClassifier classifier;
    char buffer[500];
    char name[500];
    int counts[15];
    DWORD bits[0x800];
    Creature* creature = (Creature*)m_field20c;
    SFCDoc* doc = (SFCDoc*)g_doc;
    DWORD command = *(DWORD*)m_field10;
    m_field10 = (char*)m_field10 + 5;
    int n;
    switch (command) {
    case 0x6576696c:  // "live"
        doc->m_score.IncrementStreak();
        return;
    case 0x64656964:  // "died"
        doc->m_score.Increment2();
        return;
    case 0x63746168:  // "hatc"
        doc->m_score.Increment0();
        return;
    case 0x6767656e:  // "negg"
        doc->m_score.Increment1();
        return;
    case 0x636e6170:  // "panc"
        g_mainView->SetRedrawMode(TRUE);
        g_mainView->m_camera->JumpToTarget();
        return;
    case 0x62747570: {  // "putb"
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        ReadBracketed(buffer);
        DWORD what = *(DWORD*)m_field10;
        m_field10 = (char*)m_field10 + 5;
        if (what == 0x61746164) {  // "data"
            creature->SetRecord(buffer);
        } else if (what == 0x6d616e63) {  // "cnam"
            creature->SetName(buffer);
        }
        return;
    }
    case 0x32636970: {  // "pic2"
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        int width = ReadValue();
        int height = ReadValue();
        ReadBracketed(name);
        strcpy(m_field220, "0");
        if (strlen(name) != 0 && width > 0 && height > 0 && SaveScreenSprite(width, height, (Object*)m_field20c, name)) {
            strcpy(m_field220, "1");
        }
        m_field224 = strlen(m_field220) + 1;
        return;
    }
    case 0x74636970: {  // "pict"
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        // LOGIC NOTE: the size is two single characters taken as raw bytes, not decimal numbers.
        BYTE width = *(BYTE*)m_field10;
        m_field10 = (char*)m_field10 + 2;
        BYTE height = *(BYTE*)m_field10;
        m_field10 = (char*)m_field10 + 2;
        if (!SaveScreenSprite(width, height, (Object*)m_field20c, "temp.s16")) {
            *m_field220 = 0;
            m_field224 = 0;
            return;
        }
        strcpy(m_field220, "temp.s16");
        m_field224 = strlen(m_field220) + 1;
        return;
    }
    case 0x62746567:  // "getb"
        break;
    case 0x65626f6c: {  // "lobe"
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        CBrain* brain = creature->m_brain;
        int count = brain->m_lobeCount;
        if (m_field20c->m_kind != 4) {
            return;
        }
        n = sprintf(m_field220, "%d|", count);
        m_field220 += n;
        m_field224 += n;
        for (int k = 0; k < count; k++) {
            Lobe* lobe = &brain->m_lobes[k];
            n = sprintf(m_field220, "%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|", lobe->m_x, lobe->m_y, lobe->m_width, lobe->m_height,
                        lobe->m_cellRules.m_flags, lobe->m_dendriteCount, lobe->m_dendriteRules[0].m_sourceLobe,
                        lobe->m_dendriteRules[0].m_minCount, lobe->m_dendriteRules[0].m_maxCount,
                        lobe->m_dendriteRules[1].m_sourceLobe, lobe->m_dendriteRules[1].m_minCount,
                        lobe->m_dendriteRules[1].m_maxCount);
            m_field220 += n;
            m_field224 += n;
        }
        return;
    }
    case 0x646e6564: {  // "dend"
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        if (m_field20c->m_kind != 4) {
            return;
        }
        int lobe = ReadValue();
        int cell = ReadValue();
        int type = ReadValue();
        n = creature->m_brain->DumpDendrites(m_field220, lobe, cell, type);
        m_field220 += n;
        m_field224 += n;
        *m_field220 = '|';
        m_field220++;
        m_field224++;
        return;
    }
    case 0x6c6c6563: {  // "cell"
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        int lobe = ReadValue();
        int cell = ReadValue();
        int type = ReadValue();
        creature->m_brain->DescribeCell(lobe, cell, type, m_field220);
        n = strlen(m_field220);
        m_field220 += n;
        m_field224 += n;
        return;
    }
    case 0x75656e6c: {  // "lneu"
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        CBrain* brain = creature->m_brain;
        UINT flags = ReadValue();
        if (g_macroTarget == NULL) {
            return;
        }
        n = brain->DumpFiring(m_field220, 0x2000, flags & 1, (flags >> 1) & 1);
        m_field220 += n;
        m_field224 += n;
        *m_field220 = 0;
        m_field220++;
        m_field224++;
    }
    // fall through: the gene counts follow
    case 0x656e6567:  // "gene"
        if (g_macroTarget == NULL) {
            return;
        }
        ((Creature*)g_macroTarget)->CountGenes(counts);
        for (int k = 0; k < 14; k++) {
            n = wsprintfA(m_field220, "%d|", counts[k]);
            m_field220 += n;
            m_field224 += n;
        }
        return;
    case 0x7463616e: {  // "nact"
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        if (m_field20c->m_kind != 4) {
            return;
        }
        CBrain* brain = creature->m_brain;
        int count = brain->m_lobeCount;
        n = sprintf(m_field220, "%d|", count);
        m_field220 += n;
        m_field224 += n;
        for (int k = 0; k < count; k++) {
            Lobe* lobe = &brain->m_lobes[k];
            int outputs = 0;
            int states = 0;
            int firing = 0;
            for (int c = 0; c < lobe->m_cellCount; c++) {
                outputs += lobe->m_cells[c].m_output;
                states += lobe->m_cells[c].m_state;
                if (lobe->m_cells[c].m_state != 0) {
                    firing++;
                }
            }
            n = sprintf(m_field220, "%d|%d|%d|%d|%d|", lobe->m_cellCount, lobe->m_cellRules.m_flags, firing, states, outputs);
            m_field220 += n;
            m_field224 += n;
        }
        return;
    }
    case 0x64726f77: {  // "word"
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        int index = ReadValue();
        Blackboard* board = (Blackboard*)m_field20c;
        n = wsprintfA(m_field220, "%d|", board->m_wordIds[index]);
        m_field224 += n;
        m_field220 += n;
        strcpy(m_field220, board->m_words[index]);
        n = strlen(board->m_words[index]);
        m_field220 += n;
        *m_field220 = '|';
        m_field220++;
        m_field224 += n + 1;
        return;
    }
    case 0x73747570:  // "puts"
        ReadBracketed(buffer);
        strcpy(m_field220, buffer);
        n = strlen(buffer);
        m_field220 += n;
        *m_field220 = '|';
        m_field220++;
        m_field224 += n + 1;
        return;
    case 0x76747570:  // "putv"
        n = wsprintfA(m_field220, "%d|", ReadValue());
        m_field220 += n;
        m_field224 += n;
        return;
    case 0x70726373: {  // "scrp"
        int family = ReadValue();
        int genus = ReadValue();
        int species = ReadValue();
        int event = ReadValue();
        classifier.Assign(CClassifier((BYTE)family, (BYTE)genus, species, event));
        char* text = FindScript(classifier);
        n = 0;
        if (text != NULL) {
            strcpy(m_field220, text);
            n = strlen(text);
            m_field220 += n;
        }
        *m_field220 = '|';
        m_field220++;
        m_field224 += n + 1;
        return;
    }
    case 0x73646967: {  // "gids"
        memset(bits, 0, sizeof(bits));
        DWORD what = *(DWORD*)m_field10;
        m_field10 = (char*)m_field10 + 5;
        if (what == 0x746f6f72) {  // "root": the families
            for (int k = 0; k < g_scriptCount; k++) {
                classifier.Assign(g_scripts[k].m_classifier);
                int id = classifier.m_ids >> 8;
                bits[id / 32] |= 1 << (id % 32);
            }
        } else if (what == 0x796c6d66) {  // "fmly": the genera of a family
            int family = ReadValue();
            for (int k = 0; k < g_scriptCount; k++) {
                classifier.Assign(g_scripts[k].m_classifier);
                if ((classifier.m_ids >> 8 & 0xff) == family) {
                    int id = classifier.m_ids & 0xff;
                    bits[id / 32] |= 1 << (id % 32);
                }
            }
        } else if (what == 0x73756e67) {  // "gnus": the species of a genus
            int family = ReadValue();
            int genus = ReadValue();
            for (int k = 0; k < g_scriptCount; k++) {
                classifier.Assign(g_scripts[k].m_classifier);
                if ((classifier.m_ids >> 8 & 0xff) == family && (classifier.m_ids & 0xff) == genus) {
                    int id = classifier.m_codes >> 16;
                    bits[id / 32] |= 1 << (id % 32);
                }
            }
        } else if (what == 0x73637073) {  // "spcs": the events of a species
            int family = ReadValue();
            int genus = ReadValue();
            int species = ReadValue();
            for (int k = 0; k < g_scriptCount; k++) {
                classifier.Assign(g_scripts[k].m_classifier);
                if ((classifier.m_ids >> 8 & 0xff) == family && (classifier.m_ids & 0xff) == genus &&
                    (int)(classifier.m_codes >> 16) == species) {
                    int id = classifier.m_codes & 0xffff;
                    bits[id / 32] |= 1 << (id % 32);
                }
            }
        }
        int id = 0;
        for (int k = 0; k < 0x800; k++) {
            DWORD word = bits[k];
            DWORD mask = 1;
            for (int b = 0; b < 32; b++) {
                if ((word & mask) == mask) {
                    n = sprintf(m_field220, "%d ", id);
                    m_field220 += n;
                    m_field224 += n;
                }
                mask <<= 1;
                id++;
            }
        }
        *m_field220 = '|';
        m_field220++;
        m_field224++;
        return;
    }
    default:
        ReportSyntaxError("'dde:' command");
        return;
    }

    // "getb": the answer to a second token
    DWORD what = *(DWORD*)m_field10;
    m_field10 = (char*)m_field10 + 5;
    char* out;
    switch (what) {
    case 0x626f766c: {  // "lvob": the objects of a classifier in the rooms whose m_value54c is set ("x|y|&|" each)
        int family = ReadValue();
        int genus = ReadValue();
        int species = ReadValue();
        CClassifier wanted((BYTE)family, (BYTE)genus, species, 0);
        m_field224 = 0;
        *m_field220 = 0;
        CString text;
        typedef CObjectMap::CAssoc Assoc;
        Assoc* pos = (Assoc*)-(int)(g_objects.m_nCount != 0);
        while (pos != NULL) {
            Object* object;
            do {
                Assoc* assoc = pos;
                UINT bucket;
                if (pos == (Assoc*)-1) {
                    bucket = 0;
                    if (g_objects.m_nHashTableSize != 0) {
                        Assoc** slot = g_objects.m_pHashTable;
                        do {
                            assoc = *slot;
                            if (assoc != NULL) break;
                            bucket++;
                            slot++;
                        } while (bucket < g_objects.m_nHashTableSize);
                    }
                }
                pos = assoc->pNext;
                if (pos == NULL) {
                    bucket = assoc->nHashValue + 1;
                    if (bucket < g_objects.m_nHashTableSize) {
                        Assoc** slot = g_objects.m_pHashTable + bucket;
                        do {
                            pos = *slot;
                            if (pos != NULL) break;
                            bucket++;
                            slot++;
                        } while (bucket < g_objects.m_nHashTableSize);
                    }
                }
                object = assoc->value;
                if (object == NULL) goto done;
            } while (object->m_killed != 0 && pos != NULL);
            if (object->m_killed != 0) break;
            if (object->GetClassifier().Match(wanted, TRUE, TRUE, TRUE, FALSE) && object != g_pointer) {
                if (object->m_value1ec == NULL && object->m_value14 != 3) {
                    object->UpdateLimits();
                }
                if (object->m_value1ec != NULL && object->m_value1ec->IsValue54cSet()) {
                    int y = object->GetCentre().y;
                    int x = object->GetCentre().x;
                    text.Format("%d|%d|&|", x, y);
                    strcat(m_field220, text);
                }
            }
        }
    done:
        m_field224 = strlen(m_field220) + 1;
        return;
    }
    case 0x61746164:  // "data": the creature's record
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        m_field224 = creature->m_register.WriteRecord(m_field220) + 1;
        return;
    case 0x63667373: {  // "ssfc": the floor points of a room
        CRoom* room = (CRoom*)g_map->m_slots[ReadValue()];
        out = m_field220;
        if (room == NULL) {
            sprintf(buffer, "0|");
            strncpy(out, buffer, strlen(buffer));
        } else {
            int count = room->GetPointCount();
            sprintf(buffer, "%d|", count);
            strncpy(out, buffer, strlen(buffer));
            out += strlen(buffer);
            for (int k = 0; k < count; k++) {
                CPoint* point = room->GetPoint(&k);
                sprintf(buffer, "%d|%d|", point->x, point->y);
                strncpy(out, buffer, strlen(buffer));
                out += strlen(buffer);
            }
        }
        m_field224 = strlen(m_field220) + 1;
        return;
    }
    case 0x636f6962: {  // "bioc": the 256 chemical concentrations
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        out = m_field220;
        if (m_field20c->m_kind != 4) {
            return;
        }
        for (int k = 0; k < 256; k++) {
            sprintf(buffer, "%d|", creature->m_biochemistry->m_chemicals[k].concentration);
            strncpy(out, buffer, strlen(buffer));
            out += strlen(buffer);
        }
        m_field224 = strlen(m_field220) + 1;
        return;
    }
    case 0x6476766f:  // "ovvd": the status of every creature of g_creatureList, '&' separated
        m_field224 = 0;
        *m_field220 = 0;
        for (int k = 0; k < g_creatureList.GetSize(); k++) {
            if (m_field224 != 0) {
                strcat(m_field220, "&");
                m_field224++;
            }
            m_field224 += ((Creature*)g_creatureList[k])->AppendStatus(m_field220);
        }
        m_field224 = strlen(m_field220) + 1;
        return;
    case 0x6d697463: {  // "ctim": the creature's age as minutes:seconds
        int seconds = creature->m_value1a94 / 600;
        n = wsprintfA(m_field220, "%02d:%02d|", seconds / 60, seconds % 60);
        m_field220 += n;
        m_field224 += n;
        return;
    }
    case 0x6d616e63:  // "cnam": the creature's name
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        strcpy(buffer, creature->m_register.m_name);
        n = wsprintfA(m_field220, "%s|", buffer);
        m_field224 += n;
        m_field220 += n;
        return;
    case 0x6b6e6f6d:  // "monk": the moniker
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        n = wsprintfA(m_field220, "%lx|", creature->m_value218);
        m_field220 += n;
        m_field224 += n;
        return;
    case 0x6e67726f: {  // "orgn": the organ count and every organ (the brain first)
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        if (m_field20c->m_kind != 4) {
            return;
        }
        CBiochemistry* biochemistry = creature->m_biochemistry;
        n = sprintf(m_field220, "%d|", biochemistry->m_organCount + 1);
        m_field220 += n;
        m_field224 += n;
        COrgan* organ = creature->m_brain;
        n = sprintf(m_field220, "%d|%d|%d|%d|%d|%.6f|%.6f|%.6f|%d|%d|%d|%d|%d|%d|%d|%d|", organ->m_type, organ->m_clockRate,
                    organ->m_clock, organ->m_ticks, organ->m_lifeForce, (double)organ->m_initialLifeForce,
                    (double)organ->m_shortTermLifeForce, (double)organ->m_longTermLifeForce, organ->m_damageRate,
                    organ->m_repairRate, organ->m_injury, organ->m_energyCost, organ->m_atpDamage, organ->m_receptorCount,
                    organ->m_emitterCount, organ->m_reactionCount);
        m_field220 += n;
        m_field224 += n;
        for (int k = 0; k < biochemistry->m_organCount; k++) {
            organ = biochemistry->m_organs[k];
            n = sprintf(m_field220, "%d|%d|%d|%d|%d|%.6f|%.6f|%.6f|%d|%d|%d|%d|%d|%d|%d|%d|", organ->m_type,
                        organ->m_clockRate, organ->m_clock, organ->m_ticks, organ->m_lifeForce,
                        (double)organ->m_initialLifeForce, (double)organ->m_shortTermLifeForce,
                        (double)organ->m_longTermLifeForce, organ->m_damageRate, organ->m_repairRate, organ->m_injury,
                        organ->m_energyCost, organ->m_atpDamage, organ->m_receptorCount, organ->m_emitterCount,
                        organ->m_reactionCount);
            m_field224 += n;
            m_field220 += n;
        }
        return;
    }
    case 0x72746d65: {  // "emtr": an organ's emitters (organ 0 the brain)
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        UINT index = ReadValue();
        if (m_field20c->m_kind != 4) {
            return;
        }
        COrgan* organ = index == 0 ? creature->m_brain : creature->m_biochemistry->m_organs[index];
        if (organ == NULL) {
            return;
        }
        n = sprintf(m_field220, "%d|", organ->m_emitterCount);
        m_field220 += n;
        m_field224 += n;
        for (int k = 0; k < organ->m_emitterCount; k++) {
            Emitter* emitter = &organ->m_emitters[k];
            n = sprintf(m_field220, "%d|%d|%d|%d|%d|%d|%d|%d|%d|", emitter->organ, emitter->tissue, emitter->locus,
                        emitter->chemical, emitter->threshold, emitter->rate, emitter->gain, emitter->flags,
                        *emitter->locusAddress);
            m_field220 += n;
            m_field224 += n;
        }
        return;
    }
    case 0x6e746372: {  // "rctn": an organ's reactions
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        UINT index = ReadValue();
        if (m_field20c->m_kind != 4) {
            return;
        }
        COrgan* organ = index == 0 ? creature->m_brain : creature->m_biochemistry->m_organs[index];
        if (organ == NULL) {
            return;
        }
        n = sprintf(m_field220, "%d|", organ->m_reactionCount);
        m_field220 += n;
        m_field224 += n;
        for (int k = 0; k < organ->m_reactionCount; k++) {
            Reaction* reaction = &organ->m_reactions[k];
            n = sprintf(m_field220, "%d|%d|%d|%d|%d|%d|%d|%d|%d|", reaction->reactant1Amount, reaction->reactant1,
                        reaction->reactant2Amount, reaction->reactant2, reaction->rate, reaction->product1Amount,
                        reaction->product1, reaction->product2Amount, reaction->product2);
            m_field220 += n;
            m_field224 += n;
        }
        return;
    }
    case 0x72706372: {  // "rcpr": an organ's receptors
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        UINT index = ReadValue();
        if (m_field20c->m_kind != 4) {
            return;
        }
        COrgan* organ = index == 0 ? creature->m_brain : creature->m_biochemistry->m_organs[index];
        if (organ == NULL) {
            return;
        }
        n = sprintf(m_field220, "%d|", organ->m_receptorCount);
        m_field220 += n;
        m_field224 += n;
        for (int g = 0; g < organ->m_receptorGroupCount; g++) {
            int count = organ->m_receptorGroups[g].GetSize();
            for (int k = 0; k < count; k++) {
                CReceptor* receptor = organ->m_receptorGroups[g][k];
                // ORIGINAL BUG: the fifth field is a literal "d|" (the % is missing), so settings[4] lands in the next
                // field, every later value shifts one place and the locus value is never written.
                n = sprintf(m_field220, "%d|%d|%d|%d|d|%d|%d|%d|", receptor->m_settings[0], receptor->m_settings[1],
                            receptor->m_settings[2], receptor->m_settings[3], receptor->m_settings[4],
                            receptor->m_settings[6], receptor->m_settings[7], *receptor->m_locusAddress);
                m_field220 += n;
                m_field224 += n;
            }
        }
        return;
    }
    case 0x726c6c61: {  // "allr": one property of every room slot (0 for an empty slot)
        int property = ReadValue();
        out = m_field220;
        for (int k = 0; k < 300; k++) {
            CRoom* room = (CRoom*)g_map->m_slots[k];
            int value = 0;
            if (room != NULL) {
                POINT point;
                switch (property) {
                case 0: value = room->GetRect()->left; break;
                case 1: value = room->GetRect()->top; break;
                case 2: value = room->GetRect()->right; break;
                case 3: value = room->GetRect()->bottom; break;
                case 4: value = *room->GetType(); break;
                case 5: value = *room->GetValue70(); break;
                case 6: value = *room->GetValue71(); break;
                case 7: value = *room->GetValue72(); break;
                case 8: value = *room->GetValue74(); break;
                case 9: value = *room->GetValue7d(); break;
                case 10: room->GetPoint80(&point); value = point.x; break;
                case 11: room->GetPoint80(&point); value = point.y; break;
                case 12: value = *room->GetValue8d(); break;
                case 13: value = *room->GetValue95(); break;
                case 14: value = *room->GetValue78(); break;
                case 15: value = *room->GetValue88(); break;
                case 16: value = *room->GetValue90(); break;
                case 17: value = *room->GetValue95(); break;
                }
            }
            sprintf(buffer, "%d|", value);
            strncpy(out, buffer, strlen(buffer));
            out += strlen(buffer);
        }
        m_field224 = strlen(m_field220) + 1;
        return;
    }
    case 0x74637272: {  // "rrct": the room count, then each room "id|top|left|bottom|right|set|&|"
        m_field224 = 0;
        *m_field220 = 0;
        int found = 0;
        int count = g_map->m_count;
        CString text;
        text.Format("%d|", count);
        strcat(m_field220, text.GetBuffer(1));
        for (int k = 0; k < 300; k++) {
            CRoom* room = (CRoom*)g_map->m_slots[k];
            if (room != NULL) {
                found++;
                RECT* rect = room->GetRect();
                text.Format("%d|%d|%d|%d|%d|%d|&|", room->m_id, rect->top, rect->left, rect->bottom, rect->right,
                            room->IsValue54cSet());
                strcat(m_field220, text.GetBuffer(1));
            }
            if (found > count) break;
        }
        m_field224 = strlen(m_field220) + 1;
        return;
    }
    case 0x7677656e: {  // "newv": the rooms whose m_value54c advances from 1 to 2
        m_field224 = 0;
        *m_field220 = 0;
        int count = g_map->m_count;
        CString text;
        int found = 0;
        for (int k = 0; k < 300; k++) {
            CRoom* room = (CRoom*)g_map->m_slots[k];
            if (room != NULL) {
                found++;
                if (room->AdvanceValue54c()) {
                    text.Format("%d|", room->m_id);
                    strcat(m_field220, text.GetBuffer(1));
                    text.ReleaseBuffer();
                }
            }
            if (found > count) break;
        }
        m_field224 = strlen(m_field220) + 1;
        return;
    }
    case 0x79747072: {  // "rpty": a room's properties
        CRoom* room = (CRoom*)g_map->m_slots[ReadValue()];
        POINT y;
        POINT x;
        room->GetPoint80(&y);
        room->GetPoint80(&x);
        sprintf(m_field220, "%d|%d|%d|%d|%d|%d|%d|%d|", *room->GetValue74(), *room->GetValue7d(), x.x, y.y,
                *room->GetValue8d(), *room->GetValue95(), *room->GetValue71(), *room->GetValue72());
        m_field224 = strlen(m_field220) + 1;
        return;
    }
    }
}

// 0x00429de0
// (class 254) runs the macro: instructions (four characters and a separator) are executed from the cursor until one yields
// (the next instruction waits for the next tick unless the instruction asked to continue or an "inst" block is open:
// m_field08's high word; its low word set means "retry this instruction"), m_field234 is set (Stop), or 100000
// instructions ran (message 0xf7 with the owner's category and the script, then Stop). Loops keep frames on the m_cursor
// stack in m_gap18: loop / untl / ever (the start offset), reps / repe (offset, count), enum / esee / etch / next
// (offset, position, family, genus, species, kind 0 / 1 / 2), escn / nscn (offset, index, family, genus, species), gsub /
// retn (the return offset). A thrown exception is reported (ReportException). An unknown instruction is a syntax error
// ("Instruction") that aborts the macro (m_field238)
void Macro::Execute()
{
    CClassifier classifier;
    try {
        char*& cursor = reinterpret_cast<char*&>(m_field10);
        DWORD*& stack = reinterpret_cast<DWORD*&>(m_cursor);
        char* base = (char*)m_buffer;
        Object* target = NULL;
        Object* object;
        CRoom* room;
        int count = 0;
        for (;;) {
            char* command = cursor;
            int go = 0;
            target = (Object*)m_field20c;
            DWORD token = *(DWORD*)cursor;
            cursor += 5;
            switch ((int)token) {
            // ---- the script's flow --------------------------------------------------------------------------------------
            case 0x66696f64: {  // "doif" a op b: false -> after the matching else / endi
                int a = ReadValue();
                short op = *(short*)cursor;
                cursor += 3;
                int b = ReadValue();
                BOOL holds;
                switch (op) {
                case 0x7165: holds = a == b; break;              // "eq"
                case 0x656e: holds = a != b; break;              // "ne"
                case 0x7467: holds = a > b; break;               // "gt"
                case 0x746c: holds = a < b; break;               // "lt"
                case 0x6567: holds = a >= b; break;              // "ge"
                case 0x656c: holds = a <= b; break;              // "le"
                case 0x7462: holds = (a & b) != 0; break;        // "bt"
                case 0x6662: holds = (a & b) == 0; break;        // "bf"
                default: holds = FALSE; break;
                }
                if (holds) goto cont;
                int depth = 1;
                do {
                    DWORD next;
                    while ((next = *(DWORD*)cursor) != 0x69646e65 && next != 0x65736c65 && next != 0x66696f64) cursor++;
                    if (next == 0x66696f64) {
                        depth++;
                    } else if (next == 0x69646e65 || (depth == 1 && next == 0x65736c65)) {
                        depth--;
                    }
                    cursor += 5;
                } while (depth > 0);
                go++;
                goto stay;
            }
            case 0x65736c65: {  // "else": after the matching endi
                int depth = 1;
                do {
                    DWORD next;
                    while ((next = *(DWORD*)cursor) != 0x69646e65 && next != 0x66696f64) cursor++;
                    if (next == 0x66696f64) {
                        depth++;
                    } else if (next == 0x69646e65) {
                        depth--;
                    }
                    cursor += 5;
                } while (depth > 0);
                go = 1;
                goto tail;
            }
            case 0x69646e65:  // "endi"
                go = 1;
                goto tail;
            case 0x706f6f6c:  // "loop"
                *stack = cursor - base;
                go = 1;
                stack++;
                goto tail;
            case 0x6c746e75: {  // "untl" a op b: true -> the loop ends; false -> back to its start
                int a = ReadValue();
                short op = *(short*)cursor;
                cursor += 3;
                int b = ReadValue();
                BOOL holds;
                switch (op) {
                case 0x7165: holds = a == b; break;
                case 0x656e: holds = a != b; break;
                case 0x7467: holds = a > b; break;
                case 0x746c: holds = a < b; break;
                case 0x6567: holds = a >= b; break;
                case 0x656c: holds = a <= b; break;
                case 0x7462: holds = (a & b) != 0; break;
                case 0x6662: holds = (a & b) == 0; break;
                default: holds = FALSE; break;
                }
                if (holds) {
                    stack--;
                    goto cont;
                }
                stack--;
                cursor = base + *stack;
                *stack = cursor - base;
                stack++;
                goto cont;
            }
            case 0x72657665:  // "ever": back to the loop's start
                stack--;
                cursor = base + *stack;
                *stack = cursor - base;
                go = 1;
                stack++;
                goto tail;
            case 0x73706572: {  // "reps" n
                int n = ReadValue();
                *stack = cursor - base;
                stack++;
                *stack = n;
                stack++;
                goto cont;
            }
            case 0x65706572: {  // "repe"
                stack--;
                int n = *stack - 1;
                if (n < 1) {
                    go = 1;
                    stack--;
                } else {
                    stack--;
                    go = 1;
                    cursor = base + *stack;
                    *stack = cursor - base;
                    stack++;
                    *stack = n;
                    stack++;
                }
                goto tail;
            }
            case 0x62757367: {  // "gsub" name: the return offset pushed, then the "subr name" found (the last one cached)
                *stack = command + 10 - base;
                stack++;
                DWORD name = *(DWORD*)cursor;
                cursor += 5;
                if (m_field214 == name) {
                    cursor = (char*)(UINT_PTR)m_field218;
                    go = 1;
                } else {
                    cursor = base;
                    DWORD found;
                    do {
                        char* at;
                        do {
                            at = cursor;
                            cursor = at + 1;
                        } while (*(DWORD*)at != 0x72627573);
                        cursor = at + 5;
                        found = *(DWORD*)(at + 5);
                        cursor = at + 10;
                    } while (found != name);
                    m_field218 = (DWORD)(UINT_PTR)cursor;
                    m_field214 = name;
                    go = 1;
                }
                goto tail;
            }
            case 0x6e746572:  // "retn"
                go = 1;
                stack--;
                cursor = base + *stack;
                goto tail;
            case 0x706f7473:  // "stop"
            case 0x6d646e65:  // "endm"
            case 0x72627573:  // "subr"
                cursor = command;
                Unlink();
                return;
            case 0x74736e69:  // "inst"
                m_field08 += 0x10000;
                goto tail;
            case 0x776f6c73:  // "slow"
                if ((m_field08 & 0xffff0000) != 0 && m_field23c == 0) {
                    m_field08 -= 0x10000;
                }
                goto tail;
            case 0x74696177:  // "wait" n: n ticks
                if (m_field21c == 0) {
                    m_field21c = ReadValue();
                    cursor = command + 5;
                }
                m_field21c--;
                cursor -= 5;
                if (m_field21c == 0) {
                    cursor += 5;
                    ReadValue();
                }
                goto stay;
            case 0x6b636f6c:  // "lock"
                m_field228 = 0;
                goto tail;
            case 0x6b6c6e75:  // "unlk"
                m_field228 = 1;
                goto tail;
            // ---- enumerations ----------------------------------------------------------------------------------------
            case 0x6d756e65:    // "enum" f g s: the objects of a classifier
            case 0x65657365:    // "esee" f g s: ... that m_target can see
            case 0x68637465: {  // "etch" f g s: ... that m_target touches
                int kind = token == 0x6d756e65 ? 0 : token == 0x65657365 ? 1 : 2;
                if (kind != 0 && m_target == NULL) {
                    m_field234 = 1;
                    goto stop;
                }
                int family = ReadValue();
                int genus = ReadValue();
                int species = ReadValue();
                CClassifier wanted((BYTE)family, (BYTE)genus, species, 0);
                POSITION pos = (POSITION)-(int)(g_objects.m_nCount != 0);
                BOOL found = FALSE;
                for (;;) {
                    if (pos == NULL) break;
                    DWORD key;
                    do {
                        g_objects.GetNextAssoc(pos, key, object);
                        if (object == NULL) goto none;
                    } while (object->m_killed != 0 && pos != NULL);
                    if (object->m_killed != 0) break;
                    BOOL match = object->GetClassifier().Match(wanted, TRUE, TRUE, TRUE, FALSE);
                    if (kind == 1) {
                        match = match && ((Object*)m_target)->CanSee(object, -1);
                    } else if (kind == 2) {
                        BOOL touching = ((Object*)m_target)->Overlaps(object);  // asked for every object (sic)
                        match = match && touching;
                    }
                    if (match && object != g_pointer) {
                        found = TRUE;
                        break;
                    }
                }
                if (found) {
                    m_field20c = (MacroTarget*)object;
                    stack[0] = cursor - base;
                    stack[1] = (DWORD)(UINT_PTR)pos;
                    stack[2] = family;
                    stack[3] = genus;
                    stack[4] = species;
                    stack[5] = kind;
                    stack += 6;
                    go++;
                    m_field08 += 0x10000;
                    m_field23c++;
                    if (m_field234 != 0) {
                        Stop();
                    }
                    goto tail;
                }
            none:
                while (*(DWORD*)cursor != 0x7478656e) cursor++;
                cursor += 5;
                goto tail;
            }
            case 0x7478656e: {  // "next": the next object of the enumeration
                stack -= 6;
                DWORD kind = stack[5];
                int species = stack[4];
                int genus = stack[3];
                int family = stack[2];
                POSITION pos = (POSITION)(UINT_PTR)stack[1];
                int offset = stack[0];
                CClassifier wanted((BYTE)family, (BYTE)genus, species, 0);
                BOOL live;
                for (;;) {
                    if (pos == NULL) goto ended;
                    DWORD key;
                    do {
                        g_objects.GetNextAssoc(pos, key, object);
                        if (object == NULL) goto ended;
                        live = TRUE;
                        if (object->m_killed == 0) goto check;
                    } while (pos != NULL);
                    live = object->m_killed == 0;
                check:
                    if (!live) goto ended;
                    BOOL test = FALSE;
                    if (kind == 0) {
                        test = 1;
                    } else if (kind == 1) {
                        if (m_target == NULL) {
                            m_field234 = 1;
                            Stop();
                        } else {
                            test = ((Object*)m_target)->CanSee(object, -1);
                        }
                    } else if (kind == 2) {
                        if (m_target == NULL) {
                            m_field234 = 1;
                            Stop();
                        } else {
                            test = ((Object*)m_target)->Overlaps(object);
                        }
                    }
                    if (object->GetClassifier().Match(wanted, TRUE, TRUE, TRUE, FALSE) && object != g_pointer && test != 0) {
                        break;
                    }
                }
                cursor = base + offset;
                m_field20c = (MacroTarget*)object;
                stack[0] = cursor - base;
                stack[1] = (DWORD)(UINT_PTR)pos;
                stack[2] = family;
                stack[3] = genus;
                stack[4] = species;
                stack[5] = kind;
                go++;
                stack += 6;
                goto tail;
            ended:
                m_field20c = m_target;
                m_field23c--;
                if ((m_field08 & 0xffff0000) != 0 && m_field23c == 0) {
                    m_field08 -= 0x10000;
                }
                goto tail;
            }
            case 0x6e637365: {  // "escn" f g s: the g_handleObjects objects of a classifier
                int family = ReadValue();
                int genus = ReadValue();
                int species = ReadValue();
                CClassifier wanted((BYTE)family, (BYTE)genus, species, 0);
                for (int k = 0; k < g_handleObjects.GetSize(); k++) {
                    if (((Object*)g_handleObjects[k])->GetClassifier().Match(wanted, TRUE, TRUE, TRUE, FALSE)) {
                        m_field20c = (MacroTarget*)g_handleObjects[k];
                        stack[0] = cursor - base;
                        stack[1] = k;
                        stack[2] = family;
                        stack[3] = genus;
                        stack[4] = species;
                        stack += 5;
                        go++;
                        if (m_field234 != 0) {
                            Stop();
                        }
                        goto tail;
                    }
                }
                while (*(DWORD*)cursor != 0x6e63736e) cursor++;
                cursor += 5;
                goto tail;
            }
            case 0x6e63736e: {  // "nscn"
                stack -= 5;
                int species = stack[4];
                int genus = stack[3];
                int family = stack[2];
                int k = stack[1];
                int offset = stack[0];
                CClassifier wanted((BYTE)family, (BYTE)genus, species, 0);
                do {
                    k++;
                    if (k >= g_handleObjects.GetSize()) {
                        m_field20c = m_target;
                        goto tail;
                    }
                } while (!((Object*)g_handleObjects[k])->GetClassifier().Match(wanted, TRUE, TRUE, TRUE, FALSE));
                cursor = base + offset;
                m_field20c = (MacroTarget*)g_handleObjects[k];
                stack[0] = cursor - base;
                stack[1] = k;
                stack[2] = family;
                stack[3] = genus;
                stack[4] = species;
                go++;
                stack += 5;
                goto tail;
            }
            case 0x72617472:    // "rtar" f g s: a random object of a classifier
            case 0x72617473: {  // "star" f g s: ... that m_target can see
                if (token == 0x72617473 && m_target == NULL) {
                    m_field234 = 1;
                    goto stop;
                }
                int family = ReadValue();
                int genus = ReadValue();
                int species = ReadValue();
                CClassifier wanted((BYTE)family, (BYTE)genus, species, 0);
                Object** list = (Object**)operator new(g_objects.m_nCount * sizeof(Object*));
                int n = 0;
                typedef CObjectMap::CAssoc Assoc;
                Assoc* walk = (Assoc*)-(int)(g_objects.m_nCount != 0);
                while (walk != NULL) {
                    do {
                        Assoc* assoc = walk;
                        if (walk == (Assoc*)-1) {
                            for (UINT b = 0; b < g_objects.m_nHashTableSize && (assoc = g_objects.m_pHashTable[b]) == NULL; b++) {
                            }
                        }
                        walk = assoc->pNext;
                        if (walk == NULL) {
                            for (UINT b = assoc->nHashValue + 1; b < g_objects.m_nHashTableSize; b++) {
                                if ((walk = g_objects.m_pHashTable[b]) != NULL) break;
                            }
                        }
                        object = assoc->value;
                        if (object == NULL) goto listed;
                    } while (object->m_killed != 0 && walk != NULL);
                    if (object->m_killed != 0) break;
                    if (object->GetClassifier().Match(wanted, TRUE, TRUE, TRUE, FALSE) &&
                        (token != 0x72617473 || ((Object*)m_target)->CanSee(object, -1))) {
                        list[n] = object;
                        n++;
                    }
                }
            listed:
                if (n == 0) {
                    m_field20c = NULL;
                    operator delete(list);
                    go++;
                    goto tail;
                }
                m_field20c = (MacroTarget*)list[RandomRange(n)];
                operator delete(list);
                go++;
                if (m_field234 != 0) {
                    Stop();
                }
                goto tail;
            }
            // ---- values ---------------------------------------------------------------------------------------------
            case 0x76746573: {  // "setv" name a
                DWORD name = *(DWORD*)cursor;
                cursor = command + 10;
                SetValue(name, ReadValue());
                goto cont;
            }
            case 0x76646461: {  // "addv"
                DWORD name = *(DWORD*)cursor;
                int a = ReadValue();
                int b = ReadValue();
                SetValue(name, b + a);
                goto cont;
            }
            case 0x76627573: {  // "subv"
                DWORD name = *(DWORD*)cursor;
                int a = ReadValue();
                int b = ReadValue();
                SetValue(name, a - b);
                goto cont;
            }
            case 0x766c756d: {  // "mulv"
                DWORD name = *(DWORD*)cursor;
                int a = ReadValue();
                int b = ReadValue();
                SetValue(name, b * a);
                goto cont;
            }
            case 0x76766964: {  // "divv"
                DWORD name = *(DWORD*)cursor;
                int a = ReadValue();
                int b = ReadValue();
                SetValue(name, a / b);
                goto cont;
            }
            case 0x76646f6d: {  // "modv"
                DWORD name = *(DWORD*)cursor;
                int a = ReadValue();
                int b = ReadValue();
                SetValue(name, a % b);
                goto cont;
            }
            case 0x76646e61: {  // "andv"
                DWORD name = *(DWORD*)cursor;
                int a = ReadValue();
                int b = ReadValue();
                SetValue(name, b & a);
                goto cont;
            }
            case 0x7672726f: {  // "orrv"
                DWORD name = *(DWORD*)cursor;
                int a = ReadValue();
                int b = ReadValue();
                SetValue(name, b | a);
                goto cont;
            }
            case 0x7667656e: {  // "negv"
                DWORD name = *(DWORD*)cursor;
                SetValue(name, -(int)ReadValue());
                goto cont;
            }
            case 0x76646e72: {  // "rndv" name a b: a .. b
                DWORD name = *(DWORD*)cursor;
                cursor = command + 10;
                int low = ReadValue();
                int high = ReadValue();
                SetValue(name, low + RandomRange(high + 1 - low));
                goto cont;
            }
            case 0x67726174: {  // "targ" handle
                UINT handle = ReadValue();
                if (handle != 0) {
                    m_field20c = (MacroTarget*)FindByHandle(handle);
                }
                goto cont;
            }
            case 0x74726170:  // "part" n
                m_field210 = ReadValue();
                goto cont;
            // ---- the target and the world ------------------------------------------------------------------------------
            case 0x6b636974:  // "tick" n
                if (target == NULL) { m_field234 = 1; goto stop; }
                target->m_value1dc = ReadValue();
                target->m_value1d8 = target->m_value1dc;
                goto cont;
            case 0x67697274: {  // "trig" lobe cell state
                if (target == NULL) { m_field234 = 1; goto stop; }
                int lobe = ReadValue();
                int cell = ReadValue();
                int state = ReadValue();
                ((Creature*)target)->m_brain->SetState(lobe, cell, (BYTE)state);
                goto cont;
            }
            case 0x65726966: {  // "fire" x y value
                if (target == NULL) { m_field234 = 1; goto stop; }
                int x = ReadValue();
                int y = ReadValue();
                int value = ReadValue();
                ((Creature*)target)->m_brain->SetCellAt(x, y, value);
                goto cont;
            }
            case 0x65736f70: {  // "pose" n: retried until Slotc8 accepts
                if (target == NULL) { m_field234 = 1; goto stop; }
                int pose = ReadValue();
                if (target->Slotc8(pose, m_field210) == 0) {
                    if (m_field23c == 0) {
                        m_field08 |= 0xffff;
                        cursor = command;
                    }
                } else {
                    m_field08 &= 0xffff0000;
                }
                goto stay;
            }
            case 0x7265766f:  // "over": retried until Slotc4 says the animation is over
                if (target == NULL) { m_field234 = 1; goto stop; }
                if (target->Slotc4(m_field210) == 0) {
                    if (m_field23c == 0) {
                        m_field08 |= 0xffff;
                        cursor -= 5;
                    }
                } else {
                    m_field08 &= 0xffff0000;
                }
                goto tail;
            case 0x65736162: {  // "base" n
                if (target == NULL) { m_field234 = 1; goto stop; }
                int value = ReadValue();
                target->Slotd4(value, m_field210);
                goto cont;
            }
            case 0x6d696e61:  // "anim" [...]
                if (target == NULL) { m_field234 = 1; goto stop; }
                cursor = (char*)target->Slotc0(cursor, m_field210);
                goto tail;
            case 0x646c7270:  // "prld" [...]
                if (target == NULL) { m_field234 = 1; goto stop; }
                cursor = (char*)target->Slotd0(cursor, m_field210);
                go = 1;
                goto tail;
            case 0x6574616d:  // "mate"
                if (target == NULL) { m_field234 = 1; goto stop; }
                if (m_field20c->m_kind == 4) {
                    ((Creature*)target)->Mate();
                }
                go = 1;
                goto tail;
            case 0x66646e73: {  // "sndf" fore / on__ / off_ / cons
                DWORD what = *(DWORD*)cursor;
                cursor = command + 10;
                switch (what) {
                case 0x65726f66: ((SFCView*)g_mainView)->PauseSounds(); break;
                case 0x5f5f6e6f: ((SFCView*)g_mainView)->EnableSounds(); break;
                case 0x5f66666f: ((SFCView*)g_mainView)->DisableSounds(); break;
                case 0x736e6f63: ((SFCView*)g_mainView)->ResumeSounds(); break;
                }
                go = 1;
                goto tail;
            }
            case 0x67736d6b: {  // "kmsg" i b v
                if (target == NULL) { m_field234 = 1; goto stop; }
                int i = ReadValue();
                int b = ReadValue();
                int v = ReadValue();
                ((CompoundObject*)target)->m_functionMessage[i] = v;
                ((CompoundObject*)target)->m_functionFlags[i] = (BYTE)b;
                goto stay;
            }
            case 0x6773656d: {  // "mesg" writ / wrt+ / shou / sign / tact
                if (m_target == NULL) { m_field234 = 1; goto stop; }
                DWORD what = *(DWORD*)cursor;
                cursor = command + 10;
                if (what == 0x74697277) {  // "writ" handle message
                    UINT handle = ReadValue();
                    int message = ReadValue();
                    PostObjectMessage((Object*)m_target, (Object*)FindByHandle(handle), message, 0, 0, 0);
                } else if (what == 0x2b747277) {  // "wrt+" handle message p1 p2 delay
                    UINT handle = ReadValue();
                    int message = ReadValue();
                    int p1 = ReadValue();
                    int p2 = ReadValue();
                    int delay = ReadValue();
                    PostObjectMessage((Object*)m_target, (Object*)FindByHandle(handle), message, p1, p2, delay);
                } else if (what == 0x756f6873) {  // "shou"
                    PostToCreaturesInSight((Object*)m_target, ReadValue(), 0, 0, 0);
                } else if (what == 0x6e676973) {  // "sign"
                    PostToCreaturesInView((Object*)m_target, ReadValue(), 0, 0, 0);
                } else if (what == 0x74636174) {  // "tact"
                    PostToCreaturesTouching((Object*)m_target, ReadValue(), 0, 0, 0);
                }
                goto cont;
            }
            case 0x67756264: {  // "dbug" v
                char text[32];
                wsprintfA(text, "Debug: %d", ReadValue());
                m_field08 += 0x10000;
                goto stay;
            }
            case 0x76676264: {  // "dbgv" v
                char text[32];
                wsprintfA(text, "Debug Value: %d", ReadValue());
                goto stay;
            }
            case 0x6d676264: {  // "dbgm" [...]
                char text[500];
                ReadBracketed(text);
                goto cont;
            }
            case 0x6c646e73:  // "sndl" sound: looping
                if (target == NULL) { m_field234 = 1; goto stop; }
                target->StartSound(*(DWORD*)(command + 5), TRUE);
                cursor = command + 10;
                go = 1;
                goto tail;
            case 0x63646e73:  // "sndc" sound
                if (target == NULL) { m_field234 = 1; goto stop; }
                target->StartSound(*(DWORD*)(command + 5), FALSE);
                cursor = command + 10;
                go = 1;
                goto tail;
            case 0x65646e73:  // "snde" sound
                if (target == NULL) { m_field234 = 1; goto stop; }
                target->PlaySound(*(DWORD*)(command + 5), 0);
                cursor = command + 10;
                go = 1;
                goto tail;
            case 0x71646e73: {  // "sndq" sound delay
                if (target == NULL) { m_field234 = 1; goto stop; }
                DWORD sound = *(DWORD*)(command + 5);
                cursor = command + 10;
                target->PlaySound(sound, ReadValue());
                goto cont;
            }
            case 0x76646e73: {  // "sndv" [name]
                if (target == NULL) { m_field234 = 1; goto stop; }
                char text[32];
                ReadBracketed(text);
                DWORD sound = 0;
                for (int k = 3; k >= 0; k--) {
                    sound = sound * 0x100 + text[k];
                }
                target->PlaySound(sound, 0);
                go++;
                goto tail;
            }
            case 0x63707473:  // "stpc"
                if (target == NULL) { m_field234 = 1; goto stop; }
                target->StopSound(0);
                go = 1;
                goto tail;
            case 0x65646166:  // "fade"
                if (target == NULL) { m_field234 = 1; goto stop; }
                target->StopSound(1);
                go = 1;
                goto tail;
            case 0x73646c70:  // "plds" sound
                if (target == NULL) { m_field234 = 1; goto stop; }
                if (target->GetAudibility() != 0) {
                    DWORD sound = *(DWORD*)cursor;
                    cursor += 5;
                    g_objectSounds->Preload(sound);
                }
                go = 1;
                goto tail;
            case 0x6b6c6177:  // "walk"
                if (target == NULL) { m_field234 = 1; goto stop; }
                ((Creature*)target)->ChooseGait();
                goto tail;
            case 0x72707061:  // "appr": the creature walks, then waits in "APPR"
                if (target == NULL) { m_field234 = 1; goto stop; }
                ((Creature*)target)->ChooseGait();
                cursor -= 5;
                *(DWORD*)cursor = 0x52505041;
                goto tail;
            case 0x52505041:  // "APPR": until within 0x36 of the creature's target, then "appr" again
                if (target == NULL) { m_field234 = 1; goto stop; }
                if (WorldDeltaX(((Skeleton*)target)->m_x, ((Skeleton*)target)->m_carryX, TRUE) > 0x36) {
                    cursor -= 5;
                } else {
                    *(DWORD*)(cursor - 5) = 0x72707061;
                    ((Skeleton*)target)->m_gait[0] = 0;
                    ((Skeleton*)target)->m_gaitStep = ((Skeleton*)target)->m_gait;
                }
                goto tail;
            case 0x63756f74: {  // "touc": until the creature touches its target (-1: give up, the macro ends)
                if (target == NULL) { m_field234 = 1; goto stop; }
                int touching = ((Skeleton*)target)->Slotf4(FALSE);
                if (touching == 0) {
                    cursor -= 5;
                } else if (touching == -1) {
                    ((Creature*)target)->ClearDecision();
                    Unlink();
                    return;
                }
                goto tail;
            }
            case 0x6e696f70: {  // "poin": until the creature points at its target
                if (target == NULL) { m_field234 = 1; goto stop; }
                if (((Skeleton*)target)->Slotf4(TRUE) == 0) {
                    cursor -= 5;
                }
                goto tail;
            }
            case 0x6c6c696b: {  // "kill" handle
                UINT handle = ReadValue();
                if (m_field234 != 0) {
                    Stop();
                }
                object = (Object*)FindByHandle(handle);
                BOOL self = (Object*)m_target == object;
                if (object != NULL) {
                    if (object->m_value2c == g_pointer) {
                        ((PointerTool*)g_pointer)->PickUp(object);
                    }
                    if ((object->m_classifier.m_ids >> 8) == 4 && *(int*)(g_app + 200) == 0) {
                        ((Skeleton*)object)->m_recordHandle = TRUE;
                    }
                    if (object != g_pointer) {
                        object->Kill();
                    }
                }
                if (self) {
                    return;
                }
                goto tail;
            }
            case 0x6d6f6f72: {  // "room" slot left top right bottom type 70 71 72 74 7d 8d 95 78 88 90 98 568
                int slot = ReadValue();
                int left = ReadValue();
                int top = ReadValue();
                int right = ReadValue();
                int bottom = ReadValue();
                int type = ReadValue();
                int v70 = ReadValue();
                int v71 = ReadValue();
                int v72 = ReadValue();
                int v74 = ReadValue();
                int v7d = ReadValue();
                int v8d = ReadValue();
                int v95 = ReadValue();
                int v78 = ReadValue();
                int v88 = ReadValue();
                int v90 = ReadValue();
                int v98 = ReadValue();
                int v568 = ReadValue();
                room = (CRoom*)g_map->m_slots[slot];
                if (room == NULL) {
                    room = g_map->NewRoom(slot);
                }
                SetRect(room->GetRect(), left, top, right, bottom);
                *room->GetType() = type;
                *room->GetValue70() = (BYTE)v70;
                *room->GetValue71() = (BYTE)v71;
                *room->GetValue72() = (BYTE)v72;
                *room->GetValue74() = (BYTE)v74;
                *room->GetValue7d() = (BYTE)v7d;
                *room->GetValue8d() = (BYTE)v8d;
                *room->GetValue95() = (BYTE)v95;
                *room->GetValue78() = v78;
                *room->GetValue88() = v88;
                *room->GetValue90() = v90;
                *room->GetValue98() = v98;
                room->m_value568 = v568;
                g_map->ComputeLargestRoomArea();
                goto cont;
            }
            case 0x726c6564:  // "delr" slot
                g_map->DeleteRoom(ReadValue());
                g_map->ComputeLargestRoomArea();
                goto cont;
            case 0x6e6c6564: {  // "deln" slot side
                int slot = ReadValue();
                int side = ReadValue();
                if (g_map->m_slots[slot] != NULL) {
                    ((CRoom*)g_map->m_slots[slot])->ClearDoors(side);
                }
                goto cont;
            }
            case 0x63667373: {  // "ssfc" slot count x y ...
                int slot = ReadValue();
                int n = ReadValue();
                room = (CRoom*)g_map->m_slots[slot];
                if (room != NULL) {
                    room->ClearPoints();
                    for (int k = 0; k < n; k++) {
                        CPoint* point = room->GetPoint(&k);
                        point->x = ReadValue();
                        point->y = ReadValue();
                    }
                }
                go++;
                goto stay;
            }
            case 0x63736d72: {  // "rmsc" x y [name]
                int x = ReadValue();
                int y = ReadValue();
                room = g_map->RoomAt(x, y);
                if (room != NULL) {
                    ReadBracketed(room->m_name.GetBuffer(500));
                    room->m_name.ReleaseBuffer();
                }
                goto stay;
            }
            case 0x726c6372:  // "rclr"
                for (int k = 0; k < 300; k++) {
                    if (g_map->m_slots[k] != NULL) {
                        ((CRoom*)g_map->m_slots[k])->m_name.Empty();
                    }
                }
                goto tail;
            case 0x6f636574:  // "teco"
                g_map->SetRunning(!g_map->IsRunning());
                go = 1;
                goto tail;
            case 0x61657361:  // "asea": the next season
                g_map->m_day = (g_map->m_day - g_map->m_day % 4 + 4) % 16;
                ((SFCDoc*)g_doc)->UpdateSeasonPanes();
                goto cont;
            case 0x6d697473: {  // "stim" writ handle / shou / sign / tact, then 4 bytes and 4 chemical / amount pairs
                if (m_target == NULL) { m_field234 = 1; goto stop; }
                Stimulus stimulus;
                DWORD what = *(DWORD*)cursor;
                cursor += 5;
                UINT handle = 0;
                if (what == 0x74697277) {
                    handle = ReadValue();
                }
                stimulus.m_significance = (BYTE)ReadValue();
                stimulus.m_input = (BYTE)ReadValue();
                stimulus.m_intensity = (BYTE)ReadValue();
                stimulus.m_flags = (BYTE)ReadValue();
                for (int k = 0; k < 4; k++) {
                    stimulus.m_chemicals[k] = (BYTE)ReadValue();
                    stimulus.m_amounts[k] = (BYTE)ReadValue();
                }
                if (what == 0x74697277) {
                    object = (Object*)FindByHandle(handle);
                    if (object != NULL) {
                        stimulus.Send((Object*)m_target, (Creature*)object);
                        go++;
                    }
                } else if (what == 0x6e676973) {
                    stimulus.SendInView((Object*)m_target);
                    go++;
                } else if (what == 0x74636174) {
                    stimulus.SendTouching((Object*)m_target);
                    go++;
                } else if (what == 0x756f6873) {
                    stimulus.SendInSight((Object*)m_target);
                }
                go++;
                goto stay;
            }
            case 0x236d7473: {  // "stm#" writ handle s / shou s / sign s / tact s
                if (m_target == NULL) { m_field234 = 1; goto stop; }
                DWORD what = *(DWORD*)cursor;
                cursor = command + 10;
                if (what == 0x74697277) {
                    UINT handle = ReadValue();
                    int stimulus = ReadValue();
                    ApplyStimulus((Object*)m_target, (Object*)FindByHandle(handle), stimulus);
                } else if (what == 0x6e676973) {
                    ApplyStimulusInView((Object*)m_target, ReadValue());
                } else if (what == 0x74636174) {
                    ApplyStimulusTouching((Object*)m_target, ReadValue());
                } else if (what == 0x756f6873) {
                    ApplyStimulusInSight((Object*)m_target, ReadValue());
                }
                goto cont;
            }
            case 0x6d656863: {  // "chem" c amount
                if (target == NULL) { m_field234 = 1; goto stop; }
                int c = ReadValue();
                int amount = ReadValue();
                if (m_field20c->m_kind == 4 && c != 0) {
                    BYTE* level = &((Creature*)target)->m_biochemistry->m_chemicals[c].concentration;
                    int sum = (amount & 0xff) + *level;
                    if (sum > 0xff) sum = 0xff;
                    *level = (BYTE)sum;
                }
                goto cont;
            }
            case 0x726a6e69: {  // "injr" organ amount
                if (target == NULL) { m_field234 = 1; goto stop; }
                int organ = ReadValue();
                int amount = ReadValue();
                if (m_field20c->m_kind == 4) {
                    CBiochemistry* biochemistry = ((Creature*)target)->m_biochemistry;
                    if (organ < 0 || organ >= biochemistry->m_organCount) {
                        organ = RandomRange(biochemistry->m_organCount);
                    }
                    COrgan* injured = biochemistry->m_organs[organ];
                    injured->Injure((int)((double)(amount & 0xff) * injured->m_initialLifeForce * (1.0 / 255.0) * 0.1));
                }
                goto cont;
            }
            case 0x6d696c73:  // "slim"
                if (target == NULL) { m_field234 = 1; goto stop; }
                if (target->m_value14 != 1) {
                    target->m_value14 = 0;
                    target->UpdateLimits();
                }
                go = 1;
                goto tail;
            case 0x6f74766d: {  // "mvto" x y
                if (target == NULL) { m_field234 = 1; goto stop; }
                int x = ReadValue();
                int y = ReadValue();
                target->Slot78(x, y);
                goto stay;
            }
            case 0x7962766d: {  // "mvby" dx dy
                if (target == NULL) { m_field234 = 1; goto stop; }
                int dx = ReadValue();
                int dy = ReadValue();
                target->Slot74(dx, dy);
                goto stay;
            }
            case 0x7472636d: {  // "mcrt" x y: the carried creature dropped at x y
                if (target == NULL) { m_field234 = 1; goto stop; }
                int x = ReadValue();
                int y = ReadValue();
                target->m_value2c = NULL;
                target->m_value14 = 2;
                target->UpdateLimits();
                target->Slot78(x, y);
                target->m_value14 = 0;
                target->UpdateLimits();
                goto cont;
            }
            case 0x656c6574: {  // "tele" x y: everything the target carries moves with it
                if (target == NULL) { m_field234 = 1; goto stop; }
                int x = ReadValue();
                int y = ReadValue();
                for (int k = 0; k < g_creatures.GetSize(); k++) {
                    Object* carried = (Object*)g_creatures[k];
                    if (carried->m_value2c == target) {
                        carried->m_value2c = NULL;
                        carried->m_value14 = 2;
                        carried->UpdateLimits();
                        carried->Slot78(x, y);
                        carried->m_value14 = 0;
                        carried->UpdateLimits();
                        if (carried == (Object*)g_macroTarget && ((SFCView*)g_mainView)->m_redrawMode == 2) {
                            g_mainView->m_camera->CentreOnTarget();
                            if (g_eyeView != NULL) {
                                g_eyeView->Retarget();
                            }
                        }
                    }
                }
                go++;
                goto stay;
            }
            case 0x656e6f64:  // "done"
                if (m_field234 != 0) {
                    Stop();
                }
                if ((signed char)((Creature*)target)->m_value1a9e < 0) {
                    ((Creature*)target)->m_brain->SetState(6, (signed char)((Creature*)target)->m_value1a9c, 0);
                    ((Creature*)target)->m_value1a9d = 0;
                } else {
                    ((Creature*)target)->m_value1a9e = 0xff;
                }
                go = 1;
                goto tail;
            case 0x74706d69:  // "impt" v
                if (target == NULL) { m_field234 = 1; goto stop; }
                ((Creature*)target)->m_value1a9d = (BYTE)ReadValue();
                goto cont;
            case 0x746f7073: {  // "spot" i a b c d
                if (target == NULL) { m_field234 = 1; goto stop; }
                int i = ReadValue();
                int a = ReadValue();
                int b = ReadValue();
                int c = ReadValue();
                int d = ReadValue();
                RECT* spot = &((CompoundObject*)target)->m_hotspots[i];
                spot->left = a;
                spot->top = b;
                spot->right = c;
                spot->bottom = d;
                goto cont;
            }
            case 0x626f6e6b: {  // "knob" i v
                if (target == NULL) { m_field234 = 1; goto stop; }
                int i = ReadValue();
                int v = ReadValue();
                ((CompoundObject*)target)->m_functionHotspot[i] = v;
                goto cont;
            }
            case 0x6e626163: {  // "cabn" a b c d
                if (target == NULL) { m_field234 = 1; goto stop; }
                int a = ReadValue();
                int b = ReadValue();
                int c = ReadValue();
                int d = ReadValue();
                RECT* area = &((Vehicle*)target)->m_area;
                area->left = a;
                area->top = b;
                area->right = c;
                area->bottom = d;
                goto cont;
            }
            case 0x3a6d6961:  // "aim:" v
                if (target == NULL) { m_field234 = 1; goto stop; }
                ((Skeleton*)target)->m_carryPlane = ReadValue();
                goto cont;
            case 0x61657264:  // "drea" v
                if (target == NULL) { m_field234 = 1; goto stop; }
                ((Creature*)target)->m_value44d4 = ReadValue();
                goto cont;
            case 0x706c7361:  // "aslp" v
                if (target == NULL) { m_field234 = 1; goto stop; }
                ((Creature*)target)->SetAsleep(ReadValue());
                goto cont;
            case 0x6e796173:  // "sayn"
                if (target == NULL) { m_field234 = 1; goto stop; }
                ((Creature*)target)->Hear08();
                go = 1;
                goto tail;
            case 0x23796173:  // "say#" word
                if (target == NULL) { m_field234 = 1; goto stop; }
                ((Creature*)target)->SayWord(ReadValue());
                goto cont;
            case 0x24796173: {  // "say$" [text]
                if (target == NULL) { m_field234 = 1; goto stop; }
                char text[32];
                ReadBracketed(text);
                ((Creature*)target)->Say(text);
                go = 1;
                goto tail;
            }
            case 0x706f7264:  // "drop"
                if (target == NULL) { m_field234 = 1; goto stop; }
                ((Creature*)target)->DropAll();
                go = 1;
                goto tail;
            case 0x7a656e73:  // "snez"
                if (target == NULL) { m_field234 = 1; goto stop; }
                if (m_field20c->m_kind == 4) {
                    ((Creature*)target)->m_bacterium.Spread((Creature*)target);
                }
                go = 1;
                goto tail;
            case 0x7963746c: {  // "ltcy" i low high: entry i's latency a random low .. high
                if (target == NULL) { m_field234 = 1; goto stop; }
                int i = ReadValue();
                int low = ReadValue();
                int high = ReadValue();
                go = 1;
                ((Creature*)target)->m_senses[0x23 + i * 2] = (BYTE)(RandomRange(high + 1 - low) + low);
                goto stay;
            }
            case 0x32737064:  // "dps2" v
                if (target == NULL) { m_field234 = 1; goto stop; }
                ((Vehicle*)target)->DropCreatures(ReadValue());
                go = 1;
                goto tail;
            case 0x73617064:  // "dpas"
                if (target == NULL) { m_field234 = 1; goto stop; }
                ((Vehicle*)target)->DropCreatures(1);
                go = 1;
                goto tail;
            case 0x73617067:  // "gpas"
                if (target == NULL) { m_field234 = 1; goto stop; }
                ((Vehicle*)target)->PickUpCreatures();
                go = 1;
                goto tail;
            case 0x72766862: {  // "bhvr" a b: the pointer's permissions
                if (target == NULL) { m_field234 = 1; goto stop; }
                int a = ReadValue();
                int b = ReadValue();
                if (m_field20c->m_kind == 2) {
                    ((PointerTool*)target)->SetPermissions(a, (BYTE)b);
                }
                goto cont;
            }
            case 0x73617073: {  // "spas" from to: message 4
                UINT from = ReadValue();
                UINT to = ReadValue();
                Object* toObject = (Object*)FindByHandle(to);
                PostObjectMessage((Object*)FindByHandle(from), toObject, 4, 0, 0, 0);
                goto cont;
            }
            case 0x67726263:  // "cbrg"
                if (target == NULL) { m_field234 = 1; goto stop; }
                ((CallButton*)target)->SetFloor(-1, -1);
                goto cont;
            case 0x78726263: {  // "cbrx" x y
                if (target == NULL) { m_field234 = 1; goto stop; }
                int x = ReadValue();
                int y = ReadValue();
                ((CallButton*)target)->SetFloor(x, y);
                goto cont;
            }
            case 0x64666262: {  // "bbfd" i r g b
                if (target == NULL) { m_field234 = 1; goto stop; }
                int i = ReadValue();
                int r = ReadValue();
                int g = ReadValue();
                int b = ReadValue();
                ((CompoundBubble*)target)->SetColour(i, (BYTE)r, (BYTE)g, (BYTE)b);
                goto cont;
            }
            case 0x32746262: {  // "bbt2" i [text]
                if (target == NULL) { m_field234 = 1; goto stop; }
                char text[32];
                int i = ReadValue();
                ReadBracketed(text);
                ((CompoundBubble*)target)->SetText(i, text);
                goto cont;
            }
            case 0x78746262: {  // "bbtx" i index
                if (target == NULL) { m_field234 = 1; goto stop; }
                int i = ReadValue();
                int index = ReadValue();
                ((CompoundBubble*)target)->SetTextFromList(i, index);
                goto cont;
            }
            case 0x656c6262: {  // "bble" [text] duration typing a
                if (target == NULL) { m_field234 = 1; goto stop; }
                char text[500];
                ReadBracketed(text);
                int duration = ReadValue();
                int typing = ReadValue();
                int a = ReadValue();
                target->MakeBubble(text, (BYTE)duration, typing, a, 9999);
                goto stay;
            }
            case 0x3a646262:  // "bbd:"
                RunBlackboardCommand();
                goto cont;
            case 0x3a656464:  // "dde:"
                RunDdeCommand();
                goto stay;
            case 0x3a707061:  // "app:"
                RunAppCommand();
                goto stay;
            case 0x3a737973:  // "sys:"
                RunSystemCommand();
                goto stay;
            case 0x3a77656e:  // "new:"
                RunNewCommand();
                goto tail;
            case 0x6c6f6f74: {  // "tool" [name] [text] [description] image
                char name[32];
                char text[32];
                char description[436];
                ReadBracketed(name);
                ReadBracketed(text);
                ReadBracketed(description);
                int image = ReadValue();
                AddKit(name, text, description, (char)image);
                ((CMainFrame*)g_mainFrame)->SetKitFlag(name, 1);
                goto stay;
            }
            case 0x63657865: {  // "exec" [...] [...]
                char a[32];
                char b[500];
                ReadBracketed(a);
                ReadBracketed(b);
                goto tail;
            }
            case 0x74696465:  // "edit"
                if (target == NULL) { m_field234 = 1; goto stop; }
                g_object4805b0 = target;
                SetForegroundWindow(g_mainFrame->m_hWnd);
                goto tail;
            case 0x746e7665: {  // "evnt" handle
                object = (Object*)FindByHandle(ReadValue());
                ((CEventStatusBar*)g_list481e2c)->AddEvent(object);
                if ((object->m_classifier.m_ids >> 8) == 4) {
                    if (((Creature*)object)->m_value44e4 == 0) {
                        int genus = object->GetClassifier().m_ids & 0xff;
                        if (genus == 1) {
                            ((SFCDoc*)g_doc)->m_value1ec = 0;
                        } else if (genus == 2) {
                            ((SFCDoc*)g_doc)->m_value1ec = 2;
                        } else if (genus == 3) {
                            ((SFCDoc*)g_doc)->m_value1ec = 1;
                        }
                    } else {
                        ((SFCDoc*)g_doc)->m_value1ec = 4;
                    }
                }
                goto cont;
            }
            case 0x76656d72:  // "rmev" handle
                ((CEventStatusBar*)g_list481e2c)->RemoveEvent((Object*)FindByHandle(ReadValue()), TRUE);
                goto cont;
            case 0x6e696172: {  // "rain" k v
                if (target == NULL) { m_field234 = 1; goto stop; }
                if (target->IsKindOf(RUNTIME_CLASS(RainCloud))) {
                    CWeatherEffect* effect = ((RainCloud*)target)->m_effect;
                    int k = ReadValue();
                    int v = ReadValue();
                    switch (k) {
                    case 0: effect->m_x = v + target->Slota0(); break;
                    case 1: effect->m_y = v + target->Slota4(); break;
                    case 2: effect->m_width = v; break;
                    case 3: effect->m_height = v; break;
                    case 4: effect->m_slant = v; break;
                    case 5: effect->m_field24 = v; break;
                    case 6: effect->m_field28 = v; break;
                    case 7: effect->m_kind = v; break;
                    }
                }
                goto cont;
            }
            case 0x70726373: {  // "scrp" f g s e: the rest of the script installed for the classifier; the macro ends
                int family = ReadValue();
                int genus = ReadValue();
                int species = ReadValue();
                int event = ReadValue();
                classifier.Assign(CClassifier((BYTE)family, (BYTE)genus, species, event));
                InstallScript(classifier, cursor);
                Unlink();
                if (m_field234 != 0) {
                    Stop();
                }
                return;
            }
            case 0x78726373: {  // "scrx" f g s e: the classifier's script removed
                int family = ReadValue();
                int genus = ReadValue();
                int species = ReadValue();
                int event = ReadValue();
                classifier.Assign(CClassifier((BYTE)family, (BYTE)genus, species, event));
                RemoveScript(classifier);
                goto cont;
            }
            case 0x6e737276: {  // "vrsn" v: a newer build is needed
                int build = ReadValue();
                if (g_buildNumber < build) {
                    CString format;
                    char text[1024];
                    format.LoadString(0xf9);
                    wsprintfA(text, format);
                    DisableBackgroundUpdates();
                    AfxMessageBox(text, MB_ICONEXCLAMATION, 0);
                    EnableBackgroundUpdates();
                    m_field238 = 1;
                    return;
                }
                goto cont;
            }
            default:
                ReportSyntaxError("Instruction");
                m_field238 = 1;
                return;
            }
        cont:
            go = 1;
        stay:
            if (m_field234 != 0) {
        stop:
                Stop();
            }
        tail:
            if (count++ > 100000) {
                CString text;
                CString format;
                format.LoadString(0xf7);
                text.Format(format, GetCategoryName(((Object*)m_target)->GetGenusIndex()), m_field10);
                AfxMessageBox(text, MB_ICONHAND, 0);
                Stop();
                return;
            }
            if ((go == 0 && (m_field08 & 0xffff0000) == 0) || (m_field08 & 0xffff) != 0 || m_field234 != 0) {
                break;
            }
        }
    } catch (...) {
        ReportException();
        return;
    }
    if (m_field238 != 0) {
        Release();
    }
}

// Tells the user a script asked for a sprite file that is missing (shows the script text up to here), then ends it.
// 0x00429b40
void Macro::ReportMissingSprite(const char* from)
{
    char text[0x140];
    int length;
    for (length = 0; from < (char*)m_field10 && length < 0x40; length++) {
        text[length] = *from++;
    }
    // ORIGINAL BUG: a portion of 0x40 characters puts its NUL at text[0x40], the first byte wsprintfA writes. XP's
    // wsprintfA measures the %s only when it reaches it, after the message's first part has overwritten that NUL, so
    // the portion runs on into the message itself and the output can pass the end of text (0x100 bytes from +0x40).
    text[length] = '\0';
    if (m_target == NULL) {
        CString format;
        format.LoadString(0xfa);
        wsprintfA(text + 0x40, format, text);
    } else {
        CClassifier owner = ((Object*)m_target)->GetClassifier();
        CString format;
        format.LoadString(0xfc);
        wsprintfA(text + 0x40, format, (owner.m_ids >> 8) & 0xff, owner.m_ids & 0xff, owner.m_codes >> 16, text);
    }
    DisableBackgroundUpdates();
    AfxMessageBox(text + 0x40, 0x30, 0);
    EnableBackgroundUpdates();
    m_field238 = 1;
}

// Tells the user a script has an unknown command or instruction: the bytes around it, the owner's classifier and the
// script text near the error.
// 0x00429cb0
void Macro::ReportSyntaxError(const char* type)
{
    CClassifier owner;
    if (m_target != NULL) {
        owner.Assign(((Object*)m_target)->GetClassifier());
    }
    const char* from = (char*)m_field10 - 0x14;
    if (from < (char*)m_buffer) {
        from = (char*)m_buffer;
    }
    char portion[0x32];
    strncpy(portion, from, 0x30);
    // ORIGINAL QUIRK: the terminator goes at 0x31, not 0x30, so a full 48-byte copy shows one stray byte at the end.
    portion[0x31] = '\0';  // sic: byte 0x30 is left as it was
    CString format;
    format.LoadString(0xfb);
    char text[0xc8];
    const char* cursor = (char*)m_field10;
    wsprintfA(text, format, cursor[-5], cursor[-4], cursor[-3], cursor[-2], type, (owner.m_ids >> 8) & 0xff, owner.m_ids & 0xff,
             owner.m_codes >> 16, portion);
    DisableBackgroundUpdates();
    AfxMessageBox(text, 0x30, 0);
    EnableBackgroundUpdates();
}

// Tells the user a script crashed (an exception was caught while running it), with the same details.
// 0x0042d550
void Macro::ReportException()
{
    CClassifier owner;
    if (m_target != NULL) {
        owner.Assign(((Object*)m_target)->GetClassifier());
    }
    const char* from = (char*)m_field10 - 0x14;
    if (from < (char*)m_buffer) {
        from = (char*)m_buffer;
    }
    char portion[0x32];
    strncpy(portion, from, 0x30);
    // ORIGINAL QUIRK: the terminator goes at 0x31, not 0x30, so a full 48-byte copy shows one stray byte at the end.
    portion[0x31] = '\0';  // sic: byte 0x30 is left as it was
    CString format;
    format.LoadString(0xf6);
    char text[0x400];
    // ORIGINAL BUG: m_target is checked above but not here; a script with no target that faults crashes again here.
    const char* category = GetCategoryName(((Object*)m_target)->GetGenusIndex());
    const char* cursor = (char*)m_field10;
    wsprintfA(text, format, portion, cursor[-5], cursor[-4], cursor[-3], cursor[-2], category, (owner.m_ids >> 8) & 0xff,
             owner.m_ids & 0xff, owner.m_codes >> 16);
    DisableBackgroundUpdates();
    AfxMessageBox(text, 0x30, 0);
    EnableBackgroundUpdates();
}

// The "sys:" commands: menu commands, opening a world, the camera, the main window, quitting, sprite conversion.
// 0x00428de0
void Macro::RunSystemCommand()
{
    CWnd* frame;
    ViewCamera* camera;
    RECT rect;
    int command = *(int*)m_field10;
    m_field10 = (char*)m_field10 + 5;
    switch (command) {
    case 0x646e6d63: {  // "cmnd": a menu command to the main window
        UINT id = ReadValue();
        frame = (CWnd*)g_mainFrame;
        SendMessageA(frame->m_hWnd, WM_COMMAND, id, 0);
        return;
    }
    case 0x646c7277: {  // "wrld": the world file opened
        char name[100];
        ReadBracketed(name);
        ((SFCApp*)g_app)->OpenDocumentFile(name);
        return;
    }
    case 0x61726d63: {  // "cmra": the view jumps to x, y
        g_mainView->SetRedrawMode(TRUE);
        int x = ReadValue();
        int y = ReadValue();
        g_mainView->m_camera->JumpTo(x, y);
        return;
    }
    case 0x646e7267:  // "grnd": not supported, the macro stops
        m_field234 = 1;
        ReadValue();
        ReadValue();
        return;
    case 0x70616d64:  // "dmap": the rooms and floors shown or hidden
        g_mainView->m_camera->m_showMap = ReadValue();
        camera = g_mainView->m_camera;
        rect = camera->m_view;
        camera->AddDirtyRect(&rect);
        return;
    case 0x706f7477:  // "wtop": the main window brought to the front
        frame = (CWnd*)g_mainFrame;
        SetForegroundWindow(frame->m_hWnd);
        return;
    case 0x70726d63: {  // "cmrp": the view scrolls to centre x, y
        g_mainView->SetRedrawMode(TRUE);
        int x = ReadValue();
        int y = ReadValue();
        g_mainView->m_camera->ScrollTo(x, y, 1);
        return;
    }
    case 0x746d6163:  // "camt": the view centred on the macro's target
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        g_mainView->SetRedrawMode(TRUE);
        g_mainView->m_camera->CentreOn((Object*)m_field20c);
        return;
    case 0x736f7077: {  // "wpos": the main window placed (its right / bottom kept on the screen)
        int left = ReadValue();
        int top = ReadValue();
        int right = ReadValue() + left;
        int bottom = ReadValue() + top;
        if (right > GetSystemMetrics(SM_CXSCREEN)) {
            right = GetSystemMetrics(SM_CXSCREEN);
        }
        if (bottom > GetSystemMetrics(SM_CYSCREEN)) {
            bottom = GetSystemMetrics(SM_CYSCREEN);
        }
        // ORIGINAL BUG: MoveWindow takes a width and height, but gets the right and bottom edges, so the window is
        // larger than asked by left and top (and the screen clamp does not keep it on the screen).
        ((CWnd*)g_mainFrame)->MoveWindow(left, top, right, bottom, TRUE);
        return;
    }
    case 0x74696465: {  // "edit": the camera's m_dirty rectangle set, the view redrawn
        int left = ReadValue();
        int top = ReadValue();
        int right = ReadValue();
        int bottom = ReadValue();
        camera = g_mainView->m_camera;
        camera->m_dirty.left = left;
        camera->m_dirty.top = top;
        camera->m_dirty.right = right;
        camera->m_dirty.bottom = bottom;
        camera = g_mainView->m_camera;
        rect = camera->m_view;
        camera->AddDirtyRect(&rect);
        return;
    }
    case 0x74697571:  // "quit"
        frame = (CWnd*)g_mainFrame;
        SendMessageA(frame->m_hWnd, WM_COMMAND, ID_APP_EXIT, 0);
        return;
    case 0x74726261:  // "abrt"
        frame = (CWnd*)g_mainFrame;
        SendMessageA(frame->m_hWnd, WM_COMMAND, ID_APP_EXIT, 0);
        return;
    case 0x766e6f63: {  // "conv": a gallery file converted to the screen's pixel format
        DWORD name = *(DWORD*)m_field10;
        m_field10 = (char*)m_field10 + 5;
        char path[0x104];
        strcpy(path, MakeFilePath(name, "S16", 2));
        char backup[0x104];
        strcpy(backup, ((SFCApp*)g_app)->m_dirs[2]);
        strcat(backup, "Tmp.s16");
        BOOL progress = ReadValue();
        if (progress) {
            ShowConversionProgress();
        }
        ConvertGalleryFile(path, backup, g_pixelFormat);
        if (progress) {
            CloseConversionProgress();
        }
        return;
    }
    }
    ReportSyntaxError("'sys:' command");
}

// The "new:" commands: create an object of each kind (it becomes the script's target), a creature or a genome, or add
// a part / text field to the object just made. A missing sprite file is reported and ends the script.
// 0x00429280
void Macro::RunNewCommand()
{
    char* from = (char*)m_field10 - 5;
    int command = *(int*)m_field10;
    m_field10 = (char*)m_field10 + 5;
    CGallery* gallery;
    switch (command) {
    case 0x64626b62: {  // "bkbd": a blackboard
        DWORD name = *(DWORD*)m_field10;
        m_field10 = (char*)m_field10 + 5;
        UINT size = ReadValue();
        int arg = ReadValue();
        DWORD paper = ReadValue();
        DWORD ink = ReadValue();
        DWORD shade = ReadValue();
        BYTE textX = (BYTE)ReadValue();
        BYTE textY = (BYTE)ReadValue();
        gallery = AcquireBacking(name, arg, size, 1);
        if (gallery == NULL) {
            ReportMissingSprite(from);
            return;
        }
        m_field20c = (MacroTarget*)new Blackboard(gallery, paper, ink, shade, textX, textY);
        break;
    }
    case 0x62756263: {  // "cbub": a compound bubble
        DWORD name = *(DWORD*)m_field10;
        m_field10 = (char*)m_field10 + 5;
        UINT size = ReadValue();
        int arg = ReadValue();
        int listBase = ReadValue();
        gallery = AcquireBacking(name, arg, size, 1);
        if (gallery == NULL) {
            ReportMissingSprite(from);
            return;
        }
        m_field20c = (MacroTarget*)new CompoundBubble(gallery, listBase);
        break;
    }
    case 0x61657263: {  // "crea": a creature of the moniker and sex
        DWORD moniker = ReadValue();
        int sex = ReadValue();
        m_field20c = (MacroTarget*)new Creature(moniker, sex);
        break;
    }
    case 0x656e6567: {  // "gene": a child genome of the two monikers, its moniker stored in the variable named next
        DWORD mum = ReadValue();
        DWORD dad = ReadValue();
        DWORD name = *(DWORD*)m_field10;
        m_field10 = (char*)m_field10 + 5;
        try {
            SetValue(name, CGenome::Breed(mum, dad, 0, 0, 0, 0));
        } catch (...) {
            m_field238 = 1;
            AfxMessageBox(0x8b, MB_OK, (UINT)-1);
        }
        break;
    }
    case 0x6e656373: {  // "scen": scenery
        DWORD name = *(DWORD*)m_field10;
        m_field10 = (char*)m_field10 + 5;
        UINT size = ReadValue();
        BYTE frame = (BYTE)ReadValue();
        DWORD plane = ReadValue();
        gallery = AcquireBacking(name, 0, size, 0);
        if (gallery == NULL) {
            ReportMissingSprite(from);
            return;
        }
        m_field20c = (MacroTarget*)new Scenery(gallery, frame, g_defaultEntityField10, g_defaultEntityField14, plane);
        break;
    }
    case 0x6c636876: {  // "vhcl": a vehicle
        DWORD name = *(DWORD*)m_field10;
        m_field10 = (char*)m_field10 + 5;
        UINT size = ReadValue();
        int arg = ReadValue();
        gallery = AcquireBacking(name, arg, size, 0);
        if (gallery == NULL) {
            ReportMissingSprite(from);
            return;
        }
        m_field20c = (MacroTarget*)new Vehicle(gallery);
        break;
    }
    case 0x6e696172: {  // "rain": a rain cloud
        DWORD name = *(DWORD*)m_field10;
        m_field10 = (char*)m_field10 + 5;
        UINT size = ReadValue();
        int arg = ReadValue();
        DWORD plane = ReadValue();
        int flag = ReadValue();
        gallery = AcquireBacking(name, arg, size, flag);
        if (gallery == NULL) {
            ReportMissingSprite(from);
            return;
        }
        m_field20c = (MacroTarget*)new RainCloud(gallery, g_defaultEntityField10, g_defaultEntityField14, plane, 0xff, 0xff, 0xff, 0);
        break;
    }
    case 0x706d6f63: {  // "comp": a compound object
        DWORD name = *(DWORD*)m_field10;
        m_field10 = (char*)m_field10 + 5;
        UINT size = ReadValue();
        int arg = ReadValue();
        int flag = ReadValue();
        gallery = AcquireBacking(name, arg, size, flag);
        if (gallery == NULL) {
            ReportMissingSprite(from);
            return;
        }
        m_field20c = (MacroTarget*)new CompoundObject(gallery);
        break;
    }
    case 0x706d6973: {  // "simp": a simple object (classifier family 2)
        DWORD name = *(DWORD*)m_field10;
        m_field10 = (char*)m_field10 + 5;
        UINT size = ReadValue();
        int arg = ReadValue();
        DWORD plane = ReadValue();
        int flag = ReadValue();
        gallery = AcquireBacking(name, arg, size, flag);
        if (gallery == NULL) {
            ReportMissingSprite(from);
            return;
        }
        m_field20c = (MacroTarget*)new SimpleObject(gallery, g_defaultEntityField10, g_defaultEntityField14, plane, 0,
                                                    CClassifier(2, 0, 0, 0), 0xff, 0xff, 0xff, 0);
        break;
    }
    case 0x6e746263: {  // "cbtn": a call button
        DWORD name = *(DWORD*)m_field10;
        m_field10 = (char*)m_field10 + 5;
        UINT size = ReadValue();
        int arg = ReadValue();
        DWORD plane = ReadValue();
        gallery = AcquireBacking(name, arg, size, 0);
        if (gallery == NULL) {
            ReportMissingSprite(from);
            return;
        }
        m_field20c = (MacroTarget*)new CallButton(gallery, 0, 0, plane);
        break;
    }
    case 0x7466696c: {  // "lift": a lift
        DWORD name = *(DWORD*)m_field10;
        m_field10 = (char*)m_field10 + 5;
        UINT size = ReadValue();
        int arg = ReadValue();
        gallery = AcquireBacking(name, arg, size, 0);
        if (gallery == NULL) {
            ReportMissingSprite(from);
            return;
        }
        m_field20c = (MacroTarget*)new Lift(gallery);
        break;
    }
    case 0x74726170: {  // "part": a part of the new compound object
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        int part = ReadValue();
        int x = ReadValue();
        int y = ReadValue();
        BYTE frame = (BYTE)ReadValue();
        DWORD plane = ReadValue();
        ((CompoundObject*)m_field20c)->SetPart(part, x, y, frame, plane);
        m_field210 = part;
        break;
    }
    case 0x78746262: {  // "bbtx": a text field of the new compound bubble
        if (m_field20c == NULL) {
            m_field234 = 1;
            return;
        }
        int i = ReadValue();
        int x = ReadValue();
        int y = ReadValue();
        int w = ReadValue();
        ((CompoundBubble*)m_field20c)->SetField(i, x, y, w);
        break;
    }
    default:
        ReportSyntaxError("'new:' command");
        break;
    }
    if (m_field234 != 0) {
        Stop();
    }
}

// The "app:" commands: only "quit", which closes a kit.
// 0x00429250
void Macro::RunAppCommand()
{
    int command = *(int*)m_field10;
    m_field10 = (char*)m_field10 + 5;
    if (command == 0x74697571) {
        CloseKit(ReadValue());
        return;
    }
    ReportSyntaxError("'app:' command");
}

// The "bbd:" commands, for the blackboard being built: editing, its words and speaking or showing them.
// 0x004299c0
void Macro::RunBlackboardCommand()
{
    Blackboard* board = (Blackboard*)m_field20c;
    if (board == NULL) {
        m_field234 = 1;
        return;
    }
    int command = *(int*)m_field10;
    m_field10 = (char*)m_field10 + 5;
    switch (command) {
    case 0x74696465: {  // "edit"
        board->SetEditing(ReadValue());
        return;
    }
    case 0x31626376: {  // "vcb1"
        int slot = ReadValue();
        int index = ReadValue();
        board->SetWord(slot, index);
        return;
    }
    case 0x62636f76: {  // "vocb"
        int first = ReadValue();
        int start = ReadValue();
        int count = ReadValue();
        board->SetWords(first, start, count);
        return;
    }
    case 0x64726f77: {  // "word"
        int slot = ReadValue();
        int id = ReadValue();
        char text[92];
        ReadBracketed(text);
        // ORIGINAL BUG: neither the slot (0 .. 47) nor the length (24 characters) is checked before the copy.
        strcpy(board->m_words[slot], text);
        board->m_wordIds[slot] = id;
        return;
    }
    case 0x74696d65:  // "emit"
        board->Speak(ReadValue());
        return;
    case 0x776f6873:  // "show"
        board->Draw(ReadValue());
        return;
    }
    ReportSyntaxError("'bbd:' command");
}
