#include "MenuSelectionControls.hpp"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

namespace
{
struct Storage
{
    unsigned int before;
    MenuSelectionView selection;
    unsigned int after;
};
void Setup(Storage &storage, int current, int count, int wrap)
{
    memset(&storage, 0xa5, sizeof(storage));
    storage.selection.position.current = current;
    storage.selection.position.count = count;
    storage.selection.wrapEnabled = wrap;
    storage.selection.excludedCount = 0;
}
struct MoveCase
{
    int current, count, wrap, excluded, direction, result;
};
}

int main()
{
    const int values[] = {INT_MIN, -1, 0, 1, 7, 999, INT_MAX};
    unsigned int cases = 0;
    for (unsigned int i = 0; i < sizeof(values)/sizeof(*values); ++i)
    {
        Storage actual, expected;
        Setup(actual, values[i], 5, values[i]);
        memcpy(&expected, &actual, sizeof(actual));
        expected.selection.wrapEnabled = 1;
        EnableMenuSelectionWrap(&actual.selection);
        assert(!memcmp(&actual, &expected, sizeof(actual)));
        ++cases;
        expected.selection.position.count = values[i];
        SetMenuSelectionCount(&actual.selection, values[i]);
        assert(!memcmp(&actual, &expected, sizeof(actual)));
        ++cases;
        assert(GetMenuSelectionCurrent(&actual.selection) == values[i]);
        assert(!memcmp(&actual, &expected, sizeof(actual)));
        ++cases;
        expected.selection.depth = 0;
        expected.selection.position.current = 0;
        expected.selection.excludedCount = 0;
        expected.selection.wrapEnabled = 1;
        expected.selection.position.count = 999;
        ResetMenuSelectionDefaults(&actual.selection);
        assert(!memcmp(&actual, &expected, sizeof(actual)));
        ResetMenuSelectionDefaults(&actual.selection);
        assert(!memcmp(&actual, &expected, sizeof(actual)));
        ++cases;
    }

    const MoveCase moves[] = {
        {0, 7, 1, -1, -1, 6}, {6, 7, 1, -1, 1, 0},
        {0, 7, 0, -1, -1, 0}, {6, 7, 0, -1, 1, 6},
        {2, 7, 1, 3, 1, 4}, {2, 7, 1, 1, -1, 0},
        {0, 7, 1, 6, -1, 5}, {6, 7, 1, 0, 1, 1},
        {-4, 0, 1, -1, 1, -4}, {-4, -1, 0, -1, -1, -4},
        {3, 7, 1, -1, -1, 2}, {3, 7, 1, -1, 1, 4}
    };
    for (unsigned int i = 0; i < sizeof(moves)/sizeof(*moves); ++i)
    {
        const MoveCase &c = moves[i];
        Storage actual, expected;
        Setup(actual, c.current, c.count, c.wrap);
        if (c.excluded >= 0)
        {
            actual.selection.excluded[0] = c.excluded;
            actual.selection.excludedCount = 1;
        }
        memcpy(&expected, &actual, sizeof(actual));
        expected.selection.position.current = c.result;
        const int result = c.direction < 0 ?
            MoveMenuSelectionPrevious(&actual.selection) :
            MoveMenuSelectionNext(&actual.selection);
        assert(result == c.result);
        assert(!memcmp(&actual, &expected, sizeof(actual)));
        ++cases;
    }
    printf("Menu selection controls passed (%u cases)\n", cases);
    return 0;
}
