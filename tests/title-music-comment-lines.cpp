#include "TitleMusicCommentLines.hpp"
#include <assert.h>
#include <string.h>

int main()
{
    char skipped[] = "# comment\r\n\n@next\r";
    int remaining = sizeof(skipped) - 1;
    char *cursor = SkipTitleMusicCommentLine(skipped, &remaining);
    assert(cursor == skipped + 12 && remaining == 6);
    assert(*cursor == '@' && skipped[9] == '\r' && skipped[10] == '\n');

    char input[] = "@name\r\nsecond\n\rthird\r";
    char output[32];
    remaining = sizeof(input) - 2;
    cursor = ReadTitleMusicCommentLine(input + 1, &remaining, output);
    assert(!strcmp(output, "name") && input[5] == 0 && input[6] == '\n');
    assert(cursor == input + 7 && remaining == 14);
    cursor = ReadTitleMusicCommentLine(cursor, &remaining, output);
    assert(!strcmp(output, "second") && input[13] == 0 && input[14] == '\r');
    assert(cursor == input + 15 && remaining == 6);
    cursor = ReadTitleMusicCommentLine(cursor, &remaining, output);
    assert(!strcmp(output, "third") && *cursor == 0 && remaining == 0);

    char blank[] = "\r\n\nlast";
    remaining = sizeof(blank) - 1;
    cursor = ReadTitleMusicCommentLine(blank, &remaining, output);
    assert(!strcmp(output, "") && cursor == blank + 3 && remaining == 4);
    assert(blank[0] == 0 && blank[1] == '\n' && blank[2] == '\n');

    char incomplete[] = "abc";
    remaining = 3;
    strcpy(output, "untouched");
    cursor = ReadTitleMusicCommentLine(incomplete, &remaining, output);
    assert(cursor == incomplete + 3 && !remaining && !strcmp(output, "untouched"));
    assert(!strcmp(incomplete, "abc"));
    remaining = 2;
    cursor = SkipTitleMusicCommentLine(incomplete, &remaining);
    assert(cursor == incomplete + 2 && !remaining);

    char terminators[] = "\r\n\r";
    remaining = 3;
    cursor = SkipTitleMusicCommentLine(terminators, &remaining);
    assert(cursor == terminators + 3 && !remaining);
    remaining = 0;
    assert(SkipTitleMusicCommentLine(terminators, &remaining) == terminators);
    assert(ReadTitleMusicCommentLine(terminators, &remaining, output) == terminators);
    assert(terminators[0] == '\r' && !strcmp(output, "untouched"));
    return 0;
}
