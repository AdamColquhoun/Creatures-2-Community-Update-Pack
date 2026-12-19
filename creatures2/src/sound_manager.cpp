// Sound manager: DirectSound playback with a sound cache, 32 play slots and a delayed-play queue. Class declaration:
// src/sound_manager.h. Compiler-generated, not written as source: 0x004585f0 scalar deleting destructor (calls the
// destructor, then operator delete when bit 0 of its flag is set).
#include <windows.h>
#include "sound_manager.h"

// RE_CLASS(SoundManager)
// RE_HOOK(SoundSlot, 0x00458400)
// RE_HOOK(~SoundManager, 0x00458610)
// RE_HOOK(StopAll, 0x00458d30)
// RE_HOOK(ClearQueue, 0x00458d60)
// RE_HOOK(StopSlot, 0x00458f10)
// RE_HOOK(ReleaseCached, 0x00458f70)
// RE_HOOK(ReleaseAll, 0x00459020)
// RE_HOOK(FindOrLoad, 0x00459350)
// RE_HOOK(Preload, 0x004593d0)
// RE_HOOK(PlayOrQueue, 0x00459400)
// RE_HOOK(Play, 0x004594d0)
// RE_HOOK(SetLevels, 0x00459540)
// RE_HOOK(IsFinished, 0x004595b0)
// RE_HOOK(Stop, 0x00459600)
// RE_HOOK(EvictEntry, 0x004590d0)
// RE_HOOK(MakeRoom, 0x00459120)
// RE_HOOK(SetBudget, 0x00459000)
// RE_HOOK(Disable, 0x00459080)
// RE_HOOK(Enable, 0x004590b0)
// RE_HOOK(Pause, 0x00459670)
// RE_HOOK(Resume, 0x004596a0)
// RE_HOOK(RunQueue, 0x00458db0)
// RE_HOOK(Update, 0x00458e10)

static const unsigned int MUSIC_ID_BASE = 0xff000000;  // ids from here on are tracks in Sounds\Music.mng
static const LONG MNG_INDEX_OFFSET = 0xc;               // the track table: (offset, length) pairs after a 12-byte header
static const UINT OPEN_SHARE_DENY_READ = 0x30;          // CFile::shareDenyRead
static const DWORD BUFFER_DESC_SIZE = 0x14;             // sizeof (DSBUFFERDESC) on the target
static const DWORD WAVE_FORMAT_SIZE = 0x12;             // sizeof (WAVEFORMATEX)
static const DWORD COOP_PRIORITY = 2;                   // DSSCL_PRIORITY
static const DWORD PRIMARY_BUFFER_CAPS = 0x81;          // DSBCAPS_PRIMARYBUFFER | DSBCAPS_CTRLVOLUME
static const DWORD SOUND_BUFFER_CAPS = 0x80c0;          // DSBCAPS_GLOBALFOCUS | DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLPAN
static const DWORD STATUS_PLAYING = 1;                  // DSBSTATUS_PLAYING
static const DWORD PLAY_LOOPING = 1;                    // DSBPLAY_LOOPING
static const int SLOT_COUNT = 32;
static const int QUIETEST = -5000;                      // the volume floor (hundredths of a dB)

// An idle slot.
// 0x00458400
SoundSlot::SoundSlot()
{
    m_buffer = NULL;
    m_serial = 0;
    m_field08 = 0;
    m_field0c = 0;
    m_cache = NULL;
    m_value = 0;
}

// The first instance creates the DirectSound object and sets the primary buffer to 22 kHz 16-bit stereo.
// ORIGINAL BUG: on a failed set-up it returns early, leaving m_disabled, m_playing and m_nextSerial uninitialised
// (MFC's operator new does not clear memory). SetLevels, Stop, Pause and Resume test only m_disabled.
// 0x00458420
SoundManager::SoundManager()
{
    // vtable stores, CObArray (+0x18, +0x338) and SoundSlot (x32 at +0x30,
    // stride 0x18) construction are compiler-generated member/base construction.
    m_defaultId = 0;            // +0x04
    m_budget = 0;               // +0x0c
    m_used = 0;                 // +0x10
    m_serial = 0;               // +0x14
    m_ready = 0;                // +0x334
    m_field34c = 0;             // +0x34c
    m_field350 = 0;             // +0x350
    m_baseAttenuation = 0;      // +0x354
    m_field358 = 0;             // +0x358 (BYTE store)
    if (++g_soundRefs == 1) {
        // a failed set-up returns with m_ready still 0 (and g_soundRefs still counted)
        if (DirectSoundCreate(NULL, &g_ds, NULL) != 0) {
            return;
        }
        CWnd* mainWnd = AfxGetApp()->m_pMainWnd;
        HWND hwnd = NULL;
        if (mainWnd != NULL) {
            hwnd = mainWnd->m_hWnd;
        }
        if (g_ds->SetCooperativeLevel(hwnd, COOP_PRIORITY) != 0) {
            return;
        }
        DsBufferDesc desc;
        desc.dwSize = BUFFER_DESC_SIZE;
        desc.dwFlags = PRIMARY_BUFFER_CAPS;
        desc.dwBufferBytes = 0;
        desc.dwReserved = 0;
        desc.lpwfxFormat = NULL;
        if (g_ds->CreateSoundBuffer(&desc, &g_dsPrimary, NULL) != 0) {
            return;
        }
        DsWaveFormat format;
        g_dsPrimary->GetFormat(&format, WAVE_FORMAT_SIZE, NULL);
        // 22 kHz 16-bit stereo
        format.nChannels = 2;
        format.nSamplesPerSec = 22050;
        format.nAvgBytesPerSec = 88200;
        format.nBlockAlign = 4;
        format.wBitsPerSample = 16;
        if (g_dsPrimary->SetFormat(&format) != 0) {
            g_dsPrimary->GetFormat(&format, WAVE_FORMAT_SIZE, NULL);
            return;
        }
    }
    m_playing = 0;             // +0x2c
    m_nextSerial = 1;          // +0x330
    for (int i = 0; i < SLOT_COUNT; ++i) {
        m_slots[i].m_serial = 0;
    }
    m_ready = 1;               // +0x334
    m_disabled = 0;            // +0x08
}

// Stops and frees everything; the last instance releases DirectSound.
// 0x00458610
SoundManager::~SoundManager()
{
    if (m_ready != 0) {
        StopAll();
        ReleaseAll();
        g_soundRefs = g_soundRefs - 1;
        if (g_soundRefs == 0) {
            g_dsPrimary->Release();
            g_ds->Release();
        }
    }
}

// Loads sound `id` into a new DirectSound buffer and returns a new cache entry for it, or NULL on failure.
// 0x004586b0
CachedSound* SoundManager::LoadSound(unsigned int id)
{
    if (m_ready == 0) {
        return NULL;
    }

    CFile file;

    bool music = id >= MUSIC_ID_BASE;
    if (!music) {
        if (!file.Open(MakeFilePath(id, "wav", 1), OPEN_SHARE_DENY_READ, NULL)) {
            return NULL;
        }
    } else {
        if (!file.Open("Sounds\\Music.mng", CFile::modeRead, NULL)) {
            return NULL;
        }
        // a track is a bare "fmt " chunk body onwards (no RIFF / WAVE / fmt tags)
        DWORD offset, length;
        file.Seek((id - MUSIC_ID_BASE) * 8 + MNG_INDEX_OFFSET, CFile::begin);
        file.Read(&offset, sizeof offset);
        file.Read(&length, sizeof length);
        file.Seek(offset, CFile::begin);
    }

    char tag[5];
    memcpy(tag, "xxxx", 5);
    DsWaveFormat format;
    DWORD riffSize;
    char msg[80];

    if (!music) {
        file.Read(tag, 4);
        if (strcmp(tag, "RIFF") != 0) {
            return NULL;
        }
        file.Read(&riffSize, 4);
        file.Read(tag, 4);
        if (strcmp(tag, "WAVE") != 0) {
            return NULL;
        }
        file.Read(tag, 4);
        if (strcmp(tag, "fmt ") != 0) {
            return NULL;
        }
    }

    DWORD formatSize;
    file.Read(&formatSize, 4);
    file.Read(&format.wFormatTag, 2);
    file.Read(&format.nChannels, 2);
    file.Read(&format.nSamplesPerSec, 4);
    file.Read(&format.nAvgBytesPerSec, 4);
    file.Read(&format.nBlockAlign, 2);
    file.Read(&format.wBitsPerSample, 2);
    if (formatSize > 0x10) {  // the extra format bytes skipped
        file.Seek(formatSize - 0x10, CFile::current);
    }

    file.Read(tag, 4);
    if (strcmp(tag, "fact") == 0) {  // a 4-byte fact chunk skipped
        file.Seek(8, CFile::current);
        file.Read(tag, 4);
    }
    if (strcmp(tag, "data") != 0) {
        return NULL;
    }

    DWORD dataSize;
    file.Read(&dataSize, 4);

    DsBufferDesc desc;
    desc.dwSize = BUFFER_DESC_SIZE;
    desc.dwFlags = SOUND_BUFFER_CAPS;
    desc.dwBufferBytes = dataSize;
    desc.dwReserved = 0;
    desc.lpwfxFormat = &format;

    DsBuffer* buffer;
    long hr = g_ds->CreateSoundBuffer(&desc, &buffer, NULL);
    if (hr != 0) {
        const char* text;
        if (hr == (long)0x80070057) {
            text = "Invalid parameter";
        } else if (hr == (long)0x80040110) {
            text = "NO aggregation?";
        } else if (hr == (long)0x8007000E) {
            text = "Not enough memory";
        } else if (hr == (long)0x8878000A) {
            text = "Resources already in use?";
        } else if (hr == (long)0x88780064) {
            text = "Wave format not supported";
        } else {
            return NULL;
        }
        // ORIGINAL QUIRK: the error text is copied into a local and never used
        strcpy(msg, text);  // (never shown)
        return NULL;
    }

    void* part1;
    DWORD bytes1;
    void* part2;
    DWORD bytes2;
    hr = buffer->Lock(0, dataSize, &part1, &bytes1, &part2, &bytes2, 0);
    if (hr == (long)0x88780096) {  // DSERR_BUFFERLOST
        buffer->Restore();
        hr = buffer->Lock(0, dataSize, &part1, &bytes1, &part2, &bytes2, 0);
    }
    if (hr != 0) {  // ORIGINAL BUG: the new buffer is not released on this path (a leak)
        return NULL;
    }

    file.Read(part1, bytes1);
    if (part2 != NULL) {
        file.Read(part2, bytes2);
    }
    buffer->Unlock(part1, bytes1, part2, bytes2);

    CachedSound* item = new CachedSound;
    item->m_value04 = id;
    item->m_value08 = m_serial++;
    item->m_value0c = dataSize;
    item->m_value10 = 0;
    item->m_data = (BYTE*)buffer;
    return item;
}

// Clears the queue and stops every playing slot.
// 0x00458d30
void SoundManager::StopAll()
{
    if (m_ready != 0) {
        ClearQueue();
        if (m_playing != 0) {
            for (int i = 0; i < 32; i++) {
                StopSlot(i);
            }
        }
    }
}

// Deletes every queued request.
// 0x00458d60
void SoundManager::ClearQueue()
{
    int i = 0;
    if (0 < m_queue.m_nSize) {
        do {
            SoundQueueItem* item = (SoundQueueItem*)m_queue.m_pData[i];
            if (item != NULL) {
                delete item;
            }
            i = i + 1;
        } while (i < m_queue.m_nSize);
    }
    m_queue.SetSize(0, -1);
}

// Stops the sound in slot `index` and frees the slot (releasing it if it was a duplicate buffer).
// 0x00458f10
void SoundManager::StopSlot(int index)
{
    if (m_playing != 0 && m_ready != 0) {
        SoundSlot* slot = &m_slots[index];
        if (slot->m_serial != 0) {
            slot->m_serial = 0;
            slot->m_buffer->Stop();
            if (slot->m_cache != NULL) {
                slot->m_buffer->Release();
                slot->m_cache->m_value10 = slot->m_cache->m_value10 - 1;
            }
            m_playing = m_playing - 1;
        }
    }
}

// Stops every slot playing the entry (or a duplicate of it), releases its buffer and deletes it.
// 0x00458f70
void SoundManager::ReleaseCached(CachedSound* item)
{
    if (item != NULL) {
        if (0 < item->m_value10) {
            int i = 0;
            do {
                if (m_slots[i].m_serial != 0 && m_slots[i].m_cache == item) {
                    StopSlot(i);
                }
                i = i + 1;
            } while (i < 32);
        }
        if (item->m_data != NULL) {
            int i = 0;
            do {
                if (m_slots[i].m_serial != 0 && (BYTE*)m_slots[i].m_buffer == item->m_data) {
                    StopSlot(i);
                }
                i = i + 1;
            } while (i < 32);
            ((DsBuffer*)item->m_data)->Release();
            item->m_data = NULL;
        }
        delete item;
    }
}

// Stops everything and empties the cache.
// 0x00459020
int SoundManager::ReleaseAll()
{
    if (m_ready != 0) {
        StopAll();
        if (0 < m_budget) {
            int i = 0;
            if (0 < m_cache.m_nSize) {
                do {
                    ReleaseCached((CachedSound*)m_cache.m_pData[i]);
                    i = i + 1;
                } while (i < m_cache.m_nSize);
            }
            m_cache.SetSize(0, -1);
            m_used = 0;
            return 0;
        }
    }
    m_used = 0;
    return 0;
}

// Returns the cached entry for `id` (marking it recently used), or loads it, making room in the budget first.
// 0x00459350
CachedSound* SoundManager::FindOrLoad(unsigned int id)
{
    for (int i = 0; i < m_cache.m_nSize; i++) {
        CachedSound* item = (CachedSound*)m_cache.m_pData[i];
        if ((unsigned int)item->m_value04 == id) {
            item->m_value08 = m_serial;
            m_serial = m_serial + 1;
            return item;
        }
    }
    unsigned long size = GetSoundSize(id);
    if (MakeRoom((int)size) != 0) {
        return NULL;
    }
    CachedSound* item = LoadSound(id);
    if (item != NULL) {
        m_cache.SetAtGrow(m_cache.m_nSize, (CObject*)item);
        m_used = m_used + item->m_value0c;
    }
    return item;
}

// Makes sure sound `id` is cached: 0, 3 when it cannot be loaded, 6 when sound is off.
// 0x004593d0
int SoundManager::Preload(unsigned int id)
{
    if (m_disabled == 0 && m_ready != 0) {
        return FindOrLoad(id) != NULL ? 0 : 3;
    }
    return 6;
}

// Plays sound `id` now (mode 0) or queues it to play after `mode` ticks; 0 on success, else an error code.
// 0x00459400
int SoundManager::PlayOrQueue(unsigned int id, int mode, int arg3, int arg4)
{
    unsigned int useId = m_defaultId;
    if (useId == 0) {
        useId = id;
    }
    if (m_disabled != 0 || m_ready == 0) {
        return 6;
    }
    if (mode != 0) {
        int result = Preload(useId);
        if (result == 0) {
            SoundQueueItem* item = new SoundQueueItem;
            item->m_arg3 = arg3;
            item->m_id = useId;
            item->m_mode = mode;
            item->m_arg4 = arg4;
            m_queue.SetAtGrow(m_queue.m_nSize, (CObject*)item);
        }
        return result;
    }
    CachedSound* item = FindOrLoad(useId);
    if (item == NULL) {
        return 3;
    }
    return StartSlot(item, arg3, arg4, 0) != -1 ? 0 : 3;
}

// Plays sound `id` (looping when `flag` is set) and returns its handle in *outHandle; 0 on success, 3 when it
// cannot be loaded or started, 6 when sound is off (then *outHandle is not written).
// 0x004594d0
int SoundManager::Play(int id, int* outHandle, int attenuation, int pan, int flag)
{
    unsigned int useId = m_defaultId;
    if (useId == 0) {
        useId = id;
    }
    if (m_disabled == 0 && m_ready != 0) {
        CachedSound* item = FindOrLoad(useId);
        if (item != NULL) {
            int slot = StartSlot(item, attenuation, pan, flag);
            *outHandle = slot;
            if (slot != -1) {
                m_slots[slot].m_field08 = 1;
                return 0;
            }
        }
        return 3;
    }
    return 6;
}

// Sets a sound's attenuation and pan.
// ORIGINAL BUG: it checks only that the handle is in range, not that the slot is in use, so a stale handle (e.g.
// after StopAll) calls through a released duplicate buffer or a NULL one.
// 0x00459540
int SoundManager::SetLevels(int handle, int attenuation, int pan)
{
    if (m_disabled != 0) {
        return 6;
    }
    if (0 <= handle && handle < SLOT_COUNT) {
        m_slots[handle].m_value = attenuation;
        int volume = attenuation + m_baseAttenuation;
        if (volume < QUIETEST) {
            volume = QUIETEST;
        }
        m_slots[handle].m_buffer->SetVolume(volume);
        m_slots[handle].m_buffer->SetPan(pan);
        return 0;
    }
    return 4;
}

// 0 while the sound in slot `handle` is playing, else 1.
// 0x004595b0
int SoundManager::IsFinished(int handle)
{
    if (m_disabled == 0 && 0 <= handle && handle < 32 && m_slots[handle].m_serial != 0) {
        // RECONSTRUCTION NOTE: the status DWORD reuses the handle argument's stack slot (GetStatus writes through &handle).
        m_slots[handle].m_buffer->GetStatus((DWORD*)&handle);
        if ((handle & 1) != 0) {
            return 0;
        }
    }
    return 1;
}

// Stops a sound, or with `fade` starts a fade-out of 15 Update ticks down to -50 dB (Update frees the slot then).
// A sound already at -50 dB stops at once.
// 0x00459600
int SoundManager::Stop(int handle, int fade)
{
    if (m_disabled != 0) {
        return 6;
    }
    if (0 <= handle && handle < 32) {
        SoundSlot* slot = &m_slots[handle];
        slot->m_field08 = 0;
        if (fade != 0) {
            slot->m_field0c = (-5000 - slot->m_value) / 15;
            if (slot->m_field0c < 0) {
                return 0;
            }
        }
        StopSlot(handle);
        return 0;
    }
    return 4;
}

// Removes cache entry `index`, releasing its sound.
// 0x004590d0
int SoundManager::EvictEntry(int index)
{
    // Guard polarity confirmed: fall-through block 0x4590dd is "return 3",
    // reached when m_nSize < index (compiler emits jge to the body at 0x4590e7).
    if (m_cache.m_nSize < index) {  // ORIGINAL BUG: off by one; index == m_nSize passes and reads past the array (MakeRoom only passes valid indices)
        return 3;
    }
    CachedSound* item = (CachedSound*)m_cache.m_pData[index];
    m_used = m_used - item->m_value0c;
    ReleaseCached(item);
    m_cache.RemoveAt(index, 1);
    return 0;
}

// Frees the least recently used idle cache entries until `size` more bytes fit the budget; 0, or 2 if impossible.
// 0x00459120
int SoundManager::MakeRoom(int size)
{
    if (m_budget < size) {
        return 2;
    }
    bool failed = false;
    if (m_budget - m_used < size) {
        do {
            if (failed) {
                return 2;
            }
            int victim = -1;
            int oldest = 0x7fffffff;
            if (m_cache.m_nSize < 1) {
                failed = true;
            } else {
                int i = 0;
                do {
                    CachedSound* item = (CachedSound*)m_cache.m_pData[i];
                    if (item->m_value08 < oldest) {
                        DWORD status;
                        ((DsBuffer*)item->m_data)->GetStatus(&status);
                        if ((status & 1) == 0 && item->m_value10 == 0) {
                            oldest = item->m_value08;
                            victim = i;
                        }
                    }
                    i = i + 1;
                } while (i < m_cache.m_nSize);
                if (victim == -1) {
                    failed = true;
                } else {
                    EvictEntry(victim);
                }
            }
        } while (m_budget - m_used < size);
        if (failed) {
            return 2;
        }
    }
    g_ds->Compact();
    return 0;
}

// Starts a cached sound in the first free slot (on a duplicate buffer if the cached one is already playing) and
// returns the slot index, or -1 when not ready or all 32 slots are busy.
// ORIGINAL BUG: if the duplicate cannot be made or Play fails, the slot index is still returned as success, the
// slot stays free, and the entry's duplicate count (m_value10) is never taken back down, so the entry can never be
// evicted. A failed Play on a duplicate also leaks that buffer.
// 0x00458bf0
int SoundManager::StartSlot(CachedSound* item, int attenuation, int pan, int loop)
{
    DsBuffer* buffer = (DsBuffer*)item->m_data;
    DWORD flags = 0;
    DWORD status;

    if (m_ready == 0 || m_playing >= SLOT_COUNT) {
        return -1;
    }

    int i = 0;
    while (m_slots[i].m_serial != 0 && i < SLOT_COUNT) {  // ORIGINAL QUIRK: the slot is read before the bound check, as in the binary; harmless, as m_playing < 32 guarantees a free slot
        i++;
    }

    SoundSlot* slot = &m_slots[i];
    slot->m_value = attenuation;

    bool ready = true;
    buffer->GetStatus(&status);
    if (status & STATUS_PLAYING) {
        // the cached buffer is busy: a duplicate plays, counted on the cached sound
        long hr = g_ds->DuplicateSoundBuffer(buffer, &slot->m_buffer);
        slot->m_cache = item;
        item->m_value10++;
        ready = hr == 0;
    } else {
        slot->m_buffer = buffer;
        slot->m_cache = NULL;
    }

    if (ready) {
        if (loop) {
            flags = PLAY_LOOPING;
        }
        DsBuffer* b = slot->m_buffer;
        int volume = attenuation + m_baseAttenuation;
        if (volume < QUIETEST) {
            volume = QUIETEST;
        }
        b->SetVolume(volume);
        b->SetPan(pan);
        if (b->Play(0, 0, flags) == 0) {
            slot->m_serial = ++m_nextSerial;
            m_playing++;
        }
    }

    m_slots[i].m_field08 = 0;
    m_slots[i].m_field0c = 0;
    return i;
}

// Returns the size in bytes of sound `id` (0 when its file cannot be opened); used to make room in the cache.
// 0x00459210
unsigned long __stdcall GetSoundSize(unsigned int id)
{
    DWORD size;  // a 4-byte length (unsigned long is wider on a 64-bit host)

    if (id < MUSIC_ID_BASE) {
        CFile file;
        if (!file.Open(MakeFilePath(id, "wav", 1), OPEN_SHARE_DENY_READ, NULL)) {
            return 0;
        }
        size = file.GetLength();
    } else {
        CFile file;
        if (!file.Open("Sounds\\Music.mng", CFile::modeRead, NULL)) {
            return 0;
        }
        file.Seek((id - MUSIC_ID_BASE) * 8 + MNG_INDEX_OFFSET + 4, CFile::begin);  // the track's length
        file.Read(&size, sizeof size);
    }
    return size;
}

// Empties the cache and sets its budget.
// 0x00459000
void SoundManager::SetBudget(int kilobytes)
{
    ReleaseAll();
    m_budget = kilobytes << 10;
    m_used = 0;
    m_serial = 0;
}

// Stops everything and turns sound off.
// 0x00459080
int SoundManager::Disable()
{
    if (m_disabled == 0 && m_ready != 0) {
        StopAll();
        m_disabled = 1;
        return 0;
    }
    return 6;
}

// Turns sound back on.
// 0x004590b0
int SoundManager::Enable()
{
    if (m_disabled != 0 && m_ready != 0) {
        m_disabled = 0;
    }
    return 0;
}

// Fades all sound out (the game is paused).
// 0x00459670
int SoundManager::Pause()
{
    if (m_disabled == 0) {
        m_field350 = -5000;
        m_field358 = 1;
        return 0;
    }
    return 6;
}

// Fades sound back to its normal level.
// 0x004596a0
int SoundManager::Resume()
{
    if (m_disabled == 0) {
        m_field358 = 0;
        m_field350 = m_field34c;
        return 0;
    }
    return 6;
}

// Plays the queued requests that are due and counts the others down by one tick.
// 0x00458db0
void SoundManager::RunQueue()
{
    for (int i = m_queue.m_nSize - 1; i >= 0; i--) {
        SoundQueueItem* item = (SoundQueueItem*)m_queue.m_pData[i];
        if (item->m_mode <= 0) {
            PlayOrQueue(item->m_id, 0, item->m_arg3, item->m_arg4);
            delete item;
            m_queue.RemoveAt(i, 1);
        } else {
            item->m_mode--;
        }
    }
}

// Once per tick: runs the queue, fades the base level 200 per tick towards its target, frees slots whose sound has
// ended (unless a handle holder still owns them) and applies volumes and fade-outs.
// 0x00458e10
void SoundManager::Update()
{
    if (m_ready == 0) {
        return;
    }
    RunQueue();
    int level = m_baseAttenuation;
    int target = m_field350;
    if (level < target) {
        m_baseAttenuation = level + 200;
        if (level + 200 > target) {
            m_baseAttenuation = target;
        }
    } else if (level > target) {
        m_baseAttenuation = level - 200;
        if (level - 200 < target) {
            m_baseAttenuation = target;
        }
    }
    if (m_playing == 0) {
        return;
    }
    for (int i = 0; i < 32; i++) {
        SoundSlot* slot = &m_slots[i];
        if (slot->m_serial == 0) {
            continue;
        }
        DWORD status;
        slot->m_buffer->GetStatus(&status);
        if ((status & 1) == 0) {
            if (slot->m_field08 == 0) {
                StopSlot(i);
            }
        } else if (slot->m_field0c == 0) {
            int volume = slot->m_value + m_baseAttenuation;
            if (volume < -5000) {
                volume = -5000;
            }
            slot->m_buffer->SetVolume(volume);
        } else {
            slot->m_value += slot->m_field0c;
            int volume = slot->m_value + m_baseAttenuation;
            if (volume < -4999) {
                StopSlot(i);
            } else {
                slot->m_buffer->SetVolume(volume);
            }
        }
    }
}
