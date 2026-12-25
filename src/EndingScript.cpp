#include "EndingSceneCreation.hpp"
#include "StageTween.hpp"
#include "StageSceneDrawing.hpp"
#include "SceneAnimationVm.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmBindings.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "RuntimeSessionStart.hpp"
#include "RuntimeWorkerStart.hpp"
#include "InputBackend.hpp"
#include "MusicWaveRequest.hpp"
#include "SessionMusicFade.hpp"
#include "SoundEffectEnqueue.hpp"
#include "SceneTransitionCreation.hpp"
#include <string.h>

int __stdcall PlaySessionMusic(int track, int index);

namespace
{
struct EndingInstruction
{
    unsigned short frame;
    unsigned char opcode, size;
    int arguments[1];
};
typedef char EndingInstructionLayout[(offsetof(EndingInstruction,arguments)==4)?1:-1];
__forceinline EndingInstruction *Instruction(EndingSceneAnimationsView *self)
{
    return reinterpret_cast<EndingInstruction *>(self->instruction);
}
__forceinline const AnimationVmId &VmId(const unsigned int &value)
{
    return reinterpret_cast<const AnimationVmId &>(value);
}
__forceinline SceneAnimationVmView *FindTextVm(unsigned int &id)
{
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch, VmId(id)));
    if (!vm) id = 0;
    return vm;
}
__forceinline void ReplaceEffect(EndingSceneAnimationsView *self)
{
    unsigned int *id = &self->effectIds[Instruction(self)->arguments[0]];
    ReleaseSecondaryAnimation(VmId(*id));
    *id = 0;
    EndingInstruction *instruction = Instruction(self);
    const AnimationVmId created = reinterpret_cast<SceneAnimationFileView *>(self->files[instruction->arguments[1]])->CreateVmId(instruction->arguments[2], 0, 23, 0);
    self->effectIds[Instruction(self)->arguments[0]] = created.value;
}
__forceinline void AdvanceInstruction(EndingSceneAnimationsView *self)
{
    self->instruction += Instruction(self)->size + 4;
}
}

int __stdcall UpdateEndingScript(EndingSceneAnimationsView *self)
{
    if (self->stateFlags & 4) return 0;
    while (self->scriptTime.current >= static_cast<int>(Instruction(self)->frame))
    {
        EndingInstruction *instruction = Instruction(self);
        switch (instruction->opcode)
        {
        case 0:
            return -1;
        case 3:
            if (!self->textLine)
            {
                for (int i = 0; i < 5; ++i)
                {
                    SceneAnimationVmView *vm = FindTextVm(self->ids[i]);
                    vm->FormatPositionedText(0, 0xffffff, 0, 0, 0, " ");
                    SignalSecondaryAnimationEvent(VmId(self->ids[i]), 3);
                }
                SceneAnimationVmView *vm = FindTextVm(self->ids[0]);
                const char *text = DecodeEndingMessage(self->instruction + 4);
                vm->FormatPositionedText(0, self->textColor, 0, 0, 0, text);
                SignalSecondaryAnimationEvent(VmId(self->ids[0]), 2);
                ++self->textLine;
            }
            else
            {
                const char *text = DecodeEndingMessage(self->instruction + 4);
                unsigned int color = self->textColor;
                SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(ClearMissingAnimationId(&self->ids[self->textLine]));
                vm->FormatPositionedText(0, color, 0, 0, 0, text);
                SignalSecondaryAnimationEvent(VmId(self->ids[self->textLine]), 2);
                if (++self->textLine >= 5) self->textLine = 0;
            }
            break;
        case 4:
            for (int i = 0; i < 5; ++i) SignalSecondaryAnimationEvent(VmId(self->ids[i]), 3);
            break;
        case 5:
            if (self->waitTime.current <= 0) SetStageTimer(&self->waitTime, instruction->arguments[0]);
            AddStageTimerOffset(&self->waitTime, -1.0f);
            if (Instruction(self)->arguments[0] < 0) SetStageTimer(&self->waitTime, 999);
            if (!(g_InputState.pressed & 0x80001) && self->waitTime.current > 0)
            {
                if (g_EndingScene->endingFlags & 1) return 0;
                if (!(g_InputState.current & 0x200)) return 0;
                if (self->waitTime.current % 6) return 0;
                SetStageTimer(&self->waitTime, 0);
            }
            else
            {
                QueueMenuSound(0, 0);
                SetStageTimer(&self->waitTime, 0);
            }
            break;
        case 6:
            if (self->waitTime.current <= 0) SetStageTimer(&self->waitTime, instruction->arguments[0]);
            AddStageTimerOffset(&self->waitTime, -1.0f);
            if (!(g_InputState.pressed & 0x80001) && self->waitTime.current > 0)
            {
                if (g_EndingScene->endingFlags & 1) return 0;
                if (!(g_InputState.current & 0x200)) return 0;
                if (self->waitTime.current % 6) return 0;
            }
            else QueueMenuSound(0, 0);
            SetStageTimer(&self->waitTime, 0);
            self->textLine = 0;
            g_EndingAuxiliary = 0;
            break;
        case 7:
            {
                ShowSessionTransitionOverlay(480.0f, 392.0f);
                int index = Instruction(self)->arguments[0] + 28;
                if (index >= 0) FreeAnimationDocumentSlot(g_RenderBatch, index);
                self->stateFlags |= 4;
                self->pendingFilename = reinterpret_cast<const char *>(self->instruction + 8);
                self->pendingFileSlot = Instruction(self)->arguments[0];
                StartRuntimeWorker(&self->worker, reinterpret_cast<RuntimeWorkerRoutine>(EndingAnimationLoadWorker), self);
                AdvanceInstruction(self);
                return 0;
            }
        case 8:
            ReplaceEffect(self);
            break;
        case 9:
            self->textColor = instruction->arguments[0];
            break;
        case 10:
            QueueMusicWaveRequest(0, reinterpret_cast<const char *>(self->instruction + 4));
            if (!strcmp(reinterpret_cast<const char *>(self->instruction + 4), "bgm/th12_20.wav"))
                PlaySessionMusic(0, 15);
            else PlaySessionMusic(0, 16);
            break;
        case 11:
            QueueSessionMusicFade(3.0f);
            self->stateFlags &= ~1u;
            break;
        case 12:
            {
                for (int i = 0; i < 5; ++i)
                {
                    ReleaseSecondaryAnimation(VmId(self->ids[i]));
                    self->ids[i] = 0;
                }
                unsigned char *data = ReloadEndingScript(reinterpret_cast<const char *>(self->instruction + 4));
                if (!data) return -1;
                memset(self, 0, sizeof(*self));
                self->instruction = data + *reinterpret_cast<int *>(data + 4);
                SetStageTimer(&self->time, 0);
                SetStageTimer(&self->scriptTime, 0);
                SetStageTimer(&self->waitTime, 0);
                self->stateFlags |= 2;
                self->textColor = 0xffffff;
                continue;
            }
        case 13:
            CreateStageTransition(0, instruction->arguments[0], 0, 0, 0, 70);
            break;
        case 14:
            CreateStageTransition(5, instruction->arguments[0], 0, 0, 0, 70);
            break;
        case 15:
            if (g_SecondaryActorDifficulty == 1) ReplaceEffect(self);
            break;
        case 16:
            if (g_SecondaryActorDifficulty == 2) ReplaceEffect(self);
            break;
        case 17:
            if (g_SecondaryActorDifficulty == 3) ReplaceEffect(self);
            break;
        }
        AdvanceInstruction(self);
    }
    StageTimerView &timer = self->scriptTime;
    int previous = timer.current;
    timer.previous = previous;
    if (*timer.scale > static_cast<double>(0.99f) && *timer.scale < 1.01f)
    {
        timer.fraction = static_cast<float>(timer.fraction + 1.0);
        timer.current = previous + 1;
    }
    else
    {
        timer.fraction = *timer.scale + timer.fraction;
        timer.current = static_cast<int>(timer.fraction);
    }
    return 0;
}
