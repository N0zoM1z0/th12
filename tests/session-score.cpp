#include "SessionScore.hpp"
#include <assert.h>
#include <limits.h>

int main()
{
    struct Example { int initial, amount, expected; };
    const Example examples[] = {
        {100, 9, 100}, {100, -9, 100}, {100, 19, 101}, {100, -19, 99},
        {0, INT_MIN, -214748364}, {0, INT_MAX, 214748364},
        {999999998, 10, 999999999}, {999999999, 10, 999999999},
        {1000000001, 0, 999999999}, {-100, -10, -101},
        {INT_MAX, 10, INT_MIN}, {INT_MIN, -10, 999999999}
    };
    for (unsigned int i = 0; i < sizeof(examples) / sizeof(examples[0]); ++i)
    {
        SessionScoreView view = {0x13572468, examples[i].initial};
        view.AddRawScore(examples[i].amount);
        // The i386 contract wraps before the signed upper-bound comparison.
        assert(view.score == examples[i].expected && view.unknown000 == 0x13572468);
    }
    return 0;
}
