// NeuroscienceKit.exe Layout page: a zoomable picture of the selected creature's brain lobes, a list of the lobes with
// their sizes, and, for a clicked neuron, its dendrites drawn as lines and described in two labels.
// Class declaration: src/brain_layout_page.h; the picture is src/brain_layout_wnd.h, the lobe table src/brain_lobes.h.
#include <windows.h>
#include <stdio.h>
#include "brain_layout_page.h"
#include "kit.h"
#include "macro_reply.h"

// RE_CLASS(CBrainLayoutPage)
// RE_HOOK(CreateObject, 0x00405790)
// RE_HOOK(GetRuntimeClass, 0x004057f0)
// RE_HOOK(CBrainLayoutPage, 0x00405800)
// RE_HOOK(~CBrainLayoutPage, 0x00405970)
// RE_HOOK(DoDataExchange, 0x00405a70)
// RE_HOOK(GetMessageMap, 0x00405b30)
// RE_HOOK(SetSheet, 0x00405b40)
// RE_HOOK(OnInitDialog, 0x00405b60)
// RE_HOOK(UpdateLobeList, 0x00405d70)
// RE_HOOK(Refresh, 0x00405ea0)
// RE_HOOK(OnPaint, 0x00406020)
// RE_HOOK(OnHScroll, 0x00406040)
// RE_HOOK(OnVScroll, 0x00406080)
// RE_HOOK(OnCreate, 0x004060c0)
// RE_HOOK(OnSetActive, 0x004060d0)
// RE_HOOK(OnKillActive, 0x004060e0)
// RE_HOOK(OnListNotify, 0x00406100)
// RE_HOOK(OnListClick, 0x00406110)
// RE_HOOK(OnIn, 0x00406190)
// RE_HOOK(OnOut, 0x004061b0)
// RE_HOOK(OnNeuronSelected, 0x004061d0)
// RE_HOOK(OnLobeSelected, 0x00406230)
// RE_HOOK(ShowNeuron, 0x004062b0)

static const UINT kDialogLayout = 0x81;  // dialog template

// MFC runtime-class / message-map plumbing: the base is CBasePage.
static CRuntimeClass* __stdcall CBrainLayoutPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass
{
    return RUNTIME_CLASS(CBasePage);
}

static const AFX_MSGMAP* __stdcall CBrainLayoutPage_GetBaseMessageMap()  // folded into CCoverPage's getter
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CBrainLayoutPage::classCBrainLayoutPage = {
    "CBrainLayoutPage", sizeof(CBrainLayoutPage), 0xFFFF, &CBrainLayoutPage::CreateObject,
    &CBrainLayoutPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CBrainLayoutPage::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)&CBrainLayoutPage::OnPaint},
    {WM_HSCROLL, 0, 0, 0, 29 /* AfxSig_vwwW */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, UINT, CScrollBar*))&CBrainLayoutPage::OnHScroll},
    {WM_VSCROLL, 0, 0, 0, 29 /* AfxSig_vwwW */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, UINT, CScrollBar*))&CBrainLayoutPage::OnVScroll},
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CBrainLayoutPage::OnCreate},
    {WM_NOTIFY, 0xfed2, 0x406, 0x406, 0x26, (AFX_PMSG)&CBrainLayoutPage::OnListNotify},
    // nCode 0xfffe = NM_CLICK on the lobe list (control 0x406)
    {WM_NOTIFY, 0xfffe, 0x406, 0x406, 0x26, (AFX_PMSG)&CBrainLayoutPage::OnListClick},
    {WM_COMMAND, BN_CLICKED, 0x404, 0x404, 0x0c, (AFX_PMSG)&CBrainLayoutPage::OnIn},  // BN_CLICKED is nCode 0
    {WM_COMMAND, BN_CLICKED, 0x416, 0x416, 0x0c, (AFX_PMSG)&CBrainLayoutPage::OnOut},
    // sent by the brain picture (src/brain_layout_wnd.h): WM_NEURON_SELECTED / WM_LOBE_SELECTED
    {WM_USER + 1, 0, 0, 0, 0x0a,
     (AFX_PMSG)(LRESULT (CCmdTarget::*)(WPARAM, LPARAM))&CBrainLayoutPage::OnNeuronSelected},
    {WM_USER + 2, 0, 0, 0, 0x0a,
     (AFX_PMSG)(LRESULT (CCmdTarget::*)(WPARAM, LPARAM))&CBrainLayoutPage::OnLobeSelected},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};

const AFX_MSGMAP CBrainLayoutPage::messageMap = {&CBrainLayoutPage_GetBaseMessageMap,
                                                &CBrainLayoutPage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x00405790
CObject* __stdcall CBrainLayoutPage::CreateObject()
{
    return new CBrainLayoutPage;
}

// MFC runtime-class plumbing.
// 0x004057f0
CRuntimeClass* CBrainLayoutPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CBrainLayoutPage);
}

// A page for dialog 0x81, not yet attached to the sheet.
// 0x00405800
CBrainLayoutPage::CBrainLayoutPage() : CBasePage(kDialogLayout)
{
    m_sheet = NULL;
    m_game = NULL;
}

// Nothing to do: the controls, lobe table and windows are members and clean themselves up.
// 0x00405970
CBrainLayoutPage::~CBrainLayoutPage()
{
    // The compiler destroys controls and embedded window members in reverse declaration order.
}

// Ties the member controls to their dialog controls.
// 0x00405a70
void CBrainLayoutPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, 0x42e, m_outIcon);
    DDX_Control(pDX, 0x42d, m_layoutIcon);
    DDX_Control(pDX, 0x416, m_zoomOut);
    DDX_Control(pDX, 0x404, m_zoomIn);
    DDX_Control(pDX, 0x428, m_class1Label);
    DDX_Control(pDX, 0x427, m_class0Label);
    DDX_Control(pDX, 0x415, m_caption);
    DDX_Control(pDX, 0x406, m_lobeList);
    DDX_Control(pDX, 0x426, m_inIcon);
}

// MFC message-map plumbing.
// 0x00405b30
const AFX_MSGMAP* CBrainLayoutPage::GetMessageMap() const
{
    return &CBrainLayoutPage::messageMap;
}

// Attaches the page to the sheet and its game connection.
// 0x00405b40
void CBrainLayoutPage::SetSheet(CBaseSheet* sheet)
{
    m_sheet = sheet;
    m_game = &sheet->m_game;
}

// Sets up the icons, creates the brain picture in place of the placeholder control 0x415 and the tooltip,
// adds the lobe list's three columns, then loads the creature's brain.
// 0x00405b60
BOOL CBrainLayoutPage::OnInitDialog()
{
    CString text;
    CPropertyPage::OnInitDialog();
    SetBackground(m_sheet->m_background.hBitmap);
    m_layoutIcon.SetIcon(0xa6, TRUE);
    m_outIcon.SetIcon(0xa4, TRUE);
    if (GetDlgItem(0x415) == NULL)
        return TRUE;

    RECT rect;
    ::GetWindowRect(m_caption.m_hWnd, &rect);
    ScreenToClient(&rect);
    if (!m_layout.Create(rect, this, 0))
        return TRUE;
    if (!m_tip.Create(this))
        return TRUE;

    text.LoadString(0xd3);  // column headings: the lobe, its neurons and its dendrites
    m_lobeList.InsertColumn(0, text, 0, 0x78, 0);
    text.LoadString(0xd4);
    m_lobeList.InsertColumn(1, text, 0, 0x46, 1);
    text.LoadString(0xd5);
    m_lobeList.InsertColumn(2, text, 0, 0x46, 2);
    text.LoadString(0xd6);  // the dendrite labels' text before a neuron is chosen
    m_class0Label.SetWindowText(text);
    m_class1Label.SetWindowText(text);
    Refresh();
    return TRUE;
}

// Fills the list with one row per lobe: "n: name", its neuron count and its dendrites per neuron.
// 0x00405d70
void CBrainLayoutPage::UpdateLobeList()
{
    SendMessageA(m_lobeList.m_hWnd, 0x1009, 0, 0);  // LVM_DELETEALLITEMS
    for (int i = 0; i < m_lobes.m_count; ++i) {
        char buffer[64];
        CString name = m_lobes.GetLobeName(i);
        _snprintf(buffer, sizeof(buffer), "%d: %s", i, (LPCSTR)name);
        buffer[sizeof(buffer) - 1] = '\0';

        LVITEM item;
        item.mask = 1;  // LVIF_TEXT
        item.iItem = i;
        item.iSubItem = 0;
        item.pszText = buffer;
        SendMessageA(m_lobeList.m_hWnd, 0x1007, 0, (LPARAM)&item);  // LVM_INSERTITEM

        item.iSubItem = 1;
        _snprintf(buffer, sizeof(buffer), "%d", m_lobes.m_lobes[i].m_width * m_lobes.m_lobes[i].m_height);
        buffer[sizeof(buffer) - 1] = '\0';
        SendMessageA(m_lobeList.m_hWnd, 0x1006, 0, (LPARAM)&item);  // LVM_SETITEM

        item.iSubItem = 2;
        _snprintf(buffer, sizeof(buffer), "%d", m_lobes.m_lobes[i].m_dendriteCount);
        buffer[sizeof(buffer) - 1] = '\0';
        SendMessageA(m_lobeList.m_hWnd, 0x1006, 0, (LPARAM)&item);
    }
}

// Asks the game for the selected creature's lobes ("lobe" macro), shows the totals and redraws the picture and list.
// With no creature selected the table is emptied.
// 0x00405ea0
void CBrainLayoutPage::Refresh()
{
    if (m_hWnd == NULL || m_sheet == NULL || m_game == NULL)
        return;

    if (!m_sheet->m_hasOwner) {
        m_lobes.m_count = 0;
        m_inIcon.ShowWindow(SW_HIDE);
    } else {
        try {  // FuncInfo 0x40ea08: try states 0..2 (the summary string is constructed inside the try)
            CString summary;
            LPCSTR reply = m_game->SendMacro(CString("inst,dde: lobe,endm"));
            if (!IsReplyValid(reply)) {
                m_lobes.m_count = 0;
                m_inIcon.ShowWindow(SW_HIDE);
            } else {
                m_lobes.Read(&reply);

                int neuronCount = 0;
                int dendriteCount = 0;
                for (int i = 0; i < m_lobes.m_count; ++i) {
                    neuronCount += m_lobes.m_lobes[i].m_width * m_lobes.m_lobes[i].m_height;
                    dendriteCount += m_lobes.m_lobes[i].m_dendriteCount;
                }

                m_inIcon.ShowWindow(SW_HIDE);
                summary.Format(0xd7, m_lobes.m_count, neuronCount, dendriteCount);  // lobes, neurons and dendrites in total
                m_inIcon.SetWindowText(summary);
                m_inIcon.ShowWindow(SW_SHOW);
            }
        } catch (CKitException e) {  // catch funclet 0x405fb7, continues at the epilogue 0x406007
            e.Show();
            return;
        }
    }

    m_layout.m_lobes = &m_lobes;
    m_layout.m_selectedLobe = -1;
    m_layout.m_cellX = -1;
    m_layout.m_cellY = -1;
    m_layout.m_dendriteCount = 0;
    ::RedrawWindow(m_layout.m_hWnd, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
    UpdateLobeList();
}

// WM_PAINT: nothing to draw (the background is the wallpaper, the picture paints itself).
// 0x00406020
void CBrainLayoutPage::OnPaint()
{
    CPaintDC dc(this);
}

// Scroll bars: moves the thumb to where it was dropped.
// 0x00406040
void CBrainLayoutPage::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
    if (nSBCode == SB_THUMBPOSITION && pScrollBar != NULL)
        ::SetScrollPos(pScrollBar->m_hWnd, SB_CTL, nPos, TRUE);
    CWnd::OnHScroll(nSBCode, nPos, pScrollBar);
}

// The same for the vertical scroll bar.
// 0x00406080
void CBrainLayoutPage::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
    if (nSBCode == SB_THUMBPOSITION && pScrollBar != NULL)
        ::SetScrollPos(pScrollBar->m_hWnd, SB_CTL, nPos, TRUE);
    CWnd::OnVScroll(nSBCode, nPos, pScrollBar);
}

// WM_CREATE: default handling (this body is shared with CLevelBar::OnCreate).
// 0x004060c0
int CBrainLayoutPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    return CWnd::Default() == -1 ? -1 : 0;
}

// Page shown: default handling.
// 0x004060d0
BOOL CBrainLayoutPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// Page hidden: hides the tooltip.
// 0x004060e0
BOOL CBrainLayoutPage::OnKillActive()
{
    m_tip.Hide();
    return CPropertyPage::OnKillActive();
}

// Lobe list notification 0xfed2: answered with 0, nothing else.
// 0x00406100
void CBrainLayoutPage::OnListNotify(NMHDR* pNMHDR, LRESULT* pResult)
{
    if (pResult != NULL)
        *pResult = 0;
}

// Click in the lobe list: selects the clicked lobe in the picture.
// 0x00406110
void CBrainLayoutPage::OnListClick(NMHDR* pNMHDR, LRESULT* pResult)
{
    const MSG* message = GetCurrentMessage();
    if (message != NULL) {
        CPoint point(message->pt.x, message->pt.y);
        ::ScreenToClient(m_lobeList.m_hWnd, &point);
        int lobe = m_lobeList.HitTest(point);
        if (lobe != -1)
            m_layout.SelectLobe(lobe, TRUE);
    }
    if (pResult != NULL)
        *pResult = 0;
}

// "In" button: zooms the picture in one step.
// 0x00406190
void CBrainLayoutPage::OnIn()
{
    m_layout.SetZoom(m_layout.m_zoom + 1);
}

// "Out" button: zooms the picture out one step.
// 0x004061b0
void CBrainLayoutPage::OnOut()
{
    m_layout.SetZoom(m_layout.m_zoom - 1);
}

// The picture reports a clicked neuron (WM_USER + 1): shows that neuron's dendrites.
// 0x004061d0
LRESULT CBrainLayoutPage::OnNeuronSelected(WPARAM wParam, LPARAM lParam)
{
    int x = m_layout.m_cellX;
    int y = m_layout.m_cellY;
    // FIXED (was ORIGINAL BUG): also reject negative y before the lobe hit test
    if (x >= 0 && x < kBrainSize && y >= 0 && y < kBrainSize) {
        int lobe = m_lobes.HitTest(x, y, NULL);
        if (lobe != -1)
            ShowNeuron(lobe, x - m_lobes.m_lobes[lobe].m_x, y - m_lobes.m_lobes[lobe].m_y);
    }
    return 0;
}

// The picture reports a selected lobe (WM_USER + 2): scrolls to it and highlights its row in the list.
// 0x00406230
LRESULT CBrainLayoutPage::OnLobeSelected(WPARAM wParam, LPARAM lParam)
{
    int selected = m_layout.m_selectedLobe;
    if (selected != -1) {
        SendMessageA(m_lobeList.m_hWnd, 0x1013, selected, 0);  // LVM_ENSUREVISIBLE
        for (int row = 0; row < m_lobes.m_count; ++row) {
            // LOGIC NOTE: ((row != selected) - 1) & 2 is LVIS_SELECTED (2) for the selected row and 0 for the others
            m_lobeList.SetItemState(row, ((row != selected) - 1) & 2, 2);
            SendMessageA(m_lobeList.m_hWnd, 0x102a, row, 0);  // LVM_UPDATE
        }
    }
    return 0;
}

// Asks the game for one neuron's dendrites of both classes ("dend" macro), adds them to the picture as lines,
// describes them in the two labels and names the neuron in the tooltip.
// 0x004062b0
void CBrainLayoutPage::ShowNeuron(int lobeIndex, int x, int y)
{
    CString macro;
    CString text;
    CString tipText;
    m_layout.m_dendriteCount = 0;
    if (m_game == NULL || lobeIndex < 0 || lobeIndex >= m_lobes.m_count)
        return;
    Lobe* lobe = &m_lobes.m_lobes[lobeIndex];
    const int neuron = lobe->m_width * y + x;

    try {
        macro.Format("inst,dde: dend %d %d 0", lobeIndex, neuron);
        LPCSTR reply0 = m_game->SendMacro(macro);
        int count0 = 0;
        if (IsReplyValid(reply0)) {
            count0 = ReadReplyInt(&reply0);
            int source0 = ReadReplyInt(&reply0);  // then three characters per dendrite: source x, source y, strength
            int remaining0 = count0;
            // FIXED (was ORIGINAL BUG): stop on negative count or premature end of reply, and validate source0 against m_lobes.m_count
            while (remaining0 > 0) {
                if (reply0[0] == '\0' || reply0[1] == '\0' || reply0[2] == '\0')
                    break;
                int sourceX = static_cast<unsigned char>(*reply0++) - '0';
                int sourceY = static_cast<unsigned char>(*reply0++) - '0';
                int strength = (static_cast<unsigned char>(*reply0++) - '0') * 4;
                // FIXED (was ORIGINAL BUG): bounds-check source0 (and source1 below) against m_lobes.m_count before indexing m_lobes
                if (source0 >= 0 && source0 < m_lobes.m_count) {
                    const Lobe& source = m_lobes.m_lobes[source0];
                    m_layout.AddDendrite(0, strength, lobe->m_x + x, lobe->m_y + y,
                                         source.m_x + sourceX, source.m_y + sourceY);
                }
                --remaining0;
            }
        }

        macro.Format("inst,dde: dend %d %d 1", lobeIndex, neuron);
        LPCSTR reply1 = m_game->SendMacro(macro);
        int count1 = 0;
        if (IsReplyValid(reply1)) {
            count1 = ReadReplyInt(&reply1);
            int source1 = ReadReplyInt(&reply1);
            int remaining1 = count1;
            // FIXED (was ORIGINAL BUG): stop on negative count or premature end of reply, and validate source1 against m_lobes.m_count
            while (remaining1 > 0) {
                if (reply1[0] == '\0' || reply1[1] == '\0' || reply1[2] == '\0')
                    break;
                int sourceX = static_cast<unsigned char>(*reply1++) - '0';
                int sourceY = static_cast<unsigned char>(*reply1++) - '0';
                int strength = (static_cast<unsigned char>(*reply1++) - '0') * 4;
                if (source1 >= 0 && source1 < m_lobes.m_count) {
                    const Lobe& source = m_lobes.m_lobes[source1];
                    m_layout.AddDendrite(1, strength, lobe->m_x + x, lobe->m_y + y,
                                         source.m_x + sourceX, source.m_y + sourceY);
                }
                --remaining1;
            }
        }

        if (count0 <= 0) {
            text.LoadString(0xd9);
        } else {
            CString sourceName = m_lobes.GetLobeName(lobe->m_source0);
            text.Format(0xd8, count0, (LPCSTR)sourceName, lobe->m_source0);
        }
        m_class0Label.SetWindowText(text);

        if (count1 <= 0) {
            text.LoadString(0xd9);
        } else {
            CString sourceName = m_lobes.GetLobeName(lobe->m_source1);
            text.Format(0xd8, count1, (LPCSTR)sourceName, lobe->m_source1);
        }
        m_class1Label.SetWindowText(text);

        CPoint screen = m_layout.CellToClient(lobe->m_x + x, lobe->m_y + y);
        ::ClientToScreen(m_layout.m_hWnd, &screen);
        // the lobe's name is a temporary, destroyed as soon as Format returns (confirmed on Windows XP)
        tipText.Format(0xda, (LPCSTR)m_lobes.GetLobeName(lobeIndex), neuron);
        m_tip.Show(tipText, screen.x + 16, screen.y - 32, FALSE);  // just above and right of the neuron
        ::RedrawWindow(m_layout.m_hWnd, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
    } catch (CKitException e) {
        e.Show();
    }
}
