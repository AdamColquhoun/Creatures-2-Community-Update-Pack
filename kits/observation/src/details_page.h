// ObservationKit.exe Details page: page 2 of the sheet, a list view of every creature in the world
// (the game's "dde: getb ovvd" reply), refreshed every 10 seconds while the page is shown. Double-clicking a creature
// selects it in the game. Definitions are in src/details_page.cpp; DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP written out.
#pragma once
#include "base_page.h"
#include "creature_overview.h"

class GameLink;
class CBaseSheet;

// The page listing every creature in the world.
class CDetailsPage : public CBasePage {  // vtable 0x0040c060, CRuntimeClass 0x0040bfc8, 0x14fc bytes
public:
    CListCtrl m_list;                       // +0x09c control 0x3e9 (vtable 0x0040c158)
    CBaseSheet* m_sheet;                    // +0x0dc (a CObservationSheet)
    GameLink* m_game;                       // +0x0e0 &m_sheet->m_game
    UINT_PTR m_timer;                       // +0x0e4 the 10-second refresh timer, 0 = stopped
    CImageList m_images;                    // +0x0e8 the list icons (bitmap 0x8b)
    CCreatureOverview m_creatures[128];     // +0x0f0
    int m_count;                            // +0x14f0 records in m_creatures
    int m_width;                            // +0x14f4 the sheet's size while this page is shown
    int m_height;                           // +0x14f8

    CDetailsPage();                         // 0x00406460
    virtual ~CDetailsPage();                // 0x00406650
    void SetSheet(CBaseSheet* sheet);       // 0x00406630

    virtual void DoDataExchange(CDataExchange* pDX);  // 0x004066e0 (vtable +0x8c)
    virtual BOOL OnInitDialog();                      // 0x00406720 (vtable +0xc4)
    virtual BOOL OnSetActive();                       // 0x00406b00 (vtable +0xe0)
    virtual BOOL OnKillActive();                      // 0x00406bb0 (vtable +0xe4)
    virtual BOOL Create(LPCSTR lpszClassName, LPCSTR lpszWindowName, DWORD dwStyle, const RECT& rect,
                        CWnd* pParentWnd, UINT nID, CCreateContext* pContext);  // 0x00406a40 (vtable +0x5c)
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);   // 0x00406a70 (vtable +0x64)

    void StartTimer(BOOL start);            // 0x004069f0
    void ResizeList();                      // 0x00406ab0
    void ReadOverview();                    // 0x00406d00
    void FillList();                        // 0x00406db0

    void OnShowWindow(BOOL bShow, UINT nStatus);           // WM_SHOWWINDOW 0x00406940
    void OnTimer(UINT nIDEvent);                           // WM_TIMER 0x00406950
    void OnSize(UINT nType, int cx, int cy);               // WM_SIZE 0x00406a80
    void OnDblclkList(NMHDR* pNMHDR, LRESULT* pResult);    // 0x3e9 NM_DBLCLK 0x00406c10

    static CObject* __stdcall CreateObject();         // 0x004063f0
    static const CRuntimeClass classCDetailsPage;     // 0x0040bfc8
    virtual CRuntimeClass* GetRuntimeClass() const;   // 0x00406450 (vtable +0x00)
    virtual const AFX_MSGMAP* GetMessageMap() const;  // 0x00406710 (vtable +0x30)
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040bfe8
    static const AFX_MSGMAP messageMap;               // 0x0040bfe0
};
VALIDATE_SIZE(CDetailsPage, 0x14fc);
VALIDATE_OFFSET(CDetailsPage, m_sheet, 0xdc);
VALIDATE_OFFSET(CDetailsPage, m_images, 0xe8);
VALIDATE_OFFSET(CDetailsPage, m_creatures, 0xf0);
VALIDATE_OFFSET(CDetailsPage, m_count, 0x14f0);
VALIDATE_OFFSET(CDetailsPage, m_height, 0x14f8);
