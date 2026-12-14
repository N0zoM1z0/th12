#include "SessionDistortion.hpp"
#include <assert.h>
#include <limits.h>
#include <string.h>

int main()
{
    SessionDistortionRecord record;
    memset(&record, 0x5a, sizeof(record));
    const int inputs[] = {INT_MIN, -1, 0, 1, 99997, 99998, 99999, 100000, INT_MAX};
    for (unsigned int i = 0; i < sizeof(inputs) / sizeof(inputs[0]); ++i)
    {
        record.clears = inputs[i];
        record.attempts = 123;
        SessionDistortionRecord expected = record;
        if (expected.clears < 99999) ++expected.clears;
        record.IncrementClears();
        assert(memcmp(&record, &expected, sizeof(record)) == 0);
        record.clears = 456;
        record.attempts = inputs[i];
        expected = record;
        if (expected.attempts < 99999) ++expected.attempts;
        record.IncrementAttempts();
        assert(memcmp(&record, &expected, sizeof(record)) == 0);
    }
    record.clears = record.attempts = 99998;
    record.IncrementClears(); record.IncrementClears();
    record.IncrementAttempts(); record.IncrementAttempts();
    assert(record.clears == 99999 && record.attempts == 99999);
    return 0;
}
