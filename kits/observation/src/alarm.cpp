// ObservationKit.exe alarm: one "warn me when creature X's chemical C goes above / below T" rule from the Alarms
// page. Builds the CAOS test the page sends to the game, and converts itself to and from its registry value.
// Class declaration: src/alarm.h. Used by src/alarms_page.cpp.
#include <windows.h>
#include "alarm.h"
#include "macro_reply.h"

// RE_CLASS(CAlarm)
// RE_HOOK(CAlarm, 0x00401000)
// RE_HOOK(GetRegistryValue, 0x00401070)
// RE_HOOK(Parse, 0x004010a0)
// RE_HOOK(GetText, 0x00401120)
// RE_HOOK(SetCreature, 0x00401140)
// RE_HOOK(SetOperator, 0x00401160)
// RE_HOOK(SetChemical, 0x00401180)
// RE_HOOK(SetThreshold, 0x004011a0)
// RE_HOOK(BuildText, 0x004011c0)
// RE_HOOK(~CAlarm, 0x00402860)

// A new, disabled alarm: any creature, chemical 0, "greater than" 0.
// 0x00401000
CAlarm::CAlarm()
{
    m_textValid = FALSE;
    m_enabled = FALSE;
    m_creature = 0;
    m_chemical = 0;
    m_operator = "gt";
    m_threshold = 0;
}

// Writes the alarm as its registry value "enabled|chemical|creature|operator|threshold|".
// 0x00401070
void CAlarm::GetRegistryValue(CString& value) const
{
    value.Format("%d|%d|%ld|%s|%d|", m_enabled != 0, m_chemical, m_creature, (LPCSTR)m_operator, m_threshold);
}

// Reads the alarm back from its registry value (the format GetRegistryValue writes).
// LOGIC NOTE: m_textValid is not cleared; this is safe only because Parse is used on freshly created alarms.
// 0x004010a0
void CAlarm::Parse(LPCSTR value)
{
    char op[128];
    LPCSTR cursor = (value != NULL) ? value : "";
    m_enabled = ReadReplyInt(&cursor) != 0;
    m_chemical = ReadReplyInt(&cursor);
    m_creature = ReadReplyInt(&cursor);
    ReadReplyField(&cursor, op, sizeof op);
    m_operator = op;
    m_threshold = ReadReplyInt(&cursor);
    m_textValid = FALSE;
}

// Returns the alarm's CAOS test, building it first if a field has changed.
// 0x00401120
LPCSTR CAlarm::GetText()
{
    if (!m_textValid) {
        BuildText();
    }
    return m_text;
}

// Sets the creature watched (its moniker, 0 = any creature).
// 0x00401140
void CAlarm::SetCreature(long creature)
{
    m_textValid = FALSE;
    m_creature = creature;
}

// Sets the comparison, "gt" or "lt".
// 0x00401160
void CAlarm::SetOperator(LPCSTR op)
{
    m_operator = (op != NULL) ? op : "gt";
    m_textValid = FALSE;
}

// Sets the chemical watched.
// 0x00401180
void CAlarm::SetChemical(int chemical)
{
    m_textValid = FALSE;
    m_chemical = chemical;
}

// Sets the threshold the chemical is compared with.
// 0x004011a0
void CAlarm::SetThreshold(int threshold)
{
    m_textValid = FALSE;
    m_threshold = threshold;
}

// Builds the CAOS macro that asks the game whether the alarm should go off; its reply is "1" or "0".
// 0x004011c0
void CAlarm::BuildText()
{
    // the CAOS test leaves var0 = 1 when the chemical of the creature (or of any live creature) passes the threshold
    if (m_creature != 0) {
        m_text.Format("setv var0 0,targ crea %ld,doif dead eq 0,doif chem %d %s %d,setv var0 1,endi,endi,dde: putv var0",
                      m_creature, m_chemical, (LPCSTR)m_operator, m_threshold);
    } else {
        // LOGIC NOTE: enum 4 1 0 walks family 4 (creatures), genus 1 (Norns), any species, so "any creature" appears
        // to mean any live Norn; Grendels and Ettins are not checked.
        m_text.Format("setv var0 0,enum 4 1 0,doif dead eq 0,doif chem %d %s %d,setv var0 1,endi,endi,next,"
                      "dde: putv var0",
                      m_chemical, (LPCSTR)m_operator, m_threshold);
    }
    m_textValid = TRUE;
}

// Nothing to do: the strings clean themselves up.
// 0x00402860
CAlarm::~CAlarm()
{
}
