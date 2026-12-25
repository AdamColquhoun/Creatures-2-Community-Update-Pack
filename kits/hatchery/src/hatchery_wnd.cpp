// Hatchery.exe main window CHatcheryWnd: the nest of up to 16 eggs (the .egg files in the game's Eggs directory).
// Eggs wobble when the mouse passes over them; double-clicking one exports its parents' genomes and sends the game a
// CAOS macro that creates the egg in the world, then the Hatchery closes. Dropping .egg files on the window adds them.
// Declaration: hatchery_wnd.h; game connection: game_link.cpp; drawing: dib.cpp, sprite.cpp, sprite_file.cpp.
#include <windows.h>
#include <time.h>
#include "hatchery_wnd.h"
#include "kit.h"

static const UINT DRAG_QUERY_COUNT = 0xFFFFFFFF;  // DragQueryFile index that returns the file count
// rand() range of the MSVC CRT the program was built with (the host's RAND_MAX may differ).
static const int CRT_RAND_MAX = 0x7fff;

// Images in Omelette.s16: 0..16 eggs, then the shadow, scenery (18..21) and three
// 16-frame icon animations shown over the egg under the mouse.
enum {
    SPRITE_SHADOW = 17,
    SPRITE_ICON0 = 22,  // obv1 == 0
    SPRITE_ICON2 = 38,  // obv1 == 2
    SPRITE_ICON1 = 54   // obv1 == 1
};

static const UINT ANIMATION_TIMER = 67;  // SetTimer id of the 100 ms animation timer (m_timerId)

// RE_CLASS(CHatcheryWnd)
// RE_HOOK(_GetBaseMessageMap, 0x00402910)
// RE_HOOK(GetMessageMap, 0x00402920)
// RE_HOOK(OnPaint, 0x004030f0)
// RE_HOOK(OnTimer, 0x00403160)
// RE_HOOK(OnMouseMove, 0x004035d0)
// RE_HOOK(OnAppAbout, 0x00404740)
// RE_HOOK(OnHelpFinder, 0x004047c0)
// RE_HOOK(BeginModalState, 0x00404c20)
// RE_HOOK(EndModalState, 0x00404c30)
// RE_HOOK(Create, 0x00402930)
// RE_HOOK(OnGameConnect, 0x00402d60)
// RE_HOOK(OnClose, 0x004031b0)
// RE_HOOK(OnDestroy, 0x00403260)
// RE_HOOK(OnLButtonDblClk, 0x004036b0)
// RE_HOOK(SetEggPresent, 0x00404370)
// RE_HOOK(GetDirectory, 0x00402e30)
// RE_HOOK(IsEggFile, 0x00404620)
// RE_HOOK(HatchEgg, 0x00404130)
// RE_HOOK(OnDropFiles, 0x004043c0)
// RE_HOOK(Animate, 0x004032f0)
// RE_HOOK(LoadEgg, 0x00403a80)
// RE_HOOK(LoadEggs, 0x00403810)
// RE_HOOK(ExportEgg, 0x00403d60)
// RE_HOOK(CHatcheryWnd, 0x00402470)
// RE_HOOK(~CHatcheryWnd, 0x00402850)
// RE_HOOK(OnCreate, 0x00402a10)

// Message map 0x004085d0 / entries 0x004085d8 (AfxSig values from the binary).
const AFX_MSGMAP_ENTRY CHatcheryWnd::_messageEntries[] = {
    {0x0001 /* WM_CREATE */, 0, 0, 0, 0x09 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CHatcheryWnd::OnCreate},
    {0x000F /* WM_PAINT */, 0, 0, 0, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CHatcheryWnd::OnPaint},
    {0x0113 /* WM_TIMER */, 0, 0, 0, 0x0d /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CHatcheryWnd::OnTimer},
    {0x0010 /* WM_CLOSE */, 0, 0, 0, 0x0c, (AFX_PMSG)&CHatcheryWnd::OnClose},
    {0x0002 /* WM_DESTROY */, 0, 0, 0, 0x0c, (AFX_PMSG)&CHatcheryWnd::OnDestroy},
    {0x0200 /* WM_MOUSEMOVE */, 0, 0, 0, 0x31 /* AfxSig_vwp */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CHatcheryWnd::OnMouseMove},
    {0x0203 /* WM_LBUTTONDBLCLK */, 0, 0, 0, 0x31, (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CHatcheryWnd::OnLButtonDblClk},
    {0x0111 /* WM_COMMAND */, 0, 0xE140 /* ID_APP_ABOUT */, 0xE140, 0x0c, (AFX_PMSG)&CHatcheryWnd::OnAppAbout},
    {0x0111 /* WM_COMMAND */, 0, 0xE143 /* ID_HELP_FINDER */, 0xE143, 0x0c, (AFX_PMSG)&CHatcheryWnd::OnHelpFinder},
    {0x0233 /* WM_DROPFILES */, 0, 0, 0, 0x0d /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(HDROP))&CHatcheryWnd::OnDropFiles},
    {0x8000 /* WM_APP */, 0, 0, 0, 0x0a /* AfxSig_lwl */,
     (AFX_PMSG)(LRESULT (CCmdTarget::*)(WPARAM, LPARAM))&CHatcheryWnd::OnGameConnect},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CHatcheryWnd::messageMap = {&CHatcheryWnd::_GetBaseMessageMap, &CHatcheryWnd::_messageEntries[0]};

// Base-class link for the message map chain: CWnd's map.
// 0x00402910
const AFX_MSGMAP* __stdcall CHatcheryWnd::_GetBaseMessageMap()
{
    return &CWnd::messageMap;
}

// MFC message-map getter.
// 0x00402920
const AFX_MSGMAP* CHatcheryWnd::GetMessageMap() const
{
    return &CHatcheryWnd::messageMap;
}

// Copies the off-screen background (with the eggs drawn into it) to the window.
// 0x004030f0
void CHatcheryWnd::OnPaint()
{
    CPaintDC dc(this);
    m_background.Paint(&dc, 0, 0, 0, 0, -1, -1);
}

// Animation tick (every 100 ms): redraws the eggs unless the game is paused.
// 0x00403160
void CHatcheryWnd::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == m_timerId && m_gamePaused == 0) {
        Animate();
        RedrawWindow(m_hWnd, &m_animRect, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
        m_tick++;
    }
    Default();
}

// Finds the egg under the mouse: starts its wobble and makes it the one the hover icon is drawn over.
// 0x004035d0
void CHatcheryWnd::OnMouseMove(UINT nFlags, CPoint point)
{
    m_hover = -1;

    // Front to back, so the topmost egg under the mouse becomes m_hover.
    int spriteCount = m_sprites.images.GetSize();
    for (int i = 15; i >= 0; i--) {
        int slot = m_order[i];
        if (slot < m_slotCount && m_slots[slot].present) {
            int img = m_slots[slot].image;
            if (img < 0 || img >= spriteCount || m_sprites.images[img] == NULL)
                continue;
            Sprite* sprite = m_sprites.images[img];
            if (sprite->IsOpaque(point.x - (m_slots[slot].x - sprite->width / 2),
                                 point.y - (m_slots[slot].y - sprite->height))) {
                if (m_slots[slot].highlight == 0) {
                    m_slots[slot].highlight = 10;
                }
                if (m_hover == -1) {
                    m_hover = slot;
                }
            }
        }
    }
    Default();
}

// Help > About: shows the program name and version "1.1" (with official AdvHatchery 1.1 egg description display).
// 0x00404740
void CHatcheryWnd::OnAppAbout()
{
    CString text;
    text.LoadString(101);  // window title / application name
    text += "  ";
    text += "1.1";
    AfxMessageBox(text, MB_ICONINFORMATION, 0);
}

// Help > Help Topics: opens the HTML help through CHatcheryApp::WinHelp.
// 0x004047c0
void CHatcheryWnd::OnHelpFinder()
{
    CWinApp* app = AfxGetApp();
    if (app != NULL)
        app->WinHelp(0, 0);
}

// Disables the window while a modal dialog is up.
// 0x00404c20
void CHatcheryWnd::BeginModalState()
{
    EnableWindow(m_hWnd, FALSE);
}

// Re-enables the window when the modal dialog closes.
// 0x00404c30
void CHatcheryWnd::EndModalState()
{
    EnableWindow(m_hWnd, TRUE);
}

// Registers the window class and creates the fixed-size, drop-target popup window.
// 0x00402930
BOOL CHatcheryWnd::Create()
{
    const DWORD style = WS_POPUP | WS_CAPTION | WS_SYSMENU;
    const DWORD exStyle = WS_EX_CLIENTEDGE | WS_EX_ACCEPTFILES;

    // 320 x 275 client area at (42, 42); OnCreate moves the window to its saved position.
    RECT rect = {42, 42, 362, 317};
    if (!AdjustWindowRectEx(&rect, style, TRUE, exStyle)) {
        return FALSE;
    }

    CString title;
    title.LoadString(101);

    LPCSTR className = AfxRegisterWndClass(CS_VREDRAW | CS_HREDRAW | CS_DBLCLKS, LoadCursor(NULL, IDC_ARROW));
    return CreateEx(exStyle, className, title, style, rect, NULL, 0, NULL);
}

// Posted by OnCreate: connects to the running game, asks whether it is paused, loads the eggs and starts the
// animation timer.
// 0x00402d60
LRESULT CHatcheryWnd::OnGameConnect(WPARAM wParam, LPARAM lParam)
{
    try {
        if (m_game.Connect()) {
            LPCSTR reply = m_game.SendMacro(CString("dde: putv paus"));
            m_gamePaused = (reply[0] == '1');  // the game's pause flag (variable paus)
            LoadEggs();
            Animate();
            m_tick = 0;
            m_timerId = ::SetTimer(m_hWnd, ANIMATION_TIMER, 100, NULL);
        }
    } catch (CKitException e) {
        e.Show();
    }
    return 0;
}

// On close, tells the game to drop this applet instance ("app: quit") and disconnects.
// 0x004031b0
void CHatcheryWnd::OnClose()
{
    CString macro;

    if (m_game.m_lpDispatch != NULL) {
        try {
            if (m_field40 != -1) {
                macro.Format("inst,app: quit %d,endm", m_field40);
                m_game.SendMacro(macro);
            }
        } catch (CKitException) {
        }
        m_game.Disconnect();
    }

    Default();
}

// Saves the window position to the registry ("Location") unless minimised.
// 0x00403260
void CHatcheryWnd::OnDestroy()
{
    if (m_timerId != 0) {
        ::KillTimer(m_hWnd, m_timerId);
        m_timerId = 0;
    }
    try {
        if (!IsIconic(m_hWnd)) {
            RECT r;
            ::GetWindowRect(m_hWnd, &r);

            POINT pos;
            pos.x = r.left;
            pos.y = r.top;

            m_settings.SetBinary8("Location", (BYTE*)&pos);
        }
    }
    catch (CKitException) {
    }

    CWnd::OnDestroy();
}

// Hatches the egg under the mouse: exports its genomes, sends the hatch macro, marks it used and closes.
// 0x004036b0
void CHatcheryWnd::OnLButtonDblClk(UINT nFlags, CPoint point)
{
    if (m_gamePaused != 0) {
        return;
    }

    try {
        // Front to back: hatch the topmost egg under the mouse, then close.
        int spriteCount = m_sprites.images.GetSize();
        for (int k = 15; k >= 0; k--) {
            int slot = m_order[k];
            if (slot < m_slotCount && m_slots[slot].present) {
                int img = m_slots[slot].image;
                if (img < 0 || img >= spriteCount || m_sprites.images[img] == NULL)
                    continue;
                Sprite* sprite = m_sprites.images[img];
                if (sprite->IsOpaque(point.x - (m_slots[slot].x - sprite->width / 2),
                                     point.y - (m_slots[slot].y - sprite->height))) {
                    m_hover = -1;
                    ExportEgg(m_slots[slot].name);
                    HatchEgg(slot);
                    SetEggPresent(slot, FALSE);
                    ::PostMessage(m_hWnd, WM_CLOSE, 0, 0);
                    break;
                }
            }
        }
    }
    catch (CKitException e) {
        e.Show();
    }
    catch (CException* e) {
        e->ReportError(0, 0);
        e->Delete();
    }

    Default();
}

// Shows or hides an egg and records that in the Eggstra key ("Cool and groovy" = unhatched, "Omelette" = used).
// 0x00404370
void CHatcheryWnd::SetEggPresent(int slot, BOOL present)
{
    m_slots[slot].present = present;
    if (present) {
        m_eggKey.SetString(m_slots[slot].name, "Cool and groovy");
    } else {
        m_eggKey.SetString(m_slots[slot].name, "Omelette");
    }
}

// Returns one of the game's directories from HKLM, with a trailing backslash; throws if the value is missing.
// 0x00402e30
CString CHatcheryWnd::GetDirectory(int which)
{
    RegistryKey key;
    CString keyName;
    CString valueName;
    CString dir;

    switch (which) {
    case 0:
        valueName = "Main Directory";
        break;
    case 1:
        valueName = "Genetics Directory";
        break;
    case 2:
        valueName = "Objects Directory";
        break;
    case 3:
        valueName = "Applet Data Directory";
        break;
    case 4:
        valueName = "Images Directory";
        break;
    case 5:
        valueName = "Sounds Directory";
        break;
    case 6:
        valueName = "History Directory";
        break;
    case 7:
        valueName = "Eggs Directory";
        break;
    default: {
        // FIXED (was ORIGINAL QUIRK): reject unknown directory indices instead of querying the key's default value.
        char text[512];
        throw CKitException(*(CKitException*)FormatString(text, "Internal error: unknown directory index %d", which));
    }
    }

    keyName = CString("Software\\CyberLife Technology\\Creatures 2\\1.0");

    key.Open(HKEY_LOCAL_MACHINE, keyName);

    if (!key.QueryString(valueName, dir)) {
        char text[512];
        throw CKitException(*(CKitException*)FormatString(text,
                                                          "Registry error: Could not find \"%s\" under \"HKEY_LOCAL_MACHINE\\%s\"",
                                                          (LPCSTR)valueName, (LPCSTR)keyName));
    }

    if (strcmp(dir.Right(1), "\\") != 0 && strcmp(dir.Right(1), "/") != 0) {
        dir += '\\';
    }

    return CString(dir);  // MSVC 5 has no NRVO: a copy (#535), then ~CString of dir (#800)
}

// TRUE for a file with the .egg extension whose first four bytes are "eggf".
// 0x00404620
BOOL CHatcheryWnd::IsEggFile(LPCSTR path)
{
    CString name(path);

    if (_stricmp(name.Right(4), ".egg") == 0) {
        CFile file(path, CFile::modeRead);
        char signature[4];

        // FIXED (was ORIGINAL BUG): check that all 4 signature bytes were read so short files don't read
        // uninitialised stack bytes.
        UINT nRead = file.Read(signature, 4);
        file.Close();

        if (nRead == 4 &&
            signature[0] == 'e' && signature[1] == 'g' &&
            signature[2] == 'g' && signature[3] == 'f') {
            return TRUE;
        }
    }

    return FALSE;
}

// Sends the game the CAOS macro that creates the egg object in the world (moving the camera there), with the
// parents' genomes and obv1, and lets it fall under gravity.
// 0x00404130
void CHatcheryWnd::HatchEgg(int slot)
{
    CString macro;
    CString tmp;

    macro = "inst,";
    macro += "sys: wtop,sys: cmra 4576 646,";

    tmp.Format("new: simp eggs 8 %d 2000 0,", m_slots[slot].image * 8);
    macro += tmp;

    macro += "pose 3,";
    macro += "setv cls2 2 5 2,";
    macro += "setv attr 195,";

    if (m_slots[slot].father[0] == '\0') {
        tmp.Format("new: gene tokn %c%c%c%c 0 obv0,",
                   m_slots[slot].mother[0], m_slots[slot].mother[1],
                   m_slots[slot].mother[2], m_slots[slot].mother[3]);
    } else {
        tmp.Format("new: gene tokn %c%c%c%c tokn %c%c%c%c obv0,",
                   m_slots[slot].mother[0], m_slots[slot].mother[1],
                   m_slots[slot].mother[2], m_slots[slot].mother[3],
                   m_slots[slot].father[0], m_slots[slot].father[1],
                   m_slots[slot].father[2], m_slots[slot].father[3]);
    }
    macro += tmp;

    tmp.Format("setv obv1 %d,", m_slots[slot].obv1);
    macro += tmp;

    macro += "tick 2400,";
    macro += "dde: hatc,";

    tmp.Format("mvto %d %d,", 4900 + slot * 30, 735);
    macro += tmp;

    macro += "setv grav 1,";
    macro += "endm";

    m_game.SendMacro(macro);
}

// Moves dropped .egg files into the Eggs directory, marks them unhatched and reloads the nest; other files are
// reported (Cancel stops the rest).
// 0x004043c0
void CHatcheryWnd::OnDropFiles(HDROP hDropInfo)
{
    CString target;
    CString message;

    try {
        int count = DragQueryFile(hDropInfo, DRAG_QUERY_COUNT, NULL, 0);
        for (int i = 0; i < count; i++) {
            char path[MAX_PATH] = "";
            char fname[256] = "";
            char ext[256] = "";
            char buf[512];

            if (DragQueryFile(hDropInfo, i, path, MAX_PATH) == 0)
                continue;
            _splitpath(path, NULL, NULL, fname, ext);
            target.Format("%s%s%s", (LPCSTR)GetDirectory(7), fname, ext);

            if (!IsEggFile(path)) {
                message.Format("\"%s\" is not an egg file.", path);
                if (AfxMessageBox(message, MB_OKCANCEL, 0) != IDOK) {
                    break;
                }
            } else {
                // Move the egg into the Eggs directory (unless it is already there).
                if (_stricmp(path, (LPCSTR)target) != 0) {
                    if (!CopyFile(path, target, FALSE)) {
                        throw CKitException(*(CKitException*)FormatString(buf, "Error while copying \"%s\"", path));
                    }
                    if (!DeleteFile(path)) {
                        throw CKitException(*(CKitException*)FormatString(buf, "Error removing \"%s\"", path));
                    }
                }
                message.Format("%s%s", fname, ext);
                m_eggKey.SetString(message, "Cool and groovy");
            }
        }
        LoadEggs();
    }
    catch (CKitException e) {
        e.Show();
    }
    catch (CException* e) {
        e->ReportError(0, 0);
        e->Delete();
    }

    DragFinish(hDropInfo);
    Default();
}

// Draws one animation frame into the background: backdrop, shadows, eggs (with wobble), scenery, hover icon.
// 0x004032f0
void CHatcheryWnd::Animate()
{
    int jitter[16][2];  // per-slot x / y offset of this frame (highlighted eggs wobble)

    m_backdrop.BlitTo(&m_background, m_animRect.left, m_animRect.top, 0, 0,
                      m_animRect.right - m_animRect.left,
                      m_animRect.bottom - m_animRect.top);

    int spriteCount = m_sprites.images.GetSize();

    // Shadows first, back to front, so that no shadow is drawn over an egg.
    for (int k = 0; k < 16; k++) {
        int i = m_order[k];
        if (i >= m_slotCount) {
            continue;
        }
        if (m_slots[i].highlight > 0) {
            // LOGIC NOTE: gives -1, 0 or 1, and 2 only in the rare case rand returns its maximum
            jitter[i][0] = rand() * 3 / CRT_RAND_MAX - 1;
            jitter[i][1] = rand() * 3 / CRT_RAND_MAX - 1;
            m_slots[i].highlight--;
        } else {
            jitter[i][0] = 0;
            jitter[i][1] = 0;
        }
        if (m_slots[i].present && SPRITE_SHADOW < spriteCount && m_sprites.images[SPRITE_SHADOW] != NULL) {
            Sprite* shadow = m_sprites.images[SPRITE_SHADOW];
            shadow->DrawBlended(&m_background,
                                m_slots[i].x - shadow->width / 2 + 8 + jitter[i][0],
                                m_slots[i].y - shadow->height / 2 + jitter[i][1],
                                64);
        }
    }

    // Then the eggs, back to front.
    for (int k = 0; k < 16; k++) {
        int i = m_order[k];
        if (i >= m_slotCount) {
            continue;
        }
        if (m_slots[i].present) {
            int img = m_slots[i].image;
            if (img >= 0 && img < spriteCount && m_sprites.images[img] != NULL) {
                Sprite* egg = m_sprites.images[img];
                egg->Draw(&m_background,
                          m_slots[i].x - egg->width / 2 + jitter[i][0],
                          m_slots[i].y - egg->height + jitter[i][1]);
            }
        }
    }

    // Foreground scenery in front of the eggs.
    if (20 < spriteCount && m_sprites.images[20] != NULL)
        m_sprites.images[20]->Draw(&m_background, 150, 93);
    if (18 < spriteCount && m_sprites.images[18] != NULL)
        m_sprites.images[18]->DrawBlended(&m_background, 75, 176, 128);
    if (21 < spriteCount && m_sprites.images[21] != NULL)
        m_sprites.images[21]->Draw(&m_background, 141, 177);
    if (19 < spriteCount && m_sprites.images[19] != NULL)
        m_sprites.images[19]->DrawBlended(&m_background, 181, 162, 128);

    // Animated icon above the egg under the mouse, chosen by the egg's obv1 value.
    if (m_hover >= 0 && m_hover < m_slotCount) {
        const EggSlot& slot = m_slots[m_hover];
        int frame = m_tick % 16;
        int icon;
        switch (slot.obv1) {
        case 0:
            icon = SPRITE_ICON0 + frame;
            break;
        case 1:
            icon = SPRITE_ICON1 + frame;
            break;
        case 2:
            icon = SPRITE_ICON2 + frame;
            break;
        default:
            // FIXED (was ORIGINAL QUIRK): omit the hover icon for unknown obv1 values instead of drawing egg image 0.
            icon = -1;
            break;
        }
        if (icon >= 0 && icon < spriteCount && m_sprites.images[icon] != NULL &&
            slot.image >= 0 && slot.image < spriteCount && m_sprites.images[slot.image] != NULL) {
            Sprite* iconSprite = m_sprites.images[icon];
            int eggTop = slot.y - m_sprites.images[slot.image]->height;
            iconSprite->Draw(&m_background, slot.x - iconSprite->width / 2, eggTop - iconSprite->height);
        }

        // Official AdvHatchery 1.1 enhancement: draw the hovered egg's filename and embedded description
        // at the bottom of the Hatchery window (4-way black outline + white text on m_background).
        LPCSTR descText = (LPCSTR)slot.description;
        if (m_background.hBitmap != NULL && descText != NULL && descText[0] != '\0') {
            HDC hdc = ::CreateCompatibleDC(NULL);
            if (hdc != NULL) {
                HGDIOBJ oldBmp = ::SelectObject(hdc, m_background.hBitmap);
                HGDIOBJ oldFont = ::SelectObject(hdc, ::GetStockObject(DEFAULT_GUI_FONT));
                ::SetBkMode(hdc, TRANSPARENT);

                int textLeft = 10;
                int textRight = m_animRect.right > 20 ? m_animRect.right - 10 : 310;
                int textBottom = m_animRect.bottom > 10 ? m_animRect.bottom - 10 : 265;
                RECT calcRect = {textLeft, 0, textRight, textBottom};
                int textHeight = ::DrawTextA(hdc, descText, -1, &calcRect,
                                             DT_CALCRECT | DT_WORDBREAK | DT_CENTER | DT_TOP);
                int textTop = textBottom - textHeight;
                if (textTop < 4) {
                    textTop = 4;
                }

                static const int kOutlineOffsets[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
                ::SetTextColor(hdc, RGB(0, 0, 0));
                for (int o = 0; o < 4; o++) {
                    RECT shadowRect = {textLeft + kOutlineOffsets[o][0], textTop + kOutlineOffsets[o][1],
                                       textRight + kOutlineOffsets[o][0], textBottom + kOutlineOffsets[o][1]};
                    ::DrawTextA(hdc, descText, -1, &shadowRect, DT_WORDBREAK | DT_CENTER | DT_TOP);
                }

                ::SetTextColor(hdc, RGB(255, 255, 255));
                RECT drawRect = {textLeft, textTop, textRight, textBottom};
                ::DrawTextA(hdc, descText, -1, &drawRect, DT_WORDBREAK | DT_CENTER | DT_TOP);

                if (oldFont != NULL) {
                    ::SelectObject(hdc, oldFont);
                }
                if (oldBmp != NULL) {
                    ::SelectObject(hdc, oldBmp);
                }
                ::DeleteDC(hdc);
            }
        }
    }
}

// Reads one .egg file's header (obv1, image, parents' monikers, description) into a slot; an egg recorded as
// "Omelette" in the registry is loaded but hidden.
// 0x00403a80
void CHatcheryWnd::LoadEgg(int slot, LPCSTR fileName)
{
    CString status;
    CString path;
    char buffer[512];
    char header[256];
    UINT length;

    path = GetDirectory(7) + fileName;

    CStdioFile file(path, CFile::modeRead | CFile::typeBinary);

    m_slots[slot].name = fileName;

    if (file.Read(header, 4) != 4 || header[0] != 'e' || header[1] != 'g' || header[2] != 'g' || header[3] != 'f') {
        throw CKitException(*(CKitException*)FormatString(buffer, "Error reading \"%s\": not an eggfile", (LPCSTR)path));
    }

    // Header: obv1 and image bytes, 8 unused bytes, the parents' monikers, then the description.
    if (file.Read(header, 2) != 2) {
        throw CKitException(*(CKitException*)FormatString(buffer, "Error reading \"%s\": truncated eggfile", (LPCSTR)path));
    }
    m_slots[slot].obv1 = (BYTE)header[0];
    m_slots[slot].image = (BYTE)header[1] % 17;  // 17 egg images

    file.Seek(8, CFile::current);

    if (file.Read(m_slots[slot].mother, 4) != 4 ||
        file.Read(m_slots[slot].father, 4) != 4 ||
        file.Read(&length, 4) != 4) {
        throw CKitException(*(CKitException*)FormatString(buffer, "Error reading \"%s\": truncated eggfile", (LPCSTR)path));
    }
    if (length >= 255) {
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error - string overflow"));
    }

    if (length != 0) {
        if (file.Read(header, length) != length) {
            throw CKitException(*(CKitException*)FormatString(buffer, "Error reading \"%s\": truncated eggfile", (LPCSTR)path));
        }
        header[length] = '\0';
        m_slots[slot].description.Format("Egg file: %s\n", fileName);
        m_slots[slot].description += header;
    } else {
        m_slots[slot].description.Format("Egg file: %s\nNo Description provided", fileName);
    }
    m_slots[slot].present = 1;

    if (m_eggKey.QueryString(m_slots[slot].name, status)) {
        if (_stricmp(status, "Omelette") == 0) {
            m_slots[slot].present = 0;
        }
    }

    m_slots[slot].highlight = 0;

    file.Close();
    return;
}

// Loads up to 16 eggs from the Eggs directory; if all have hatched, offers to put up to four back at random.
// 0x00403810
void CHatcheryWnd::LoadEggs()
{
    CString dir;
    int eggCount = 0;
    WIN32_FIND_DATA fd;

    srand((unsigned int)time(NULL));
    dir = GetDirectory(7);
    m_slotCount = 0;

    // Load up to 16 eggs from the Eggs directory.
    // FIXED (was ORIGINAL BUG): close hFind with FindClose on all paths, and catch per-file exceptions so one
    // bad *.egg file does not abort loading the remaining eggs or leak the find handle.
    HANDLE hFind = FindFirstFile(dir + "*.egg", &fd);
    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                continue;
            try {
                LoadEgg(m_slotCount, fd.cFileName);
                if (m_slots[m_slotCount].present) {
                    eggCount++;
                }
                m_slotCount++;
            } catch (CKitException) {
            } catch (CException* e) {
                e->Delete();
            }
        } while (m_slotCount < 16 && FindNextFile(hFind, &fd));
        FindClose(hFind);

        if (eggCount != 0) {
            return;
        }
    }

    // Every egg has hatched: offer to put up to four of them, chosen at random, back.
    if (m_slotCount > 0) {
        CDialog dlg(129, NULL);
        if (dlg.DoModal() == IDOK) {
            CArray<int, int> empty;
            for (int i = 0; i < m_slotCount; i++) {
                if (!m_slots[i].present) {
                    empty.Add(i);
                }
            }
            for (int placed = 0; placed < 4 && empty.GetSize() > 0; placed++) {
                int r = rand() % empty.GetSize();
                SetEggPresent(empty[r], TRUE);
                empty.RemoveAt(r);
            }
        }
    }
}

// Writes the egg's parent genomes to <Genetics>\<moniker>.gen so the game can find them when the egg hatches.
// 0x00403d60
void CHatcheryWnd::ExportEgg(LPCSTR name)
{
    CString eggPath;
    CString genPath;

    eggPath = GetDirectory(7) + name;

    CStdioFile egg(eggPath, CFile::modeRead | CFile::typeBinary);

    char signature[4];
    char message[512];
    if (egg.Read(signature, 4) != 4 || signature[0] != 'e' || signature[1] != 'g' || signature[2] != 'g' || signature[3] != 'f') {
        throw CKitException(*(CKitException*)FormatString(message, "Error reading \"%s\": not an eggfile", (LPCSTR)eggPath));
    }

    char mother[4];
    char father[4];
    UINT descriptionLength;
    UINT length;
    char buffer[1024];

    // Skip obv1, image and the 8 unused bytes; read the parents' monikers; skip the description.
    egg.Seek(10, CFile::current);
    if (egg.Read(mother, 4) != 4 || egg.Read(father, 4) != 4 || egg.Read(&descriptionLength, 4) != 4) {
        throw CKitException(*(CKitException*)FormatString(message, "Error reading \"%s\": truncated eggfile", (LPCSTR)eggPath));
    }
    if (descriptionLength > 0x7fffffffu) {
        throw CKitException(*(CKitException*)FormatString(message, "Error reading \"%s\": invalid description length", (LPCSTR)eggPath));
    }
    if (descriptionLength != 0) {
        egg.Seek((LONG)descriptionLength, CFile::current);
    }

    // The mother's genome follows, then (when there is a father) the father's, each
    // preceded by its length; each is copied to <Genetics>\<moniker>.gen.
    // FIXED (was ORIGINAL BUG): check every Read call so a truncated egg file throws instead of spinning forever.
    if (egg.Read(&length, 4) != 4) {
        throw CKitException(*(CKitException*)FormatString(message, "Error reading \"%s\": truncated eggfile", (LPCSTR)eggPath));
    }
    genPath.Format("%s%c%c%c%c.gen", (LPCSTR)GetDirectory(1), mother[0], mother[1], mother[2], mother[3]);
    CStdioFile motherOut(genPath, CFile::modeCreate | CFile::modeWrite | CFile::typeBinary);
    while (length != 0) {
        UINT want = length > sizeof(buffer) ? sizeof(buffer) : length;
        UINT got = egg.Read(buffer, want);
        if (got == 0) {
            throw CKitException(*(CKitException*)FormatString(message, "Error reading \"%s\": truncated eggfile", (LPCSTR)eggPath));
        }
        length -= got;
        motherOut.Write(buffer, got);
    }
    motherOut.Close();

    if (father[0] != '\0') {
        if (egg.Read(&length, 4) != 4) {
            throw CKitException(*(CKitException*)FormatString(message, "Error reading \"%s\": truncated eggfile", (LPCSTR)eggPath));
        }
        genPath.Format("%s%c%c%c%c.gen", (LPCSTR)GetDirectory(1), father[0], father[1], father[2], father[3]);
        CStdioFile fatherOut(genPath, CFile::modeCreate | CFile::modeWrite | CFile::typeBinary);
        while (length != 0) {
            UINT want = length > sizeof(buffer) ? sizeof(buffer) : length;
            UINT got = egg.Read(buffer, want);
            if (got == 0) {
                throw CKitException(*(CKitException*)FormatString(message, "Error reading \"%s\": truncated eggfile", (LPCSTR)eggPath));
            }
            length -= got;
            fatherOut.Write(buffer, got);
        }
        fatherOut.Close();
    }

    egg.Close();
}

// Sets the fixed egg positions in the nest and works out the back-to-front drawing order.
// 0x00402470
CHatcheryWnd::CHatcheryWnd()
{
    m_field40 = -1;
    m_game.buffer = NULL;
    m_timerId = 0;
    m_tick = 0;
    m_gamePaused = FALSE;
    m_hover = -1;
    m_slotCount = 0;

    // Full client area (matching official AdvHatchery 1.1) so the egg description text drawn at the bottom
    // is restored cleanly from m_backdrop every animation frame.
    m_animRect.left = 0;
    m_animRect.top = 0;
    m_animRect.right = 320;
    m_animRect.bottom = 275;

    // Egg positions in the nest (x = centre, y = bottom).
    m_slots[0].x = 90;   m_slots[0].y = 178;
    m_slots[1].x = 113;  m_slots[1].y = 180;
    m_slots[2].x = 148;  m_slots[2].y = 196;
    m_slots[3].x = 177;  m_slots[3].y = 200;
    m_slots[4].x = 202;  m_slots[4].y = 188;
    m_slots[5].x = 230;  m_slots[5].y = 194;
    m_slots[6].x = 115;  m_slots[6].y = 223;
    m_slots[7].x = 153;  m_slots[7].y = 154;
    m_slots[8].x = 192;  m_slots[8].y = 219;
    m_slots[9].x = 229;  m_slots[9].y = 172;
    m_slots[10].x = 95;  m_slots[10].y = 211;
    m_slots[11].x = 158; m_slots[11].y = 181;
    m_slots[12].x = 135; m_slots[12].y = 217;
    m_slots[13].x = 190; m_slots[13].y = 166;
    m_slots[14].x = 213; m_slots[14].y = 210;
    m_slots[15].x = 124; m_slots[15].y = 157;

    // Sort the drawing order back to front (intended: ascending y). Note that the swap is done on
    // every comparison, not once per pass, so this is not a textbook selection sort.
    // LOGIC NOTE: odd as it is, it does give ascending y for the sixteen fixed positions above.
    for (int i = 0; i < 16; i++) {
        m_order[i] = i;
    }
    for (int n = 15; n > 0; n--) {
        int best = 0;
        for (int j = 1; j <= n; j++) {
            if (m_slots[m_order[j]].y > m_slots[m_order[best]].y) {
                best = j;
            }
            int tmp = m_order[n];
            m_order[n] = m_order[best];
            m_order[best] = tmp;
        }
    }

    // FIXED (was ORIGINAL QUIRK): removed unnecessary 10 ms startup Sleep.
}

// Nothing of its own; the members' destructors free the surfaces, sprites and registry keys.
// 0x00402850
CHatcheryWnd::~CHatcheryWnd()
{
}

// Opens the registry keys, loads the background and sprites, sets the menu and icon, restores the window
// position and posts WM_APP to connect to the game.
// 0x00402a10
int CHatcheryWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    CString key;

    if (Default() == -1) {
        return -1;
    }

    try {
        key = CString("Software\\CyberLife Technology\\Creatures 2\\Hatchery\\1.0");

        m_settings.Create(HKEY_CURRENT_USER, key, NULL);
        try {
            m_machineKey.Create(HKEY_LOCAL_MACHINE, key, NULL);
        } catch (CKitException) {
            // Non-admin users may not have write access to HKLM; m_machineKey is not required to run.
        }
        m_eggKey.CreateUnder(m_settings, "Eggstra", NULL);

        {
            CString dir = GetDirectory(3);
            CString path = dir + "Hatchery.bmp";
            m_background.LoadBmp(path);
        }
        {
            CString dir = GetDirectory(3);
            CString path = dir + "Omelette.s16";
            m_sprites.Load(path);
        }

        if (m_background.info != NULL) {
            LONG bgW = m_background.info->bmiHeader.biWidth;
            LONG bgH = m_background.info->bmiHeader.biHeight;
            if (bgH < 0) bgH = -bgH;
            if (bgW > 0 && m_animRect.right > bgW) m_animRect.right = bgW;
            if (bgH > 0 && m_animRect.bottom > bgH) m_animRect.bottom = bgH;
        }
        m_backdrop.Create(m_animRect.right - m_animRect.left,
                          m_animRect.bottom - m_animRect.top,
                          m_background.format);
        m_background.BlitTo(&m_backdrop, 0, 0, m_animRect.left, m_animRect.top,
                            m_animRect.right - m_animRect.left,
                            m_animRect.bottom - m_animRect.top);

        CMenu menu;
        if (menu.LoadMenu(130)) {
            SetMenu(&menu);
            menu.Detach();
        }

        CWinApp* app = AfxGetApp();
        HICON icon = (app != NULL) ? app->LoadIcon(128) : NULL;
        if (icon != NULL) {
            SetIcon(icon, FALSE);
        }

        // Centre the window on the screen unless a position was saved by OnDestroy, but
        // never place it beyond the bottom right corner.
        RECT rect;
        GetWindowRect(&rect);
        int screenWidth = ::GetSystemMetrics(SM_CXFULLSCREEN);
        int screenHeight = ::GetSystemMetrics(SM_CYFULLSCREEN);
        int maxX = screenWidth - (rect.right - rect.left);
        int maxY = screenHeight - (rect.bottom - rect.top);

        POINT pos;
        pos.x = maxX / 2;
        pos.y = maxY / 2;
        m_settings.QueryBinary8("Location", (BYTE*)&pos);

        if (pos.x > maxX) {
            pos.x = maxX;
        }
        if (pos.y > maxY) {
            pos.y = maxY;
        }

        SetWindowPos(&wndNoTopMost, pos.x, pos.y, 0, 0, SWP_NOSIZE | SWP_SHOWWINDOW);
        DragAcceptFiles(TRUE);
        ::PostMessage(m_hWnd, WM_APP, 0, 0);  // OnGameConnect
    }
    catch (CKitException e) {
        e.Show();
        return -1;
    }

    return 0;
}
