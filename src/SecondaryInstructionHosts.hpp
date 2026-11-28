#pragma once
#include "SessionLowerCleanup.hpp"
#include "CameraVector.hpp"

// Prefix of the actual objects linked through session owner 44F4. This is not
// the master actor list or a claim about the full derived allocations.
struct SessionInstructionObjectView : SessionOwnedNodeView
{
    unsigned char unknown00c[0x80 - 0x0c];
    unsigned int id;
    unsigned char unknown084[0x460 - 0x84];
    CameraVector vector460;
    void SetVector(const CameraVector *value);
};
typedef char SessionInstructionObjectLayout[(
    offsetof(SessionInstructionObjectView, id) == 0x80 &&
    offsetof(SessionInstructionObjectView, vector460) == 0x460) ? 1 : -1];

void __fastcall SetActorInstructionHostPair(int index, int integer, float real);
int __cdecl ReadActorInstructionRetentionValue();
void __cdecl ReleaseActorInstructionDistortion();
SessionInstructionObjectView *__fastcall FindSessionInstructionObject(unsigned int id);
