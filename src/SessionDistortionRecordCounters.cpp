#include "SessionDistortion.hpp"

void SessionDistortionRecord::IncrementClears()
{
    int count = clears;
    if (count < 99999)
        clears = count + 1;
}

void SessionDistortionRecord::IncrementAttempts()
{
    int count = attempts;
    if (count < 99999)
        attempts = count + 1;
}
