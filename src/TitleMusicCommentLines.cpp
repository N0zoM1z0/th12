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

char *__stdcall ReadTitleMusicCommentLine(char *cursor, int *remaining, char *destination)
{
    char *start = cursor;
    while (*cursor != '\n' && *cursor != '\r')
    {
        if (!*remaining) return cursor;
        ++cursor;
        --*remaining;
    }
    int left = *remaining;
    if (left)
    {
        *cursor = '\0';
        strcpy(destination, start);
        ++cursor;
        --left;
        for (;;)
        {
            char value = *cursor;
            *remaining = left;
            if ((value != '\n' && value != '\r') || !left) break;
            ++cursor;
            --left;
        }
    }
    return cursor;
}
