// ScienceKit.exe pop-up graph window: a mini frame ("BioChem") that fills its client area with a CGrapher and tells
// its owner, the biochemistry page, when it is destroyed (CBiochemPage::OnPopGraphClosed clears
// CBiochemPage::m_popGraph). Apparently meant to show the biochemistry graph in a window of its own, but DEAD CODE in
// ScienceKit.exe: nothing creates one. CreateObject 0x0040d910 is reached only through the CRuntimeClass record, which
// only GetRuntimeClass references; the constructor is called only by CreateObject; Create is reached only through the
// vtable; CBiochemPage::m_popGraph is only ever set to NULL (constructor 0x004040d1, OnPopGraphClosed 0x00404820). The
// class is kept as written.
// DECLARE_DYNCREATE / DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x00416cf0 (0x97c bytes), vtable 0x00416d58 (64 slots:
// CMiniFrameWnd's 63 + Create at +0xfc), message map 0x00416d08. Members are in src/pop_graph.cpp.
#pragma once
#include "mfc_app.h"
#include "grapher.h"
#include "layout_check.h"

class CBiochemPage;

class CPopGraph : public CMiniFrameWnd {
public:
    CGrapher m_graph;       // +0x0d0 fills the client area (child id 0)
    CBiochemPage* m_owner;  // +0x978 the page told about the window's end (Create's pOwner), NULL until Create

    CPopGraph();                     // 0x0040d990
    virtual ~CPopGraph();            // 0x0040da10 (scalar deleting destructor 0x0040d9f0)
    // vtable +0xfc (0x0040da90): a visible captioned pop-up owned by the page
    virtual BOOL Create(const RECT& rect, CBiochemPage* pOwner);

    int OnCreate(LPCREATESTRUCT lpCreateStruct);  // WM_CREATE 0x0040dac0
    void OnDestroy();                             // WM_DESTROY 0x0040db20

    static CObject* __stdcall CreateObject();         // 0x0040d910
    static CRuntimeClass* __stdcall _GetBaseClass();  // 0x0040d970
    static const CRuntimeClass classCPopGraph;        // 0x00416cf0
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00 0x0040d980
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x0040da70
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30 0x0040da80
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x00416d10
    static const AFX_MSGMAP messageMap;               // 0x00416d08
};
VALIDATE_SIZE(CPopGraph, 0x97c);
VALIDATE_OFFSET(CPopGraph, m_graph, 0xd0);
VALIDATE_OFFSET(CPopGraph, m_owner, 0x978);
