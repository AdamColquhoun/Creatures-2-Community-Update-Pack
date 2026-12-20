// NornVerter.exe's copy of the Creatures2.exe file name helper declarations and the small utilities of the same source
// file: data-file lookup with the CD fallback, the open / save file dialog, the macro keyboard queue, the help target
// (the object that receives typed text) and the category names. Addresses are Creatures2.exe's; the members are in its
// src/file_path.cpp.
#pragma once
#include "mfc_app.h"

class Object;

// Creatures2.exe 0x00420160 (cdecl) builds "<directory><name>.<ext>" in g_filePath and returns it: `name` is a four-character code stored
// as an integer (its bytes are the file name, written over the first four characters of g_fileName), `ext` a three-character
// extension (written after the dot), `dir` an index into the application's directory table (-1: no directory). The result is
// also copied to g_lastFilePath.
char* __cdecl MakeFilePath(unsigned int name, const char* ext, int dir);
// Creatures2.exe 0x00420230 (cdecl) the path copied to g_dataFilePath when the file exists (CFile::GetStatus); a missing file returns
// NULL when `quiet`, else looks on the CD (the registry's "CD Drive", default "D:"): asks (retry / cancel) until its
// Genetics folder exists, then tries the path there (a drive prefix "X:\" dropped)
char* __cdecl FindDataFile(const char* path, int quiet);
CString __cdecl StripSpacesBeforeExtension(CString name);  // Creatures2.exe 0x004203f0 "a  .txt" -> "a.txt" (spaces before the last dot)
// Creatures2.exe 0x00420500 a file dialog (CSFCFileDialog; open or save) for path (in: the initial name, out: the chosen one, spaces
// before the extension stripped); names of 256 characters or more are refused (message 0xef18) and asked again;
// option (if given): the dialog's read-only check box. Also declared in sfc_doc.h.
BOOL __cdecl AskFileName(BOOL open, char* path, LPCSTR filter, LPCSTR ext, LPCSTR title, int* option);
float __cdecl ByteToFloat(BYTE value);      // Creatures2.exe 0x00420720 value / 255
BYTE __cdecl FloatToByte(float value);      // Creatures2.exe 0x00420740 value * 255 truncated
bool __cdecl KeyAvailable();                // Creatures2.exe 0x00420750 the keyboard queue is not empty
int __cdecl GetKey();                       // Creatures2.exe 0x00420770 the next queued key (sign-extended), 0 when empty
void __cdecl QueueKey(char key);             // Creatures2.exe 0x004207a0 (also declared in sfc_view.h) dropped when the queue is full
void __cdecl SetHelpTarget(Object* object, int maxLength, BYTE flags);  // Creatures2.exe 0x004207d0 (also in pointer_tool.h)
void __cdecl ClearHelpTarget(Object* object);  // Creatures2.exe 0x00420800 (also in pointer_tool.h) back to g_pointer when it is object
void __cdecl HandleTypedKey();              // Creatures2.exe 0x00420840 one queued key into g_helpText, the help target told
const char* __cdecl GetCategoryName(int category);  // Creatures2.exe 0x00420980 "me (0)" .. "shee (39)", else "<n>"
// Creatures2.exe 0x004209b0 (also declared in sfc_app.h) path = dir + name + the user's three-letter language abbreviation + ext, else
// its first two letters, else the first file matching two letters and one more, else dir + name + ext; FALSE when no
// such file exists (or the locale has no abbreviation)
BOOL __cdecl FindLanguageFile(LPCSTR dir, LPCSTR name, LPCSTR ext, CString* path);

extern char g_keyBuffer[16];        // Creatures2.exe 0x004799f8 the macro keyboard queue (a ring)
extern char* g_keyHead;             // Creatures2.exe 0x0047179c where QueueKey writes
extern char* g_keyTail;             // Creatures2.exe 0x004717a0 where GetKey reads
extern Object* g_helpTarget;        // Creatures2.exe 0x00479a08 the object typed text goes to
extern char g_helpText[0x50];       // Creatures2.exe 0x00479a0c the typed text
extern char g_dataFilePath[0x80];   // Creatures2.exe 0x00479a5c the path FindDataFile returns
extern int g_helpLength;            // Creatures2.exe 0x00479be8 its length
extern int g_helpMaxLength;         // Creatures2.exe 0x00471794 (0x24)
extern BYTE g_helpFlags;            // Creatures2.exe 0x00471798 the allowed characters (0xef): 1 letters, 2 space / '_', 4 '?', 8 '!',
                                    // 0x10 punctuation, 0x20 digits, 0x40 '-', 0x80 accented letters
extern const char* g_categoryNames[40];  // Creatures2.exe 0x004717a4
extern char g_categoryNameBuffer[16];    // Creatures2.exe 0x00479bf4

extern char g_fileName[];      // Creatures2.exe 0x00471788 the name template, initially "####.###"
extern char g_filePath[];      // Creatures2.exe 0x00479adc the path MakeFilePath returns
extern char g_lastFilePath[];  // Creatures2.exe 0x00480034 a copy of the last path built
extern unsigned char* g_app;   // Creatures2.exe 0x00481e00 the application object: its directory table (char[0x104] entries) starts at +0x120
