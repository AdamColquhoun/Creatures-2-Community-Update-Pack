// Sound manager: the game's DirectSound wrapper. Two instances exist: g_objectSounds for sound effects and
// g_soundManager for the music layers. Each caches loaded sounds (CachedSound entries, within a byte budget), plays
// them in up to 32 slots (a slot index is a sound's handle), can queue a sound to play a few ticks later, and fades
// the overall level for pause and resume. Sounds are .wav files, or waves inside Sounds\Music.mng for ids from
// 0xff000000. Members are in src/sound_manager.cpp; the constructor 0x00458420 does the DirectSound set-up.
#pragma once
#include <windows.h>
#include "mfc_app.h"
#include "layout_check.h"
#include "cached_sound.h"
#include "file_path.h"

#pragma pack(push, 1)
struct DsWaveFormat {  // WAVEFORMATEX (18 bytes)
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
};
#pragma pack(pop)
VALIDATE_SIZE(DsWaveFormat, 0x12);

struct DsBufferDesc {  // DSBUFFERDESC (0x14 bytes on the target)
    DWORD dwSize;
    DWORD dwFlags;              // 0x81 = DSBCAPS_PRIMARYBUFFER | DSBCAPS_CTRLVOLUME
    DWORD dwBufferBytes;
    DWORD dwReserved;
    DsWaveFormat* lpwfxFormat;
};

struct DsBuffer {  // IDirectSoundBuffer (COM, stdcall); only the slots used are named
    virtual long __stdcall QueryInterface(const void* iid, void** out);  // +0x00
    virtual unsigned long __stdcall AddRef();                             // +0x04
    virtual unsigned long __stdcall Release();                            // +0x08
    virtual long __stdcall Slot3();
    virtual long __stdcall Slot4();
    virtual long __stdcall GetFormat(DsWaveFormat* format, DWORD size, DWORD* written);  // +0x14
    virtual long __stdcall Slot6();
    virtual long __stdcall Slot7();
    virtual long __stdcall Slot8();
    virtual long __stdcall GetStatus(DWORD* status);                                        // +0x24  bit 0: the buffer is playing
    virtual long __stdcall Slot10();
    virtual long __stdcall Lock(DWORD offset, DWORD bytes, void** part1, DWORD* bytes1, void** part2, DWORD* bytes2, DWORD flags);  // +0x2c
    virtual long __stdcall Play(unsigned long reserved, unsigned long priority, unsigned long flags);  // +0x30
    virtual long __stdcall Slot13();
    virtual long __stdcall SetFormat(const DsWaveFormat* format);  // +0x38
    virtual long __stdcall SetVolume(long volume);                        // +0x3c
    virtual long __stdcall SetPan(long pan);                              // +0x40
    virtual long __stdcall Slot17();
    virtual long __stdcall Stop();                                        // +0x48
    virtual long __stdcall Unlock(void* part1, DWORD bytes1, void* part2, DWORD bytes2);  // +0x4c
    virtual long __stdcall Restore();                                     // +0x50
};

struct DsObject {  // IDirectSound (COM); only the slots used are named
    virtual long __stdcall QueryInterface(const void* iid, void** out);  // +0x00
    virtual unsigned long __stdcall AddRef();                             // +0x04
    virtual unsigned long __stdcall Release();                            // +0x08
    virtual long __stdcall CreateSoundBuffer(const DsBufferDesc* desc, DsBuffer** buffer, void* outer);  // +0x0c
    virtual long __stdcall Slot4();
    virtual long __stdcall DuplicateSoundBuffer(DsBuffer* original, DsBuffer** duplicate);  // +0x14
    virtual long __stdcall SetCooperativeLevel(HWND window, DWORD level);  // +0x18 (2 = DSSCL_PRIORITY)
    virtual long __stdcall Compact();                                     // +0x1c
};

struct SoundSlot {      // 0x18 bytes, 32 of them in SoundManager
    DsBuffer* m_buffer;      // +0x00  the playing buffer
    int m_serial;            // +0x04  non-zero while the slot is playing
    int m_field08;           // +0x08  set to 1 when Play starts the sound, cleared by Stop; while set, Update does not free the slot when the sound ends, so the caller's handle stays valid
    int m_field0c;           // +0x0c  fade step Stop computes from m_value (negative: the sound keeps playing while it fades)
    CachedSound* m_cache;    // +0x10  cache entry the buffer was duplicated from (its m_value10 counts the users), or NULL
    int m_value;             // +0x14  the attenuation last set for the sound (SetLevels)
    SoundSlot();             // 0x00458400
};
VALIDATE_SIZE(SoundSlot, 0x18);

class SoundQueueItem : public CObject {  // 0x14 bytes, vtable 0x00466c4c; built inline by PlayOrQueue (no constructor function)
public:
    int m_id;       // +0x04  sound id
    int m_mode;     // +0x08  non-zero: queue the sound; zero: start it now. In the queue: the ticks left before RunQueue plays it
    int m_arg3;     // +0x0c  attenuation
    int m_arg4;     // +0x10  pan
};

// Derives from CObject: its vtable 0x00466c34 is CObject's (0x0046301c: GetRuntimeClass ordinal 3663, then the
// destructor at +0x04 and the Serialize / AssertValid / Dump stubs), with only the destructor replaced
class SoundManager : public CObject {  // vtable 0x00466c34
public:
    SoundManager();                    // 0x00458420 (on the first instance it creates the DirectSound object and the 22050 Hz 16-bit stereo primary buffer)
    virtual ~SoundManager();           // vtable +0x04 (scalar deleting 0x004585f0), body 0x00458610
    // 0x00458e10 once a tick, nothing while m_ready is 0: RunQueue; m_baseAttenuation moves 200 towards m_field350 (not past
    // it); then each playing slot: stopped (StopSlot) when its buffer is no longer playing (GetStatus bit 0) unless m_field08
    // is set; else with no fade step its volume set to m_value + m_baseAttenuation (at least -5000), or with one m_value
    // moved by m_field0c and the slot stopped once m_value + m_baseAttenuation falls below -4999 (else that volume set)
    void Update();

    int m_defaultId;        // +0x04  when non-zero, played instead of every requested id (the "Sonic" registry joke setting, src/sfc_app.cpp)
    int m_disabled;         // +0x08  non-zero: every request fails with 6
    int m_budget;           // +0x0c  cache budget
    int m_used;             // +0x10  cache bytes in use
    int m_serial;           // +0x14  counter stamped into a cache entry's m_value08 each time it is used
    CObArray m_cache;       // +0x18  CachedSound* entries: m_pData +0x1c, m_nSize +0x20 (a CObArray in the original: ctor #414, SetAtGrow #5859)
    int m_playing;          // +0x2c  slots in use
    SoundSlot m_slots[32];  // +0x30
    int m_nextSerial;       // +0x330 serial given to the next playing slot, starts at 1
    int m_ready;            // +0x334 non-zero when DirectSound was set up
    CObArray m_queue;       // +0x338 SoundQueueItem*: m_pData +0x33c, m_nSize +0x340 (CObArray, as m_cache)
    int m_field34c;         // +0x34c  the normal base level Resume returns to (0)
    int m_field350;         // +0x350  the base level m_baseAttenuation fades towards (-5000 while paused)
    int m_baseAttenuation;  // +0x354 added to a slot's attenuation
    BYTE m_field358;        // +0x358  1 while paused

    int Play(int id, int* outHandle, int attenuation, int pan, int flag);  // 0x004594d0 starts a sound: 0 on success (the handle is stored in *outHandle), else an error code
    int SetLevels(int handle, int attenuation, int pan);                  // 0x00459540 sets a playing sound's attenuation (hundredths of dB) and pan
    int IsFinished(int handle);  // 0x004595b0 0 while the sound in slot `handle` is playing (DsBuffer::GetStatus bit 0), else 1 (also when disabled, the handle is out of range or the slot is free)
    int Stop(int handle, int fade);  // 0x00459600 stops (fade != 0: fades out) a playing sound; returns 0 or an error code (4 bad handle, 6 not ready)
    void StopAll();                         // 0x00458d30
    void ClearQueue();                      // 0x00458d60
    void StopSlot(int index);               // 0x00458f10
    // 0x00458db0 the queue from its last item down: an item whose tick count (m_mode) is at most 0 is played
    // (PlayOrQueue(m_id, 0, m_arg3, m_arg4)), deleted and removed; the others count down by one
    void RunQueue();
    void ReleaseCached(CachedSound* item);  // 0x00458f70
    int ReleaseAll();                       // 0x00459020
    int Disable();                          // 0x00459080 StopAll, m_disabled 1: 0, 6 when disabled already or not ready
    int Enable();                           // 0x004590b0 m_disabled 0 when disabled and ready: always 0
    int Pause();                            // 0x00459670 the volume down (m_field350 -5000, m_field358 1): 0, 6 when disabled
    int Resume();                           // 0x004596a0 m_field358 0, m_field350 back to m_field34c: 0, 6 when disabled
    void SetBudget(int kilobytes);          // 0x00459000 ReleaseAll, m_budget = kilobytes << 10, m_used = m_serial = 0
    CachedSound* FindOrLoad(unsigned int id);  // 0x00459350
    int Preload(unsigned int id);              // 0x004593d0 0 when the sound is (now) cached, else an error code
    int PlayOrQueue(unsigned int id, int mode, int arg3, int arg4);  // 0x00459400
    int MakeRoom(int size);                    // 0x00459120 frees the least recently used idle cache entries until `size` bytes fit, then compacts: 0, or 2 when it cannot
    int EvictEntry(int index);                 // 0x004590d0 removes cache entry `index` (releases it): 0, or 3 when index is beyond the cache
    CachedSound* LoadSound(unsigned int id);   // 0x004586b0 reads a sound (a RIFF WAVE file, or an entry of Sounds\\Music.mng for ids from 0xff000000) into a new DirectSound buffer and returns a new cache entry for it, NULL on failure
    int StartSlot(CachedSound* item, int attenuation, int pan, int loop);  // 0x00458bf0 starts the entry's sound in the first free slot (a duplicate of its buffer when that one is already playing): the slot index, or -1 when not ready or all 32 slots are busy
};
VALIDATE_SIZE(SoundManager, 0x35c);
VALIDATE_OFFSET(SoundManager, m_cache, 0x18);
VALIDATE_OFFSET(SoundManager, m_playing, 0x2c);
VALIDATE_OFFSET(SoundManager, m_slots, 0x30);
VALIDATE_OFFSET(SoundManager, m_ready, 0x334);
VALIDATE_OFFSET(SoundManager, m_queue, 0x338);
VALIDATE_OFFSET(SoundManager, m_baseAttenuation, 0x354);

unsigned long __stdcall GetSoundSize(unsigned int id);  // 0x00459210 the byte size of a sound: ids below 0xff000000 are .wav files (the file length), the others entries of Sounds\\Music.mng (read from its table); 0 when the file cannot be opened

// C linkage, as the Windows library that provides it exports it (htmlhelp.lib, ddraw.lib or dsound.lib).
extern "C" long __stdcall DirectSoundCreate(const GUID* device, DsObject** ds, void* outer);  // DSOUND.DLL ordinal 1

extern SoundManager* g_soundManager;  // 0x0047fdf8
extern int g_soundRefs;               // 0x00481e50 number of live SoundManagers
extern DsObject* g_ds;                // 0x00481e54 the IDirectSound object
extern DsBuffer* g_dsPrimary;         // 0x00481e58 the primary buffer
