#include "TitleCardPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "SessionDistortion.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include <string.h>

extern const char g_StoredCardCategories[113];
extern const char g_TitleCardKnownFormat[];
extern const char g_TitleCardUnknownFormat[];

namespace
{
struct TitleCardRows
{
    unsigned char unknown000[0x670];
    unsigned int ids[10];
};
struct StoredCardRecordFields
{
    unsigned char unknown000[0x664];
    SessionDistortionRecord cards[113];
};
typedef char CardRowsLayout[(offsetof(TitleCardRows, ids) == 0x670 &&
    sizeof(StoredCardRecordFields) == 0x45f4 &&
    offsetof(StoredCardRecordFields, cards) == 0x664 &&
    offsetof(ScoreRecordingWorkspaceView, records) + 6 * sizeof(StoredCharacterRecordView) +
        offsetof(StoredCardRecordFields, cards) == 0x1aa24 &&
    offsetof(SessionDistortionRecord, attempts) == 0x84) ? 1 : -1];

__forceinline StoredCardRecordFields *Records()
{
    return reinterpret_cast<StoredCardRecordFields *>(
        static_cast<ScoreRecordingWorkspaceView *>(g_ReplayRecordingWorkspace)->records);
}
__forceinline SceneAnimationVmView *LookupInline(unsigned int &id)
{
    SceneVmRegistryView *renderer = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    if (id)
    {
        for (SceneVmNodeView *node = renderer->first; node; node = node->next)
            if (node->vm->id == id) return node->vm;
        for (SceneVmNodeView *node = renderer->second; node; node = node->next)
            if (node->vm->id == id) return node->vm;
    }
    id = 0;
    return 0;
}
}

void __fastcall RefreshTitleCardPage(TitleSceneView *scene)
{
    int index = 0;
    int skipped = 0;
    if (scene->selection1d8.position.current * 10 - 10 > 0)
    {
        do
        {
            if (g_StoredCardCategories[index] == scene->selection100.position.current)
                ++skipped;
            ++index;
        } while (skipped < scene->selection1d8.position.current * 10 - 10);
    }
    unsigned int *ids = reinterpret_cast<TitleCardRows *>(scene)->ids;
    scene->unknown2b0 = 0;
    int row = 0;
    for (; row < 10; ++row)
    {
        while (index < 113 &&
            g_StoredCardCategories[index] != scene->selection100.position.current)
            ++index;
        if (index >= 113) break;
        if (Records()[6].cards[index].attempts)
        {
            char name[168];
            strcpy(name, Records()[6].cards[index].name);
            int length = static_cast<int>(strlen(name));
            if (length < 42)
            {
                memset(name + length, ' ', 42 - length);
                length = 42;
            }
            SessionDistortionRecord *card = &Records()[scene->selection.position.current].cards[index];
            name[length] = 0;
            SceneAnimationVmView *vm = LookupInline(ids[row]);
            vm->FormatCenteredText(card->clears ? 0xffff80 : 0xefefef, 0, 0, 0,
                g_TitleCardKnownFormat, index + 1, name, card->clears, card->attempts);
        }
        else
        {
            SessionDistortionRecord *card = &Records()[scene->selection.position.current].cards[index];
            SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(
                FindAnimationVmById(g_RenderBatch, AnimationVmId(ids[row])));
            if (!vm) ids[row] = 0;
            vm->FormatCenteredText(0x808080, 0, 0, 0,
                g_TitleCardUnknownFormat, index + 1, card->clears, card->attempts);
        }
        ++index;
        ++scene->unknown2b0;
    }
    for (; row < 10; ++row)
    {
        SceneAnimationVmView *vm = LookupInline(ids[row]);
        vm->FormatCenteredText(0xffffffff, 0, 0, 0, " ");
    }
}
