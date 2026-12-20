// EcologyKit.exe "Advanced Settings" dialog (the name is ours): dialog resource 0x86 (list 0x3ea, edits
// Family 0x3eb / Genus 0x3ec / Species 0x3ed / Name 0x3f0, buttons Add / Replace 0x3ee, Delete 0x3ef, Reset 0x3f1)
// editing the AgentSchema (src/agent_schema.h). Members are in src/advanced_dialog.cpp.
// ORIGINAL QUIRK: dead code: nothing constructs the dialog (no CDialog constructor is even imported), so the linker dropped its
// constructor, vtable, GetMessageMap and DoDataExchange; it kept the message map 0x0040d568 (entries 0x0040d570) with
// _GetBaseMessageMap 0x00401000 and the four handlers, and FillList, which they call. The size is unknown (no
// constructor or operator new); the offsets come from the handlers.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class AgentSchema;

class CAdvancedDialog : public CDialog {
public:
    AgentSchema* m_schema;  // +0x60
    CListCtrl m_list;       // +0x64 control 0x3ea
    CString m_name;         // +0xa4 edit 0x3f0
    CString m_genus;        // +0xa8 edit 0x3ec
    CString m_family;       // +0xac edit 0x3eb
    CString m_species;      // +0xb0 edit 0x3ed

    void FillList();                                    // 0x00401010
    void OnClickList(NMHDR* pNMHDR, LRESULT* pResult);  // NM_CLICK 0x3ea, 0x004011f0
    void OnAddReplace();                                // BN_CLICKED 0x3ee, 0x00401360
    void OnDelete();                                    // BN_CLICKED 0x3ef, 0x004015b0
    void OnReset();                                     // BN_CLICKED 0x3f1, 0x00401650

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x00401000
    static const AFX_MSGMAP_ENTRY _messageEntries[];          // 0x0040d570
    static const AFX_MSGMAP messageMap;                       // 0x0040d568
};
VALIDATE_OFFSET(CAdvancedDialog, m_schema, 0x60);
VALIDATE_OFFSET(CAdvancedDialog, m_list, 0x64);
VALIDATE_OFFSET(CAdvancedDialog, m_name, 0xa4);
VALIDATE_OFFSET(CAdvancedDialog, m_genus, 0xa8);
VALIDATE_OFFSET(CAdvancedDialog, m_family, 0xac);
VALIDATE_OFFSET(CAdvancedDialog, m_species, 0xb0);
