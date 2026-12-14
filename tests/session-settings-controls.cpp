#include "SessionSettingsControls.hpp"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

namespace
{
struct Storage
{
    unsigned int before;
    union Data { unsigned int align; unsigned char bytes[sizeof(RuntimeSessionStartSettingsView)]; } data;
    unsigned int after;
};
typedef void (__stdcall *Setter)(RuntimeSessionStartSettingsView *, int);
struct SetterCase { Setter setter; size_t offset; };
const SetterCase setters[] = {
    {SetSessionSettingsAdjustment, 0x8c},
    {SetSessionSettingsLives, 0x58},
    {SetSessionSettingsLifeFragments, 0x5c},
    {SetSessionSettingsBombFragments, 0x64},
    {SetSessionSettingsScore, 0x04},
    {SetSessionSettingsValue9c, 0x9c},
    {SetSessionSettingsContinueCount, 0x84}
};
RuntimeSessionStartSettingsView *View(Storage &storage)
{
    return reinterpret_cast<RuntimeSessionStartSettingsView *>(storage.data.bytes);
}
void Initialize(Storage &storage, unsigned int pattern)
{
    memset(&storage, pattern, sizeof(storage));
}
}

int main()
{
    const int values[] = {INT_MIN, -12345, -1, 0, 1, 12345, INT_MAX};
    for (unsigned int i=0;i<sizeof(setters)/sizeof(*setters);++i)
        for (unsigned int j=0;j<sizeof(values)/sizeof(*values);++j)
        {
            Storage actual, expected;
            Initialize(actual, 0xa5);
            expected=actual;
            memcpy(expected.data.bytes+setters[i].offset, values+j, sizeof(int));
            setters[i].setter(View(actual), values[j]);
            assert(!memcmp(&actual,&expected,sizeof(actual)));
        }
    for (unsigned int i=0;i<sizeof(values)/sizeof(*values);++i)
        for (unsigned int j=0;j<sizeof(values)/sizeof(*values);++j)
        {
            Storage actual, expected;
            Initialize(actual, 0x5a);
            View(actual)->power=values[i];
            View(actual)->step=values[j];
            expected=actual;
            if(values[i]<values[j]) View(expected)->power=values[j];
            ClampSessionSettingsPowerMinimum(View(actual));
            assert(!memcmp(&actual,&expected,sizeof(actual)));
        }
    struct ScaledCase {float value; int result;};
    const ScaledCase scaled[] = {
        {0.0f,0}, {-0.0f,0}, {0.125f,12}, {-0.125f,-12},
        {1.25f,125}, {-1.25f,-125}, {0.01f,0}, {-0.01f,0},
        {0.1f,10}, {-0.1f,-10}, {16777216.0f,1677721600}
    };
    for(unsigned int i=0;i<sizeof(scaled)/sizeof(*scaled);++i)
    {
        Storage actual, expected;
        Initialize(actual,0x96);
        expected=actual;
        View(expected)->value38=scaled[i].result;
        SetSessionSettingsScaledValue38(View(actual),scaled[i].value);
        assert(!memcmp(&actual,&expected,sizeof(actual)));
    }
    for(unsigned int pattern=0;pattern<4;++pattern)
    {
        Storage actual, expected;
        Initialize(actual,0x55*pattern);
        expected=actual;
        View(expected)->transition7c=View(expected)->transition80=0;
        ClearSessionSettingsTransition(View(actual));
        assert(!memcmp(&actual,&expected,sizeof(actual)));
        ClearSessionSettingsTransition(View(actual));
        assert(!memcmp(&actual,&expected,sizeof(actual)));
    }
    puts("Session settings controls passed (113 cases, four repeated reset patterns)");
    return 0;
}
