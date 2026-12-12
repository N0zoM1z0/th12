#include "SecondaryEndingUpdate.hpp"
#include "SessionHostLifetime.hpp"
#include "SessionValueQueue.hpp"
#include "RuntimeSessionLifetime.hpp"

void __stdcall RefreshSessionValueAnimationSpriteBank(int alternate)
{
    SessionHostStorageView *self = static_cast<SessionHostStorageView *>(g_SessionOwner43e4);
    int index = static_cast<int>(self->unknown6788 + 1u);
    const int base = 59 + 4 * (alternate != 0);
    const SessionValueQueueView &queue = *reinterpret_cast<const SessionValueQueueView *>(
        reinterpret_cast<const unsigned char *>(&g_SessionSettings) + 0xc);
    SceneAnimationVmView *vm = &self->auxiliaryVms[index];
    if (vm->file) vm->file->BindSprite(reinterpret_cast<AnimationVmView *>(vm), base + queue.values[0]);
    if (++index >= 4) index = 1;
    vm = &self->auxiliaryVms[index];
    if (vm->file) vm->file->BindSprite(reinterpret_cast<AnimationVmView *>(vm), base + queue.values[1]);
    if (++index >= 4) index = 1;
    vm = &self->auxiliaryVms[index];
    if (vm->file) vm->file->BindSprite(reinterpret_cast<AnimationVmView *>(vm), base + queue.values[2]);
}
