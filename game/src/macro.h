// CAOS macro interpreter for Creatures2.exe. Creatures 2's objects and creatures are driven by small scripts in
// the CAOS language ("macros"): four-letter commands separated by commas or spaces. A Macro is one running copy of a
// script: its source text, its read position, its variables, its loop stack and the objects it works on. Every live
// macro is in the global list g_macros (up to 320) and gets one time slice per game tick (RunMacros). Release()
// unlinks a macro and deletes it when m_deleteFlag is set. A Macro is also saved with the world (0x240 bytes).
// Members are in src/macro.cpp; the script table functions in src/macro_scripts.cpp; the table entry in
// src/script_entry.cpp. The DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "classifier.h"

class MacroTargetBody;

// Stand-in view of the object a macro works on (really an Object, src/object.h, usually a Creature); only the
// fields used here are named.
struct MacroTarget {  // the object the macro works on (only the fields used here)
    BYTE m_pad0[9];
    BYTE m_kind;               // +0x09  4 when the target has a handle
    BYTE m_pad1[0x190e];
    UINT m_handle;             // +0x1918
    BYTE m_pad2[0x180];
    BYTE m_value1a9c;          // +0x1a9c (the DDE SysInfo reports it signed)
    BYTE m_value1a9d;          // +0x1a9d
    BYTE m_pad3[0x2982];
    MacroTargetBody* m_body;   // +0x4420 the object that formats the macro slots
};
VALIDATE_OFFSET(MacroTarget, m_kind, 0x09);
VALIDATE_OFFSET(MacroTarget, m_handle, 0x1918);
VALIDATE_OFFSET(MacroTarget, m_body, 0x4420);

void* __cdecl FindByHandle(UINT handle);  // 0x00439800 (declared only)

class Object;
// Fires an event on an object (the way every object event and message ends up running a script).
// 0x00422720 runs the script of the classifier for owner: the exact entry of g_scripts, else the last genus wildcard
// entry, else the last family wildcard entry (0 when none); a running macro of owner is reused unless forceNew (event 9,
// the timer, never interrupts one; nor does any event but 0xff a macro whose m_field228 is 0); otherwise a new Macro(1).
BOOL __cdecl FireScript(Object* owner, Object* from, CClassifier script, BOOL forceNew, int param1, int param2);

// One installed script: the CAOS source text and the classifier (object kind + event) it is for.
struct ScriptEntry {             // 0x14 bytes, members in src/script_entry.cpp
    char* m_text;                // +0x00 the macro source (operator new)
    CClassifier m_classifier;    // +0x04 the object kind and event it runs for
    DWORD m_field10;             // +0x10  // purpose unknown; never set by this code

    ScriptEntry();               // 0x00421f50 no text, an all zero classifier
    void Clear();                // 0x00422680 the text freed, the classifier zeroed
};
extern ScriptEntry g_scripts[1000];  // 0x00479d40 the loaded scripts
extern int g_scriptCount;            // 0x0047f074 number of entries in use
// The script table and macro list functions are in src/macro_scripts.cpp.
// 0x00422ed0 the script of classifier set to a copy of text (an existing entry replaced, else appended; at 1000 entries
// message 0xef34 instead)
void __cdecl InstallScript(CClassifier classifier, const char* text);
char* __cdecl FindScript(CClassifier classifier);  // 0x00422e30 the text of the first entry equal to classifier, else NULL
void __cdecl RemoveScript(CClassifier classifier);  // 0x00423010 the first entry equal to classifier freed, the rest moved down
// 0x00422620 every live macro of g_macros released, every script text freed, g_scriptCount 0
void __cdecl ReleaseMacrosAndScripts();
class Macro;
BOOL __cdecl CloseKit(int kit);  // 0x0045c230 (src/kits.cpp; declared in src/main_frame.h too)
// 0x00421f00 IMPLEMENT_SERIAL-style extraction: ReadObject(RUNTIME_CLASS(Macro))
CArchive& __stdcall operator>>(CArchive& ar, Macro*& pOb);
void __cdecl SaveScripts(CArchive& ar);  // 0x00423200 the script table written: the count, then classifier and text of each
// 0x004230e0 the count and entries of the scripts whose family, genus and species are those of classifier (any event)
void __cdecl SaveScripts(CArchive& ar, CClassifier classifier);
// 0x004232b0 scripts read and installed (InstallScript); the old format has a packed DWORD classifier
void __cdecl LoadScripts(CArchive& ar, BOOL oldFormat);
void __cdecl RunMacros();  // 0x004225a0 every live macro of g_macros executed (Macro::Execute), then the list closed up
void __cdecl ReleaseMacrosOf(Object* object);  // 0x004226e0 the macros on object with m_deleteFlag set released

class Macro;
extern Macro* g_macros[320];       // 0x0047eb60 live macros (a null entry is free)
extern int g_macroCount;           // 0x0047f070 number of live macros
extern MacroTarget* g_macroTarget;  // 0x00480524 initial value of m_target
extern DWORD g_macroInitial204;    // 0x0047f078 initial value of m_field204

// One running CAOS script. Field names m_fieldNNN are offsets: their purpose is given where it is known.
// Words used below: the "owner" is m_target (the object whose script this is), the "target" is m_field20c (the
// object the commands act on; "targ" and "enum" change it).
class Macro : public CObject {  // vtable 0x00464188, CRuntimeClass 0x00471c60
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00421e70
    static const CRuntimeClass classMacro;            // 0x00471c60 (its _GetBaseClass, 0x00422a70-adjacent, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00421ed0

    DWORD m_deleteFlag;     // +0x04  Release() sets it; Unlink() then deletes the macro
    DWORD m_field08;        // +0x08  // high word: "inst" nesting (run without yielding); low word set: retry this instruction next tick
    void* m_buffer;         // +0x0c  freed by the destructor
    void* m_field10;        // +0x10  copy of m_buffer made by Init  // the read position in the script
    DWORD m_field14;        // +0x14  capacity of m_buffer (SetScript: strlen + 6, allocating 4 bytes more)
    BYTE m_gap18[0x50];     // +0x18  // the loop stack: 20 words (loop / reps / enum / gsub frames)
    void* m_cursor;         // +0x68  points at m_gap18 after Init  // the loop stack pointer
    DWORD m_slots[100];     // +0x6c  cleared by Init  // the variables var0 .. var9 / va00 .. va99
    MacroTarget* m_target;  // +0x1fc  // the owner: the object whose script this is ("ownr")
    void* m_field200;       // +0x200 the object that sent the event (FireScript's from)
    DWORD m_field204;       // +0x204  // an object pointer kept as a DWORD ("exec")
    void* m_field208;       // +0x208 the object found for m_target's handle
    MacroTarget* m_field20c;  // +0x20c copy of m_target made by Init  // the current target ("targ")
    DWORD m_field210;       // +0x210  // the part number of a compound object ("part")
    DWORD m_field214;       // +0x214  // the last "gsub" name looked up
    DWORD m_field218;       // +0x218  // where that "subr" was found (an absolute address)
    DWORD m_field21c;       // +0x21c  // ticks left of a "wait"
    char* m_field220;       // +0x220 the output buffer of Run
    DWORD m_field224;       // +0x224  // the length written to m_field220
    DWORD m_field228;       // +0x228  // 0 after "lock": events other than 0xff cannot interrupt the macro
    DWORD m_field22c;       // +0x22c  // the event's first parameter ("_p1_")
    DWORD m_field230;       // +0x230  // the event's second parameter ("_p2_")
    DWORD m_field234;       // +0x234  // set when an object the macro needs is missing: the macro is stopped
    BYTE m_field238;        // +0x238  // set on a fatal error: Execute releases the macro
    DWORD m_field23c;       // +0x23c  // how many "enum" loops are open

    Macro();                                          // 0x004229f0
    explicit Macro(DWORD deleteFlag);                 // 0x00422a90 same as Macro() but m_deleteFlag = deleteFlag
    virtual ~Macro();                                 // vtable +0x04 (scalar deleting 0x00422a70), body 0x00422b20
    virtual void Serialize(CArchive& ar);             // vtable +0x08, 0x00421fc0 (class 250)
    void Init();                                      // 0x00422b70
    void Release();                                   // 0x00422c20
    void Unlink();                                    // 0x00422de0
    int Run(char* out);                               // 0x00422960 runs the macro once into out ("0000" on an error), returns the length
    void Restart();                                   // 0x00422d00 Init, then Execute when Register succeeds
    void SetScript(const char* text);                 // 0x00422c30 copies the source into m_buffer, ",endm" appended unless it ends so ("endm" when empty)
    BOOL Register();                                  // 0x00422d20 adds the macro to g_macros (message 0xef33 when full)
    void Execute();                                   // 0x00429de0 runs the macro (not reconstructed yet)
    // 0x00426d20 the text after the cursor (m_field10, at the opening '[') up to the closing ']' copied into out (NUL
    // ended); the cursor ends past the ']' and the character after it
    void ReadBracketed(char* out);
    // 0x00429b40 the "missing sprite file" box (string 0xfa, or 0xfc with the target's family / genus / species): the script
    // from `from` up to the cursor (at most 64 characters); the macro is then aborted (m_field238 = 1)
    void ReportMissingSprite(const char* from);
    // 0x00429cb0 the "syntax error" box (string 0xfb): the four characters before the cursor's last one, the token type, the
    // target's family / genus / species (zero without one) and the script from 20 characters before the cursor (48 at most)
    void ReportSyntaxError(const char* type);
    // 0x0042d550 (the catch block of Execute) the "exception" box (string 0xf6): as ReportSyntaxError, with the target's
    // category name (GetCategoryName of its genus index) in place of a type
    void ReportException();
    UINT ReadValue();                                 // 0x004233d0 (class 253) the next value of the script
    // 0x00429250 the "app:" command: the token at the cursor (4 characters and a separator) is "quit": CloseKit(ReadValue());
    // otherwise a syntax error ("'app:' command")
    void RunAppCommand();
    // 0x00426d50 (class 252) the "dde:" command: score events, putb / pic2 / pict, getb (objects, rooms, organs, the
    // creatures' status, ... written to m_field220 / m_field224), the brain dumps, word, gene, puts / putv, scrp, gids;
    // otherwise a syntax error ("'dde:' command")
    void RunDdeCommand();
    // 0x00428de0 the "sys:" command: the token at the cursor (4 characters and a separator): "cmnd" (WM_COMMAND id to the main
    // window), "wrld" (OpenDocumentFile of the bracketed name), "cmra" / "cmrp" (redraw on, JumpTo / ScrollTo(x, y, 1)), "grnd"
    // (m_field234 = 1, two values skipped), "dmap" (the camera's m_showMap, its view redrawn), "wtop" (SetForegroundWindow),
    // "camt" (CentreOn m_field20c; none: m_field234 = 1), "wpos" (MoveWindow, the right / bottom edge within the screen), "edit"
    // (the camera's m_dirty, its view redrawn), "quit" / "abrt" (ID_APP_EXIT), "conv" (a gallery name token: the file converted
    // to g_pixelFormat via the images directory's Tmp.s16, the progress dialog when the value is non-zero); otherwise a syntax
    // error ("'sys:' command")
    void RunSystemCommand();
    // 0x00429280 the "new:" command: the token at the cursor (4 characters and a separator); bkbd / cbub / scen / vhcl / rain /
    // comp / simp / cbtn / lift read a gallery name token and their values, AcquireBacking (missing: ReportMissingSprite from 5
    // characters before the token, and return) and the new object becomes m_field20c; crea a new Creature(moniker, sex); gene
    // SetValue(the next name token, CGenome::Breed(mum, dad, 0, 0, 0, 0)), any exception: m_field238 = 1 and message box 0x8b;
    // part / bbtx (no m_field20c: m_field234 = 1, return) SetPart (m_field210 = part) / SetField; otherwise a syntax error
    // ("'new:' command"). Then Stop when m_field234 is set
    void RunNewCommand();
    void SetValue(DWORD name, int value);  // 0x004258a0 (class 251) the lvalue the name token names set to value
    // 0x004299c0 the "bbd:" command on the target as a blackboard (no target: m_field234 = 1): the token at the cursor (4
    // characters and a separator) is "edit" (SetEditing), "vcb1" (SetWord), "vocb" (SetWords), "word" (slot, id and the
    // bracketed text: the text copied into the slot's word unchecked, the id stored), "emit" (Speak) or "show" (Draw), each
    // with its values read in order; otherwise a syntax error ("'bbd:' command")
    void RunBlackboardCommand();
    BOOL RefersTo(void* object);                      // 0x0042d690 m_target, m_field200, m_field204, m_field208 or m_field20c is the object
    void Forget(void* object);                        // 0x0042d700 m_field200, m_field204, m_field208, m_field20c and m_target cleared where they are the object
    // 0x0042d760 the macro is stopped (m_field234 set): with a target, its script for event 0xff is fired (m_field238 = 1);
    // without one, m_deleteFlag = 0 and the macro is unlinked
    void Stop();
};
VALIDATE_SIZE(Macro, 0x240);
VALIDATE_OFFSET(Macro, m_deleteFlag, 0x04);
VALIDATE_OFFSET(Macro, m_buffer, 0x0c);
VALIDATE_OFFSET(Macro, m_cursor, 0x68);
VALIDATE_OFFSET(Macro, m_slots, 0x6c);
VALIDATE_OFFSET(Macro, m_target, 0x1fc);
VALIDATE_OFFSET(Macro, m_field208, 0x208);
VALIDATE_OFFSET(Macro, m_field238, 0x238);
VALIDATE_OFFSET(Macro, m_field23c, 0x23c);
