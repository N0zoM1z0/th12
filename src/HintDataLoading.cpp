#include "HintData.hpp"
#include "ResourceFile.hpp"
#include "SecondaryEffectList.hpp"
#include <stdlib.h>
#include <string.h>

namespace
{
// The outer reader performs this split twice; the inner record loop calls
// the separate maintained SplitHintLine owner instead.
__forceinline void SplitOuterHintLine(const char *line, char *key, char *value)
{
    strcpy(key, line);
    char *colon = strchr(key, ':');
    if (colon)
    {
        strcpy(value, colon + 1);
        *colon = '\0';
        TrimHintText(key);
        TrimHintText(value);
    }
    else TrimHintText(key);
}
__forceinline void AppendHint(HintListLink *head, HintListLink *link)
{
    // The existing native append accesses only the common three-word link
    // prefix, shared by these hint records and retained effect records.
    AppendSecondaryEffectNode(reinterpret_cast<SecondaryEffectNodeView *>(head),
        reinterpret_cast<SecondaryEffectNodeView *>(link));
}
}

int __stdcall LoadHintText(HintOwnerView *owner, const char *filename, int primaryOnly)
{
    int stage = -1, count = 0;
    unsigned int remaining;
    char *file = reinterpret_cast<char *>(LoadResourceFile(filename, &remaining, 1));
    if (!file) return -1;
    char *line = static_cast<char *>(malloc(0x1000));
    char *key = static_cast<char *>(malloc(0x1000));
    char *value = static_cast<char *>(malloc(0x1000));
    char *cursor = file;
    while (static_cast<int>(remaining) > 0)
    {
        cursor = ReadHintLine(cursor, &remaining, line);
        SplitOuterHintLine(line, key, value);
        strcpy(key, line);
        char *trimmed = key;
        char *colon = strchr(key, ':');
        if (colon)
        {
            strcpy(value, colon + 1);
            *colon = '\0';
            TrimHintText(key);
            trimmed = value;
        }
        TrimHintText(trimmed);
        if (strcmp(key, "Version") == 0)
        {
            if (strcmp(value, "0.0") != 0)
            {
                ClearHintLists(owner);
                break;
            }
        }
        else if (strcmp(key, "Stage") == 0)
        {
            stage = atoi(value);
            count = 0;
            if (stage < 1 || stage > 7) stage = -1;
        }
        else if (strcmp(key, "StageEnd") == 0)
            stage = -1;
        else if (strcmp(key, "Tips") == 0 && stage > 0)
        {
            if (count >= 255)
            {
                stage = -1;
                continue;
            }
            HintDataView *hint = new HintDataView;
            ++count;
            hint->elapsed = 0;
            while (static_cast<int>(remaining) > 0)
            {
                cursor = ReadHintLine(cursor, &remaining, line);
                SplitHintLine(line, key, value);
                if (strcmp(key, "Pos") == 0)
                {
                    char *comma = strchr(value, ',');
                    if (comma)
                    {
                        *comma = '\0';
                        TrimHintText(value);
                        TrimHintText(comma + 1);
                        hint->x = static_cast<float>(atoi(value));
                        hint->y = static_cast<float>(atoi(comma + 1));
                    }
                }
                else if (strcmp(key, "Text") == 0)
                {
                    char *first = strchr(value, '"');
                    if (first)
                    {
                        char *last = strrchr(first + 1, '"');
                        if (!last) break;
                        *last = '\0';
                        strncpy(hint->text, first + 1, sizeof(hint->text));
                    }
                }
                else if (strcmp(key, "Count") == 0)
                    hint->count = atoi(value);
                else if (strcmp(key, "Time") == 0)
                    hint->time = atoi(value);
                else if (strcmp(key, "Base") == 0)
                    hint->base = LookupHintKeyword(value, g_HintBaseKeywords, 61);
                else if (strcmp(key, "Align") == 0)
                    hint->align = LookupHintKeyword(value, g_HintAlignmentKeywords, 3);
                else if (strcmp(key, "Remain") == 0)
                    hint->remain = atoi(value);
                else if (strcmp(key, "Scale") == 0)
                {
                    float scale = static_cast<float>(atof(value));
                    hint->scale = scale;
                    if (scale > 4.0f) hint->scale = 4.0f;
                    else if (scale < -4.0f) hint->scale = -4.0f;
                }
                else if (strcmp(key, "Color") == 0)
                {
                    char *comma = strchr(value, ',');
                    if (comma)
                    {
                        *comma = '\0';
                        hint->channels.red = static_cast<unsigned char>(atoi(TrimHintText(value)));
                        char *second = strchr(comma + 1, ',');
                        if (second)
                        {
                            *second = '\0';
                            TrimHintText(comma + 1);
                            hint->channels.green = static_cast<unsigned char>(atoi(comma + 1));
                            hint->channels.blue = static_cast<unsigned char>(atoi(TrimHintText(second + 1)));
                        }
                    }
                }
                else if (strcmp(key, "Alpha") == 0)
                    hint->channels.alpha = static_cast<unsigned char>(atoi(value));
                else if (strcmp(key, "End") == 0)
                    break;
            }
            hint->textWidth = static_cast<float>(strlen(hint->text) * hint->scale * 15.0 * 0.5);
            AppendHint(&owner->primary[stage], &hint->link);
            if (!primaryOnly)
            {
                HintDataView *copy = new HintDataView;
                *copy = *hint;
                copy->link.data = copy;
                copy->link.next = 0;
                copy->link.previous = 0;
                AppendHint(&owner->secondary[stage], &copy->link);
            }
        }
    }
    free(line);
    free(key);
    free(value);
    free(file);
    return 0;
}
