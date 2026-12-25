// HealthKit.exe brain monitor page: a picture of the brain whose regions light up with the selected creature's lobe
// activity. Class declaration: src/brain_monitor_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CBrainMonitorPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00404290 the scalar deleting destructor; m_lobeImages is constructed
// inline (SpriteFile's implicit constructor: the CArray vtable 0x00410b00 and four zeroes); 0x00404950 / 0x00404970 are the
// CArray<Sprite*, Sprite*> deleting / inline destructors emitted in this object.
// Identical-code folding: CBrainMonitorPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401070),
// CBrainMonitorPage::_GetBaseMessageMap is CBasePage::GetMessageMap (0x00401140); DoDataExchange is the body at 0x00404320
// (CCoverPage::DoDataExchange's row), SetSheet the one at 0x0040ad90 (CNewFitnessPage::SetSheet's), OnCreate the one at
// 0x00407d50 (CDoctorsPage's range): none of the three has a row here.
#include <windows.h>
#include <stdlib.h>
#include "brain_monitor_page.h"
#include "health_sheet.h"
#include "kit.h"
#include "macro_reply.h"

// RE_CLASS(CBrainMonitorPage)
// RE_HOOK(CreateObject, 0x004040e0)
// RE_HOOK(GetRuntimeClass, 0x00404140)
// RE_HOOK(CBrainMonitorPage, 0x00404150)
// RE_HOOK(~CBrainMonitorPage, 0x004042b0)
// RE_HOOK(GetMessageMap, 0x00404330)
// RE_HOOK(OnInitDialog, 0x00404340)
// RE_HOOK(OnSetActive, 0x004044b0)
// RE_HOOK(OnKillActive, 0x004044d0)
// RE_HOOK(OnTimer, 0x004044f0)
// RE_HOOK(EnableTimer, 0x00404520)
// RE_HOOK(Update, 0x00404570)
// RE_HOOK(DrawLobes, 0x00404800)
// RE_HOOK(OnPaint, 0x004048d0)

static const UINT IDD_BRAIN_MONITOR = 0x83;
static const int kAppletDataDirectory = 3;          // CBaseSheet::GetDirectory
static const char kBrainFile[] = "Brain.bmp";
static const char kLobeImagesFile[] = "lobes.s16";
static const char kNeuronActivityMacro[] = "inst,dde: nact,endm";

static const UINT kBrainTimer = 0x4f;
static const UINT kTimerPeriod = 500;               // ms
static const int kNotShown = -1;                    // Lobe::shownImage

// The "nact" reply: a count, then five numbers per lobe: its neuron count, flags, one unused number, the lobe's
// activity and one more unused number. Bit 0 of the flags: the activity is a level already, otherwise a sum over the
// neurons. At most ten lobes are read; the levels are 0..255.
static const int kReplyLobes = 10;
static const int kActivityIsLevel = 1;
static const int kMaxLevel = 255;
static const int kLevels = 256;
// Gains of the quieter lobes (the levels are clamped to 255 after scaling)
static const int kGainX64 = 64;
static const int kGainX32 = 32;
static const int kGainX4 = 4;
static const int kGainX2 = 2;

// Where the regions are in Brain.bmp
static const POINT kLobePositions[CBrainMonitorPage::kLobes] = {
    {0x81, 0x06}, {0x33, 0xa4}, {0xc6, 0x3f}, {0x18, 0x0f}, {0x8b, 0x7b}, {0x7c, 0x46}, {0x1d, 0x6f}};

static int Clamp(int level)
{
    return level > kMaxLevel ? kMaxLevel : level;
}

// ---- class records ---------------------------------------------------------------------------------------------
static CRuntimeClass* __stdcall CBrainMonitorPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CBrainMonitorPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CBrainMonitorPage::classCBrainMonitorPage = {
    "CBrainMonitorPage", sizeof(CBrainMonitorPage), 0xFFFF, &CBrainMonitorPage::CreateObject,
    &CBrainMonitorPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CBrainMonitorPage::_messageEntries[] = {
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CBrainMonitorPage::OnTimer},
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CBrainMonitorPage::OnCreate},
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CBrainMonitorPage::OnPaint},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBrainMonitorPage::messageMap = {&CBrainMonitorPage_GetBaseMessageMap,
                                                  &CBrainMonitorPage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x004040e0
CObject* __stdcall CBrainMonitorPage::CreateObject()
{
    return new CBrainMonitorPage;
}

// MFC runtime-class plumbing.
// 0x00404140
CRuntimeClass* CBrainMonitorPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CBrainMonitorPage);
}

// Page for dialog template 0x83; places the seven regions, none drawn yet.
// 0x00404150
CBrainMonitorPage::CBrainMonitorPage() : CBasePage(IDD_BRAIN_MONITOR, 0)
{
    m_sheet = NULL;
    m_timerId = 0;
    m_offsetX = 0;
    m_offsetY = 0;
    for (int i = 0; i < kLobes; i++) {
        m_lobes[i].x = kLobePositions[i].x;
        m_lobes[i].y = kLobePositions[i].y;
        m_lobes[i].firstImage = i * kLobeImages;
        m_lobes[i].image = m_lobes[i].firstImage;
        m_lobes[i].shownImage = kNotShown;
    }
}

// Nothing to do here.
// 0x004042b0
CBrainMonitorPage::~CBrainMonitorPage()
{
    // Intentionally empty: the compiler destroys m_lobeImages and m_brain, then the CBasePage base. The timer is not
    // killed here (the window is gone by now).
}

// identical-code folded into CNewFitnessPage::SetSheet (0x0040ad90)
void CBrainMonitorPage::SetSheet(CHealthSheet* sheet)
{
    m_sheet = sheet;
}

// identical-code folded into 0x00404320 (CCoverPage::DoDataExchange's row): the page has no controls
void CBrainMonitorPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
}

// MFC message-map plumbing.
// 0x00404330
const AFX_MSGMAP* CBrainMonitorPage::GetMessageMap() const
{
    return &CBrainMonitorPage::messageMap;
}

// Loads Brain.bmp and lobes.s16 and starts the half-second updates.
// 0x00404340: loads the picture and the region images, centres the picture, starts the updates. Always TRUE.
BOOL CBrainMonitorPage::OnInitDialog()
{
    CBasePage::OnInitDialog();
    CString directory;
    try
    {
        directory = m_sheet->GetDirectory(kAppletDataDirectory);
        m_brain.LoadBmp(directory + kBrainFile);
        m_lobeImages.Load(directory + kLobeImagesFile);
        RECT client;
        GetClientRect(&client);
        const BITMAPINFOHEADER& picture = m_brain.info->bmiHeader;
        m_offsetX = (client.right - client.left - picture.biWidth) / 2;
        m_offsetY = (client.bottom - client.top - abs(picture.biHeight)) / 2;
        SetBackground(m_sheet->m_background.hBitmap);
        EnableTimer(TRUE);
    }
    catch (CKitException e)
    {
        e.Show();
    }
    return TRUE;
}

// The page was brought to the front: restarts the updates.
// 0x004044b0
BOOL CBrainMonitorPage::OnSetActive()
{
    BOOL active = CBasePage::OnSetActive();
    if (active)
        EnableTimer(TRUE);
    return active;
}

// The page is being left: stops the updates.
// 0x004044d0
BOOL CBrainMonitorPage::OnKillActive()
{
    BOOL canLeave = CBasePage::OnKillActive();
    if (canLeave)
        EnableTimer(FALSE);
    return canLeave;
}

// WM_TIMER: refreshes the regions.
// 0x004044f0
void CBrainMonitorPage::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == m_timerId)
        Update();
    CBasePage::OnTimer(nIDEvent);
}

// Starts or stops the half-second update timer.
// 0x00404520
void CBrainMonitorPage::EnableTimer(BOOL enable)
{
    if (enable) {
        if (m_timerId == 0)
            m_timerId = SetTimer(kBrainTimer, kTimerPeriod, NULL);
    } else if (m_timerId != 0) {
        KillTimer(m_timerId);
        m_timerId = 0;
    }
}

// Asks the game how active each brain lobe is and picks each region's brightness.
// 0x00404570: with an owner and the game running, reads the lobes' activity levels and picks each region's image:
// image = first image + level * 6 / 256, from the level of one lobe (scaled up for the quieter lobes) or of two
// lobes together. Region <- reply lobe: 0 <- 8, 1 <- 6, 2 <- 7, 3 <- 5 and 6, 4 <- 1, 5 <- 9, 6 <- 3 and 4 (0 and 2 unused).
void CBrainMonitorPage::Update()
{
    try
    {
        if (!m_sheet->m_hasOwner || m_sheet->m_paused)
            return;
        int levels[kReplyLobes];
        for (int i = 0; i < kReplyLobes; i++)
            levels[i] = 0;
        LPCSTR reply = m_sheet->m_game.SendMacro(kNeuronActivityMacro);
        if (!IsReplyValid(reply))
            return;
        int count = ReadReplyInt(&reply);
        for (int i = 0; i < count && i < kReplyLobes; i++) {
            int neurons = ReadReplyInt(&reply);
            int flags = ReadReplyInt(&reply);
            ReadReplyInt(&reply);
            int activity = ReadReplyInt(&reply);
            ReadReplyInt(&reply);
            if (flags & kActivityIsLevel)
                levels[i] = activity;
            else
                // FIXED (was ORIGINAL BUG): avoid division by zero when a lobe has no neurons
                levels[i] = neurons > 0 ? activity / neurons : 0;
            if (levels[i] < 0)
                levels[i] = 0;
            else if (levels[i] > kMaxLevel)
                levels[i] = kMaxLevel;
        }
        m_lobes[0].image = m_lobes[0].firstImage + Clamp(levels[8] * kGainX64) * kLobeImages / kLevels;
        m_lobes[1].image = m_lobes[1].firstImage + levels[6] * kLobeImages / kLevels;
        m_lobes[2].image = m_lobes[2].firstImage + levels[7] * kLobeImages / kLevels;
        // FIXED (was ORIGINAL BUG): scale the sum of both clamped levels by kLobeImages so images 4 and 5 can show
        m_lobes[3].image = m_lobes[3].firstImage + ((Clamp(levels[5] * kGainX4) + Clamp(levels[6] * kGainX4)) * kLobeImages) / (2 * kLevels);
        m_lobes[4].image = m_lobes[4].firstImage + levels[1] * kLobeImages / kLevels;
        m_lobes[5].image = m_lobes[5].firstImage + Clamp(levels[9] * kGainX2) * kLobeImages / kLevels;
        // FIXED (was ORIGINAL BUG): scale the sum of both clamped levels by kLobeImages (same fix as region 3)
        m_lobes[6].image = m_lobes[6].firstImage + ((Clamp(levels[3] * kGainX32) + Clamp(levels[4] * kGainX32)) * kLobeImages) / (2 * kLevels);
        DrawLobes();
    }
    catch (CKitException e)
    {
        e.Show();
    }
}

// Draws the regions that changed.
// 0x00404800: draws the regions whose image changed into the picture, then copies just those rectangles to the screen
void CBrainMonitorPage::DrawLobes()
{
    if (!m_brain.IsValid())
        return;
    int imageCount = m_lobeImages.images.GetSize();
    for (int i = 0; i < kLobes; i++) {
        const Lobe& lobe = m_lobes[i];
        // FIXED (was ORIGINAL BUG): bounds-check lobe.image against loaded images before indexing m_lobeImages.images
        if (lobe.image != lobe.shownImage && lobe.image >= 0 && lobe.image < imageCount)
            m_lobeImages.images[lobe.image]->Draw(&m_brain, lobe.x, lobe.y);
    }
    CDC* pDC = GetDC();
    if (pDC == NULL)
        return;
    for (int i = 0; i < kLobes; i++) {
        Lobe& lobe = m_lobes[i];
        if (lobe.image != lobe.shownImage && lobe.image >= 0 && lobe.image < imageCount) {
            const Sprite* image = m_lobeImages.images[lobe.image];
            m_brain.Paint(pDC, m_offsetX + lobe.x, m_offsetY + lobe.y, lobe.x, lobe.y, image->width, image->height);
            lobe.shownImage = lobe.image;
        }
    }
    ReleaseDC(pDC);
}

// identical-code folded into 0x00407d50 (CDoctorsPage's range)
int CBrainMonitorPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CBasePage::OnCreate(lpCreateStruct) == -1)
        return -1;
    return 0;
}

// WM_PAINT: draws the brain picture.
// 0x004048d0
void CBrainMonitorPage::OnPaint()
{
    CPaintDC dc(this);
    if (m_brain.IsValid())
        m_brain.Paint(&dc, m_offsetX, m_offsetY, 0, 0, -1, -1);
}
