// GraveyardKit.exe: the "Groovy" easter-egg tab, a colour-cycling animation unlocked by a special
// epitaph. Class declaration: src/groovy_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CGroovyPage, CPropertyPage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00407910 scalar deleting destructor, the catch funclet 0x00407a2b
// (OnInitDialog).
// Identical-code folding: CGroovyPage::_GetBaseClass is CBasePage::_GetBaseClass (0x00401060: &CPropertyPage's record),
// _GetBaseMessageMap is CBasePage::_GetBaseMessageMap (0x00401130: &CPropertyPage::messageMap) and DoDataExchange is
// CBasePage::DoDataExchange (0x00401120: empty); the record, the map and the vtable reference those functions, so this
// unit keeps copies of them without rows (the rows are CBasePage's: src/base_page.cpp).
// No relative has this class.
#include <windows.h>
#include <stdlib.h>
#include "groovy_page.h"
#include "mfc_gdi.h"
#include "kit.h"

// RE_CLASS(CGroovyPage)
// RE_HOOK(CreateObject, 0x00407840)
// RE_HOOK(GetRuntimeClass, 0x004078a0)
// RE_HOOK(CGroovyPage, 0x004078b0)
// RE_HOOK(~CGroovyPage, 0x00407930)
// RE_HOOK(GetMessageMap, 0x00407990)
// RE_HOOK(OnInitDialog, 0x004079a0)
// RE_HOOK(OnTimer, 0x00407a40)
// RE_HOOK(Animate, 0x00407a70)
// RE_HOOK(OnSetActive, 0x00407ba0)
// RE_HOOK(OnKillActive, 0x00407bd0)
// RE_HOOK(OnPaint, 0x00407c00)

static const UINT IDD_GROOVY = 0x87;           // dialog "Groovy" (no controls)
static const UINT kTimerId = 0x2a;
static const UINT kFirstInterval = 50;         // ms: the timer OnInitDialog starts
static const UINT kInterval = 100;             // ms: the timer OnSetActive starts when none runs
static const int kCanvasFormat = 6;            // Dib::Create: 24-bit BGR
static const int kSquaresPerTick = 10;
static const int kSquareSize = 64;
static const int kRandMax = 0x7fff;            // MSVC's RAND_MAX (rand() is 0..32767)
// the tick counter's phases: green up to 49, red up to 99, blue up to 149 (then back to 0)
static const int kRedFrom = 50;
static const int kBlueFrom = 100;
static const int kRestartAt = 150;
// Dib::Tint shifts every channel by (value - 0x80): the phase's colour channel gains 4, the other two lose 2
static const int kChannelUp = 0x84;
static const int kChannelDown = 0x7e;

int CGroovyPage::s_tick = 0;

static CRuntimeClass* __stdcall CGroovyPage_GetBaseClass()  // folded into CBasePage::_GetBaseClass in the binary
{
    return RUNTIME_CLASS(CPropertyPage);
}
static const AFX_MSGMAP* __stdcall CGroovyPage_GetBaseMessageMap()  // folded into CBasePage::_GetBaseMessageMap
{
    return &CPropertyPage::messageMap;
}

const CRuntimeClass CGroovyPage::classCGroovyPage = {
    "CGroovyPage", sizeof(CGroovyPage), 0xFFFF, &CGroovyPage::CreateObject, &CGroovyPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CGroovyPage::_messageEntries[] = {
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CGroovyPage::OnTimer},
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)&CGroovyPage::OnPaint},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CGroovyPage::messageMap = {&CGroovyPage_GetBaseMessageMap, &CGroovyPage::_messageEntries[0]};

// MFC factory (IMPLEMENT_DYNCREATE).
// 0x00407840
CObject* __stdcall CGroovyPage::CreateObject()
{
    return new CGroovyPage;
}

// MFC runtime-class boilerplate: returns this class's record.
// 0x004078a0
CRuntimeClass* CGroovyPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CGroovyPage);
}

// Builds the page from dialog 0x87.
// 0x004078b0: no timer yet (the canvas is created by OnInitDialog)
CGroovyPage::CGroovyPage()
    : CPropertyPage(IDD_GROOVY)
{
    m_timer = 0;
}

// Members clean themselves up.
// 0x00407930
CGroovyPage::~CGroovyPage()
{
    // Intentionally empty: the compiler destroys m_canvas (Dib::~Dib 0x00402ca0) and the CPropertyPage base. A running
    // timer is not killed here (OnKillActive kills it).
}

// MFC message-map boilerplate: returns this class's map.
// 0x00407990
const AFX_MSGMAP* CGroovyPage::GetMessageMap() const
{
    return &CGroovyPage::messageMap;
}

// No dialog controls to exchange.
// folded copy (no row here): GraveyardKit.exe's body is CBasePage::DoDataExchange 0x00401120 (`ret 4`), CGroovyPage's
// vtable slot +0x8c points there
void CGroovyPage::DoDataExchange(CDataExchange* pDX)
{
}

// Makes the off-screen picture and starts the animation timer.
// 0x004079a0: a canvas the size of the page's client area, then the 50 ms timer. CDialog::OnInitDialog runs before the try
// (its result is not used); a CKitException from Dib::Create is shown and the timer is not started. Always TRUE.
BOOL CGroovyPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();

    try {
        CRect client;
        GetClientRect(&client);
        m_canvas.Create(client.Width(), client.Height(), kCanvasFormat);
        m_timer = SetTimer(kTimerId, kFirstInterval, NULL);
    } catch (CKitException e) {
        e.Show();
    }
    return TRUE;
}

// WM_TIMER: advances the animation.
// 0x00407a40: the page's own timer animates; every WM_TIMER then goes to the default handling
void CGroovyPage::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == m_timer)
        Animate();
    CPropertyPage::OnTimer(nIDEvent);
}

// One animation step: tints ten random squares and repaints.
// 0x00407a70: ten squares at random places, tinted with the phase's colour, then the canvas is painted onto the page
void CGroovyPage::Animate()
{
    int red, green, blue;

    // ORIGINAL QUIRK: the counter is incremented before the test and reset to 0 after tick 150, so the green phase lasts
    // 49 ticks (1..49), the red 50 and the blue 51 (100..150)
    if (++s_tick < kRedFrom) {
        red = kChannelDown;
        green = kChannelUp;
        blue = kChannelDown;
    } else if (s_tick < kBlueFrom) {
        red = kChannelUp;
        green = kChannelDown;
        blue = kChannelDown;
    } else {
        red = kChannelDown;
        green = kChannelDown;
        blue = kChannelUp;
        if (s_tick >= kRestartAt)
            s_tick = 0;
    }
    COLORREF colour = RGB(red, green, blue);

    for (int i = 0; i < kSquaresPerTick; i++) {
        // the canvas size is read again for every square; a bottom-up DIB has a negative height
        int x = rand() * (m_canvas.info->bmiHeader.biWidth - (kSquareSize + 1)) / kRandMax;
        int y = rand() * (abs(m_canvas.info->bmiHeader.biHeight) - (kSquareSize + 1)) / kRandMax;
        m_canvas.Tint(x, y, kSquareSize, kSquareSize, colour);
    }

    CDC* dc = GetDC();
    // ORIGINAL BUG: the window DC from GetDC is never released (no ReleaseDC): every tick leaks one
    if (dc != NULL)
        m_canvas.Paint(dc, 0, 0, 0, 0, -1, -1);
}

// The tab is shown: (re)starts the animation timer.
// 0x00407ba0: the 100 ms timer unless one runs (the 50 ms one OnInitDialog started keeps running at the first activation)
BOOL CGroovyPage::OnSetActive()
{
    // ORIGINAL QUIRK: the first activation keeps OnInitDialog's 50 ms timer, every later one starts a 100 ms timer
    if (m_timer == 0)
        m_timer = SetTimer(kTimerId, kInterval, NULL);
    return CPropertyPage::OnSetActive();
}

// The tab is left: stops the animation timer.
// 0x00407bd0
BOOL CGroovyPage::OnKillActive()
{
    if (m_timer != 0) {
        KillTimer(m_timer);
        m_timer = 0;
    }
    return CPropertyPage::OnKillActive();
}

// WM_PAINT: draws the current picture.
// 0x00407c00
void CGroovyPage::OnPaint()
{
    CPaintDC dc(this);
    m_canvas.Paint(&dc, 0, 0, 0, 0, -1, -1);
}
