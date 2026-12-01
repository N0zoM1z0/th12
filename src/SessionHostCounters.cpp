#include "SessionHostLifetime.hpp"

void __stdcall UpdateSessionHostLives(void *host, int active, int fragments)
{
    SessionHostStorageView *self = static_cast<SessionHostStorageView *>(host);
    int index = 0;
    for (; index < active; ++index)
        self->primaryVms[index].Notify(2);
    if (index < sizeof(self->primaryVms) / sizeof(self->primaryVms[0]))
    {
        SceneAnimationVmView &vm = self->primaryVms[index];
        short eventValue = static_cast<short>(static_cast<unsigned int>(fragments) + 7u);
        if (vm.callback)
            vm.callback(reinterpret_cast<AnimationEventVmView *>(&vm), eventValue);
        ++index;
        vm.event = eventValue;
    }
    for (; index < sizeof(self->primaryVms) / sizeof(self->primaryVms[0]); ++index)
        self->primaryVms[index].Notify(3);
}

void __stdcall UpdateSessionHostBombs(void *host, int active, int fragments)
{
    SessionHostStorageView *self = static_cast<SessionHostStorageView *>(host);
    int index = 0;
    for (; index < active; ++index)
        self->secondaryVms[index].Notify(2);
    if (index < sizeof(self->secondaryVms) / sizeof(self->secondaryVms[0]))
    {
        SceneAnimationVmView &vm = self->secondaryVms[index];
        short eventValue = static_cast<short>(static_cast<unsigned int>(fragments) + 7u);
        if (vm.callback)
            vm.callback(reinterpret_cast<AnimationEventVmView *>(&vm), eventValue);
        ++index;
        vm.event = eventValue;
    }
    for (; index < sizeof(self->secondaryVms) / sizeof(self->secondaryVms[0]); ++index)
        self->secondaryVms[index].Notify(3);
}
