// RainCloud: a cloud object that rains on the area beneath it.
//
// The cloud is a SimpleObject (a single sprite). On its first tick it creates a CWeatherEffect, a
// rectangle of falling rain 250 pixels tall hanging below the cloud, and from then on moves the rain
// with the cloud. The cloud's reported size includes the rain while it is falling, so the rain is
// redrawn along with the cloud.
//
// Related files: rain_cloud.cpp (the members), weather_effect.h (the rain itself), simple_object.h (the
// base class), macro.cpp (the CAOS command that creates a cloud).
//
// Technical notes: Creatures2.exe class RainCloud; a SimpleObject with a CWeatherEffect (the rain) below its
// frame, made on the first tick and moved with the cloud. Members are in src/rain_cloud.cpp; the
// DECLARE_SERIAL members are written out.
#pragma once
#include "simple_object.h"
#include "weather_effect.h"

// A cloud with rain beneath it (see the file header).
class RainCloud : public SimpleObject {  // vtable 0x00464f44, CRuntimeClass 0x00472810, size 0x25c
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x004376b0
    static const CRuntimeClass classRainCloud;        // 0x00472810 (schema 0x80000002; its _GetBaseClass, 0x00437710,
                                                      // is folded with SimpleObject::GetRuntimeClass)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00437720

    int m_density;            // +0x24c  the rain's kind (CWeatherEffect's second argument), 4 at first
    int m_rainHeight;         // +0x250  250 at first; the height of the rain in pixels
    int m_inset;              // +0x254  the rain's inset from the frame's sides: a tenth of the frame's width
    CWeatherEffect* m_effect; // +0x258  the rain, NULL until the first tick

    RainCloud();                                      // 0x0043dff0 SimpleObject(), no rain, density 4, height 250
    // 0x0043e050 SimpleObject(gallery, x, y, plane, 0, CClassifier(2, 0, 0, 0), b0, b1, b2, b3), density 4, height 250, no rain
    RainCloud(CGallery* gallery, int x, int y, DWORD plane, BYTE b0, BYTE b1, BYTE b2, BYTE b3);
    virtual ~RainCloud();                             // vtable +0x04 (scalar deleting 0x0043e030), body 0x0043e0d0 (empty)
    virtual void Serialize(CArchive& ar);             // vtable +0x08, 0x0043e110 SimpleObject::Serialize, then m_effect
    virtual void Kill();                              // +0x4c 0x0043e0e0 deletes the rain, then Object::Kill
    // Moving the cloud also moves its rain.
    virtual void Slot68(int dx, int dy);              // 0x0043e150 SimpleObject::Slot68, the rain moves by the same
    // 0x0043e180 SimpleObject::Slot70 (Scenery's code), the rain to (x + m_inset, y + the frame's height)
    virtual void Slot70(int x, int y);
    // The cloud's area and size, including the rain while it is falling.
    // +0x90 0x0043e350 with active rain (m_field28): the union of the rain's m_bounds and the cloud's bound, else the cloud's
    virtual void GetBound(RECT* rect);
    // +0xa8 0x0043e3f0 / +0xac 0x0043e4e0 the frame's width (the rain's when wider) / height (plus the rain's height),
    // the rain counting only while active
    virtual int Slota8();
    virtual int Slotac();
    // The per-tick update: creates the rain the first time, then animates it.
    // RECONSTRUCTION NOTE: the name UpdateSound is the base slot's; here the slot is the whole tick.
    // +0xd8 0x0043e1f0 the tick: the first one makes the rain below the frame (m_inset = width / 10; area from (x + m_inset,
    // y + height) to (x + width - m_inset, y + height + m_rainHeight), new CWeatherEffect(&area, m_density); an MFC exception
    // is reported), then the rain's Update and SimpleObject::UpdateSound
    virtual void UpdateSound();
};
VALIDATE_OFFSET(RainCloud, m_density, 0x24c);
VALIDATE_OFFSET(RainCloud, m_effect, 0x258);
VALIDATE_SIZE(RainCloud, 0x25c);
