#pragma once
#include "StageSceneObjects.hpp"
#include "StageTween.hpp"

// A projection of existing Stage storage, including TH12's third vector tween.
struct StageScriptMachineView
{
    unsigned char unknown000[0x20];
    unsigned char oscillator;
    unsigned char unknown021[3];
    StageTimerView oscillatorTime, scriptTime;
    StageScriptInstruction *instruction;
    StageVectorTween targetTween, positionTween, upTween;
    StageFogTween fogTween;
};
struct StageScriptMesh : StageMeshView
{
    StageScriptMesh(int rows, int columns);
};
typedef char StageScriptMachineLayout[(
    offsetof(StageScriptMachineView, instruction) == 0x4c &&
    offsetof(StageScriptMachineView, targetTween) == 0x50 &&
    offsetof(StageScriptMachineView, positionTween) == 0x9c &&
    offsetof(StageScriptMachineView, upTween) == 0xe8 &&
    offsetof(StageScriptMachineView, fogTween) == 0x134 &&
    sizeof(StageScriptMachineView) == 0x1c0 &&
    sizeof(StageScriptMesh) == 0x18) ? 1 : -1];
