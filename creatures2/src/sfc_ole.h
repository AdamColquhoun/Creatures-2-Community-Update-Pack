// CSfcOLE: the game's OLE automation server, "SFC2.OLE". It is the dispatch interface the kits and other external
// tools use to create macro holders (CMacroHolder), load CAOS scripts into them, run them and read back the
// results. Members are in src/sfc_ole.cpp.
#pragma once
#include "mfc_app.h"
#include "macro_holder.h"
#include "layout_check.h"

// {22582D66-4EE0-11D1-8791-0060B07BFA18} the dispatch interface (0x00465d48)
extern const GUID IID_ISfcOLE;

// One CSfcOLE exists per connected client. Handles given to the client are raw CMacroHolder addresses.
class CSfcOLE : public CCmdTarget {  // vtable 0x00465d84, CRuntimeClass 0x00465ba0, 0x3c bytes
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();          // 0x0044b470
    static const CRuntimeClass classCSfcOLE;           // 0x00465ba0 (schema 0xffff; its _GetBaseClass, 0x0044b4d0,
                                                       // returns RUNTIME_CLASS(CCmdTarget))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0044b4e0

    CObList m_holders;    // +0x20 the CMacroHolder objects this server created (owned)

    CSfcOLE();                                         // 0x0044b5a0
    virtual ~CSfcOLE();                                // 0x0044b620 (scalar deleting destructor 0x0044b600)
    virtual void OnFinalRelease();                     // vtable +0x18, 0x0044b6b0
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x0044b4f0
    virtual const AFX_DISPMAP* GetDispatchMap() const; // vtable +0x38, 0x0044b510
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;  // vtable +0x40, 0x0044b530

    BOOL AddHolder(CMacroHolder* holder);              // 0x0044b6c0
    BOOL RemoveHolder(CMacroHolder* holder);           // 0x0044b6e0 removes and deletes it

    // dispatch methods (DISP_FUNCTION, in dispatch map order). The "Macro" ones pass the holder in a VARIANT's
    // byref field; the "Command" ones pass it as a long. All return TRUE on success.
    BOOL RequestMacro(VARIANT* macro, VARIANT* message);   // 0x0044b840
    BOOL ExecuteMacro(VARIANT* macro, VARIANT* script);    // 0x0044b870
    BOOL CreateMacro(VARIANT* type, VARIANT* macro);       // 0x0044b720
    BOOL DestroyMacro(VARIANT* macro, VARIANT* unused);    // 0x0044b800
    BOOL LoadMacro(VARIANT* macro, VARIANT* script);       // 0x0044b810
    long CreateCommand(short type);                        // 0x0044b8a0
    BOOL DestroyCommand(long command);                     // 0x0044b950
    void LoadCommand(long command, LPCSTR script);         // 0x0044b990
    BOOL RequestCommand(long command, BSTR* result);       // 0x0044ba30
    BOOL FireCommand(short type, LPCSTR script, BSTR* result);  // 0x0044baf0

    static const AFX_MSGMAP messageMap;                // 0x00465bb8 (no entries)
    static const AFX_DISPMAP dispatchMap;              // 0x00465bd8
    static const AFX_INTERFACEMAP interfaceMap;        // 0x00465d58
    static COleObjectFactory factory;                  // 0x00480498 IMPLEMENT_OLECREATE(CSfcOLE, "SFC2.OLE", ...)
    static const GUID guid;                            // 0x00465d70 {22582D67-4EE0-11D1-8791-0060B07BFA18}
};
VALIDATE_SIZE(CSfcOLE, 0x3c);
VALIDATE_OFFSET(CSfcOLE, m_holders, 0x20);
