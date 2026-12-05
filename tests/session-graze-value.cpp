#include "SessionGrazeValue.hpp"
#include "SecondaryGraze.hpp"
#include <assert.h>
#include <limits.h>
#include <string.h>

int main()
{
    const struct { int input, expected; } cases[] =
    {
        {0, 0}, {99, 0}, {100, 0}, {999, 0}, {1000, 10},
        {1099, 10}, {1999, 10}, {2000, 20},
        {-99, 0}, {-100, 0}, {-999, 0}, {-1000, -10},
        {-1099, -10}, {-1999, -10}, {-2000, -20},
        {INT_MAX, 21474830}, {INT_MIN, -21474830}
    };
    SecondaryGrazeSettingsView settings, before;
    for (unsigned int i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i)
    {
        memset(&settings, 0xa5, sizeof(settings));
        settings.value = cases[i].input;
        memcpy(&before, &settings, sizeof(settings));
        assert(GetRoundedSessionGrazeValue(&settings) == cases[i].expected);
        assert(memcmp(&settings, &before, sizeof(settings)) == 0);
    }
    return 0;
}
