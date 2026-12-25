// NeuroscienceKit.exe Activity page: a live picture of the selected creature's brain, showing which neurons fire (green)
// and through which dendrites, refreshed once a second; clicking a neuron fires it in the game.
// Class declaration: src/brain_activity_page.h; the lobe table is src/brain_lobes.h.
// Expanded from IMPLEMENT_DYNCREATE(CBrainActivityPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00403fa0 the scalar deleting destructor, 0x00404440 OnDestroy (a jmp
// to CWnd::OnDestroy; CDecisionLobePage's map uses the same body), 0x004054d0 / 0x004054f0 CPen's scalar deleting /
// implicit destructor (the inline ~CGdiObject of DrawMarker's local pen), 0x00405540 / 0x00405560 CStatic's / CSliderCtrl's
// scalar deleting destructors (their vtables are emitted here: the members are constructed inline), and the catch funclets
// 0x00404402 (OnInitDialog), 0x004044f6 (OnTimer), 0x00404d05 (Refresh), 0x00404e3b (OnLButtonDown), 0x0040546e /
// 0x00405482 (OnSetActive).
// Identical-code folding: the record's _GetBaseClass is CBasePage::GetRuntimeClass 0x00401080 (base_page.cpp's row) and
// the map's _GetBaseMessageMap is CBasePage::GetMessageMap 0x00407540 (in CCoverPage's object: CCoverPage::_GetBaseMessageMap's row).
// The game's replies (Creatures2.exe's macros): "lobe" (BrainLobes::Read), "lneu" (CBrain::DumpFiring: per firing neuron
// three characters x + '0', y + '0', (state >> 2) + '0', then per requested dendrite class a count digit and three
// characters per firing dendrite: the source neuron's x + '0', y + '0' and a strength digit), "fire x y value" (sets a
// neuron's state).
#include <windows.h>
#include "brain_activity_page.h"
#include "kit.h"
#include "macro_reply.h"

// RE_CLASS(CBrainActivityPage)
// RE_HOOK(CreateObject, 0x00403d30)
// RE_HOOK(GetRuntimeClass, 0x00403d90)
// RE_HOOK(CBrainActivityPage, 0x00403da0)
// RE_HOOK(~CBrainActivityPage, 0x00403fc0)
// RE_HOOK(SetSheet, 0x004040f0)
// RE_HOOK(DoDataExchange, 0x00404110)
// RE_HOOK(GetMessageMap, 0x004041f0)
// RE_HOOK(OnInitDialog, 0x00404200)
// RE_HOOK(OnClose, 0x00404420)
// RE_HOOK(OnTimer, 0x00404450)
// RE_HOOK(EnableFiring, 0x00404550)
// RE_HOOK(ReadFiring, 0x00404560)
// RE_HOOK(DrawBrain, 0x00404880)
// RE_HOOK(Refresh, 0x00404b90)
// RE_HOOK(EnableTimer, 0x00404d20)
// RE_HOOK(OnLButtonDown, 0x00404d80)
// RE_HOOK(OnMouseMove, 0x00404e80)
// RE_HOOK(DrawMarker, 0x004050a0)
// RE_HOOK(OnPaint, 0x00405280)
// RE_HOOK(UpdateStrength, 0x00405360)
// RE_HOOK(OnSetActive, 0x00405420)
// RE_HOOK(OnKillActive, 0x004054b0)

static const UINT IDD_ACTIVITY = 0x82;
static const int IDC_CLASS0 = 0x401, IDC_CLASS1 = 0x402, IDC_GRID = 0x40e, IDC_STRENGTH_SLIDER = 0x410;
static const int IDC_STRENGTH_TEXT = 0x414, IDC_CLASS0_ICON = 0x41f, IDC_CLASS1_ICON = 0x420, IDC_GRID_ICON = 0x421;
static const int IDC_FIRE_ICON = 0x423, IDC_FRAME = 0x42c, IDC_STRENGTH_LABEL = 0x42f;
static const UINT IDI_GRID = 0xa3, IDI_CLASS1 = 0xa4, IDI_CLASS0 = 0xa6, IDI_FIRE = 0xa7;

static const UINT kTimerId = 0x49;
static const UINT kTimerPeriod = 1000;      // ms
static const int kGridSize = 64;            // the brain grid is 64 x 64 neurons (brain_layout_wnd.h kBrainSize)
static const int kCell = 5;                 // pixels per neuron
static const int kDibSize = 320;            // the picture: 64 neurons of 5 pixels, square
static const int kDibFormat = 6;            // 24-bit (Dib::Create)
static const int kShownWidth = 320;         // the part painted on the page
static const int kShownHeight = 240;
static const int kMaxStrengthPercent = 125; // the slider's range 0..125
static const int kStartStrengthPercent = 100;
static const int kTickFrequency = 10;
static const int kFullStrength = 255;       // m_strength at 100 %; from here the marker is red

static const COLORREF kBlack = RGB(0, 0, 0);
static const COLORREF kGridColour = RGB(0, 0x2d, 0);
static const BYTE kLobeGrey = 0x60, kInputLobeGrey = 0x96;  // lobes without / with cell-rule flag 1
static const int kMinDendriteBrightness = 0x80;
static const COLORREF kFullMarker = RGB(255, 0, 0);
static const COLORREF kMarker = RGB(255, 255, 0);
static const COLORREF kIdleMarker = RGB(192, 192, 192);

static const char kFiringMacro[] = "inst,dde: lneu %d,endm";   // %d: 1 class 0 dendrites, 2 class 1 dendrites
static const char kLobesMacro[] = "inst,dde: lobe,endm";
static const char kFireMacro[] = "inst,fire %d %d %d,endm";    // x, y, strength
static const char kTipFormat[] = "%s (%d)";                    // lobe name, neuron
static const char kPercentFormat[] = "%d%%";
static const char kOverPercentFormat[] = "%d%% (!!!)";

// ---- DECLARE_DYNCREATE / message map -----------------------------------------------------------------------------
// MFC runtime-class / message-map plumbing: the base is CBasePage.
static CRuntimeClass* __stdcall CBrainActivityPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass 0x00401080
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CBrainActivityPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap 0x00407540
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CBrainActivityPage::classCBrainActivityPage = {
    "CBrainActivityPage", sizeof(CBrainActivityPage), 0xFFFF, &CBrainActivityPage::CreateObject,
    &CBrainActivityPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CBrainActivityPage::_messageEntries[] = {
    {WM_DESTROY, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)&CBrainActivityPage::OnDestroy},
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CBrainActivityPage::OnTimer},
    {WM_CLOSE, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)&CBrainActivityPage::OnClose},
    {WM_LBUTTONDOWN, 0, 0, 0, 49 /* AfxSig_vwp */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CBrainActivityPage::OnLButtonDown},
    {WM_MOUSEMOVE, 0, 0, 0, 49 /* AfxSig_vwp */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CBrainActivityPage::OnMouseMove},
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)&CBrainActivityPage::OnPaint},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBrainActivityPage::messageMap = {&CBrainActivityPage_GetBaseMessageMap,
                                                   &CBrainActivityPage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x00403d30
CObject* __stdcall CBrainActivityPage::CreateObject()
{
    return new CBrainActivityPage;
}

// MFC runtime-class plumbing.
// 0x00403d90
CRuntimeClass* CBrainActivityPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CBrainActivityPage);
}

// A page for dialog 0x82 with empty readings, no neuron under the mouse and firing disabled.
// 0x00403da0
// The members are built in declaration order (the lobe table's 64 inline Lobe constructors clear each lobe's rectangle and
// flags only); m_unused3dc / m_unused33e8 and the dendrite lists are left as they are.
CBrainActivityPage::CBrainActivityPage() : CBasePage(IDD_ACTIVITY)
{
    m_sheet = NULL;
    m_game = NULL;
    m_timer = 0;
    m_unused3d8 = 0;
    m_ticks = 0;
    m_cellX = -1;
    m_cellY = -1;
    m_strength = 0;
    m_canFire = FALSE;
    m_dibX = 0;
    m_dibY = 0;
    m_dendrite0Count = 0;
    m_dendrite1Count = 0;
    m_current = m_neurons[0];
    m_previous = m_neurons[1];
    memset(m_current, 0, kActivityNeurons);
    memset(m_previous, 0, kActivityNeurons);
}

// Nothing to do: the members clean themselves up.
// 0x00403fc0
CBrainActivityPage::~CBrainActivityPage()
{
    // Intentionally empty: the compiler destroys the members in reverse order (m_dib, m_tip, m_images, the buttons, the
    // slider, the statics, m_strengthLabel), then the CBasePage base.
}

// Attaches the page to the sheet and its game connection.
// 0x004040f0
void CBrainActivityPage::SetSheet(CBaseSheet* sheet)
{
    m_sheet = sheet;
    m_game = &sheet->m_game;
}

// Ties the member controls to their dialog controls.
// 0x00404110
void CBrainActivityPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_STRENGTH_LABEL, m_strengthLabel);
    DDX_Control(pDX, IDC_FRAME, m_frame);
    DDX_Control(pDX, IDC_GRID_ICON, m_gridIcon);
    DDX_Control(pDX, IDC_FIRE_ICON, m_fireIcon);
    DDX_Control(pDX, IDC_CLASS1_ICON, m_class1Icon);
    DDX_Control(pDX, IDC_CLASS0_ICON, m_class0Icon);
    DDX_Control(pDX, IDC_STRENGTH_TEXT, m_strengthText);
    DDX_Control(pDX, IDC_STRENGTH_SLIDER, m_strengthSlider);
    DDX_Control(pDX, IDC_GRID, m_grid);
    DDX_Control(pDX, IDC_CLASS1, m_class1);
    DDX_Control(pDX, IDC_CLASS0, m_class0);
}

// MFC message-map plumbing.
// 0x004041f0
const AFX_MSGMAP* CBrainActivityPage::GetMessageMap() const
{
    return &CBrainActivityPage::messageMap;
}

// Sets up the icons, check boxes (all on) and strength slider, creates the picture and tooltip, then loads the brain.
// 0x00404200
// The picture is centred in the frame control by its shown size (320 x 240); the base's result is not used.
BOOL CBrainActivityPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    try {
        SetBackground(m_sheet->m_background.hBitmap);
        m_class0Icon.SetIcon((HICON)::LoadImage(AfxGetResourceHandle(), MAKEINTRESOURCE(IDI_CLASS0), IMAGE_ICON, 0, 0, 0));
        m_class1Icon.SetIcon((HICON)::LoadImage(AfxGetResourceHandle(), MAKEINTRESOURCE(IDI_CLASS1), IMAGE_ICON, 0, 0, 0));
        m_gridIcon.SetIcon((HICON)::LoadImage(AfxGetResourceHandle(), MAKEINTRESOURCE(IDI_GRID), IMAGE_ICON, 0, 0, 0));
        m_fireIcon.SetIcon((HICON)::LoadImage(AfxGetResourceHandle(), MAKEINTRESOURCE(IDI_FIRE), IMAGE_ICON, 0, 0, 0));
        m_class0.SetCheck(1);
        m_class1.SetCheck(1);
        m_grid.SetCheck(1);
        m_strengthSlider.SetRange(0, kMaxStrengthPercent, FALSE);
        m_strengthSlider.SetPos(kStartStrengthPercent);
        m_strengthSlider.SetTicFreq(kTickFrequency);
        m_strength = 1;  // UpdateStrength sets the real value on the first tick
        m_dib.Create(kDibSize, kDibSize, kDibFormat);
        CRect frame;
        m_frame.GetWindowRect(&frame);
        ScreenToClient(&frame);
        m_dibX = (frame.right - frame.left - kShownWidth) / 2 + frame.left;
        m_dibY = (frame.bottom - frame.top - kShownHeight) / 2 + frame.top;
        m_tip.Create(this);
        Refresh();
    }
    catch (CKitException e) {
        e.Show();
    }
    return TRUE;
}

// WM_CLOSE: stops the timer.
// 0x00404420
void CBrainActivityPage::OnClose()
{
    EnableTimer(FALSE);
    CWnd::OnClose();
}

// WM_DESTROY: default handling.
// compiler-generated jmp in the binary (0x00404440)
void CBrainActivityPage::OnDestroy()
{
    CWnd::OnDestroy();
}

// WM_TIMER (once a second): reads the firing neurons and redraws the picture.
// 0x00404450
// Every tick (while the game has an owner and is not paused) the picture is redrawn; the neurons are read every second
// tick. A CKitException stops the timer before it is shown.
void CBrainActivityPage::OnTimer(UINT nIDEvent)
{
    if (m_timer != 0 && nIDEvent == m_timer && m_sheet != NULL) {
        try {
            UpdateStrength();
            if (m_sheet->m_hasOwner && !m_sheet->m_paused) {
                if (++m_ticks > 1) {
                    m_ticks = 0;
                    ReadFiring();
                }
                DrawBrain();
                if (m_cellX != -1 && m_cellY != -1)
                    DrawMarker(m_cellX, m_cellY, TRUE);
            }
        }
        catch (CKitException e) {
            if (m_timer != 0) {
                KillTimer(m_timer);
                m_timer = 0;
            }
            e.Show();
        }
    }
    CWnd::OnTimer(nIDEvent);
}

// Allows clicks to fire neurons.
// 0x00404550
void CBrainActivityPage::EnableFiring()
{
    m_canFire = TRUE;
}

// Asks the game which neurons are firing now ("lneu" macro), with their firing dendrites of the checked classes.
// 0x00404560
// The buffers swap (m_previous keeps the last reading, never read again) and the new one is cleared, as are both dendrite
// lists; then, for each firing neuron of the reply, its level (4 * the state digit; 0 stored as 1) and, per checked class,
// its firing dendrites (the first 128 of each class are kept). The reply's characters are unsigned.
void CBrainActivityPage::ReadFiring()
{
    CString macro;
    if (m_sheet->m_hasOwner) {
        BOOL class0 = m_class0.GetCheck() != 0;
        BOOL class1 = m_class1.GetCheck() != 0;
        BYTE* reading = m_previous;
        m_previous = m_current;
        m_current = reading;
        memset(reading, 0, kActivityNeurons);
        m_dendrite0Count = 0;
        m_dendrite1Count = 0;
        int classes = 0;
        if (class0)
            classes = 1;
        if (class1)
            classes |= 2;
        macro.Format(kFiringMacro, classes);
        const BYTE* p = (const BYTE*)m_game->SendMacro(macro);
        if (IsReplyValid((LPCSTR)p)) {
            while (*p != '\0') {
                // FIXED (was ORIGINAL BUG): ensure all three characters of a neuron record are present before reading
                if (p[0] == '\0' || p[1] == '\0' || p[2] == '\0')
                    break;
                int x = *p++ - '0';
                int y = *p++ - '0';
                BYTE level = (BYTE)((*p++ - '0') * 4);
                if (level == 0)
                    level = 1;
                // FIXED (was ORIGINAL BUG): range-check x and y against kGridSize before writing m_current
                if (x >= 0 && x < kGridSize && y >= 0 && y < kGridSize)
                    m_current[y * kGridSize + x] = level;
                if (class0) {
                    if (*p == '\0')
                        break;
                    int count = *p++ - '0';
                    while (count-- > 0) {
                        if (p[0] == '\0' || p[1] == '\0' || p[2] == '\0')
                            break;
                        int sourceX = *p++ - '0';
                        int sourceY = *p++ - '0';
                        int strength = (*p++ - '0') * 4;
                        if (m_dendrite0Count < kMaxActivityDendrites) {
                            m_dendrites0[m_dendrite0Count].m_x = x;
                            m_dendrites0[m_dendrite0Count].m_y = y;
                            m_dendrites0[m_dendrite0Count].m_sourceX = sourceX;
                            m_dendrites0[m_dendrite0Count].m_sourceY = sourceY;
                            m_dendrites0[m_dendrite0Count].m_strength = strength;
                            m_dendrite0Count++;
                        }
                    }
                }
                if (class1) {
                    if (*p == '\0')
                        break;
                    int count = *p++ - '0';
                    while (count-- > 0) {
                        if (p[0] == '\0' || p[1] == '\0' || p[2] == '\0')
                            break;
                        int sourceX = *p++ - '0';
                        int sourceY = *p++ - '0';
                        int strength = (*p++ - '0') * 4;
                        if (m_dendrite1Count < kMaxActivityDendrites) {
                            m_dendrites1[m_dendrite1Count].m_x = x;
                            m_dendrites1[m_dendrite1Count].m_y = y;
                            m_dendrites1[m_dendrite1Count].m_sourceX = sourceX;
                            m_dendrites1[m_dendrite1Count].m_sourceY = sourceY;
                            m_dendrites1[m_dendrite1Count].m_strength = strength;
                            m_dendrite1Count++;
                        }
                    }
                }
            }
        }
    }
}

// Draws the picture: grid, lobes, dendrites and firing neurons.
// 0x00404880
// Black, the grid (63 lines each way, every 5 pixels from 0), each lobe's outline (lighter grey for cell-rule flag 1),
// the dendrites of each checked class (red / blue, brightness the strength but at least 128, as a byte), then each firing
// neuron as a 5 x 5 square (green: level + 64, at most 255); the picture is then painted on the window.
void CBrainActivityPage::DrawBrain()
{
    if (!m_dib.IsValid())
        return;
    m_dib.FillRect(0, 0, kDibSize, kDibSize, kBlack);
    if (m_grid.GetCheck()) {
        for (int y = 0; y < (kGridSize - 1) * kCell; y += kCell)
            m_dib.DrawLine(0, y, kDibSize - 1, y, kGridColour);
        for (int x = 0; x < (kGridSize - 1) * kCell; x += kCell)
            m_dib.DrawLine(x, 0, x, kDibSize - 1, kGridColour);
    }
    // FIXED (was ORIGINAL BUG): BrainLobes::BrainLobes() now initialises m_count to 0 (and clamp defensively to kMaxLobes)
    int lobeCount = m_lobes.m_count < kMaxLobes ? m_lobes.m_count : kMaxLobes;
    for (int i = 0; i < lobeCount; i++) {
        const Lobe& lobe = m_lobes.m_lobes[i];
        BYTE grey = (lobe.m_flags & 1) ? kInputLobeGrey : kLobeGrey;
        COLORREF colour = RGB(grey, grey, grey);
        m_dib.DrawLine(lobe.m_x * kCell, lobe.m_y * kCell, (lobe.m_x + lobe.m_width) * kCell - 1, lobe.m_y * kCell, colour);
        m_dib.DrawLine((lobe.m_x + lobe.m_width) * kCell - 1, lobe.m_y * kCell, (lobe.m_x + lobe.m_width) * kCell - 1,
                       (lobe.m_y + lobe.m_height) * kCell - 1, colour);
        m_dib.DrawLine((lobe.m_x + lobe.m_width) * kCell - 1, (lobe.m_y + lobe.m_height) * kCell - 1, lobe.m_x * kCell,
                       (lobe.m_y + lobe.m_height) * kCell - 1, colour);
        m_dib.DrawLine(lobe.m_x * kCell, (lobe.m_y + lobe.m_height) * kCell - 1, lobe.m_x * kCell, lobe.m_y * kCell, colour);
    }
    if (m_class0.GetCheck()) {
        for (int i = 0; i < m_dendrite0Count; i++) {
            const ActivityDendrite& d = m_dendrites0[i];
            int brightness = d.m_strength;
            if (brightness < kMinDendriteBrightness)
                brightness = kMinDendriteBrightness;
            else if (brightness > 255)
                brightness = 255;
            m_dib.DrawLine(d.m_x * kCell, d.m_y * kCell, d.m_sourceX * kCell, d.m_sourceY * kCell, RGB(brightness, 0, 0));
        }
    }
    if (m_class1.GetCheck()) {
        for (int i = 0; i < m_dendrite1Count; i++) {
            const ActivityDendrite& d = m_dendrites1[i];
            int brightness = d.m_strength;
            if (brightness < kMinDendriteBrightness)
                brightness = kMinDendriteBrightness;
            else if (brightness > 255)
                brightness = 255;
            m_dib.DrawLine(d.m_x * kCell, d.m_y * kCell, d.m_sourceX * kCell, d.m_sourceY * kCell, RGB(0, 0, brightness));
        }
    }
    for (int row = 0; row < kGridSize; row++) {
        for (int column = 0; column < kGridSize; column++) {
            BYTE level = m_current[row * kGridSize + column];
            if (level != 0) {
                if (level > 0xff - 0x40)
                    level = 0xff;
                else
                    level += 0x40;
                m_dib.FillRect(column * kCell, row * kCell, kCell, kCell, RGB(0, level, 0));
            }
        }
    }
    CDC* pDC = GetDC();
    if (pDC != NULL) {
        // ORIGINAL QUIRK: the picture is 320 x 320 but only its top 240 rows are shown (brain rows 48..63 never appear)
        m_dib.Paint(pDC, m_dibX, m_dibY, 0, 0, kShownWidth, kShownHeight);
        ReleaseDC(pDC);
    }
}

// Reloads the selected creature's lobes and restarts the readings (called on set-up and when the creature changes).
// 0x00404b90
// Without a window nothing happens. The timer stops and the dendrite lists empty; with an owner the lobes are read again,
// both readings cleared, the timer restarted and the picture drawn from a fresh reading; without one the picture is
// cleared (by the DIB's own size) and painted.
void CBrainActivityPage::Refresh()
{
    if (m_hWnd != NULL) {
        try {
            EnableTimer(FALSE);
            m_dendrite0Count = 0;
            m_dendrite1Count = 0;
            if (m_sheet->m_hasOwner) {
                LPCSTR reply = m_game->SendMacro(CString(kLobesMacro));
                if (IsReplyValid(reply)) {
                    m_lobes.Read(&reply);
                    memset(m_current, 0, kActivityNeurons);
                    memset(m_previous, 0, kActivityNeurons);
                    EnableTimer(TRUE);
                    ReadFiring();
                    DrawBrain();
                    EnableFiring();
                }
            } else {
                // FIXED (was ORIGINAL QUIRK): removed redundant EnableTimer(FALSE) (already stopped above) and clear stale lobes
                m_lobes.m_count = 0;
                if (m_dib.IsValid()) {
                    m_dib.FillRect(0, 0, m_dib.info->bmiHeader.biWidth, abs(m_dib.info->bmiHeader.biHeight), kBlack);
                    CDC* pDC = GetDC();
                    if (pDC != NULL) {
                        m_dib.Paint(pDC, m_dibX, m_dibY, 0, 0, kShownWidth, kShownHeight);
                        ReleaseDC(pDC);
                    }
                }
            }
        }
        catch (CKitException e) {
            e.Show();
        }
    }
}

// Starts or stops the one-second refresh timer.
// 0x00404d20
void CBrainActivityPage::EnableTimer(BOOL enable)
{
    if (enable) {
        m_ticks = 0;
        m_timer = SetTimer(kTimerId, kTimerPeriod, NULL);
    } else if (m_timer != 0) {
        KillTimer(m_timer);
        m_timer = 0;
    }
}

// Click: fires the neuron under the mouse in the game at the slider's strength ("fire" macro).
// 0x00404d80
// A click on the neuron under the mouse (OnMouseMove) fires it when it lies in a lobe. Without an owner the click is
// not passed on (no Default).
void CBrainActivityPage::OnLButtonDown(UINT nFlags, CPoint point)
{
    CString macro;
    try {
        if (!m_sheet->m_hasOwner)
            return;
        if (m_canFire && m_cellX != -1 && m_cellY != -1 && m_lobes.HitTest(m_cellX, m_cellY, NULL) != -1) {
            macro.Format(kFireMacro, m_cellX, m_cellY, m_strength);
            m_game->SendMacro(macro);
        }
    }
    catch (CKitException e) {
        e.Show();
    }
    Default();
}

// Mouse move: outlines the neuron under the mouse and names it in the tooltip.
// 0x00404e80
// The old neuron's outline is erased; the neuron under the mouse (cell = (point - picture position) / 5, rounded toward
// 0) becomes the current one when it lies in a lobe: outlined, and named in the tooltip 8 pixels right of and 24 above
// the mouse. Elsewhere there is none and the tooltip hides. Without an owner nothing happens (no Default).
void CBrainActivityPage::OnMouseMove(UINT nFlags, CPoint point)
{
    CString text;
    if (!m_sheet->m_hasOwner)
        return;
    int oldX = m_cellX;
    int oldY = m_cellY;
    // FIXED (was ORIGINAL QUIRK): check relative pixel coordinates are inside the shown picture before dividing by kCell
    int relX = point.x - m_dibX;
    int relY = point.y - m_dibY;
    int newX = -1;
    int newY = -1;
    int lobe = -1;
    int neuron = 0;
    if (relX >= 0 && relX < kShownWidth && relY >= 0 && relY < kShownHeight) {
        int x = relX / kCell;
        int y = relY / kCell;
        if (x >= 0 && x < kGridSize && y >= 0 && y < kGridSize) {
            lobe = m_lobes.HitTest(x, y, &neuron);
            if (lobe != -1) {
                newX = x;
                newY = y;
            }
        }
    }
    // FIXED (was ORIGINAL BUG): only erase the old outline when moving to a different cell, so moving within the same
    // neuron does not leave its outline erased until the next tick
    if (newX != oldX || newY != oldY) {
        if (oldX != -1 && oldY != -1)
            DrawMarker(oldX, oldY, FALSE);
        m_cellX = newX;
        m_cellY = newY;
        if (lobe != -1) {
            text.Format(kTipFormat, (LPCSTR)m_lobes.GetLobeName(lobe), neuron);
            DrawMarker(m_cellX, m_cellY, TRUE);
            CPoint screen = point;
            ClientToScreen(&screen);
            screen.x += 8;
            screen.y -= 24;
            m_tip.Show(text, screen.x, screen.y, FALSE);
        } else {
            m_tip.Hide();
        }
    }
    Default();
}

// Draws or erases the outline around one neuron, straight on the window.
// 0x004050a0
// show: the neuron's 7 x 7 outline (around its 5 x 5 square) in the strength's colour (grey when the strength is 0 or
// firing is not enabled yet, red from full strength, else yellow); else the picture's pixels under it painted back.
void CBrainActivityPage::DrawMarker(int x, int y, BOOL show)
{
    CPen pen;
    CDC* pDC = GetDC();
    if (pDC == NULL)
        return;
    COLORREF colour;
    if (m_strength != 0 && m_canFire)
        colour = m_strength >= kFullStrength ? kFullMarker : kMarker;
    else
        colour = kIdleMarker;
    if (!pen.CreatePen(PS_SOLID, 1, colour)) {
        // FIXED (was ORIGINAL BUG): release the window DC before returning on CreatePen failure
        ReleaseDC(pDC);
        return;
    }
    int left = m_dibX + x * kCell;
    int top = m_dibY + y * kCell;
    if (show) {
        CPen* oldPen = pDC->SelectObject(&pen);
        pDC->MoveTo(left - 1, top - 1);
        pDC->LineTo(left - 1, top + kCell);
        pDC->LineTo(left + kCell, top + kCell);
        pDC->LineTo(left + kCell, top - 1);
        pDC->LineTo(left - 1, top - 1);
        if (oldPen != NULL)
            pDC->SelectObject(oldPen);
    } else {
        m_dib.Paint(pDC, left - 1, top - 1, left - m_dibX - 1, top - m_dibY - 1, kCell + 2, kCell + 2);
    }
    ReleaseDC(pDC);
}

// WM_PAINT: draws the sunken frame and the picture.
// 0x00405280
void CBrainActivityPage::OnPaint()
{
    CPaintDC dc(this);
    int edgeX = GetSystemMetrics(SM_CXEDGE);
    int edgeY = GetSystemMetrics(SM_CYEDGE);
    CRect frame(m_dibX - edgeX, m_dibY - edgeY, m_dibX + kShownWidth + edgeX, m_dibY + kShownHeight + edgeY);
    ::DrawEdge(dc.m_hDC, &frame, EDGE_SUNKEN, BF_RECT);
    m_dib.Paint(&dc, m_dibX, m_dibY, 0, 0, kShownWidth, kShownHeight);
}

// Reads the strength slider: m_strength = percent * 255 / 100, and shows the percentage ("(!!!)" above 100 %).
// 0x00405360
void CBrainActivityPage::UpdateStrength()
{
    CString text;
    int percent = m_strengthSlider.GetPos();
    m_strength = percent * kFullStrength / 100;
    if (percent > 100)
        text.Format(kOverPercentFormat, percent);
    else
        text.Format(kPercentFormat, percent);
    m_strengthText.SetWindowText(text);
}

// Page shown: allows firing, takes a reading, draws it and starts the timer.
// 0x00405420
BOOL CBrainActivityPage::OnSetActive()
{
    try {
        EnableFiring();
        ReadFiring();
        DrawBrain();
        EnableTimer(TRUE);
    }
    catch (CKitException e) {
        e.Show();
    }
    return CPropertyPage::OnSetActive();
}

// Page hidden: stops the timer and hides the tooltip.
// 0x004054b0
BOOL CBrainActivityPage::OnKillActive()
{
    EnableTimer(FALSE);
    m_tip.Hide();
    return CPropertyPage::OnKillActive();
}
