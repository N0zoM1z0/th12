#include "TitleMusicCommentLines.hpp"

// The 0044949F caller passes the current file cursor and remaining byte count.
extern "C" char *__stdcall TitleMusicCommentSkipProbe(char *cursor, int *remaining)
{
    return SkipTitleMusicCommentLine(cursor, remaining);
}
