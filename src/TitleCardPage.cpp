#include "TitleCardPage.hpp"
#include "TitleHistoryData.hpp"
#include "TitleSceneLifetime.hpp"
#include "SessionDistortion.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include <string.h>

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
__forceinline SceneAnimationVmView *FindInline(unsigned int id)
{
    if (!id) return 0;
    SceneVmRegistryView *renderer = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    for (SceneVmNodeView *node = renderer->first; node; node = node->next)
        if (node->vm->id == id) return node->vm;
    for (SceneVmNodeView *node = renderer->second; node; node = node->next)
        if (node->vm->id == id) return node->vm;
    return 0;
}
__forceinline SceneAnimationVmView *LookupInline(unsigned int &id)
{
    SceneAnimationVmView *vm = FindInline(id);
    if (!vm) id = 0;
    return vm;
}
}

int __fastcall RefreshTitleCardPage(TitleSceneView *scene)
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
                const int padding = 42 - length;
                memset(name + length, ' ', padding);
                length += padding;
            }
            StoredCardRecordFields &record = Records()[scene->selection.position.current];
            name[length] = 0;
            SceneAnimationVmView *vm = LookupInline(reinterpret_cast<TitleCardRows *>(scene)->ids[row]);
            vm->FormatCenteredText(record.cards[index].clears ? 0xffff80 : 0xefefef, 0, 0, 0,
                g_TitleCardKnownFormat, index + 1, name, record.cards[index].clears,
                record.cards[index].attempts);
        }
        else
        {
            StoredCardRecordFields &record = Records()[scene->selection.position.current];
            SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(
                FindAnimationVmById(g_RenderBatch,
                    reinterpret_cast<const AnimationVmId &>(reinterpret_cast<TitleCardRows *>(scene)->ids[row])));
            if (!vm) reinterpret_cast<TitleCardRows *>(scene)->ids[row] = 0;
            vm->FormatCenteredText(0x808080, 0, 0, 0,
                g_TitleCardUnknownFormat, index + 1, record.cards[index].clears,
                record.cards[index].attempts);
        }
        ++index;
        ++scene->unknown2b0;
    }
    for (; row < 10; ++row)
    {
        SceneAnimationVmView *vm = LookupInline(reinterpret_cast<TitleCardRows *>(scene)->ids[row]);
        vm->FormatCenteredText(0xffffffff, 0, 0, 0, " ");
    }
    return 0;
}
