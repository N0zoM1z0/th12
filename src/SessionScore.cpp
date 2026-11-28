#include "SessionScore.hpp"

void SessionScoreView::AddRawScore(int amount)
{
    score += amount / 10;
    if (score >= 1000000000) score = 999999999;
}
