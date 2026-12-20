// Creatures2.exe status bar panes (CPane and CPaneItem).
//
// A CPane is the contents of one owner-drawn status bar pane: a background colour (optionally cycling through a list of
// colours, as the health pane does when it flashes) and a row of CPaneItems. A CPaneItem is an optional bitmap
// (optionally animated through a list of bitmap resources, such as the weather or the day/night clock) followed by an
// optional text. The bar itself is CBetterStatusBar (src/better_status_bar.h). Part of the UI library at the bottom of
// the image. Members are in src/status_pane.cpp (CPane) and src/pane_item.cpp (CPaneItem).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "persistent_object.h"
#include "better_bitmap.h"
#include "better_status_bar.h"


// One item in a pane: a bitmap (one frame of an animation) and/or a text, laid out left to right.
class CPaneItem : public PersistentObject {  // vtable 0x00463264, CRuntimeClass 0x00470410 "CPaneItem", 0x38 bytes
public:
    // DECLARE_SERIAL members first
    static CObject* __stdcall CreateObject();         // (class 150) 0x00402640 new CPaneItem
    static const CRuntimeClass classCPaneItem;        // 0x00470410
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, (class 150) 0x004026a0

    RECT m_rect;          // +0x04 where it was laid out (relative to the pane)
    CString m_text;       // +0x14 "" (0x0047528c) when constructed
    int m_frameCount;     // +0x18 bitmap resources in m_frames
    BOOL m_transparent;   // +0x1c the bitmap is drawn transparently
    BOOL m_animating;     // +0x20
    int m_rate;           // +0x24 frames per 10 ticks (it steps every 10 / m_rate ticks)
    int m_frame;          // +0x28 the current frame
    int m_firstFrame;     // +0x2c the animation loops from m_lastFrame back to here
    int m_lastFrame;      // +0x30 the last frame of the loop (m_frameCount - 1 by default)
    DWORD* m_frames;      // +0x34 the bitmap resource ids

    CPaneItem();                                      // (class 150) 0x00403c30
    CPaneItem(const CPaneItem& other);                // (class 150) 0x00403ce0
    virtual ~CPaneItem();                             // (class 150) vtable +0x04 (scalar deleting 0x00403cc0), body 0x00403dc0
    virtual void Serialize(CArchive& ar);             // (class 150) vtable +0x08 0x00403e20
    virtual int Update(UINT tick, RECT* pane, int* x);  // (class 150) vtable +0x14 0x004040b0
    virtual void Draw(CDC* dc, int* position);        // (class 150) vtable +0x18 0x004041a0
    virtual void GetRect(RECT* rect);                 // (class 150) vtable +0x1c 0x00404360
    virtual RECT GetTextRect(int width);              // (class 150) vtable +0x20 0x00404380
    virtual RECT GetBitmapRect();                     // (class 150) vtable +0x24 0x004044f0
    virtual BOOL Layout(int x, int y);                // (class 150) vtable +0x28 0x00404690 the rect moved: TRUE when it changed
};

typedef CTypedPtrArray<CPtrArray, CPaneItem*> CPaneItemArray;  // the original's instantiation (RTTI), vtable 0x00463234

// The contents of one status bar pane: a background colour (cycling when animated) and a row of items.
class CPane : public PersistentObject {  // vtable 0x00463214, CRuntimeClass 0x004703f8 "CPane", 0x3c bytes
public:
    // DECLARE_SERIAL members first
    static CObject* __stdcall CreateObject();         // 0x004025b0 new CPane(4)
    static const CRuntimeClass classCPane;            // 0x004703f8
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00402610

    int m_index;              // +0x04 the status bar pane, -1 when constructed
    int m_spacing;            // +0x08 added before each item
    int m_colourCount;        // +0x0c entries in m_colours
    BOOL m_animating;         // +0x10 the colours cycle
    int m_rate;               // +0x14 colour changes per 10 ticks (2)
    int m_colour;             // +0x18 the current colour
    int m_firstColour;        // +0x1c (stored and loaded, but the cycle always restarts at 0)
    int m_lastColour;         // +0x20 m_colourCount - 1
    DWORD* m_colours;         // +0x24 COLORREFs, new[]
    CPaneItemArray m_items;   // +0x28: m_pData +0x2c, m_nSize +0x30; owned

    explicit CPane(int spacing);  // 0x00402fc0 one colour: GetSysColor(COLOR_BTNFACE)
    // 0x00403080 (__cdecl: varargs) the colours follow the arguments
    CPane(int spacing, int colourCount, BOOL animating, int rate, int firstColour, ...);
    CPane(const CPane& other);    // 0x00403140 the items deep copied
    virtual ~CPane();             // vtable +0x04 (scalar deleting 0x00403060), body 0x00403280 the items deleted
    virtual void Serialize(CArchive& ar);  // vtable +0x08 0x00403310
    int AddItem();                // 0x004035a0 a new CPaneItem appended: its index
    // 0x00403610 (__cdecl: varargs) item `index`'s bitmap frames (they follow firstFrame, which is also the current frame), the
    // item laid out again and redrawn; FALSE when the frame array is not allocated
    BOOL SetItemFrames(int index, int frameCount, BOOL transparent, BOOL animating, int rate, int firstFrame, ...);
    BOOL SetItemText(int index, UINT id);           // 0x00403740 the text from a string resource
    BOOL SetItemText(int index, const char* text);  // 0x00403850
    virtual BOOL Update(UINT tick);                 // vtable +0x14 0x00403910 the colour and the items animated: TRUE when redrawn
    virtual void Draw(CDC* dc, RECT* rect);         // vtable +0x18 0x004039d0 the colour block, then the items
    void StartItem(int index);                      // 0x00403b00 m_animating set, the pane redrawn
    void StopItem(int index);                       // 0x00403b50
    void SetItemFrame(int index, int frame);        // 0x00403ba0 redrawn
    void SetItemRate(int index, int rate);          // 0x00403bf0
    void SetItemRange(int index, int first, int last);  // 0x00403c10
};
VALIDATE_SIZE(CPane, 0x3c);
VALIDATE_OFFSET(CPane, m_colours, 0x24);
VALIDATE_OFFSET(CPane, m_items, 0x28);
VALIDATE_SIZE(CPaneItem, 0x38);
VALIDATE_OFFSET(CPaneItem, m_text, 0x14);
VALIDATE_OFFSET(CPaneItem, m_frames, 0x34);
