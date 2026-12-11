#include "TitleMusicCommentLines.hpp"
#include <string.h>

char *__stdcall SkipTitleMusicCommentLine(char *cursor, int *remaining)
{
    while (*cursor != '\n' && *cursor != '\r')
    {
        if (!*remaining) return cursor;
        --*remaining;
        ++cursor;
    }
    if (*remaining)
    {
        while (*cursor == '\n' || *cursor == '\r')
        {
            if (!*remaining) break;
            ++cursor;
            --*remaining;
        }
    }
    return cursor;
}

char *__stdcall ReadTitleMusicCommentLine(char *start, int *remaining, char *destination)
{
    char *cursor = start;
    while (*cursor != '\n' && *cursor != '\r')
    {
        if (!*remaining) return cursor;
        ++cursor;
        --*remaining;
    }
    int length = *remaining;
    if (length != 0)
    {
        *cursor = '\0';
        strcpy(destination, start);
        ++cursor;
        int left = length - 1;
        for (;;)
        {
            char value = *cursor;
            *remaining = left;
            if (value != '\n' && value != '\r') break;
            if (!left) break;
            ++cursor;
            --left;
        }
    }
    return cursor;
}
