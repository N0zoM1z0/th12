#include "SessionRetention.hpp"

// Actual service inputs, independent of the retained-host global.
extern "C" void __stdcall SessionRetentionProbe(int operation,
    SessionRetentionAnimationsPrefixView *animations)
{
    if (operation) DestroySessionRetentionAnimations(animations);
    else PrepareSessionRetention();
}
