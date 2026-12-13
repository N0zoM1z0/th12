#include "SessionActorCornerCount.hpp"
#include "SessionActorRecordArea.hpp"

namespace
{
__forceinline bool NearEitherCorner(const CameraVector &center,
    float x, float y, float otherY, float radiusSquared)
{
    double dx = static_cast<double>(center.x) - x;
    double dy = static_cast<double>(center.y) - y;
    double xSquared = dx * dx;
    float squared = static_cast<float>(xSquared + dy * dy);
    if (!(squared > radiusSquared)) return true;
    dy = static_cast<double>(center.y) - otherY;
    squared = static_cast<float>(xSquared + dy * dy);
    return !(squared > radiusSquared);
}
}

int __stdcall CountSessionActorCornersInCircle(SessionActorFilesStorageView *owner,
    const CameraVector *center, float radius)
{
    float radiusSquared = radius * radius;
    int count = 0;
    SessionActorFileRecordView *record = owner->records;
    for (int remaining = 2000; remaining; --remaining, ++record)
    {
        if (!record->state532 || record->state532 == 3)
            continue;
        const SessionActorRecordAreaFields &fields =
            *reinterpret_cast<const SessionActorRecordAreaFields *>(record);
        CameraVector first, second, third, fourth;
        double halfWidth = fields.width * 0.5;
        first.x = static_cast<float>(fields.position.x - halfWidth);
        double halfHeight = fields.height * 0.5;
        first.y = static_cast<float>(fields.position.y - halfHeight);
        second.x = first.x;
        second.y = first.y + fields.height;
        third.x = static_cast<float>(fields.position.x + halfWidth);
        third.y = static_cast<float>(fields.position.y + halfHeight);
        fourth.x = third.x;
        fourth.y = third.y - fields.height;
        if (!(NearEitherCorner(*center, first.x, first.y, second.y, radiusSquared) ||
              NearEitherCorner(*center, third.x, third.y, fourth.y, radiusSquared)))
            continue;
        AnimationSpriteView *sprite = record->vm.sprite;
        if (!sprite) continue;
        float width = sprite->width;
        if (width <= 8.0f)
            ++count;
        else if (width <= 16.0f)
            ++count;
        else if (width <= 32.0f)
            count += 4;
        else if (width <= 64.0f)
            count += 10;
    }
    return count;
}
