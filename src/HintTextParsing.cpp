#include "HintTextParsing.hpp"
#include <string.h>

int __stdcall LookupHintKeyword(const char *name, const HintKeyword *entries, int count)
{
    for (int index = 0; index < count; ++index)
        if (strcmp(name, entries[index].name) == 0)
            return entries[index].value;
    return 0;
}

namespace
{
__forceinline bool IsHintWhitespace(char character)
{
    return character == ' ' || character == '\t' || character == '\n' || character == '\r';
}
}

char *__stdcall TrimHintText(char *text)
{
    while (IsHintWhitespace(*text))
    {
        // VC9 turns this forward shift into REP MOVSB.
        const int length = static_cast<int>(strlen(text));
        for (int i = 0; i < length; ++i) text[i] = text[i + 1];
    }
    for (int index = static_cast<int>(strlen(text)) - 1; index >= 0; --index)
    {
        if (!IsHintWhitespace(text[index])) break;
        text[index] = '\0';
    }
    return text;
}

char *__stdcall SplitHintLine(const char *line, char *key, char *value)
{
    strcpy(key, line);
    char *colon = strchr(key, ':');
    if (!colon) return TrimHintText(key);
    strcpy(value, colon + 1);
    *colon = '\0';
    TrimHintText(key);
    return TrimHintText(value);
}

char *__stdcall ReadHintLine(char *cursor, unsigned int *remaining, char *line)
{
    memset(line, 0, 0x1000);
    while (!*line)
    {
        char *end = strchr(cursor, '\n');
        if (!end) end = strchr(cursor, '\r');
        if (!end)
        {
            memcpy(line, cursor, *remaining);
            *remaining = 0;
            break;
        }
        int length = static_cast<int>(end - cursor);
        if (length >= 0xfff) length = 0xfff;
        memcpy(line, cursor, length);
        *remaining -= static_cast<unsigned int>(end - cursor);
        cursor = end;
        while (*cursor == '\n' || *cursor == '\r')
        {
            ++cursor;
            --*remaining;
        }
        char *comment = strchr(line, '#');
        if (comment)
        {
            memset(comment, 0, line + 0x1000 - comment);
            *comment = '\0';
        }
        TrimHintText(line);
    }
    return cursor;
}
