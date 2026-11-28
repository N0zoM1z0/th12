#pragma once
#include <stddef.h>

// A projection of the existing session settings prefix; this supplies no new
// storage and does not infer a nominal type for the remaining settings.
struct SessionScoreView
{
    unsigned int unknown000;
    int score;
    void AddRawScore(int amount);
};
typedef char SessionScoreLayout[(offsetof(SessionScoreView, score) == 4) ? 1 : -1];
