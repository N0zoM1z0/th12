#pragma once

struct HintKeyword
{
    const char *name;
    int value;
};

int __stdcall LookupHintKeyword(const char *name, const HintKeyword *entries, int count);
char *__stdcall TrimHintText(char *text);
char *__stdcall SplitHintLine(const char *line, char *key, char *value);
char *__stdcall ReadHintLine(char *cursor, unsigned int *remaining, char *line);
