// Creatures2.exe progress user-interface thread (CProgressThread).
//
// A Windows user-interface thread whose main window is a modeless CProgressDialog (template 0xcd), so that the
// progress window keeps repainting while the game is busy with a long job. Members are in src/progress_thread.cpp.
#pragma once
#include "progress_dlg.h"
#include "layout_check.h"

// The thread object that owns a progress dialog. It is not deleted automatically when it ends.
class CProgressThread : public CWinThread {  // vtable 0x004659ac, CRuntimeClass 0x00465970, 0x6c bytes
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();          // 0x00444ff0
    static const CRuntimeClass classCProgressThread;   // 0x00465970 (schema 0xffff; its _GetBaseClass, 0x00445050,
                                                       // returns RUNTIME_CLASS(CWinThread))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00445060

    BYTE m_threadData[0x6c - 0x2c];  // +0x2c the rest of CWinThread, not modelled

    CProgressThread();                                 // 0x00445070
    virtual ~CProgressThread();                        // 0x00445120 (scalar deleting destructor 0x00445100)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // 0x00445150, vtable +0x30
    virtual BOOL InitInstance();                       // vtable +0x58: 0x0041ec80 (return TRUE, folded; not hooked)
    virtual int ExitInstance();                        // 0x00445130, vtable +0x70

    static const AFX_MSGMAP messageMap;                // 0x00465988 (no entries)
};
VALIDATE_SIZE(CProgressThread, 0x6c);
