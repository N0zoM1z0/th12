#include "TitleDrawingData.hpp"

// The complete ten-entry stage-name table at 4AEE60. The following
// replay-specific name table is a distinct owner.
const char *const g_TitleStageNames[10] = {
    "test   ", "Stage 1", "Stage 2", "Stage 3", "Stage 4",
    "Stage 5", "Stage 6", "Extra  ", "Clear  ", "ExClear"
};
const char g_TitleStageUnavailableFormat[] = "%s  ---------";
const char g_TitleStageValueFormat[] = "%s  %.8d0";
const char g_TitleScoreDatedFormat[] = "%2d  %s  %9ld%d  %.4d/%.2d/%.2d %.2d:%.2d  %s  %2.1f%%";
const char g_TitleScoreUndatedFormat[] = "%2d  %s  %9ld%d  ----/--/-- --:--  Stage -  ---%%";
const char g_TitleScoreCountFormat[] = "    %5d";
const char g_TitleScoreTimeFormat[] = "%3d:%.2d:%.2d";
