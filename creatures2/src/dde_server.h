// Creatures2.exe DDE server: how the separate kit programs (Health Kit, Science Kit, ...) talk to the running game.
// A kit connects to the DDE service "Vivarium", sends CAOS script text to run, and asks for results.
// This is the "Vivarium" DDEML service (g_ddeServer, 0x00475c48) with its topics (Macro, BrainActivity, BrainWiring,
// SysInfo) and a conversation, with its own Macro, per client. A kit names itself as the conversation's topic,
// which marks it as connected on the kits toolbar (CMainFrame::SetKitFlag, src/main_frame.h). Scripts run through
// the Macro class (src/macro.h). Members are in src/dde_server.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class Macro;
class DdeTopic;
// a topic: its name, string handle and the request handler that answers it for a conversation's macro
typedef HDDEDATA (DdeTopic::*DdeTopicHandler)(Macro* macro);
class DdeTopic {  // 0x10 bytes (static objects 0x00475cd0 .. 0x00475d00)
public:
    LPCSTR m_name;               // +0x00
    HSZ m_hsz;                   // +0x04 (Register)
    DdeTopicHandler m_handler;   // +0x08
    DdeTopic(LPCSTR name, DdeTopicHandler handler);  // 0x00419540
    ~DdeTopic();                 // 0x00419560 the string handle freed
    void Register();             // 0x00419570 the string handle created
    HDDEDATA CreateData(LPBYTE data, DWORD size);  // 0x00419590 CF_TEXT data for the topic's item
    // the handlers (thiscall on the topic)
    HDDEDATA RunMacro(Macro* macro);       // 0x004195c0 the macro run, its text output (an exception: a message, no text)
    HDDEDATA BrainActivity(Macro* macro);  // 0x00419660 the target's brain cells (its slots 0 / 1: mode, type)
    HDDEDATA NoData(Macro* macro);         // 0x0043a7a0 (folded with Object::Slotcc) NULL
    HDDEDATA SysInfo(Macro* macro);        // 0x004196b0 13 counters as "%d|" text
};

// a client's conversation: its handle, the macro its commands run in and the topic (a kit of that name is flagged)
class DdeConversation {  // 0x28 bytes
public:
    HCONV m_conv;       // +0x00
    Macro* m_macro;     // +0x04
    char m_topic[0x20]; // +0x08
    DdeConversation(HCONV conv, HSZ topic);  // 0x00419750
    ~DdeConversation();                      // 0x004197e0
    void Execute(HDDEDATA data);             // 0x00419810 the script set and the macro restarted
    void Poke(HDDEDATA data);                // 0x00419840 the script set
    HDDEDATA Request(HSZ item);              // 0x00419870 the item's topic handler for the macro
};

// The DDE service itself: its registered topics and up to 20 open conversations.
class DdeServer {  // 0x84 bytes (g_ddeServer)
public:
    LPCSTR m_service;              // +0x00
    HSZ m_serviceHsz;              // +0x04
    DWORD m_idInst;                // +0x08
    DdeTopic* m_topics[8];         // +0x0c
    int m_topicCount;              // +0x2c (not initialised: the static object starts at 0)
    DdeConversation* m_convs[20];  // +0x30
    int m_convCount;               // +0x80
    // 0x00419130 the non-NULL topics kept, DDEML initialised (DdeCallback), the service registered and the topics' handles
    DdeServer(LPCSTR service, DdeTopic* t1, DdeTopic* t2, DdeTopic* t3, DdeTopic* t4, DdeTopic* t5, DdeTopic* t6, DdeTopic* t7,
              DdeTopic* t8);
    ~DdeServer();  // 0x00419250 the service unregistered, its handle freed, DDEML uninitialised
    // 0x00419280 the DDEML callback's work: connect (fewer than 20 conversations, this service), connect confirm,
    // execute / poke (DDE_FACK), request, disconnect
    HDDEDATA Callback(UINT type, UINT format, HCONV conv, HSZ hsz1, HSZ hsz2, HDDEDATA data, ULONG_PTR data1, ULONG_PTR data2);
    DdeConversation* FindConversation(HCONV conv);  // 0x00419370 NULL when none
    void AddConversation(HCONV conv, HSZ topic);     // 0x004193b0
    void RemoveConversation(HCONV conv);             // 0x00419430 the first one with the handle deleted
    DdeTopic* FindTopic(HSZ item);                   // 0x004194a0 NULL when none
    HSZ CreateString(LPCSTR text);                   // 0x004194e0 (CP_WINANSI)
    DWORD QueryString(HSZ hsz, LPSTR text, DWORD size);  // 0x00419500
    BOOL FreeString(HSZ hsz);                        // 0x00419520
};
VALIDATE_OFFSET(DdeServer, m_topicCount, 0x2c);
VALIDATE_OFFSET(DdeServer, m_convCount, 0x80);

// 0x004190f0 the DDEML callback: g_ddeServer.Callback with the first six arguments
HDDEDATA CALLBACK DdeCallback(UINT type, UINT format, HCONV conv, HSZ hsz1, HSZ hsz2, HDDEDATA data, ULONG_PTR data1, ULONG_PTR data2);
extern DdeServer g_ddeServer;          // 0x00475c48
extern DdeTopic g_ddeTopicMacro;       // 0x00475d00 "Macro"
extern DdeTopic g_ddeTopicBrainActivity;  // 0x00475cf0 "BrainActivity"
extern DdeTopic g_ddeTopicBrainWiring;    // 0x00475ce0 "BrainWiring"
extern DdeTopic g_ddeTopicSysInfo;        // 0x00475cd0 "SysInfo"
