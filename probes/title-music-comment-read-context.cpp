#include "TitleMusicCommentLines.hpp"

// The first 0044945C read skips the '@' marker, then writes into a title row.
extern "C" char *__stdcall TitleMusicCommentReadProbe(char *cursor, int *remaining,
    char *destination)
{
    return ReadTitleMusicCommentLine(cursor + 1, remaining, destination);
}
