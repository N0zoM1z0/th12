#include "SessionResourceFlagControls.hpp"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

namespace
{
struct Storage
{
    unsigned int before;
    SessionResourceFlagView settings;
    unsigned int after;
};

void Check(unsigned int initial, unsigned int value, unsigned int bit)
{
    Storage actual, expected;
    memset(&actual, 0xa5, sizeof(actual));
    actual.settings.flags = initial;
    memcpy(&expected, &actual, sizeof(actual));
    expected.settings.flags = (initial & ~(1u << bit)) | ((value & 1u) << bit);
    if (bit == 3)
        actual.settings.SetBit3(value);
    else if (bit == 1)
        actual.settings.SetBit1(value);
    else
        SetSessionResourceFlagBit0(&actual.settings, value);
    assert(!memcmp(&actual, &expected, sizeof(actual)));
    assert(GetSessionResourceFlagBit1(&actual.settings) == ((expected.settings.flags >> 1) & 1u));
    assert(!memcmp(&actual, &expected, sizeof(actual)));
}
}

int main()
{
    const unsigned int patterns[] = {0, 1, 2, 4, 8, 15, 0xffffffffu, 0x55555555u,
        0xaaaaaaaau, 0x80000000u, 0x12345678u};
    const unsigned int values[] = {0, 1, 2, 3, 0xffffffffu, 0x80000000u, 0x80000001u};
    unsigned int cases = 0;
    for (unsigned int i = 0; i < sizeof(patterns) / sizeof(*patterns); ++i)
    {
        for (unsigned int j = 0; j < sizeof(values) / sizeof(*values); ++j)
        {
            Check(patterns[i], values[j], 0);
            Check(patterns[i], values[j], 1);
            Check(patterns[i], values[j], 3);
            cases += 3;
        }
        Storage actual, expected;
        memset(&actual, 0x5a, sizeof(actual));
        actual.settings.flags = patterns[i];
        memcpy(&expected, &actual, sizeof(actual));
        expected.settings.flags &= ~4u;
        ClearSessionResourceFlagBit2(&actual.settings);
        assert(!memcmp(&actual, &expected, sizeof(actual)));
        ClearSessionResourceFlagBit2(&actual.settings);
        assert(!memcmp(&actual, &expected, sizeof(actual)));
        ++cases;
    }
    printf("Session resource flag controls passed (%u cases)\n", cases);
    return 0;
}
