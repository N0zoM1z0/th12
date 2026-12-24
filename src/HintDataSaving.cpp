#include "HintDataSaving.hpp"
#include "SharedFile.hpp"
#include <direct.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

namespace
{
// In the native record loop the shared-file write contract is expanded at
// each line; the header uses the independent out-of-line service.
__forceinline void WriteHintRecordLine(const char *line)
{
    unsigned int length = static_cast<unsigned int>(strlen(line));
    if (g_SharedFile != INVALID_HANDLE_VALUE)
    {
        DWORD written;
        WriteFile(g_SharedFile, line, length, &written, 0);
        if (length != written)
        {
            CloseHandle(g_SharedFile);
            UnlockSharedFile();
        }
    }
}
__forceinline const char *HintKeywordName(int value, const HintKeyword *entries, int count)
{
    for (int i = 0; i < count; ++i)
        if (entries[i].value == value) return entries[i].name;
    return 0;
}
}

int __stdcall SaveHintText(HintOwnerView *owner)
{
    char *line = static_cast<char *>(malloc(0x1000));
    _mkdir("hint");
    if (OpenSharedFileForWrite("hint/hint_auto.txt") == 0)
    {
        sprintf(line, "# ========================================================= \r\n");
        WriteSharedFile(line, static_cast<unsigned int>(strlen(line)));
        sprintf(line, "# \223\214\225\373\225\227\220_\230^\201@\215U\227\252\203q\203\223\203g\203t\203@\203C\203\213 \r\n");
        WriteSharedFile(line, static_cast<unsigned int>(strlen(line)));
        sprintf(line, "#\r\n");
        WriteSharedFile(line, static_cast<unsigned int>(strlen(line)));
        sprintf(line, "# \202\261\202\314\203t\203@\203C\203\213\202\315\201A\216\251\223\256\223I\202\311\220\266\220\254\201A\217\343\217\221\202\253\202\263\202\352\202\334\202\267 \r\n");
        WriteSharedFile(line, static_cast<unsigned int>(strlen(line)));
        sprintf(line, "# \216\251\225\252\202\305\215U\227\252\203q\203\223\203g\202\360\215\\\220\254\202\265\202\275\202\242\217\352\215\207\202\315\201A\225\312\202\314\203t\203@\203C\203\213\202\360\216g\227p\202\265\202\304\202\255\202\276\202\263\202\242 \r\n");
        WriteSharedFile(line, static_cast<unsigned int>(strlen(line)));
        sprintf(line, "#\r\n");
        WriteSharedFile(line, static_cast<unsigned int>(strlen(line)));
        {
            __time64_t now;
            _time64(&now);
            tm *local = _localtime64(&now);
            sprintf(line, "#                                Time-stamp: <%.4d/%.2d/%.2d %.2d:%.2d>\r\n",
                local->tm_year + 1900, local->tm_mon + 1, local->tm_mday,
                local->tm_hour, local->tm_min);
            WriteSharedFile(line, static_cast<unsigned int>(strlen(line)));
        }
        sprintf(line, "\r\n\r\n");
        WriteSharedFile(line, static_cast<unsigned int>(strlen(line)));
        sprintf(line, "Version = %s\r\n\r\n", "0.0");
        WriteSharedFile(line, static_cast<unsigned int>(strlen(line)));

        for (int stage = 0; stage < 8; ++stage)
        {
            int count = 0;
            for (HintListLink *node = owner->secondary[stage].next; node;)
            {
                HintDataView *hint = node->data;
                HintListLink *next = node->next;
                if (hint->remain == 0)
                {
                    node = next;
                    continue;
                }
                {
                    if (count == 0)
                    {
                        sprintf(line, "# ================================== \r\n");
                        WriteHintRecordLine(line);
                        sprintf(line, "Stage : %d\r\n\r\n", stage);
                        WriteHintRecordLine(line);
                    }
                    // The native call passes the stage, which the format ignores.
                    sprintf(line, "Tips\r\n", stage);
                    WriteHintRecordLine(line);
                    // For negative remain the native owner writes the unchanged
                    // previous Tips line a second time; retain that behavior.
                    if (hint->remain > 0)
                        sprintf(line, "\tRemain\t: %d\r\n", hint->remain);
                    WriteHintRecordLine(line);
                    sprintf(line, "\tText\t: \"%s\"\r\n", hint->text);
                    WriteHintRecordLine(line);
                    int y = static_cast<int>(hint->y);
                    int x = static_cast<int>(hint->x);
                    sprintf(line, "\tPos\t\t: %d, %d\r\n", x, y);
                    WriteHintRecordLine(line);
                    sprintf(line, "\tCount\t: %d\r\n", hint->count);
                    WriteHintRecordLine(line);
                    sprintf(line, "\tBase\t: %s\r\n", HintKeywordName(hint->base, g_HintBaseKeywords, 61));
                    WriteHintRecordLine(line);
                    sprintf(line, "\tAlign\t: %s\r\n", HintKeywordName(hint->align, g_HintAlignmentKeywords, 3));
                    WriteHintRecordLine(line);
                    sprintf(line, "\tTime\t: %d\r\n", hint->time);
                    WriteHintRecordLine(line);
                    sprintf(line, "\tAlpha\t: %d\r\n", static_cast<unsigned int>(hint->channels.alpha));
                    WriteHintRecordLine(line);
                    sprintf(line, "\tColor\t: %d, %d, %d\r\n", static_cast<unsigned int>(hint->channels.red),
                        static_cast<unsigned int>(hint->channels.green), static_cast<unsigned int>(hint->channels.blue));
                    WriteHintRecordLine(line);
                    sprintf(line, "\tScale\t: %.1f\r\n", static_cast<double>(hint->scale));
                    WriteHintRecordLine(line);
                    sprintf(line, "End\r\n\r\n", stage);
                    WriteHintRecordLine(line);
                    if (++count >= 255) break;
                }
                node = next;
            }
            if (count)
            {
                sprintf(line, "StageEnd\r\n");
                WriteHintRecordLine(line);
            }
        }
    }
    CloseSharedFile();
    free(line);
    return 0;
}
