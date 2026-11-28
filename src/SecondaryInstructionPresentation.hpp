#pragma once
#include "StageSceneDrawing.hpp"
#include "SecondaryMotion.hpp"
#include "VmBindings.hpp"

struct ActorInstructionAngle
{
    float value;
    explicit ActorInstructionAngle(float angle);
};
typedef char ActorInstructionAngleSize[(sizeof(ActorInstructionAngle) == 4) ? 1 : -1];

void __stdcall SelectActorInstructionCamera(MainRuntimeView *runtime, int index);
void __stdcall DeleteActorInstructionMesh(VmBindingBlockView *mesh);
void __stdcall SetActorInstructionMotionAngle(SecondaryMotionView *motion, float angle);
float __cdecl ActorInstructionRandomAngle();
