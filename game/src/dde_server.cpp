// Creatures2.exe DDE server: the "Vivarium" service through which the kit programs run CAOS scripts in the game
// and read back results. See src/dde_server.h.
#include <windows.h>
#include "dde_server.h"
#include "macro.h"
#include "macro_holder.h"
#include "main_frame.h"
#include "map_data.h"
#include "entity.h"
#include "gallery.h"
#include "image.h"
#include "sfc_app.h"
#include <stdio.h>

// RE_CLASS(DdeServer)
// RE_HOOK(DdeCallback, 0x004190f0)
// RE_HOOK(DdeServer, 0x00419130)
// RE_HOOK(~DdeServer, 0x00419250)
// RE_HOOK(Callback, 0x00419280)
// RE_HOOK(FindConversation, 0x00419370)
// RE_HOOK(AddConversation, 0x004193b0)
// RE_HOOK(RemoveConversation, 0x00419430)
// RE_HOOK(FindTopic, 0x004194a0)
// RE_HOOK(CreateString, 0x004194e0)
// RE_HOOK(QueryString, 0x00419500)
// RE_HOOK(FreeString, 0x00419520)
// RE_HOOK(DdeTopic, 0x00419540)
// RE_HOOK(~DdeTopic, 0x00419560)
// RE_HOOK(Register, 0x00419570)
// RE_HOOK(CreateData, 0x00419590)
// RE_HOOK(RunMacro, 0x004195c0)
// RE_HOOK(BrainActivity, 0x00419660)
// RE_HOOK(SysInfo, 0x004196b0)
// RE_HOOK(DdeConversation, 0x00419750)
// RE_HOOK(~DdeConversation, 0x004197e0)
// RE_HOOK(Execute, 0x00419810)
// RE_HOOK(Poke, 0x00419840)
// RE_HOOK(Request, 0x00419870)

class MainFrame;
extern MainFrame* g_mainFrame;  // 0x00481e08 (src/creature.h)
extern int g_value47ff64;       // 0x0047ff64 (SysInfo's first counter)
extern int g_value480568;       // 0x00480568 (SysInfo's third counter)

static const UINT CLIPBOARD_TEXT = 1;          // CF_TEXT
// FIXED (was ORIGINAL BUG): size RunMacro's reply buffer to 0x2000 (8 KB), matching CSfcOLE::RequestCommand and
// `dde: lneu` so large DDE replies cannot overrun the heap buffer.
static const size_t MACRO_OUTPUT_SIZE = 0x2000;  // RunMacro's reply buffer
static const size_t BRAIN_ACTIVITY_SIZE = 0x2328;
static const size_t SYSINFO_SIZE = 0x1000;

// the static objects (each with an atexit destructor)
// LOGIC NOTE: the order matters. The topics are defined before the server in this file, so they are constructed
// first; the server's constructor then registers each topic's name. They are destroyed in the reverse order.
DdeTopic g_ddeTopicMacro("Macro", &DdeTopic::RunMacro);
DdeTopic g_ddeTopicBrainActivity("BrainActivity", &DdeTopic::BrainActivity);
DdeTopic g_ddeTopicBrainWiring("BrainWiring", &DdeTopic::NoData);
DdeTopic g_ddeTopicSysInfo("SysInfo", &DdeTopic::SysInfo);
DdeServer g_ddeServer("Vivarium", &g_ddeTopicMacro, &g_ddeTopicBrainActivity, &g_ddeTopicBrainWiring, &g_ddeTopicSysInfo, NULL, NULL,
                      NULL, NULL);

// The function DDEML calls for every DDE transaction; it hands the work to the one server object.
// 0x004190f0
HDDEDATA CALLBACK DdeCallback(UINT type, UINT format, HCONV conv, HSZ hsz1, HSZ hsz2, HDDEDATA data, ULONG_PTR data1, ULONG_PTR data2)
{
    return g_ddeServer.Callback(type, format, conv, hsz1, hsz2, data, data1, data2);
}

// Keeps the topics that are not NULL, starts DDEML, registers the service name and creates each topic's string
// handle.
// LOGIC NOTE: m_topicCount is never set to 0 here. It works because g_ddeServer is a global, whose memory is
// zero before any constructor runs; a DdeServer created anywhere else would start from a garbage count.
// 0x00419130
DdeServer::DdeServer(LPCSTR service, DdeTopic* t1, DdeTopic* t2, DdeTopic* t3, DdeTopic* t4, DdeTopic* t5, DdeTopic* t6, DdeTopic* t7,
                     DdeTopic* t8)
{
    m_topicCount = 0;
    if (t1 != NULL) {
        m_topics[m_topicCount] = t1;
        m_topicCount = m_topicCount + 1;
    }
    if (t2 != NULL) {
        m_topics[m_topicCount] = t2;
        m_topicCount = m_topicCount + 1;
    }
    if (t3 != NULL) {
        m_topics[m_topicCount] = t3;
        m_topicCount = m_topicCount + 1;
    }
    if (t4 != NULL) {
        m_topics[m_topicCount] = t4;
        m_topicCount = m_topicCount + 1;
    }
    if (t5 != NULL) {
        m_topics[m_topicCount] = t5;
        m_topicCount = m_topicCount + 1;
    }
    if (t6 != NULL) {
        m_topics[m_topicCount] = t6;
        m_topicCount = m_topicCount + 1;
    }
    if (t7 != NULL) {
        m_topics[m_topicCount] = t7;
        m_topicCount = m_topicCount + 1;
    }
    if (t8 != NULL) {
        m_topics[m_topicCount] = t8;
        m_topicCount = m_topicCount + 1;
    }
    m_convCount = 0;
    m_idInst = 0;
    // APPCLASS_STANDARD | CBF_FAIL_ADVISES (0x4000) | CBF_SKIP_REGISTRATIONS (0x80000) | CBF_SKIP_UNREGISTRATIONS
    // (0x100000): no advise loops, and no notices about other servers coming and going
    DdeInitializeA(&m_idInst, DdeCallback, 0x184000, 0);
    m_service = service;
    m_serviceHsz = NULL;
    m_serviceHsz = CreateString(service);
    DdeNameService(m_idInst, m_serviceHsz, (HSZ)0, 5);  // DNS_REGISTER | DNS_FILTERON: only connections to our name
    int i = 0;
    if (0 < m_topicCount) {
        DdeTopic** topic = &m_topics[0];
        do {
            (*topic)->Register();
            i = i + 1;
            topic = topic + 1;
        } while (i < m_topicCount);
    }
}

// Unregisters the service, frees its name and shuts DDEML down (at program exit).
// FIXED (was ORIGINAL QUIRK): free topic string handles before DdeUninitialize and clear m_idInst so ~DdeTopic
// does not call DdeFreeStringHandle on an uninitialized DDEML instance.
// 0x00419250
DdeServer::~DdeServer()
{
    for (int i = 0; i < m_convCount; i++) {
        delete m_convs[i];
        m_convs[i] = NULL;
    }
    m_convCount = 0;
    if (m_idInst != 0) {
        for (int i = 0; i < m_topicCount; i++) {
            if (m_topics[i] != NULL && m_topics[i]->m_hsz != NULL) {
                FreeString(m_topics[i]->m_hsz);
                m_topics[i]->m_hsz = NULL;
            }
        }
        DdeNameService(m_idInst, (HSZ)0, (HSZ)0, 2);  // DNS_UNREGISTER, every name
        if (m_serviceHsz != NULL) {
            FreeString(m_serviceHsz);
            m_serviceHsz = NULL;
        }
        DdeUninitialize(m_idInst);
        m_idInst = 0;
    }
}

// Answers one DDE transaction: accepts connections to "Vivarium" while fewer than 20 are open, records a new
// conversation once confirmed, runs an execute (set the script and run it) or a poke (set the script only),
// answers a request from the matching topic, and forgets a conversation on disconnect.
// RECONSTRUCTION NOTE: the nested comparisons are the original compiler's binary search over the transaction
// types, kept as they are.
// 0x00419280
HDDEDATA DdeServer::Callback(UINT type, UINT format, HCONV conv, HSZ hsz1, HSZ hsz2, HDDEDATA data, ULONG_PTR, ULONG_PTR)
{
    if (type < 0x4051) {
        if (type == 0x4050) {  // XTYP_EXECUTE
            DdeConversation* c = FindConversation(conv);
            if (c == NULL) {
                return (HDDEDATA)0;
            }
            c->Execute(data);
            return (HDDEDATA)0x8000;  // DDE_FACK
        }
        if (type < 0x2023) {
            // FIXED (was ORIGINAL QUIRK): removed redundant type != 0x2022 && type != 0x1030 checks
            if (type == 0x1062) {      // XTYP_CONNECT
                // hsz2 is the service name the client asked for (a wildcard NULL connection is refused)
                if (m_convCount < 20 && hsz2 == m_serviceHsz) {
                    return (HDDEDATA)1;
                }
            }
        } else if (type == 0x20b0) {   // XTYP_REQUEST
            DdeConversation* c = FindConversation(conv);
            if (c == NULL) {
                return NULL;
            }
            return (HDDEDATA)c->Request(hsz2);
        }
    } else if (type < 0x8073) {
        if (type == 0x8072) {          // XTYP_CONNECT_CONFIRM
            AddConversation(conv, hsz1);
            return (HDDEDATA)0;
        }
        if (type == 0x4090) {          // XTYP_POKE
            DdeConversation* c = FindConversation(conv);
            if (c == NULL) {
                return (HDDEDATA)0;
            }
            c->Poke(data);
            return (HDDEDATA)0x8000;   // DDE_FACK
        }
    } else if (type == 0x80c2) {       // XTYP_DISCONNECT
        RemoveConversation(conv);
    }
    (void)format;
    return (HDDEDATA)0;
}

// Returns the open conversation with handle `conv`, or NULL.
// 0x00419370
DdeConversation* DdeServer::FindConversation(HCONV conv)
{
    int i = 0;
    if (0 < m_convCount) {
        do {
            if (m_convs[i] != NULL && m_convs[i]->m_conv == conv) {
                return m_convs[i];
            }
            i++;
        } while (i < m_convCount);
    }
    return NULL;
}

// Starts a new conversation on `topic` (the topic name is the connecting kit's name).
// LOGIC NOTE: there is no check for a full table here; the 20-conversation limit is enforced at XTYP_CONNECT.
// 0x004193b0
void DdeServer::AddConversation(HCONV conv, HSZ topic)
{
    if (m_convCount >= 20) {
        return;
    }
    m_convs[m_convCount] = new DdeConversation(conv, topic);
    m_convCount = m_convCount + 1;
}

// Deletes the conversation with handle `conv` and closes the gap in the table.
// 0x00419430
void DdeServer::RemoveConversation(HCONV conv)
{
    for (int i = 0; i < m_convCount; i++) {
        DdeConversation* c = m_convs[i];
        // FIXED (was ORIGINAL QUIRK): check c != NULL before dereferencing c->m_conv instead of after
        if (c != NULL && c->m_conv == conv) {
            delete c;
            m_convCount--;
            for (int j = i; j < m_convCount; j++) {
                m_convs[j] = m_convs[j + 1];
            }
            return;
        }
    }
}

// Returns the topic whose string handle is `item`, or NULL.
// 0x004194a0
DdeTopic* DdeServer::FindTopic(HSZ item)
{
    for (int k = 0; k < m_topicCount; k++) {
        if (m_topics[k] != NULL && m_topics[k]->m_hsz == item) return m_topics[k];
    }
    return NULL;
}

// Makes a DDE string handle for `text` (code page 0x3ec, CP_WINANSI).
// 0x004194e0
HSZ DdeServer::CreateString(LPCSTR text)
{
    return DdeCreateStringHandleA(m_idInst, text, 0x3ec);
}

// Copies the text of a DDE string handle into `text` (at most `size` bytes).
// 0x00419500
DWORD DdeServer::QueryString(HSZ hsz, LPSTR text, DWORD size)
{
    return DdeQueryStringA(m_idInst, hsz, text, size, 0x3ec);
}

// Frees a DDE string handle.
// 0x00419520
BOOL DdeServer::FreeString(HSZ hsz)
{
    return DdeFreeStringHandle(m_idInst, hsz);
}

// A topic: its name and the member function that answers requests for it. The string handle is made later, in
// Register, once DDEML is running.
// 0x00419540
DdeTopic::DdeTopic(LPCSTR name, DdeTopicHandler handler)
{
    m_name = name;
    m_hsz = NULL;
    m_handler = handler;
}

// Frees the topic's string handle.
// 0x00419560
DdeTopic::~DdeTopic()
{
    if (m_hsz != NULL && g_ddeServer.m_idInst != 0) {
        g_ddeServer.FreeString(m_hsz);
        m_hsz = NULL;
    }
}

// Creates the topic's string handle.
// 0x00419570
void DdeTopic::Register()
{
    m_hsz = NULL;  // (stored twice, as in the binary)
    m_hsz = g_ddeServer.CreateString(m_name);
}

// Wraps reply bytes as CF_TEXT data for the client, tagged with this topic's name as the item.
// 0x00419590
HDDEDATA DdeTopic::CreateData(LPBYTE data, DWORD size)
{
    return DdeCreateDataHandle(g_ddeServer.m_idInst, data, size, 0, m_hsz, CLIPBOARD_TEXT, 0);
}

// "Macro" request: runs the conversation's script once and returns its text output.
// If the script throws, the player is warned and an empty reply is sent.
// 0x004195c0
HDDEDATA DdeTopic::RunMacro(Macro* macro)
{
    if (macro == NULL) {
        return NULL;
    }
    char* out = (char*)operator new(MACRO_OUTPUT_SIZE);
    out[0] = '\0';
    int size;
    try {
        size = macro->Run(out);
    } catch (...) {
        AfxMessageBox("An exception was encountered during a DDE (iMacro) command.\n You are advised to exit Creatures now and restart it.\n",
                      MB_ICONEXCLAMATION, 0);
        size = 0;
    }
    if (size < 0) {
        size = 0;
    } else if ((size_t)size > MACRO_OUTPUT_SIZE) {
        size = (int)MACRO_OUTPUT_SIZE;
    }
    HDDEDATA result = CreateData((LPBYTE)out, (DWORD)size);
    operator delete(out);
    return result;
}

// "BrainActivity" request: a text dump of the brain cells of the creature the script targets, for a kit's brain
// display. The script's slots 0 and 1 choose what is shown (mode and type).
// FIXED (was ORIGINAL BUG): check macro, m_field20c (and that it is a creature), and m_body before formatting.
// 0x00419660
HDDEDATA DdeTopic::BrainActivity(Macro* macro)
{
    if (macro == NULL || macro->m_field20c == NULL || macro->m_field20c->m_kind != 4 ||
        macro->m_field20c->m_body == NULL) {
        return NULL;
    }
    char text[BRAIN_ACTIVITY_SIZE];
    // Format (0x00409d10) returns the text's size including the terminator
    int size = macro->m_field20c->m_body->Format(text, macro->m_slots[0], macro->m_slots[1]);
    return CreateData((LPBYTE)text, size);
}

// "BrainWiring" request: no data. The topic exists, but this version of the game sends nothing for it.
// folded at 0x0043a7a0 with Object::Slotcc (object.cpp), which has the row: returns FALSE
HDDEDATA DdeTopic::NoData(Macro*)
{
    return NULL;
}

// "SysInfo" request: thirteen numbers about the running game as "n|n|...|" text, among them the entity, script,
// macro, gallery and image counts, two map values (a count and the time of day), three values of the selected
// creature and the average idle time.
// 0x004196b0
// FIXED (was ORIGINAL BUG): check g_macroTarget (and g_map) for NULL before reading their fields; report 0 when
// no creature is selected.
HDDEDATA DdeTopic::SysInfo(Macro*)
{
    char text[SYSINFO_SIZE];
    int mapCount = g_map != NULL ? g_map->m_count : 0;
    int timeOfDay = g_map != NULL ? g_map->m_timeOfDay : 0;
    int val1a9c = (g_macroTarget != NULL && g_macroTarget->m_kind == 4) ? (int)(signed char)g_macroTarget->m_value1a9c : 0;
    int val1a9d = (g_macroTarget != NULL && g_macroTarget->m_kind == 4) ? (int)(signed char)g_macroTarget->m_value1a9d : 0;
    int handle = (g_macroTarget != NULL && g_macroTarget->m_kind == 4) ? (int)g_macroTarget->m_handle : 0;
    int length = _snprintf(text, sizeof(text), "%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|", g_value47ff64, g_entities.m_nSize,
                           g_value480568, g_scriptCount, g_macroCount, g_galleries.m_nSize, g_imageCount, mapCount,
                           timeOfDay, val1a9c, val1a9d, handle, g_idleAverage);
    if (length < 0 || (size_t)length >= sizeof(text)) {
        text[sizeof(text) - 1] = '\0';
        length = (int)sizeof(text) - 1;
    }
    return CreateData((LPBYTE)text, (DWORD)(length + 1));
}

// A kit has connected: remembers the topic name (the kit's name), marks that kit as connected on the toolbar and
// gives the conversation its own script runner.
// 0x00419750
DdeConversation::DdeConversation(HCONV conv, HSZ topic)
{
    m_conv = conv;
    m_topic[0] = '\0';
    g_ddeServer.QueryString(topic, m_topic, sizeof m_topic);
    if (g_mainFrame != NULL) {
        ((CMainFrame*)g_mainFrame)->SetKitFlag(m_topic, 1);
    }
    m_macro = new Macro(0);
}

// The kit has gone: ends the conversation, clears the kit's toolbar mark and releases the script runner.
// 0x004197e0
DdeConversation::~DdeConversation()
{
    DdeDisconnect(m_conv);
    if (m_topic[0] != '\0' && g_mainFrame != NULL) {
        ((CMainFrame*)g_mainFrame)->SetKitFlag(m_topic, 0);
    }
    if (m_macro != NULL) {
        m_macro->Release();
    }
}

// DDE execute: the sent text becomes the conversation's script, which is started at once.
// 0x00419810
void DdeConversation::Execute(HDDEDATA data)
{
    if (m_macro == NULL) {
        return;
    }
    DWORD dataSize = 0;
    LPBYTE text = DdeAccessData(data, &dataSize);
    if (text != NULL) {
        if (dataSize > 0 && memchr(text, '\0', dataSize) != NULL) {
            m_macro->SetScript((const char*)text);
            m_macro->Restart();
        } else if (dataSize > 0) {
            char* copy = (char*)operator new(dataSize + 1);
            memcpy(copy, text, dataSize);
            copy[dataSize] = '\0';
            m_macro->SetScript(copy);
            operator delete(copy);
            m_macro->Restart();
        }
        DdeUnaccessData(data);
    }
}

// DDE poke: the sent text becomes the conversation's script, to be run by a later "Macro" request.
// 0x00419840
void DdeConversation::Poke(HDDEDATA data)
{
    if (m_macro == NULL) {
        return;
    }
    DWORD dataSize = 0;
    LPBYTE text = DdeAccessData(data, &dataSize);
    if (text != NULL) {
        if (dataSize > 0 && memchr(text, '\0', dataSize) != NULL) {
            m_macro->SetScript((const char*)text);
        } else if (dataSize > 0) {
            char* copy = (char*)operator new(dataSize + 1);
            memcpy(copy, text, dataSize);
            copy[dataSize] = '\0';
            m_macro->SetScript(copy);
            operator delete(copy);
        }
        DdeUnaccessData(data);
    }
}

// DDE request: answers from the topic named by `item`.
// FIXED (was ORIGINAL BUG): return NULL when FindTopic finds no matching topic instead of dereferencing NULL.
// 0x00419870
HDDEDATA DdeConversation::Request(HSZ item)
{
    DdeTopic* topic = g_ddeServer.FindTopic(item);
    if (topic == NULL) {
        return NULL;
    }
    return (topic->*topic->m_handler)(m_macro);
}
