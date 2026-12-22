#include "SessionRetainedPoolLifetime.hpp"
#include "SecondaryInstructionUi.hpp"
#include "SecondaryItemPowerPickup.hpp"
#include "StageSceneDrawing.hpp"

// The shipping program calls these services from many other owners with other
// argument values. Keep them variable in this reduced graph.
struct SecondaryItemServiceArguments
{
    StageTimerView *timer;
    float offset;
    int value;
    const CameraVector *position;
    unsigned int color;
    SecondaryActorReferencesView *references;
};

// Drive the registered callback with a live pool. This link graph is not runnable.
extern "C" int __stdcall SecondaryItemUpdateProbe(void *pool)
{
    const SecondaryItemServiceArguments &other =
        *static_cast<const SecondaryItemServiceArguments *>(pool);
    AddStageTimerOffset(other.timer, other.offset);
    PublishActorInstructionPopup(other.value, other.position, other.color);
    RefreshSecondaryReferenceEmitters(other.references);
    return SessionRetainedPoolUpdateCallback(pool);
}
