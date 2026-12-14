#include "HintDataCreation.hpp"
#include "RuntimeSessionLifetime.hpp"
#include <assert.h>
#include <string.h>

SessionSettingsPrefixView g_SessionSettings;
unsigned int g_StageVariant;
unsigned int g_SessionTransitionValue0, g_SessionTransitionValue1;

namespace
{
void Style(int value)
{
    memcpy(g_SessionSettings.unknown000 + 0x78, &value, sizeof(value));
}
void Check(const HintDataView *hint, const CameraVector &position, int style,
    int count, const char *text)
{
    assert(hint->link.data == hint && hint->link.next == 0);
    assert(memcmp(&hint->x, &position, sizeof(position)) == 0);
    assert(hint->remain == 30 && hint->time == 300 && hint->scale == 1.0f);
    assert(hint->color == 0xffffffffu && hint->elapsed == 0 && hint->textWidth == 0.0f);
    assert(hint->base == style && hint->count == count && hint->align == 0);
    assert(!strncmp(hint->text, text, 64) && hint->text[64] == 0);
}
}

int main()
{
    HintOwnerView owner;
    memset(&owner, 0, sizeof(owner));
    g_SessionTransitionValue0 = 17;
    g_SessionTransitionValue1 = 91;
    CameraVector position = {123.5f, -0.0f, -7.0f};
    const unsigned int nan = 0x7fc12345;
    memcpy(&position.z, &nan, 4);
    char longText[90];
    memset(longText, 'x', sizeof(longText));
    longText[sizeof(longText) - 1] = 0;

    for (unsigned int stage = 0; stage < 8; ++stage)
    {
        g_StageVariant = stage;
        Style(0);
        HintDataView *first = CreateRecordedHint(&owner, &position, "first");
        Check(first, position, 0, 17, "first");
        assert(owner.secondary[stage].next == &first->link && first->link.previous == &owner.secondary[stage]);
        Style(stage + 1);
        HintDataView *second = CreateRecordedHint(&owner, &position, longText);
        Check(second, position, stage + 1, 91, longText);
        assert(first->link.next == &second->link && second->link.previous == &first->link);
        assert(strlen(second->text) == 64);
        Style(-1);
        g_SessionTransitionValue1 = 0xffffffffu;
        HintDataView *third = CreateRecordedHint(&owner, &position, "");
        Check(third, position, -1, -1, "");
        assert(second->link.next == &third->link && third->link.previous == &second->link);
        g_SessionTransitionValue1 = 91;
        for (unsigned int other = 0; other < 8; ++other)
        {
            assert(!owner.primary[other].next && !owner.primary[other].previous);
            if (other > stage) assert(!owner.secondary[other].next);
        }
    }
    ClearHintLists(&owner);
    return 0;
}
