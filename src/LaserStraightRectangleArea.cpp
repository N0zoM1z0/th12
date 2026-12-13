#include "LaserLineInitialization.hpp"
#include "SessionObjectTransition.hpp"
#include "SessionObjectPolar.hpp"
#include "SessionObjectGeometry.hpp"
#include "LaserAreaEmission.hpp"
#include <string.h>

namespace
{
struct RectangleLineStateView
{
    unsigned char unknown000[0x70];
    float width, unknown074, removedLength;
    unsigned char disabled, unknown07d[3];
    unsigned int id;
};
struct RectangleLaserOwnerView
{
    unsigned char unknown000[0x464];
    LaserDataInf *last;
    int count;
    unsigned int serial;
};
struct InfiniteRectangleInputView
{
    unsigned char unknown000[0x474];
    float remainingDistance;
    unsigned char unknown478[0x2c];
    short descriptor, variant;
};
typedef char RectangleLineLayout[(
    offsetof(RectangleLineStateView, removedLength) == 0x78 &&
    offsetof(RectangleLineStateView, disabled) == 0x7c &&
    offsetof(RectangleLineStateView, id) == 0x80 &&
    offsetof(RectangleLaserOwnerView, last) == 0x464 &&
    offsetof(RectangleLaserOwnerView, count) == 0x468 &&
    offsetof(RectangleLaserOwnerView, serial) == 0x46c &&
    offsetof(InfiniteRectangleInputView, descriptor) == 0x4a4) ? 1 : -1];

__forceinline bool AppendRectangleLine(RectangleLaserOwnerView *owner,
    const LaserLineInitialDataView &settings)
{
    int &count = owner->count;
    if (count >= 256) return false;
    unsigned int &serial = owner->serial;
    ++serial;
    if (static_cast<int>(serial) < 0x10000) serial = 0x10000;
    LaserLineInf *line = new LaserLineInf;
    reinterpret_cast<RectangleLineStateView *>(line)->id = serial;
    LaserDataInf *previous = owner->last;
    line->previous = previous;
    previous->next = line;
    ++count;
    owner->last = line;
    line->Slot04(&settings);
    return true;
}

__forceinline CameraVector RunPosition(const CameraVector &origin,
    const CameraVector &step, int index)
{
    float start = static_cast<float>(index);
    CameraVector offset = {start * step.x, step.y * start, step.z * start};
    CameraVector position = {origin.x + offset.x, origin.y + offset.y, origin.z + offset.z};
    return position;
}
}

int LaserLineInf::Slot18(const CameraVector *center, const CameraVector *size,
    unsigned int itemFlags, int respectProtection)
{
    if (respectProtection && protection) return 0;
    RectangleLineStateView &state = *reinterpret_cast<RectangleLineStateView *>(this);
    LaserLineInitialDataView &input = *reinterpret_cast<LaserLineInitialDataView *>(&extension);
    CameraVector origin = position;
    float distance = 8.0f;
    unsigned char selected[256];
    int hits = 0, count = 0;
    memset(selected, 0, sizeof(selected));
    float halfWidth = static_cast<float>(size->x * 0.5);
    float halfHeight = static_cast<float>(0.5 * size->y);
    float left = center->x - halfWidth, top = center->y - halfHeight;
    float right = center->x + halfWidth, bottom = halfHeight + center->y;
    CameraVector step;
    step.z = 0.0f;
    reinterpret_cast<SessionObjectPolarPair *>(&step)->SetPolar(angle, 8.0f);
    CameraVector at = {position.x + step.x, position.y + step.y, position.z + step.z};
    at.z = 0.0f;
    step.x += step.x;
    step.y += step.y;
    step.z += step.z;
    if (distance + 8.0 <= length)
    {
        do
        {
            if (!(left > at.x) && !(right < at.x) && !(top > at.y) && !(bottom < at.y))
            {
                ++hits;
                selected[count] = 1;
                if (itemFlags && !IsSessionObjectPositionOutside(&at, 32.0f, 32.0f))
                    EmitAreaItem(at);
                EmitAreaEffect(at, input.variant * 2 + 4);
            }
            ++count;
            at.x = step.x + at.x;
            at.y = step.y + at.y;
            at.z = step.z + at.z;
            distance += 16.0;
        } while (distance + 8.0 <= length);
    }
    if (!hits) return hits;
    if (hits >= count)
    {
        state.disabled = 1;
        return hits;
    }
    int index = 0;
    while (index < count && selected[index]) ++index;
    if (index)
    {
        float leading = static_cast<float>(index);
        CameraVector offset = {leading * step.x, step.y * leading, step.z * leading};
        position.x += offset.x;
        position.y = offset.y + position.y;
        position.z += offset.z;
        float removed = static_cast<float>(leading * 16.0);
        length -= removed;
        if (!(length > 24.0f))
        {
            state.disabled = 1;
            return hits;
        }
        input.value010 = length;
        state.removedLength = removed;
    }
    int kept = 0;
    while (index < count && !selected[index]) { ++index; ++kept; }
    if (index >= count) return hits;
    float keptLength = static_cast<float>(kept * 16.0);
    input.value010 -= length - keptLength;
    length = keptLength;
    if (keptLength < 24.0f) state.disabled = 1;
    RectangleLaserOwnerView *owner = static_cast<RectangleLaserOwnerView *>(g_SessionOwner44f4);
    while (index < count)
    {
        while (index < count && selected[index]) ++index;
        if (index >= count) break;
        int start = index, run = 0;
        while (index < count && !selected[index]) { ++index; ++run; }
        LaserLineInitialDataView settings = input;
        settings.value010 = settings.length = static_cast<float>(run * 16.0);
        if (settings.length > 24.0f)
        {
            settings.position = RunPosition(origin, step, start);
            if (AppendRectangleLine(owner, settings))
                owner = static_cast<RectangleLaserOwnerView *>(g_SessionOwner44f4);
        }
    }
    return hits;
}

int LaserInfiniteInf::Slot18(const CameraVector *center, const CameraVector *size,
    unsigned int itemFlags, int respectProtection)
{
    if (respectProtection && protection) return 0;
    RectangleLineStateView &state = *reinterpret_cast<RectangleLineStateView *>(this);
    InfiniteRectangleInputView &input = *reinterpret_cast<InfiniteRectangleInputView *>(this);
    CameraVector origin = position;
    float distance = 8.0f;
    unsigned char selected[256];
    int hits = 0, count = 0;
    memset(selected, 0, sizeof(selected));
    float halfWidth = static_cast<float>(size->x * 0.5);
    float halfHeight = static_cast<float>(0.5 * size->y);
    float left = center->x - halfWidth, top = center->y - halfHeight;
    float right = center->x + halfWidth, bottom = halfHeight + center->y;
    CameraVector step;
    step.z = 0.0f;
    reinterpret_cast<SessionObjectPolarPair *>(&step)->SetPolar(angle, 8.0f);
    CameraVector at = {step.x + position.x, position.y + step.y, position.z + step.z};
    at.z = 0.0f;
    step.x += step.x;
    step.y += step.y;
    step.z += step.z;
    if (distance + 8.0 < length)
    {
        do
        {
            if (!(left > at.x) && !(right < at.x) && !(top > at.y) && !(bottom < at.y))
            {
                ++hits;
                selected[count] = 1;
                if (itemFlags && !IsSessionObjectPositionOutside(&at, 32.0f, 32.0f))
                    EmitAreaItem(at);
                if (!IsSessionObjectPositionOutside(&at, 32.0f, 32.0f))
                    EmitAreaEffect(at, input.variant * 2 + 4);
            }
            ++count;
            at.x = step.x + at.x;
            at.y = step.y + at.y;
            at.z += step.z;
            distance += 16.0;
        } while (distance + 8.0 < length);
    }
    if (!hits) return hits;
    int index = 0;
    while (index < count && selected[index]) ++index;
    if (index) length = 0.0f;
    else
    {
        int kept = 0;
        while (index < count && !selected[index]) { ++index; ++kept; }
        if (index >= count) return hits;
        length = static_cast<float>(16.0 * kept);
    }
    while (index < count)
    {
        while (index < count && selected[index]) ++index;
        if (index >= count) break;
        int start = index, run = 0;
        while (index < count && !selected[index]) { ++index; ++run; }
        LaserLineInitialDataView settings;
        memset(&settings, 0, sizeof(settings));
        settings.value010 = settings.length = static_cast<float>(run * 16.0);
        settings.position = RunPosition(origin, step, start);
        settings.descriptor = input.descriptor;
        settings.variant = input.variant;
        RectangleLaserOwnerView *owner = static_cast<RectangleLaserOwnerView *>(g_SessionOwner44f4);
        settings.speed = 8.0f;
        settings.angle = angle;
        settings.value01c = state.width;
        settings.value018 = static_cast<float>(input.remainingDistance - static_cast<float>(start) * 16.0);
        // The rectangle path does not clip the child start to the screen.
        AppendRectangleLine(owner, settings);
    }
    return hits;
}
