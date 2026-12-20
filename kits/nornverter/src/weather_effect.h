// NornVerter.exe's cut-down copy of CWeatherEffect from Creatures 2: a rectangle of falling rain drawn over the world.
// In Creatures 2 each effect is an area in which a 64 x 64 rain texture scrolls downwards, slanting with the room's
// wind; rain clouds (src/rain_cloud.h) own one each. NornVerter.exe links only the factory, the default constructor,
// the destructor and Serialize, and keeps no list of live effects.
// A 0x44 byte saved object; it holds a reference to the shared "rain" backing (gallery). Members are in
// src/weather_effect.cpp; the DECLARE_SERIAL members are written out. Addresses marked Creatures2.exe are declared only.
#pragma once
#include "mfc_app.h"
#include "map_data.h"
#include "layout_check.h"

class CWeatherEffect;
extern CWeatherEffect* g_weatherEffects;  // Creatures2.exe 0x00482ce0 head of the list of live effects (linked through m_next; NornVerter.exe
                                          // keeps no list)

// One area of falling rain (see the file header).
class CWeatherEffect : public CObject {  // vtable 0x004170d4, CRuntimeClass 0x0041af08
public:
    enum { DEFAULT_SIZE = 100, DEFAULT_KIND = 7 };  // the default constructor's area width / height and kind
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00412da0
    static const CRuntimeClass classCWeatherEffect;   // 0x0041af08 (schema 0x80000001; its _GetBaseClass, Creatures2.exe 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00412e00

    CWeatherEffect* m_next;  // +0x04  next effect on g_weatherEffects
    CBacking* m_backing;     // +0x08  the "rain" backing, reference counted (count at backing +0x14)
    int m_x;                 // +0x0c  area left
    int m_y;                 // +0x10  area top
    int m_width;             // +0x14  area width (100 by default)
    int m_height;            // +0x18  area height (100 by default)
    int m_slant;             // +0x1c  horizontal drift in 1/256 of the height
    int m_field20;           // +0x20
    int m_field24;           // +0x24  8 when constructed
    int m_field28;           // +0x28
    int m_field2c;           // +0x2c
    RECT m_bounds;           // +0x30  covered rectangle (left, top, right, bottom)
    int m_kind;              // +0x40  the second constructor argument (7 by default)

    // The empty effect (for loading) and an effect covering `area` drawn with image `kind`. In Creatures2.exe both
    // join the global list and the destructor leaves it.
    CWeatherEffect();                                 // 0x00412e50 (NornVerter.exe: m_bounds untouched, not listed)
    CWeatherEffect(const RECT* area, int kind);       // Creatures2.exe 0x0045cf10
    virtual ~CWeatherEffect();                        // vtable +0x04 (scalar deleting 0x00412e90), body 0x00412eb0
    // Saves or loads the effect with the world.
    // 0x00412f00, vtable +0x08: g_value482ce4 first (the screen flashes), the backing, the fields and m_bounds
    virtual void Serialize(CArchive& ar);
    // The per-tick update: advances starting / stopping, follows the wind and scrolls the rain.
    // Creatures2.exe 0x0045d860 the tick: nothing while m_field28 is 0; m_field28 2 / 3 step m_field2c by m_field24 (past the height: 0,
    // m_field28 1 / 0); the slant eases toward 3 x the wind of the room at the area's centre; m_bounds follow; the area
    // (old bounds widened to the new left / right) is redrawn; m_field20 steps back by m_field24 (mod 64)
    void Update();
    // Move the rain area (the owning cloud calls these).
    void MoveBy(int dx, int dy);       // Creatures2.exe 0x0045da70 the area moves (x wrapped to the world), m_bounds follow
    void MoveTo(int x, int y);         // Creatures2.exe 0x0045da00 the area's corner, m_bounds follow
    // Draws the rain into the screen buffer; returns the next effect so the caller can walk the list.
    // Creatures2.exe 0x0045d3d0 the backing's frame m_kind is locked; while m_field28 is set its 64 x 64 texture (zero pixels clear) is
    // drawn over the area into the target, the view's top left at (a, b): rows from m_field20 (mod 64), each shifted by
    // the slant (1/256 pixel per row), clipped to the view (m_field28 2 draws only m_field2c rows, 3 skips them); the frame
    // is locked again; returns m_next
    CWeatherEffect* Draw(class RenderTarget* target, RECT* view, int a, int b);
};
CArchive& __stdcall operator>>(CArchive& ar, CWeatherEffect*& pOb);  // 0x00412e30 ReadObject(RUNTIME_CLASS(CWeatherEffect))
extern int g_value482ce4;  // 0x0042080c (Creatures2.exe 0x00482ce4) the screen flashes left (saved with every effect)
VALIDATE_SIZE(CWeatherEffect, 0x44);
VALIDATE_OFFSET(CWeatherEffect, m_next, 0x04);
VALIDATE_OFFSET(CWeatherEffect, m_backing, 0x08);
VALIDATE_OFFSET(CWeatherEffect, m_x, 0x0c);
VALIDATE_OFFSET(CWeatherEffect, m_y, 0x10);
VALIDATE_OFFSET(CWeatherEffect, m_width, 0x14);
VALIDATE_OFFSET(CWeatherEffect, m_height, 0x18);
VALIDATE_OFFSET(CWeatherEffect, m_slant, 0x1c);
VALIDATE_OFFSET(CWeatherEffect, m_field20, 0x20);
VALIDATE_OFFSET(CWeatherEffect, m_field24, 0x24);
VALIDATE_OFFSET(CWeatherEffect, m_field28, 0x28);
VALIDATE_OFFSET(CWeatherEffect, m_field2c, 0x2c);
VALIDATE_OFFSET(CWeatherEffect, m_bounds, 0x30);
VALIDATE_OFFSET(CWeatherEffect, m_kind, 0x40);
