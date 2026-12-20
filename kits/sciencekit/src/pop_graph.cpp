// ScienceKit.exe pop-up graph window (never used: see pop_graph.h). Class declaration: src/pop_graph.h.
// Expanded from IMPLEMENT_DYNCREATE(CPopGraph, CMiniFrameWnd) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// ORIGINAL QUIRK: the whole class is dead code: nothing in ScienceKit.exe creates a CPopGraph (see pop_graph.h).
// Compiler-generated, not reconstructed as source: 0x0040d9f0 scalar deleting destructor.
#include <windows.h>
#include "pop_graph.h"
#include "biochem_page.h"

// RE_CLASS(CPopGraph)
// RE_HOOK(CreateObject, 0x0040d910)
// RE_HOOK(_GetBaseClass, 0x0040d970)
// RE_HOOK(GetRuntimeClass, 0x0040d980)
// RE_HOOK(CPopGraph, 0x0040d990)
// RE_HOOK(~CPopGraph, 0x0040da10)
// RE_HOOK(_GetBaseMessageMap, 0x0040da70)
// RE_HOOK(GetMessageMap, 0x0040da80)
// RE_HOOK(Create, 0x0040da90)
// RE_HOOK(OnCreate, 0x0040dac0)
// RE_HOOK(OnDestroy, 0x0040db20)

static const char kTitle[] = "BioChem";
static const UINT ID_POP_GRAPH = 0;

// ---- class records ---------------------------------------------------------------------------------------------
const CRuntimeClass CPopGraph::classCPopGraph = {
    "CPopGraph", sizeof(CPopGraph), 0xFFFF, &CPopGraph::CreateObject, &CPopGraph::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CPopGraph::_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CPopGraph::OnCreate},
    {WM_DESTROY, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)&CPopGraph::OnDestroy},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CPopGraph::messageMap = {&CPopGraph::_GetBaseMessageMap, &CPopGraph::_messageEntries[0]};

// Creates the window object from its runtime class (IMPLEMENT_DYNCREATE).
// 0x0040d910
CObject* __stdcall CPopGraph::CreateObject()
{
    return new CPopGraph;
}

// MFC runtime-class plumbing: the base class is CMiniFrameWnd.
// 0x0040d970
CRuntimeClass* __stdcall CPopGraph::_GetBaseClass()
{
    return RUNTIME_CLASS(CMiniFrameWnd);
}

// MFC runtime-class plumbing.
// 0x0040d980
CRuntimeClass* CPopGraph::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CPopGraph);
}

// No owner until Create.
// 0x0040d990
CPopGraph::CPopGraph()
{
    m_owner = NULL;
}

// Nothing to do: the graph cleans itself up.
// 0x0040da10
CPopGraph::~CPopGraph()
{
}

// MFC message-map plumbing: the base map is CMiniFrameWnd's.
// 0x0040da70
const AFX_MSGMAP* __stdcall CPopGraph::_GetBaseMessageMap()
{
    return &CMiniFrameWnd::messageMap;
}

// MFC message-map plumbing.
// 0x0040da80
const AFX_MSGMAP* CPopGraph::GetMessageMap() const
{
    return &CPopGraph::messageMap;
}

// Opens the "BioChem" window over `rect`, owned by the biochemistry page.
// 0x0040da90: the owner page is also the window's parent
BOOL CPopGraph::Create(const RECT& rect, CBiochemPage* pOwner)
{
    m_owner = pOwner;
    return CMiniFrameWnd::Create(NULL, kTitle,
                                 WS_POPUP | WS_VISIBLE | WS_CAPTION | WS_SYSMENU | MFS_SYNCACTIVE | MFS_THICKFRAME, rect,
                                 pOwner);
}

// WM_CREATE: creates the graph control.
// 0x0040dac0: the graph fills the client area
int CPopGraph::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CMiniFrameWnd::OnCreate(lpCreateStruct) == -1)
        return -1;
    CRect rect;
    GetClientRect(&rect);
    m_graph.Create(WS_CHILD | WS_VISIBLE, rect, this, ID_POP_GRAPH);
    return 0;
}

// WM_DESTROY: tells the owner page that the window has gone.
// 0x0040db20
void CPopGraph::OnDestroy()
{
    CMiniFrameWnd::OnDestroy();
    // ORIGINAL BUG: m_owner is not checked (NULL when the window was created other than through Create)
    m_owner->OnPopGraphClosed();
}
