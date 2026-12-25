// Creatures 2 background thread.
//
// A worker thread started when the application starts. It keeps the music and sound effects playing smoothly by
// ticking the music and sound managers every 100 ms, independently of the main window's message loop. While
// "background updates" are on, it also wakes an idle main frame every 100 ms so that the world keeps running, and
// at that moment checks that the game disc is still in the drive (asking the player to insert it if not).
//
// The functions here are free functions. Declarations are in src/sfc_app.h and src/main_frame.h. Related files:
// src/music_manager.cpp, src/sound_manager.cpp, src/main_frame.cpp (CMainFrame::Wake), src/disc_check.cpp.
#include <windows.h>
#include <mmsystem.h>
#include "sfc_app.h"
#include "main_frame.h"
#include "music_manager.h"
#include "sound_manager.h"

// RE_HOOK(BackgroundThread, 0x0045c2b0)
// RE_HOOK(StartBackgroundThread, 0x0045c390)
// RE_HOOK(EnableBackgroundUpdates, 0x0045c3b0)
// RE_HOOK(DisableBackgroundUpdates, 0x0045c3c0)
// RE_HOOK(IsBackgroundPaused, 0x0045c3d0)
// RE_HOOK(IsBackgroundBusy, 0x0045c3e0)

class MainFrame;
extern MainFrame* g_mainFrame;  // 0x00481e08 (src/creature.h)

bool g_backgroundUpdates = true;  // 0x004750b4 the thread wakes the idle main frame
bool g_backgroundBusy;            // 0x00482cb8 the thread is running

// The thread body. Runs until the main view is destroyed: every 100 ms it updates music and sound, and (when
// background updates are on) wakes the idle main frame and checks for the game disc.
// FIXED (was ORIGINAL QUIRK): sleep 10 ms between checks instead of Sleep(0) to avoid spinning a CPU at 100%.
// FIXED (was ORIGINAL BUG): use unsigned DWORD timestamps with wrap-safe signed difference comparisons so
// timeGetTime() 24.85/49.7-day wraparound never stalls updates, and use volatile accesses for cross-thread globals.
// 0x0045c2b0
UINT __cdecl BackgroundThread(LPVOID param)
{
    (void)param;
    *(volatile bool*)&g_backgroundBusy = true;
    DWORD nextSound = timeGetTime();  // next time (ms) the music and sound managers are due an update
    DWORD nextWake = nextSound;       // next time (ms) the idle main frame is due a wake-up
    while (*(void* volatile*)&g_mainView != NULL) {
        DWORD now = timeGetTime();
        if ((int)(now - nextSound) >= 0) {
            MusicManager* music = *(MusicManager* volatile*)&g_musicManager;
            if (music != NULL) {
                music->Update();
            }
            SoundManager* sound = *(SoundManager* volatile*)&g_soundManager;
            if (sound != NULL) {
                sound->Update();
            }
            nextSound = now + 100;
        }
        if (*(volatile bool*)&g_backgroundUpdates && (int)(now - nextWake) >= 0) {
            CMainFrame* frame = (CMainFrame*)(*(void* volatile*)&g_mainFrame);
            if (frame != NULL && *(volatile BYTE*)&frame->m_idle) {  // the main frame has finished its last world tick and is waiting
                frame->Wake();
            }
            nextWake = now + 100;
        }
        Sleep(10);
    }
    *(volatile bool*)&g_backgroundBusy = false;
    return 0;
}

// Starts BackgroundThread with MFC's AfxBeginThread. Returns TRUE when the thread was created.
// 0x0045c390
BOOL __cdecl StartBackgroundThread()
{
    return AfxBeginThread(BackgroundThread, NULL) != NULL;
}

// Lets the background thread wake the main frame again (the world keeps running).
// 0x0045c3b0
void __cdecl EnableBackgroundUpdates()
{
    *(volatile bool*)&g_backgroundUpdates = true;
}

// Stops the background thread waking the main frame; music and sound are still updated.
// 0x0045c3c0
void __cdecl DisableBackgroundUpdates()
{
    *(volatile bool*)&g_backgroundUpdates = false;
}

// Reports whether background updates are on. Callers save this value before turning updates off, so that they can
// put it back afterwards.
// RECONSTRUCTION NOTE: the name is a guess based on how callers use it; despite the name it returns TRUE when
// updates are ON, not when they are paused.
// 0x0045c3d0
bool __cdecl IsBackgroundPaused()
{
    return *(volatile bool*)&g_backgroundUpdates;
}

// Reports whether the background thread is still running (callers can wait for it to finish at shutdown).
// 0x0045c3e0
bool __cdecl IsBackgroundBusy()
{
    return *(volatile bool*)&g_backgroundBusy;
}
