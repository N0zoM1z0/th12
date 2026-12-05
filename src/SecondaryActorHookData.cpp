#include "SecondaryActorInstructionHooks.hpp"

// The parent score counter is reset at 15, so these are the complete
// fifteen live entries consumed by PublishHookScore.
const int g_SecondaryHookScoreValues[15] = {
    100, 100, 100, 50, 150,
    100, 100, 50, 50, 100,
    150, 100, 100, 50, 300
};

// Native format string at 0049F484.
const char g_SecondaryHookScoreFormat[] = "%d";
