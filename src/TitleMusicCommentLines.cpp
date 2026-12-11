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
        char value = *cursor;
        *remaining = left;
        while (value == '\n' || value == '\r')
        {
            if (!left) break;
            ++cursor;
            --left;
            value = *cursor;
            *remaining = left;
        }
    }
    return cursor;
}
