#include "SecondaryProgramExtension.hpp"
#include "ChainRegistration.hpp"
#include <new>

int __fastcall SecondaryMasterUpdateCallback(void *context);
int __fastcall SecondaryMasterDrawCallback(void *context);

namespace
{
struct MasterChainElementWithConstructor : ChainElement
{
    MasterChainElementWithConstructor()
    {
        flags &= ~1u;
        callback = 0;
        unknown0c = 0;
        auxiliaryCallback = 0;
        priority = 0;
        link.element = this;
        link.next = 0;
        link.previous = 0;
    }
};
typedef char MasterChainSize[(sizeof(MasterChainElementWithConstructor) == 0x24) ? 1 : -1];

__forceinline ChainElement *CreateMasterChainElement(SecondaryMasterView *master,
    ChainCallback callback, int priority, bool update)
{
    ChainElement *element = new MasterChainElementWithConstructor;
    element->callback = callback;
    element->unknown0c = 0;
    element->auxiliaryCallback = 0;
    element->context = master;
    element->flags = (element->flags & ~2u) | 1u;
    if (update)
        AddToUpdateChain(element, priority);
    else
        AddToDrawChain(element, priority);
    return element;
}

// This anchor reset differs from SetStageTimer's current-frame assignment.
__forceinline void SetHostTimerFrame(StageTimerView *time, int value)
{
    if (!(time->flags & 1))
    {
        time->fraction = 0.0f;
        time->current = 0;
        time->previous = -999999;
        time->scale = &g_AnimationTimeScale;
        time->flags |= 1;
    }
    time->current = 0;
    time->fraction = 0.0f;
    time->previous = value;
}
}

int __stdcall InitializeSecondaryHost(SecondaryMasterView *self, const char *filename)
{
    self->actorFile = g_SecondaryActorFiles->file;
    SecondaryProgramWithExtensions *program = new SecondaryProgramWithExtensions;
    *reinterpret_cast<SecondaryProgramWithExtensions **>(
        reinterpret_cast<unsigned char *>(self) + 0x64) = program;
    program->LoadFile(filename);
    self->updateChain = CreateMasterChainElement(self, SecondaryMasterUpdateCallback, 18, true);
    self->drawChain = CreateMasterChainElement(self, SecondaryMasterDrawCallback, 21, false);
    StageTimerView *time = reinterpret_cast<StageTimerView *>(
        reinterpret_cast<unsigned char *>(self) + 0x50);
    SetHostTimerFrame(time, -1);
    return 0;
}
