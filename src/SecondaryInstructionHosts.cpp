#include "SecondaryInstructionHosts.hpp"
#include "SessionHostLifetime.hpp"
#include "StageSceneObjects.hpp"
#include "AnimationVmBindings.hpp"

namespace
{
struct InstructionHostPair
{
    float real;
    int integer;
};
struct InstructionHostPairsView
{
    unsigned char unknown000[0x6cf8];
    InstructionHostPair pairs[4];
};
struct InstructionRetentionView
{
    unsigned char unknown000[0x8c];
    int value;
};
struct InstructionDistortionView
{
    unsigned char unknown000[0x20];
    AnimationVmId animation;
    unsigned char unknown024[0x7c - 0x24];
    unsigned int flags;
};
typedef char InstructionHostLayouts[(
    offsetof(InstructionHostPairsView, pairs) == 0x6cf8 &&
    sizeof(InstructionHostPairsView) == offsetof(SessionHostStorageView, flags) &&
    offsetof(InstructionRetentionView, value) == 0x8c &&
    offsetof(InstructionDistortionView, animation) == 0x20 &&
    offsetof(InstructionDistortionView, flags) == 0x7c) ? 1 : -1];
}

void __fastcall SetActorInstructionHostPair(int index, int integer, float real)
{
    InstructionHostPairsView *host =
        static_cast<InstructionHostPairsView *>(g_SessionOwner43e4);
    host->pairs[index].real = real;
    host->pairs[index].integer = integer;
}

int __cdecl ReadActorInstructionRetentionValue()
{
    SessionHostStorageView *host = static_cast<SessionHostStorageView *>(g_SessionOwner43e4);
    return reinterpret_cast<InstructionRetentionView *>(host->animations)->value;
}

void __cdecl ReleaseActorInstructionDistortion()
{
    InstructionDistortionView *gate =
        reinterpret_cast<InstructionDistortionView *>(g_StageDistortionGate);
    gate->flags |= 0x10;
    ReleaseSecondaryAnimation(gate->animation);
    gate->animation.value = 0;
}

SessionInstructionObjectView *__fastcall FindSessionInstructionObject(unsigned int id)
{
    SessionOwnedNodeView *node =
        static_cast<SessionListOwner44f4PrefixView *>(g_SessionOwner44f4)->first;
    if (!id) return 0;
    for (; node; node = node->next)
        if (static_cast<SessionInstructionObjectView *>(node)->id == id)
            return static_cast<SessionInstructionObjectView *>(node);
    return 0;
}
