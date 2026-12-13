#include "SecondaryInstructionHosts.hpp"
#include "SessionHostLifetime.hpp"
#include "SessionDistortion.hpp"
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
typedef char InstructionHostLayouts[(
    offsetof(InstructionHostPairsView, pairs) == 0x6cf8 &&
    sizeof(InstructionHostPairsView) == offsetof(SessionHostStorageView, flags) &&
    offsetof(InstructionRetentionView, value) == 0x8c &&
    offsetof(SessionDistortionFields, positionId) == 0x20 &&
    offsetof(SessionDistortionFields, flags) == 0x7c) ? 1 : -1];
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
    SessionDistortionFields *gate =
        reinterpret_cast<SessionDistortionFields *>(g_StageDistortionGate);
    gate->flags |= 0x10;
    ReleaseSecondaryAnimation(AnimationVmId(gate->positionId));
    gate->positionId = 0;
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
