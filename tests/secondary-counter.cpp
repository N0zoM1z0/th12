#include "SecondaryCounter.hpp"
#include <assert.h>
#include <limits.h>

int main()
{
    SecondaryCounterView counter = { 10, 11, 12, 70, 10, 0x80 };
    assert(counter.Subtract(3) == 7 && counter.scaled == 70);
    counter.value = INT_MIN;
    assert(counter.Subtract(1) == INT_MAX);

    counter.flags = 0xa5;
    counter.SetFlag(2);
    assert(counter.flags == 0xa4);
    counter.SetFlag(3);
    assert(counter.flags == 0xa5);
    counter.baseline = 10;
    counter.SetScaled(10);
    // A negative remainder is truncated toward zero, not rounded down.
    assert(counter.Subtract(1) == 10 && counter.scaled == 69);
    assert(counter.Subtract(6) == 9 && counter.scaled == 63);
    assert(counter.Subtract(-14) == 11 && counter.scaled == 77);

    counter.baseline = -3;
    counter.SetScaled(-3);
    assert(counter.Subtract(1) == -3 && counter.scaled == -22);
    counter.baseline = INT_MAX;
    counter.SetScaled(INT_MAX);
    assert(counter.scaled == 2147483641);
    assert(counter.Subtract(1) == INT_MAX);
    counter.baseline = INT_MIN;
    counter.SetScaled(INT_MIN);
    assert(counter.scaled == INT_MIN);
    assert(counter.Subtract(1) == INT_MIN && counter.scaled == INT_MAX);

    counter.value = -1;
    assert(counter.IsPositive() == 0);
    counter.value = 0;
    assert(counter.IsPositive() == 0);
    counter.value = 1;
    assert(counter.IsPositive() == 1);
    counter.flags = 0xf3;
    counter.unknown004 = 11;
    counter.unknown008 = 12;
    counter.ResetValues();
    assert(counter.flags == 0xf1);
    assert(counter.value == 0 && counter.unknown004 == 0 && counter.unknown008 == 0);
    assert(counter.scaled == INT_MAX && counter.baseline == INT_MIN);
    return 0;
}
