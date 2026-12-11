#include "TitleHistoryData.hpp"

// Stored spell-card category order, shared by the score initializer and
// history page. The irregular omissions and Extra tail are intentional.
const char g_StoredCardCategories[113] = {
    2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1,
    2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1,
    2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1,
    2, 3, 0, 1, 2, 3,
    1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0,
    1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0,
    1, 2, 3, 0, 1, 2, 3,
    1, 2, 3, 0, 1, 2, 3,
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4
};

const char g_TitleCardKnownFormat[] = "No.%3d %s %4d/%4d";
// The Japanese build uses CP932 full-width question marks.
const char g_TitleCardUnknownFormat[] = "No.%3d "
    "\x81H\x81H\x81H\x81H\x81H\x81H\x81H"
    "\x81H\x81H\x81H\x81H\x81H\x81H\x81H"
    "\x81H\x81H\x81H\x81H\x81H\x81H\x81H"
    " %4d/%4d";

const int g_TitleHistoryUnlockKeys[12] = {
    0x19, 0x13, 0x12, 0x32, 0x17, 0x16,
    0x32, 0x32, 0x1e, 0x26, 0x14, 0x1f
};

unsigned char g_TitleHistoryKeys[256], g_TitleHistoryPreviousKeys[256];
unsigned char g_TitleHistoryPressedKeys[256];
unsigned int g_TitleHistoryUnlockProgress;
int g_TitleHistoryUnlockFrames;
