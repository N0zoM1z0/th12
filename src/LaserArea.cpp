#include "LaserLineInitialization.hpp"
#include "SessionObjectTransition.hpp"
#include "SessionObjectPolar.hpp"
#include "LaserAreaEmission.hpp"
#include <string.h>

namespace
{
// Observed common motion/death/ID prefix. The nominal tween member types remain
// unestablished; this view does not change the accepted base-class layout.
struct AreaStateView
{
    unsigned char unknown000[0x50];
    CameraVector position;
    unsigned char unknown05c[0xc];
    float angle, length, value070, value074, value078;
    unsigned char disabled, unknown07d[3];
    unsigned int id;
};
struct AreaOwnerView
{
    unsigned char unknown000[0x464];
    LaserDataInf *last;
    int count;
    unsigned int serial;
    unsigned char unknown470[0x18];
    SceneAnimationFileView *file;
};
struct InfiniteAreaInputView
{
    unsigned char unknown000[0x474];
    float value474;
    unsigned char unknown478[0x2c];
    short descriptor, variant;
};
typedef char AreaLayout[(offsetof(AreaStateView, disabled) == 0x7c &&
    offsetof(AreaStateView, id) == 0x80 &&
    offsetof(AreaOwnerView, last) == 0x464 &&
    offsetof(AreaOwnerView, count) == 0x468 &&
    offsetof(AreaOwnerView, serial) == 0x46c &&
    offsetof(AreaOwnerView, file) == 0x488 &&
    offsetof(InfiniteAreaInputView, descriptor) == 0x4a4) ? 1 : -1];

__forceinline bool OutsideAreaRectangle(const CameraVector &at)
{
    return at.x + 32.0 <= -192.0 || at.x - 32.0 >= 192.0 ||
        at.y + 32.0 <= 0.0 || at.y - 32.0 >= 448.0;
}

__forceinline void AppendAreaLine(AreaOwnerView *owner,
    const LaserLineInitialDataView &settings)
{
    if (owner->count < 256)
    {
        ++owner->serial;
        if (static_cast<int>(owner->serial) < 0x10000) owner->serial = 0x10000;
        LaserLineInf *line = new LaserLineInf;
        reinterpret_cast<AreaStateView *>(line)->id = owner->serial;
        line->previous = owner->last;
        owner->last->next = line;
        ++owner->count;
        owner->last = line;
        line->Slot04(&settings);
    }
}

__forceinline CameraVector AreaRunPosition(const CameraVector &origin,
    const CameraVector &step, int start)
{
    float index = static_cast<float>(start);
    CameraVector offset = {step.x * index, step.y * index, step.z * index};
    CameraVector position = {origin.x + offset.x, origin.y + offset.y, origin.z + offset.z};
    return position;
}
}

int LaserLineInf::ApplyArea(const CameraVector *center, float radius,
    unsigned int flags, int respectProtection)
{
    if (respectProtection && protection) return 0;
    AreaStateView &state = *reinterpret_cast<AreaStateView *>(this);
    LaserLineInitialDataView &input = *reinterpret_cast<LaserLineInitialDataView *>(&extension);
    CameraVector origin = position;
    unsigned char selected[256];
    memset(selected, 0, sizeof(selected));
    SessionObjectPolarPair pair;
    pair.SetPolar(angle, 8.0f);
    CameraVector step = {pair.x, pair.y, 0.0f};
    CameraVector at = {position.x + step.x, position.y + step.y, position.z + step.z};
    at.z = 0.0f;
    step.x += step.x;
    step.y += step.y;
    step.z += step.z;
    radius *= radius;
    int count = 0, hits = 0;
    float distance = 8.0f;
    if (state.length >= 16.0)
    {
        do
        {
            float dx = center->x - at.x, dy = center->y - at.y;
            float squared = dx * dx + dy * dy;
            if (!(radius < squared))
            {
                ++hits;
                selected[count] = 1;
                if ((flags & 1) && !OutsideAreaRectangle(at)) EmitAreaItem(at);
                EmitAreaEffect(at,
                    reinterpret_cast<SessionObjectTransitionView *>(this)->lineScript * 2 + 4);
            }
            ++count;
            at.x += step.x;
            at.y += step.y;
            at.z += step.z;
            distance += 16.0;
        } while (state.length >= distance + 8.0);
    }
    if (!hits) return 0;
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
        CameraVector offset = {step.x * leading, step.y * leading, step.z * leading};
        position.x += offset.x;
        position.y += offset.y;
        position.z += offset.z;
        float removed = leading * 16.0;
        state.length -= removed;
        if (!(state.length > 24.0f))
        {
            state.disabled = 1;
            return hits;
        }
        input.value010 = state.length;
        state.value078 = removed;
    }
    int kept = 0;
    while (index < count && !selected[index]) { ++index; ++kept; }
    if (index >= count) return hits;
    float keptLength = static_cast<float>(kept) * 16.0;
    input.value010 -= state.length - keptLength;
    state.length = keptLength;
    if (keptLength < 24.0f) state.disabled = 1;
    AreaOwnerView *owner = static_cast<AreaOwnerView *>(g_SessionOwner44f4);
    while (index < count)
    {
        while (index < count && selected[index]) ++index;
        if (index >= count) break;
        int start = index, run = 0;
        while (index < count && !selected[index]) { ++index; ++run; }
        LaserLineInitialDataView settings = input;
        settings.value010 = settings.length = static_cast<float>(run) * 16.0;
        if (settings.length > 24.0f)
        {
            settings.position = AreaRunPosition(origin, step, start);
            bool canAppend = owner->count < 256;
            AppendAreaLine(owner, settings);
            if (canAppend) owner = static_cast<AreaOwnerView *>(g_SessionOwner44f4);
        }
    }
    return hits;
}

int LaserInfiniteInf::ApplyArea(const CameraVector *center, float radius,
    unsigned int flags, int respectProtection)
{
    if (respectProtection && protection) return 0;
    AreaStateView &state = *reinterpret_cast<AreaStateView *>(this);
    InfiniteAreaInputView &input = *reinterpret_cast<InfiniteAreaInputView *>(this);
    CameraVector origin = position;
    unsigned char selected[256];
    memset(selected, 0, sizeof(selected));
    SessionObjectPolarPair pair;
    pair.SetPolar(angle, 8.0f);
    CameraVector step = {pair.x, pair.y, 0.0f};
    CameraVector at = {position.x + step.x, position.y + step.y, position.z + step.z};
    at.z = 0.0f;
    step.x += step.x;
    step.y += step.y;
    step.z += step.z;
    radius *= radius;
    int count = 0, hits = 0;
    float distance = 8.0f;
    if (state.length > 16.0)
    {
        do
        {
            float dx = center->x - at.x, dy = center->y - at.y;
            float squared = dx * dx + dy * dy;
            if (!(squared > radius))
            {
                ++hits;
                selected[count] = 1;
                if ((flags & 1) && !OutsideAreaRectangle(at))
                {
                    float currentDy = center->y - at.y;
                    float currentSquared = dx * dx + currentDy * currentDy;
                    if (currentSquared <= radius) EmitAreaItem(at);
                }
                if (!OutsideAreaRectangle(at)) EmitAreaEffect(at, input.variant * 2 + 4);
            }
            ++count;
            at.x += step.x;
            at.y += step.y;
            at.z += step.z;
            distance += 16.0;
        } while (state.length > distance + 8.0);
    }
    if (!hits) return 0;
    int index = 0;
    while (index < count && selected[index]) ++index;
    if (index) state.length = 0.0f;
    else
    {
        int kept = 0;
        while (index < count && !selected[index]) { ++index; ++kept; }
        if (index >= count) return hits;
        state.length = static_cast<float>(kept) * 16.0;
    }
    while (index < count)
    {
        while (index < count && selected[index]) ++index;
        if (index >= count) break;
        int start = index, run = 0;
        while (index < count && !selected[index]) { ++index; ++run; }
        CameraVector runPosition = AreaRunPosition(origin, step, start);
        if (!OutsideAreaRectangle(runPosition))
        {
            LaserLineInitialDataView settings;
            memset(&settings, 0, sizeof(settings));
            settings.position = runPosition;
            settings.value010 = settings.length = static_cast<float>(run) * 16.0;
            settings.speed = 8.0f;
            settings.descriptor = input.descriptor;
            settings.variant = input.variant;
            settings.angle = angle;
            settings.value01c = state.value070;
            settings.value018 = input.value474 - static_cast<float>(start) * 16.0;
            AppendAreaLine(static_cast<AreaOwnerView *>(g_SessionOwner44f4), settings);
        }
    }
    return hits;
}
