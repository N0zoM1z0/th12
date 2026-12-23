#pragma once
struct SecondaryDebugSelectionView
{
    int current, previous, count;
    // Out of line at every native call, but callers treat ECX and EDX as
    // clobbered, as for an inline definition that was not expanded.
    __declspec(noinline) int SelectMenuItem(int value)
    {
        const int limit = count;
        if (limit)
        {
            if (value >= limit)
                return current = limit - 1;
            const int nonnegativeMask = value < 0 ? 0 : -1;
            return current = value & nonnegativeMask;
        }
        return current = value;
    }
};
