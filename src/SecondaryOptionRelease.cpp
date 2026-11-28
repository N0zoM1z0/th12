#include "SecondaryActorLifetime.hpp"
#include "AnimationVmEvents.hpp"

// Eight E4h option records of the 4B4514 owner, each with two VM IDs.
struct SecondaryOptionRecordView
{
    AnimationVmId primaryVm, secondaryVm;
    unsigned char unknown008[0xe4 - 8];
};
struct SecondaryOptionFieldsView
{
    unsigned char unknown0000[0x8310];
    SecondaryOptionRecordView options[8];
    unsigned char unknown8a30[0xc414 - 0x8a30];
    unsigned int flags;
    int optionCount;
};
typedef char SecondaryOptionLayout[(offsetof(SecondaryOptionFieldsView, flags) == 0xc414) ? 1 : -1];

// Host event at 0041FCC0: hide all options and send both VMs event 3.
void __cdecl ReleaseSecondaryOptions()
{
    SecondaryOptionFieldsView *owner =
        reinterpret_cast<SecondaryOptionFieldsView *>(g_SecondaryActorReferences);
    owner->flags |= 8;
    for (int index = 0; index < 8; ++index)
    {
        SignalSecondaryAnimationEvent(owner->options[index].primaryVm, 3);
        SignalSecondaryAnimationEvent(owner->options[index].secondaryVm, 3);
    }
    owner->optionCount = 0;
}
