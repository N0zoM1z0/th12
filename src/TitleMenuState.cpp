#include "TitleMenuState.hpp"

// The initialized data cells and zero-filled runtime cells are shared
// by the title pages and the return-to-title runtime transition.
int g_RuntimeTitleEntrySelection = 0;
int g_TitleIdleFrames = 0;
int g_TitleDemoIndex = 0;
int g_TitleSavedDifficulty = 0;
int g_TitleSavedReplaySlot = 0;
int g_TitlePracticeStageIndex = 0;
int g_TitleSavedCharacterIndex = 0;
int g_TitleSavedShotIndex = 0;
unsigned char g_TitlePracticeKeyboardKeys[256];
