// ScienceKit.exe biochemistry themes: loading, saving and editing the named chemical sets of the biochemistry page.
// Declarations: src/theme_list.h.
// Compiler-generated, not reconstructed as source: 0x00404130 (the implicit destructor's out-of-line copy for the unwind
// funclets of CBiochemPage) and 0x00405f20 (CStringArray::GetAt, afxcoll.inl, emitted out of line).
#include <windows.h>
#include <stdlib.h>
#include "theme_list.h"

// RE_CLASS(CThemeList)
// RE_HOOK(Load, 0x00405680)
// RE_HOOK(Save, 0x00405840)
// RE_HOOK(GetName, 0x00405940)
// RE_HOOK(GetValues, 0x00405960)
// RE_HOOK(Add, 0x00405ac0)
// RE_HOOK(SetValues, 0x00405b90)
// RE_HOOK(Remove, 0x00405c30)

static const char kThemesKey[] = "Themes";
static const UINT IDS_DEFAULT_THEME = 0x190f;  // name of the theme made when the registry holds none
static const int kDefaultThemeSlots = 6;

// Reads every theme from the "Themes" registry key (creating it if needed); makes a default theme if there is none.
// 0x00405680
BOOL CThemeList::Load(HKEY settings)
{
    if (settings == NULL)
        return FALSE;
    int defaults[kDefaultThemeSlots] = {-1, -1, -1, -1, -1, -1};
    HKEY key;
    DWORD disposition;
    if (RegCreateKeyEx(settings, kThemesKey, 0, NULL, REG_OPTION_NON_VOLATILE, KEY_READ, NULL, &key, &disposition)
        != ERROR_SUCCESS)
    {
        return FALSE;
    }

    m_names.SetSize(0);
    m_values.SetSize(0);
    if (disposition == REG_OPENED_EXISTING_KEY)
    {
        char name[64];
        char value[64];
        DWORD nameSize = sizeof name - 1;
        DWORD valueSize = sizeof value - 1;
        DWORD type;
        int count = 0;
        for (DWORD index = 0;
             RegEnumValue(key, index, name, &nameSize, NULL, &type, (BYTE*)value, &valueSize) == ERROR_SUCCESS;
             index++)
        {
            if (type == REG_SZ || type == REG_EXPAND_SZ)
            {
                name[nameSize < sizeof name ? nameSize : sizeof name - 1] = '\0';
                value[valueSize < sizeof value ? valueSize : sizeof value - 1] = '\0';
                m_names.SetAtGrow(count, name);
                m_values.SetAtGrow(count, value);
                count++;
            }
            nameSize = sizeof name - 1;
            valueSize = sizeof value - 1;
        }
    }
    RegCloseKey(key);

    if (m_names.GetSize() <= 0)
    {
        // FIXED (was ORIGINAL QUIRK): initialise all 6 empty slots matching the biochemistry page's 6 graph slots
        CString name;
        name.LoadString(IDS_DEFAULT_THEME);
        Add(name, defaults, kDefaultThemeSlots);
    }
    return TRUE;
}

// Replaces the stored themes with the current list.
// 0x00405840
BOOL CThemeList::Save(HKEY settings)
{
    if (settings == NULL)
        return FALSE;
    HKEY key;
    DWORD disposition;
    if (RegCreateKeyEx(settings, kThemesKey, 0, NULL, REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &key, &disposition)
        != ERROR_SUCCESS)
    {
        return FALSE;
    }

    if (disposition == REG_OPENED_EXISTING_KEY)
    {
        // delete the stored themes: always value 0, since the others move up behind a deleted one
        char name[64];
        DWORD nameSize = sizeof name;
        while (RegEnumValue(key, 0, name, &nameSize, NULL, NULL, NULL, NULL) == ERROR_SUCCESS)
        {
            if (RegDeleteValue(key, name) != ERROR_SUCCESS)
                break;
            nameSize = sizeof name;
        }
    }
    for (int i = 0; i < m_names.GetSize(); i++)
    {
        // FIXED (was ORIGINAL BUG): include the terminating NUL byte in the REG_SZ data length (and NUL-terminate on Load)
        RegSetValueEx(key, m_names[i], 0, REG_SZ, (const BYTE*)(LPCSTR)m_values[i], m_values[i].GetLength() + 1);
    }
    RegCloseKey(key);
    return TRUE;
}

// The name of theme `index`.
// 0x00405940
CString CThemeList::GetName(int index) const
{
    if (index < 0 || index >= m_names.GetSize())
        return CString();
    return m_names.GetAt(index);
}

// Splits theme `index` into up to `count` chemical numbers; missing slots are -1.
// 0x00405960
void CThemeList::GetValues(int index, int* values, int count) const
{
    if (values == NULL || count <= 0)
        return;
    CString field;
    CString text;
    for (int i = 0; i < count; i++)
        values[i] = -1;

    if (index < 0 || index >= m_values.GetSize())
        return;
    text = m_values.GetAt(index);
    for (int i = 0; i < count && text.GetLength() != 0; i++)
    {
        field = text.SpanExcluding("|");
        int remain = text.GetLength() - field.GetLength() - 1;
        text = remain > 0 ? text.Right(remain) : "";
        values[i] = atoi(field);
    }
}

// Appends a theme with the given chemicals and returns its index.
// 0x00405ac0
int CThemeList::Add(CString name, const int* values, int count)
{
    CString field;
    int index = m_names.GetSize();
    m_names.SetAtGrow(index, name);
    m_values.SetAtGrow(index, "");
    if (values != NULL)
    {
        for (int i = 0; i < count; i++)
        {
            field.Format("%d|", values[i]);
            m_values[index] += field;
        }
    }
    return index;
}

// Replaces the chemicals of theme `index`.
// 0x00405b90
void CThemeList::SetValues(int index, const int* values, int count)
{
    if (index < 0 || index >= m_values.GetSize() || values == NULL)
        return;
    CString field;
    m_values[index].Empty();
    for (int i = 0; i < count; i++)
    {
        field.Format("%d|", values[i]);
        m_values[index] += field;
    }
}

// Deletes theme `index`.
// 0x00405c30
void CThemeList::Remove(int index)
{
    if (index < 0 || index >= m_names.GetSize())
        return;
    m_names.RemoveAt(index);
    if (index < m_values.GetSize())
        m_values.RemoveAt(index);
}
