// GraveyardKit.exe: the gravestone window, drawing a dead creature's engraved stone and letting the
// player pick its photo and write its epitaph. Class declaration: src/grave_wnd.h.
// Message map from BEGIN_MESSAGE_MAP(CGraveWnd, CWnd) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004054b0 scalar deleting destructor; the catch funclets 0x004058e4
// (OnCreate), 0x004061bd (LoadPhotos), 0x0040631f (OnNextPhoto), 0x004063ae (OnPreviousPhoto); the out-of-line inlines of
// the members' classes: 0x00406460 / 0x00406480 CArray<Sprite*, Sprite*> (SpriteFile's) deleting / plain destructor,
// 0x004064e0 / 0x00406500 CGdiObject (the CFont's base) deleting / plain destructor, 0x00406550 CEdit deleting destructor.
// Identical-code folding: CGraveWnd::_GetBaseMessageMap is folded into CIconLabel::_GetBaseMessageMap 0x0040a030 (both
// return &CWnd::messageMap; the kept copy sits in icon_label.obj); this is the class's own copy, without a row.
#include <windows.h>
#include <stdlib.h>
#include "grave_wnd.h"
#include "kit.h"

// RE_CLASS(CGraveWnd)
// RE_HOOK(CGraveWnd, 0x00405320)
// RE_HOOK(~CGraveWnd, 0x004054d0)
// RE_HOOK(GetMessageMap, 0x004055b0)
// RE_HOOK(Create, 0x004055c0)
// RE_HOOK(OnCreate, 0x00405620)
// RE_HOOK(OnPaint, 0x00405910)
// RE_HOOK(PreCreateWindow, 0x00406010)
// RE_HOOK(SetRecord, 0x00406030)
// RE_HOOK(SetEditable, 0x00406070)
// RE_HOOK(LoadPhotos, 0x004060d0)
// RE_HOOK(OnMouseMove, 0x00406210)
// RE_HOOK(OnEpitaphChange, 0x00406220)
// RE_HOOK(OnNextPhoto, 0x004062a0)
// RE_HOOK(OnPreviousPhoto, 0x00406330)
// RE_HOOK(UpdateControls, 0x004063c0)

static const char kGraveFileName[] = "Grave.bmp";        // in the Applet Data directory
static const char kAlbumFileFormat[] = "Photo_%s.s16";   // in the History directory, %s = the moniker
static const char kDateFormat[] = "%d %b %Y";
static const char kDateSeparator[] = ": ";
static const UINT IDS_BORN = 0x65;                       // "Born"
static const UINT IDS_DIED = 0x66;                       // "Died"
static const int kNoPhoto = -1;                          // CCreatureRegister::m_value44 without a photo

// the stone's layout (Grave.bmp's client coordinates: the constructor)
static const int kDiedLineOffset = 16;                   // the "Died" line under the "Born" line
static const int kButtonWidth = 30;                      // the photo buttons, kButtonGap from the photo
static const int kButtonHeight = 32;
static const int kButtonGap = 2;

static const DWORD kEpitaphStyle = WS_CHILD | WS_BORDER | ES_WANTRETURN | ES_MULTILINE | ES_CENTER;  // created hidden
static const DWORD kButtonStyle = WS_CHILD | WS_BORDER;                                             // created hidden
static const UINT kTextFormat = DT_NOPREFIX | DT_WORDBREAK | DT_CENTER;
// the engraving: a light edge below, a dark edge above, the text itself
static const COLORREF kHighlight = RGB(180, 180, 180);
static const COLORREF kShadow = RGB(0, 0, 0);
static const COLORREF kEngraving = RGB(112, 112, 112);
static const int kFontHeight = 16;

const AFX_MSGMAP_ENTRY CGraveWnd::_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CGraveWnd::OnCreate},
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CGraveWnd::OnPaint},
    {WM_MOUSEMOVE, 0, 0, 0, 49 /* AfxSig_vwp */, (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CGraveWnd::OnMouseMove},
    {WM_COMMAND, EN_CHANGE, IDC_EPITAPH, IDC_EPITAPH, 12 /* AfxSig_vv */, (AFX_PMSG)&CGraveWnd::OnEpitaphChange},
    {WM_COMMAND, BN_CLICKED, IDC_NEXT_PHOTO, IDC_NEXT_PHOTO, 12 /* AfxSig_vv */, (AFX_PMSG)&CGraveWnd::OnNextPhoto},
    {WM_COMMAND, BN_CLICKED, IDC_PREVIOUS_PHOTO, IDC_PREVIOUS_PHOTO, 12 /* AfxSig_vv */, (AFX_PMSG)&CGraveWnd::OnPreviousPhoto},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CGraveWnd::messageMap = {&CGraveWnd::_GetBaseMessageMap, &CGraveWnd::_messageEntries[0]};

// MFC message-map boilerplate: base map is CWnd's.
// folded into CIconLabel::_GetBaseMessageMap 0x0040a030 (that row's)
const AFX_MSGMAP* __stdcall CGraveWnd::_GetBaseMessageMap()
{
    return &CWnd::messageMap;
}

// Sets the stone's fixed layout (positions within Grave.bmp); no creature yet.
// 0x00405320
CGraveWnd::CGraveWnd()
{
    m_record = NULL;
    m_editable = FALSE;
    m_epitaphRect = CRect(30, 224, 210, 279);
    m_nameRect = CRect(48, 29, 192, 47);
    m_datesRect = CRect(20, 48, 220, 83);
    m_photoRect = CRect(60, 83, 180, 223);  // 120 x 140: a photo
}

// Members clean themselves up.
// 0x004054d0
CGraveWnd::~CGraveWnd()
{
    // Body is empty: the vtable store (0x0040cbf0), the members' destructors (the CFont's inline: DeleteObject) and
    // CWnd::~CWnd are compiler-generated.
}

// MFC message-map boilerplate: returns this class's map.
// 0x004055b0
const AFX_MSGMAP* CGraveWnd::GetMessageMap() const
{
    return &CGraveWnd::messageMap;
}

// Remembers the image folders and creates the child window.
// 0x004055c0: the window itself is created with an empty name; OnCreate resizes it to Grave.bmp, centred in rect
BOOL CGraveWnd::Create(LPCSTR imageDir, LPCSTR photoDir, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID)
{
    m_imageDir = imageDir;
    m_photoDir = photoDir;
    m_area = rect;
    return CWnd::Create(NULL, "", dwStyle, rect, pParentWnd, nID, NULL);
}

// WM_CREATE: sizes the window to the stone and builds the hidden edit box, buttons and font.
// 0x00405620: loads the stone (twice: the plain copy and the canvas), takes its size centred in m_area, creates the
// (hidden) epitaph box and photo buttons and the engraving font; a CKitException is shown and fails the creation
int CGraveWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CWnd::OnCreate(lpCreateStruct) == -1)
        return -1;

    try {
        m_background.LoadBmp(m_imageDir + kGraveFileName);
        m_canvas.LoadBmp(m_imageDir + kGraveFileName);

        CRect rect(0, 0, m_background.info->bmiHeader.biWidth, abs(m_background.info->bmiHeader.biHeight));
        DWORD exStyle = GetExStyle();  // named: MSVC evaluates AdjustWindowRectEx's arguments right to left
        DWORD style = GetStyle();
        if (::AdjustWindowRectEx(&rect, style, FALSE, exStyle))
            SetWindowPos(NULL, m_area.left + (m_area.Width() - rect.Width()) / 2,
                         m_area.top + (m_area.Height() - rect.Height()) / 2, rect.Width(), rect.Height(),
                         SWP_NOZORDER | SWP_NOACTIVATE);

        rect = m_epitaphRect;
        ::AdjustWindowRectEx(&rect, kEpitaphStyle, FALSE, 0);
        m_epitaph.Create(kEpitaphStyle, rect, this, IDC_EPITAPH);

        rect.left = m_photoRect.left - kButtonGap - kButtonWidth;
        rect.right = rect.left + kButtonWidth;
        rect.top = m_photoRect.top;
        rect.bottom = m_photoRect.top + kButtonHeight;
        ::AdjustWindowRectEx(&rect, kButtonStyle, FALSE, 0);
        m_previous.Create("<", kButtonStyle, rect, this, IDC_PREVIOUS_PHOTO);

        rect.left = m_photoRect.right + kButtonGap;
        rect.right = rect.left + kButtonWidth;
        rect.top = m_photoRect.top;
        rect.bottom = m_photoRect.top + kButtonHeight;
        ::AdjustWindowRectEx(&rect, kButtonStyle, FALSE, 0);
        m_next.Create(">", kButtonStyle, rect, this, IDC_NEXT_PHOTO);

        LOGFONT logFont;  // only the first character of the face name is set
        logFont.lfHeight = kFontHeight;
        logFont.lfWidth = 0;
        logFont.lfEscapement = 0;
        logFont.lfOrientation = 0;
        logFont.lfWeight = FW_BOLD;
        logFont.lfItalic = FALSE;
        logFont.lfUnderline = FALSE;
        logFont.lfStrikeOut = FALSE;
        logFont.lfCharSet = ANSI_CHARSET;
        logFont.lfOutPrecision = OUT_TT_PRECIS;
        logFont.lfClipPrecision = CLIP_TT_ALWAYS;
        logFont.lfQuality = PROOF_QUALITY;
        logFont.lfPitchAndFamily = VARIABLE_PITCH | FF_SWISS;
        logFont.lfFaceName[0] = '\0';
        if (!m_font.CreateFontIndirect(&logFont)) {
            char text[512];
            throw CKitException(*(CKitException*)FormatString(text, "Error: Couldn't create an appropriate font"));
        }
        m_epitaph.SetFont(&m_font);
    }
    catch (CKitException e) {
        e.Show();
        return -1;
    }
    return 0;
}

// WM_PAINT: draws the stone, the chosen photo and the engraved text.
// 0x00405910: the canvas (with the photo, or the stone restored where it goes), then the engraved name, dates and (unless
// the edit box shows it) epitaph; without a creature the plain stone
void CGraveWnd::OnPaint()
{
    CString text;
    CPaintDC dc(this);
    if (m_record == NULL) {
        m_background.Paint(&dc, 0, 0, 0, 0, -1, -1);
        return;
    }

    CFont* oldFont = dc.SelectObject(&m_font);
    int photo = m_record->m_value44;
    // ORIGINAL QUIRK: the kNoPhoto test is redundant (the >= 0 test excludes it too)
    if (photo != kNoPhoto && photo >= 0 && photo < m_photos.images.GetSize())
        m_photos.images[photo]->DrawOpaque(&m_canvas, m_photoRect.left, m_photoRect.top);
    else
        m_background.BlitTo(&m_canvas, m_photoRect.left, m_photoRect.top, m_photoRect.left, m_photoRect.top,
                            m_photoRect.Width(), m_photoRect.Height());
    m_canvas.Paint(&dc, 0, 0, 0, 0, -1, -1);
    dc.SetBkMode(TRANSPARENT);

    // the creature's text is assigned through its LPCSTR (CString::operator=(LPCSTR), as in the original)
    // CWnd::IsWindowVisible (afxwin2.inl) written out: the shared header has no member (it would hide the Win32 function
    // that CBaseSheet::OnSize calls unqualified)
    if (!::IsWindowVisible(m_epitaph.m_hWnd)) {
        text = (LPCSTR)m_record->m_text40;
        dc.SetTextColor(kHighlight);
        dc.DrawText(text, m_epitaphRect + CPoint(0, 1), kTextFormat);
        dc.SetTextColor(kShadow);
        dc.DrawText(text, m_epitaphRect + CPoint(0, -1), kTextFormat);
        dc.SetTextColor(kEngraving);
        dc.DrawText(text, &m_epitaphRect, kTextFormat);
    }

    text = (LPCSTR)m_record->m_name;
    dc.SetTextColor(kHighlight);
    dc.DrawText(text, m_nameRect + CPoint(0, 1), kTextFormat);
    dc.SetTextColor(kShadow);
    dc.DrawText(text, m_nameRect + CPoint(0, -1), kTextFormat);
    dc.SetTextColor(kEngraving);
    dc.DrawText(text, &m_nameRect, kTextFormat);

    CTime time = m_record->m_birthTime;
    text.LoadString(IDS_BORN);
    text += kDateSeparator;
    text += time.Format(kDateFormat);
    dc.SetTextColor(kHighlight);
    dc.DrawText(text, m_datesRect + CPoint(0, 1), kTextFormat);
    dc.SetTextColor(kShadow);
    dc.DrawText(text, m_datesRect + CPoint(0, -1), kTextFormat);
    dc.SetTextColor(kEngraving);
    dc.DrawText(text, &m_datesRect, kTextFormat);

    time = m_record->m_time48;
    text.LoadString(IDS_DIED);
    text += kDateSeparator;
    text += time.Format(kDateFormat);
    dc.SetTextColor(kHighlight);
    dc.DrawText(text, m_datesRect + CPoint(0, kDiedLineOffset + 1), kTextFormat);
    dc.SetTextColor(kShadow);
    dc.DrawText(text, m_datesRect + CPoint(0, kDiedLineOffset - 1), kTextFormat);
    dc.SetTextColor(kEngraving);
    dc.DrawText(text, m_datesRect + CPoint(0, kDiedLineOffset), kTextFormat);

    if (oldFont != NULL)
        dc.SelectObject(oldFont);
}

// Gives the window a thin sunken border.
// 0x00406010
BOOL CGraveWnd::PreCreateWindow(CREATESTRUCT& cs)
{
    cs.dwExStyle |= WS_EX_STATICEDGE;
    return CWnd::PreCreateWindow(cs);
}

// Shows a creature's stone (NULL: a blank one) and loads its photo album.
// 0x00406030
void CGraveWnd::SetRecord(CCreatureRegister* record)
{
    m_record = record;
    if (record != NULL)
        m_epitaph.SetWindowText(record->m_text40);
    LoadPhotos();
    Invalidate();
    UpdateControls();
}

// Turns editing (epitaph box and photo buttons) on or off.
// 0x00406070: the New Deaths page's "Preview" check box (editable = unchecked)
void CGraveWnd::SetEditable(BOOL editable)
{
    m_editable = editable;
    if (editable) {
        if (m_record != NULL)
            m_epitaph.SetWindowText(m_record->m_text40);
    } else {
        m_epitaph.ShowWindow(SW_HIDE);  // ORIGINAL QUIRK: redundant: UpdateControls below hides the box too
    }
    Invalidate();
    UpdateControls();
}

// Loads the creature's photo album; a missing album just leaves it empty.
// 0x004060d0: the album History\Photo_<moniker>.s16 (the moniker's four characters are packed into the register's
// m_value04, the first in the low byte); a failed load (no album) leaves it empty. A creature without a photo gets the
// album's first one.
void CGraveWnd::LoadPhotos()
{
    CString fileName;
    CString moniker;
    try {
        m_photos.Clear();
        if (m_record != NULL) {
            DWORD packed = m_record->m_value04;
            moniker += (char)packed;
            packed >>= 8;
            moniker += (char)packed;
            packed >>= 8;
            moniker += (char)packed;
            packed >>= 8;
            moniker += (char)packed;
            fileName.Format(kAlbumFileFormat, (LPCSTR)moniker);
            m_photos.Load(m_photoDir + fileName);
            if (m_record->m_value44 == kNoPhoto && m_photos.images.GetSize() > 0)
                m_record->m_value44 = 0;
        }
    }
    catch (CKitException) {
    }
    Invalidate();
    UpdateControls();
}

// WM_MOUSEMOVE: default handling only.
// 0x00406210
void CGraveWnd::OnMouseMove(UINT nFlags, CPoint point)
{
    CWnd::OnMouseMove(nFlags, point);
}

// The player typed in the epitaph box: copy the text into the creature's record.
// 0x00406220: the edit box's text becomes the creature's epitaph
void CGraveWnd::OnEpitaphChange()
{
    CString text;
    if (m_record != NULL) {
        m_epitaph.GetWindowText(text);
        m_record->m_text40 = (LPCSTR)text;
    }
}

// ">" button: show the next photo in the album.
// 0x004062a0: the album's next photo (none for an empty album)
void CGraveWnd::OnNextPhoto()
{
    if (m_record != NULL) {
        try {
            int count = m_photos.images.GetSize();
            int photo = m_record->m_value44;
            if (count == 0)
                photo = kNoPhoto;
            else if (photo < count - 1)
                photo++;
            m_record->m_value44 = photo;
            InvalidateRect(&m_photoRect, TRUE);
            UpdateControls();
        }
        catch (CKitException e) {  // ORIGINAL QUIRK: nothing in the try throws a CKitException
            e.Show();
        }
    }
}

// "<" button: show the previous photo in the album.
// 0x00406330: the album's previous photo (none for an empty album)
void CGraveWnd::OnPreviousPhoto()
{
    if (m_record != NULL) {
        try {
            int count = m_photos.images.GetSize();
            int photo = m_record->m_value44;
            if (count == 0)
                photo = kNoPhoto;
            else if (photo > 0)
                photo--;
            m_record->m_value44 = photo;
            InvalidateRect(&m_photoRect, TRUE);
            UpdateControls();
        }
        catch (CKitException e) {  // ORIGINAL QUIRK: nothing in the try throws a CKitException
            e.Show();
        }
    }
}

// Shows or hides the editing controls to match the current state.
// 0x004063c0: the photo buttons while editable with an album (each only where there is a photo to go to), the epitaph box
// while editable
void CGraveWnd::UpdateControls()
{
    if (m_editable && m_photos.images.GetSize() != 0 && m_record != NULL) {
        m_next.ShowWindow(m_record->m_value44 < m_photos.images.GetSize() - 1 ? SW_SHOW : SW_HIDE);
        m_previous.ShowWindow(m_record->m_value44 > 0 ? SW_SHOW : SW_HIDE);
    } else {
        m_next.ShowWindow(SW_HIDE);
        m_previous.ShowWindow(SW_HIDE);
    }
    m_epitaph.ShowWindow(m_record != NULL && m_editable ? SW_SHOW : SW_HIDE);
}
