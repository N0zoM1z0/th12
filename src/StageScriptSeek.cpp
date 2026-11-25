// Semantic TH12 source. Native entry consumes its marker in EDX; the
// original LTCG context that assigns that register remains unrecovered.
#include "StageScript.hpp"

void __cdecl SeekStageScriptMarker(int marker)
{
    StageResourceView *stage = g_StagePrimary;
    StageScriptInstruction *cursor = reinterpret_cast<StageScriptInstruction *>(stage->section008);
    while (cursor->frame >= 0)
    {
        if (cursor->opcode == 16 && cursor->args.words[0] == marker)
        {
            StageScriptInstruction *next = reinterpret_cast<StageScriptInstruction *>(
                reinterpret_cast<unsigned char *>(cursor) + cursor->byteSize);
            StageScriptStateView &state = *reinterpret_cast<StageScriptStateView *>(stage);
            state.instruction = next;
            StageTimerView &timer = state.scriptTime;
            int frame = state.instruction->frame;
            if (!(timer.flags & 1))
            {
                timer.fraction = 0.0f;
                timer.current = 0;
                timer.previous = -999999;
                timer.scale = &g_AnimationTimeScale;
                timer.flags |= 1;
            }
            timer.current = frame;
            timer.previous = static_cast<int>(static_cast<unsigned int>(frame) - 1);
            timer.fraction = static_cast<float>(frame);
            return;
        }
        cursor = reinterpret_cast<StageScriptInstruction *>(
            reinterpret_cast<unsigned char *>(cursor) + cursor->byteSize);
    }
}
