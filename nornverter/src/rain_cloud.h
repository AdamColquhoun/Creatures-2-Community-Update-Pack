// NornVerter.exe's cut-down copy of RainCloud from Creatures 2: a SimpleObject with a CWeatherEffect (the rain that
// falls beneath it). Members are in src/rain_cloud.cpp; the DECLARE_SERIAL members are written out. Its fields lie 8
// bytes later than in Creatures2.exe (0x25c bytes there); NornVerter.exe has only the constructor, destructor, Kill and
// Serialize of it.
#pragma once
#include "simple_object.h"
#include "weather_effect.h"

// A cloud with rain beneath it (see the file header).
class RainCloud : public SimpleObject {  // vtable 0x00416b68, CRuntimeClass 0x0041a9c0, size 0x264
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040a450 new RainCloud
    static const CRuntimeClass classRainCloud;        // 0x0041a9c0 (schema 0x80000002; its _GetBaseClass, 0x0040a250,
                                                      // is folded with SimpleObject::GetRuntimeClass)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040a4b0

    int m_density;            // +0x254  the rain's kind, 4 at first
    int m_rainHeight;         // +0x258  250 at first
    int m_inset;              // +0x25c  0 at first
    CWeatherEffect* m_effect; // +0x260  the rain, NULL at first

    RainCloud();                                      // 0x0040b660 SimpleObject(), the defaults
    virtual ~RainCloud();                             // vtable +0x04 (scalar deleting 0x0040b6a0), 0x0040b6c0 empty
    // vtable +0x08, 0x0040b700 SimpleObject::Serialize (empty), then the rain (WriteObject / operator>>)
    virtual void Serialize(CArchive& ar);
    virtual void Kill();                              // vtable +0x14, 0x0040b6d0 the rain deleted, then Object::Kill
};
VALIDATE_OFFSET(RainCloud, m_density, 0x254);
VALIDATE_OFFSET(RainCloud, m_rainHeight, 0x258);
VALIDATE_OFFSET(RainCloud, m_inset, 0x25c);
VALIDATE_OFFSET(RainCloud, m_effect, 0x260);
VALIDATE_SIZE(RainCloud, 0x264);
