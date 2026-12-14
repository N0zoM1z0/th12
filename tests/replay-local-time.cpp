#include "ReplayLocalTime.hpp"
#include <assert.h>
#include <stdlib.h>

int main()
{
    assert(_putenv("TZ=UTC0") == 0);
    _tzset();
    const __time64_t timestamps[] = {0, 86400, 951782400, 123456789, 2147483647, 2147483648LL, 4102444800LL};
    for (unsigned int i = 0; i < sizeof(timestamps)/sizeof(timestamps[0]); ++i)
    {
        __time64_t value = timestamps[i];
        struct tm expected = *_localtime64(&value);
        struct tm *actual = GetReplayLocalTime(&value);
        assert(actual && actual->tm_sec == expected.tm_sec && actual->tm_min == expected.tm_min);
        assert(actual->tm_hour == expected.tm_hour && actual->tm_mday == expected.tm_mday);
        assert(actual->tm_mon == expected.tm_mon && actual->tm_year == expected.tm_year);
        assert(actual->tm_wday == expected.tm_wday && actual->tm_yday == expected.tm_yday);
        assert(actual->tm_isdst == expected.tm_isdst && value == timestamps[i]);
    }
    __time64_t negative = -1;
    assert(GetReplayLocalTime(&negative) == 0 && negative == -1);
    return 0;
}
