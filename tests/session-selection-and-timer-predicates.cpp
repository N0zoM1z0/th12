#include "SessionSelectionIndex.hpp"
#include "StageTimerPredicates.hpp"
#include <assert.h>
#include <limits.h>
#include <string.h>

int main()
{
    const int values[] = {INT_MIN, -1, 0, 1, 2, INT_MAX};
    for (unsigned int i = 0; i < sizeof(values) / sizeof(values[0]); ++i)
        for (unsigned int j = 0; j < sizeof(values) / sizeof(values[0]); ++j)
        {
            SessionSelectionIndexView settings, before;
            memset(&settings, 0xa5, sizeof(settings));
            settings.primarySelection = values[i];
            settings.secondarySelection = values[j];
            before = settings;
            unsigned int expected = static_cast<unsigned int>(values[i]) * 2u + static_cast<unsigned int>(values[j]);
            assert(static_cast<unsigned int>(GetSessionSelectionIndex(&settings)) == expected);
            assert(!memcmp(&settings, &before, sizeof(settings)));
            StageTimerPredicateView timer, saved;
            memset(&timer, 0xa5, sizeof(timer));
            timer.current = values[i];
            timer.previous = values[j];
            saved = timer;
            assert(timer.IsAfter(values[j]) == (values[i] > values[j]));
            assert(timer.IsBefore(values[j]) == (values[i] < values[j]));
            assert(timer.IsAt(values[j]) == (values[i] == values[j]));
            assert(timer.IsAtOrBefore(values[j]) == (values[i] <= values[j]));
            assert(timer.IsAtOrAfter(values[j]) == (values[i] >= values[j]));
            assert(HasStageTimerFrameChanged(&timer) == (values[i] != values[j]));
            assert(!memcmp(&timer, &saved, sizeof(timer)));
        }
    return 0;
}
