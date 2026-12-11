#include "TitleReplayDrawingData.hpp"

const char *const g_TitleReplayPlayerNames[6] = {
    "ReimuA ", "ReimuB ", "MarisaA", "MarisaB", "SanaeA ", "SanaeB "
};
const char *const g_TitleReplayDifficultyNames[10] = {
    "Easy   ", "Normal ", "Hard   ", "Lunatic", "Extra  ", "E", "N", "H", "L", "X"
};
const char *const g_TitleReplayStageNames[10] = {
    "tst", "St1", "St2", "St3", "St4", "St5", "St6", "Ex ", "All", "ExA"
};
const char g_TitleReplaySlotFormat[] =
    "No.%.2d %s %.2d/%.2d/%.2d %.2d:%.2d %s %s %s %2.1f%%";
const char g_TitleReplayEmptySlotFormat[] =
    "No.%.2d -------- --/--/-- --:-- ------- ------- --- ---%%";
namespace
{
const char UserReplayFormat[] =
    "%s  %s %.2d/%.2d/%.2d %.2d:%.2d %s %s %s %2.1f%%";
const char UserReplayEmptyFormat[] =
    "User  -------- --/--/-- --:-- ------- ------- --- ---%%";
}
// The mutable format pointer table and filename scratch cell have
// distinct native storage from the immutable pointed-to strings.
const char *g_TitleReplayFormats[4] = {
    g_TitleReplaySlotFormat, g_TitleReplayEmptySlotFormat,
    UserReplayFormat, UserReplayEmptyFormat
};
const char g_TitleReplayStageValueFormat[] = "%s  %.8d%d";
const char g_TitleNameTextFormat[] = "%s";
const char g_TitleNameCursorFormat[] = "_";
const char g_TitleNameCharacterFormat[] = "%c";
char g_TitleReplayUserName[5];
