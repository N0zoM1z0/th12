#pragma once
#include <stddef.h>
struct StageScriptInstruction
{
    int frame;
    short opcode, byteSize;
    union { int words[11]; float values[11]; } args;
};
struct StageTimerView
{
    int previous, current;
    float fraction;
    float *scale;
    unsigned int flags;
};
struct StageResourceView
{
    unsigned char unknown000[0x1c];
    unsigned char *section008;
};
struct StageScriptStateView
{
    unsigned char unknown000[0x38];
    StageTimerView scriptTime;
    StageScriptInstruction *instruction;
};
typedef char StageScriptCursorOffset[(offsetof(StageScriptStateView, instruction) == 0x4c) ? 1 : -1];
extern StageResourceView *g_StagePrimary;
extern float g_AnimationTimeScale;
void __cdecl SeekStageScriptMarker(int marker);
