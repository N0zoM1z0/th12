#include "SessionRetainedAnimationExecution.hpp"
#include "SessionRetainedAnimationConstruction.hpp"
#include "SessionRetainedCompletion.hpp"
#include "AnimationSpriteBinding.hpp"
#include "AnimationVmOffsetById.hpp"
#include "AnimationVmScriptLookup.hpp"
#include "AnimationVmSpriteById.hpp"
#include "EndingSceneCreation.hpp"
#include "InputBackend.hpp"
#include "MainRuntimeMode.hpp"
#include "ReplayEndMenu.hpp"
#include "ReplayInputRepeat.hpp"
#include "ReplayResultMenu.hpp"
#include "ReplayStartup.hpp"
#include "RuntimeSessionStart.hpp"
#include "SceneAnimationFactory.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "SecondaryActorInstructionSetup.hpp"
#include "SessionGrazeValue.hpp"
#include "SessionHostState.hpp"
#include "SessionMusicFade.hpp"
#include "SessionReferencesLifetime.hpp"
#include "SessionScore.hpp"
#include "SoundEffectEnqueue.hpp"
#include "StageTween.hpp"
#include <stdlib.h>
#include <string.h>

int __stdcall PlaySessionMusic(int track, int index);
void __cdecl ReleaseSecondaryOptions();
void __cdecl UpdateSessionOwner43c4Selection();
void __cdecl AdvanceSessionStageVariant();

namespace
{
#pragma pack(push, 1)
struct RetainedInstruction
{
    unsigned short frame;
    unsigned char opcode, length;
};
struct RetainedIntegerInstruction
{
    RetainedInstruction header;
    int operand;
};
#pragma pack(pop)
struct RetainedMasterFiles
{
    unsigned char unknown000[0x48];
    AnimationDocumentView *stage, *alternate;
};
struct RetainedCompletionHostFields
{
    unsigned char unknown000[0x6d48];
    unsigned int rawBonus;
    int finishFrames;
};
struct RetainedCompletionSettings
{
    unsigned char unknown000[8];
    unsigned int power;
    unsigned char unknown00c[0x58 - 0xc];
    unsigned int lives, lifeFragments, bombs;
};
struct RetainedReplayMode
{
    unsigned char unknown000[0x10];
    int mode;
};
typedef char RetainedExecutionLayout[(sizeof(RetainedInstruction) == 4 &&
    offsetof(RetainedIntegerInstruction, operand) == 4 &&
    offsetof(SessionRetainedAnimationStorageView, unknown090) == 0x90 &&
    offsetof(SessionRetainedAnimationStorageView, unknown09c) == 0x9c &&
    offsetof(SceneAnimationVmView, extraOffset) + offsetof(CameraVector, y) == 0x440 &&
    offsetof(ReplayStartupPayloadView, flags) == 0xa &&
    offsetof(RetainedMasterFiles, alternate) == 0x4c &&
    offsetof(RetainedCompletionSettings, bombs) == 0x60 &&
    offsetof(RetainedCompletionHostFields, finishFrames) == 0x6d4c) ? 1 : -1];

__forceinline const RetainedInstruction &Instruction(const SessionRetainedAnimationStorageView *self)
{
    return *reinterpret_cast<const RetainedInstruction *>(self->entry);
}
__forceinline int IntOperand(const SessionRetainedAnimationStorageView *self)
{
    int operand;
    memcpy(&operand, self->entry + sizeof(RetainedInstruction), sizeof(operand));
    return operand;
}
__forceinline float HeightOperand(const SessionRetainedAnimationStorageView *self)
{
    return static_cast<float>(reinterpret_cast<const RetainedIntegerInstruction *>(self->entry)->operand);
}
__forceinline SessionHostStorageView *Host()
{
    return static_cast<SessionHostStorageView *>(g_SessionOwner43e4);
}
__forceinline RetainedMasterFiles &MasterFiles()
{
    return *reinterpret_cast<RetainedMasterFiles *>(g_SecondaryMaster);
}
__forceinline const ReplayInputRepeatView &Input()
{
    return *reinterpret_cast<const ReplayInputRepeatView *>(&g_InputState);
}
__forceinline int Font(const SessionRetainedAnimationStorageView *self)
{
    return (self->unknown090 >> 1) & 1;
}
__forceinline unsigned int Color(const SessionRetainedAnimationStorageView *self)
{
    return self->colors[self->unknown09c];
}
__forceinline SceneAnimationVmView *FindTextVm(RenderBatchView *renderer, unsigned int &id)
{
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(renderer, AnimationVmId(id)));
    if (!vm) id = 0;
    return vm;
}
__forceinline void Notify(const SessionRetainedAnimationStorageView *self, int slot, short event)
{
    SignalSecondaryAnimationEvent(AnimationVmId(self->animationIds[slot]), event);
}
__forceinline void CopyTextLayout(SessionRetainedAnimationStorageView *self, int layout, bool shareRenderer)
{
    self->unknown09c = layout;
    CopyAnimationVmOffsetFromId(&self->animationIds[3], &self->vectors[layout]);
    CopyAnimationVmOffsetFromId(&self->animationIds[4], &self->vectors[self->unknown09c]);
    RenderBatchView *renderer = g_RenderBatch;
    FindTextVm(renderer, self->animationIds[3])->extraOffset.y = 0.0f;
    FindTextVm(shareRenderer ? renderer : g_RenderBatch, self->animationIds[4])->extraOffset.y = 0.0f;
    CopyAnimationVmOffsetFromId(&self->animationIds[5], &self->vectors[self->unknown09c]);
    CopyAnimationVmOffsetFromId(&self->animationIds[6], &self->vectors[self->unknown09c]);
    SceneAnimationVmView *third = FindTextVm(g_RenderBatch, self->animationIds[5]);
    RenderBatchView *lastRenderer;
    if (layout == 2)
    {
        third->extraOffset.y = 0.0f;
        lastRenderer = g_RenderBatch;
    }
    else
    {
        lastRenderer = g_RenderBatch;
        third->extraOffset.y = 0.0f;
    }
    FindTextVm(lastRenderer, self->animationIds[6])->extraOffset.y = 0.0f;
    if (layout == 2) self->unknown090 |= 2;
    else self->unknown090 &= ~2u;
    self->unknown094 = 0;
    self->unknown098 = 0;
}
__forceinline void DrawText(SessionRetainedAnimationStorageView *self, int slot, const char *text,
    int font, int x, unsigned int spacing)
{
    const unsigned int color = Color(self);
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(ClearMissingAnimationId(&self->animationIds[slot]));
    vm->FormatPositionedText(font, color, 0, x, spacing, text);
}
__forceinline void DrawStyledText(SessionRetainedAnimationStorageView *self, int slot, const char *text)
{
    const char *first = text + 1;
    const int x = atoi(first);
    const char *second = strchr(first, ',') + 1;
    const unsigned int spacing = static_cast<unsigned int>(atoi(second));
    DrawText(self, slot, strchr(second, ',') + 1, 2, x, spacing);
    Notify(self, slot, 2);
}
__forceinline void BindTextChild(unsigned int root, int sprite)
{
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch, AnimationVmId(root)));
    if (vm)
        BindAnimationSprite(vm->file, sprite, reinterpret_cast<AnimationVmView *>(vm));
}
__forceinline StoredCharacterRecordView &Record(ReplayRecordingWorkspacePrefixView *workspace)
{
    return static_cast<ScoreRecordingWorkspaceView *>(workspace)->records[
        g_SessionHostSecondarySelection + g_SessionHostPrimarySelection * 2];
}
__forceinline StoredStageCellView &ClearCell(ReplayRecordingWorkspacePrefixView *workspace, int difficulty)
{
    // These are one-based stage numbers within each group of six cells.
    const volatile int &primary = g_SessionHostPrimarySelection;
    const volatile int &shot = g_SessionHostSecondarySelection;
    const volatile unsigned int &stage = g_StageVariant;
    const int bank = shot + primary * 2;
    const unsigned int cell = difficulty * 6 + stage - 1;
    StoredCharacterRecordView &record = static_cast<ScoreRecordingWorkspaceView *>(workspace)->records[bank];
    return *reinterpret_cast<StoredStageCellView *>(reinterpret_cast<unsigned char *>(&record) +
        offsetof(StoredCharacterRecordView, stages) + cell * sizeof(StoredStageCellView));
}
__forceinline void CountClear(ReplayRecordingWorkspacePrefixView *workspace)
{
    unsigned int &count = Record(workspace).difficultyCounts[g_SecondaryActorDifficulty];
    if (static_cast<int>(count) < 99999) ++count;
}
__forceinline RetainedCompletionHostFields &Completion(SessionHostStorageView *host)
{
    return *reinterpret_cast<RetainedCompletionHostFields *>(host);
}
}

int __stdcall ExecuteSessionRetainedAnimation(SessionRetainedAnimationStorageView *self)
{
    if (static_cast<int>(self->value08c) > 0) --self->value08c;
    StageTimerView &clock = self->secondTime;
    if ((self->unknown090 & 1) && (Input().current & 0x200))
    {
        const int frame = Instruction(self).frame;
        if (!(clock.flags & 1))
        {
            clock.fraction = 0.0f;
            clock.current = 0;
            clock.previous = -999999;
            clock.scale = &g_AnimationTimeScale;
            clock.flags |= 1;
        }
        clock.current = frame;
        clock.previous = frame - 1;
        clock.fraction = static_cast<float>(frame);
    }
    while (clock.current >= Instruction(self).frame)
    {
        switch (Instruction(self).opcode)
        {
        case 26:
            self->unknown090 |= 2;
            break;
        case 15:
        {
            SceneAnimationVmView *vm = FindTextVm(g_RenderBatch, self->animationIds[3]);
            const char *text = DecodeEndingMessage(self->entry + sizeof(RetainedInstruction));
            vm->FormatPositionedText(Font(self), Color(self), 0, 0, 0, text);
            Notify(self, 3, 2);
            break;
        }
        case 16:
        {
            SceneAnimationVmView *vm = FindTextVm(g_RenderBatch, self->animationIds[4]);
            const char *text = DecodeEndingMessage(self->entry + sizeof(RetainedInstruction));
            vm->FormatPositionedText(Font(self), Color(self), 0, 0, 0, text);
            Notify(self, 4, 2);
            break;
        }
        case 17:
            if (!self->unknown094)
            {
                if (!self->unknown098)
                {
                    DrawText(self, 3, " ", Font(self), 0, 0);
                    DrawText(self, 4, " ", Font(self), 0, 0);
                    DrawText(self, 5, " ", Font(self), 0, 1);
                    DrawText(self, 6, " ", Font(self), 0, 1);
                    self->unknown098 = 1;
                    Notify(self, 3, 3);
                    Notify(self, 4, 3);
                    Notify(self, 5, 3);
                    Notify(self, 6, 3);
                }
                const char *text = DecodeEndingMessage(self->entry + sizeof(RetainedInstruction));
                if (*text == '|')
                    DrawStyledText(self, 5, text);
                else
                {
                    DrawText(self, 3, text, Font(self), 0, 0);
                    Notify(self, 3, 2);
                    ++self->unknown094;
                }
            }
            else
            {
                const char *text = DecodeEndingMessage(self->entry + sizeof(RetainedInstruction));
                if (*text == '|')
                    DrawStyledText(self, 6, text);
                else
                {
                    DrawText(self, 4, text, Font(self), 0, 0);
                    Notify(self, 4, 2);
                    self->unknown094 = 0;
                    self->unknown098 = 0;
                }
            }
            break;
        case 18:
            Notify(self, 3, 3);
            Notify(self, 4, 3);
            Notify(self, 5, 3);
            Notify(self, 6, 3);
            break;
        case 3:
            self->animationIds[2] = CreateSceneAnimationVmId(Host()->attachedFile, 52, 23, 0, 0).value;
            break;
        case 1:
        {
            const int script = g_RetainedCharacterScripts[g_SessionHostPrimarySelection];
            AnimationFileView *file = reinterpret_cast<SessionReferencesLifetimePrefixView *>(g_SecondaryActorReferences)->file;
            self->animationIds[0] = CreateSceneAnimationVmId(file, script, 23, 0, 0).value;
            break;
        }
        case 2:
            if (g_StageVariant == 5 && self->index >= 2)
                self->animationIds[1] = CreateSceneAnimationVmId(MasterFiles().alternate, 10, 23, 0, 0).value;
            else if (g_StageVariant == 7 && self->index >= 2)
                self->animationIds[1] = CreateSceneAnimationVmId(MasterFiles().alternate, 13, 23, 0, 0).value;
            else
                self->animationIds[1] = CreateSceneAnimationVmId(MasterFiles().stage,
                    g_RetainedStageScripts[g_StageVariant], 23, 0, 0).value;
            break;
        case 25:
        {
            RenderBatchView *renderer = g_RenderBatch;
            SceneAnimationVmView *vm = FindTextVm(renderer, self->animationIds[3]);
            vm->extraOffset.y = HeightOperand(self);
            vm = FindTextVm(renderer, self->animationIds[4]);
            vm->extraOffset.y = HeightOperand(self);
            vm = FindTextVm(renderer, self->animationIds[5]);
            vm->extraOffset.y = HeightOperand(self);
            vm = FindTextVm(renderer, self->animationIds[6]);
            vm->extraOffset.y = HeightOperand(self);
            break;
        }
        case 23:
            Notify(self, 0, 7);
            break;
        case 24:
            Notify(self, 1, 7);
            break;
        case 4:
            Notify(self, 0, 1);
            self->animationIds[0] = 0;
            break;
        case 5:
        {
            Notify(self, 1, 1);
            const AnimationVmId extra(self->animationIds[7]);
            self->animationIds[1] = 0;
            SignalSecondaryAnimationEvent(extra, 1);
            break;
        }
        case 6:
            Notify(self, 2, 1);
            Notify(self, 3, 1);
            Notify(self, 4, 1);
            Notify(self, 5, 1);
            Notify(self, 6, 1);
            break;
        case 7:
            Notify(self, 1, 3);
            Notify(self, 0, 2);
            Notify(self, 2, 2);
            CopyTextLayout(self, 0, true);
            break;
        case 8:
            Notify(self, 0, 3);
            Notify(self, 1, 2);
            Notify(self, 2, 3);
            CopyTextLayout(self, 1, false);
            break;
        case 9:
            Notify(self, 1, 8);
            Notify(self, 0, 8);
            Notify(self, 2, 8);
            CopyTextLayout(self, 2, true);
            break;
        case 10:
            self->unknown090 = (self->unknown090 & ~1u) | (self->entry[4] & 1);
            break;
        case 13:
            for (int i = 0; i < 3; ++i)
            {
                const int character = g_SessionHostPrimarySelection;
                const int sprite = IntOperand(self) + g_RetainedCharacterSpriteBases[character][i];
                const AnimationVmId id = FindSecondaryAnimationByScript(&self->animationIds[0],
                    g_RetainedCharacterChildScripts[character][i]);
                BindTextChild(id.value, sprite);
            }
            break;
        case 14:
        {
            unsigned int stage = g_StageVariant;
            if (stage == 5 && self->index >= 2)
            {
                for (int i = 0; i < 3; ++i)
                {
                    const int base = g_RetainedStage5SpriteBases[i];
                    if (base >= 0)
                    {
                        const int sprite = IntOperand(self) + base;
                        const AnimationVmId id = FindSecondaryAnimationByScript(&self->animationIds[1], g_RetainedStage5ChildScripts[i]);
                        BindAnimationVmSpriteFromId(&id.value, sprite);
                    }
                }
            }
            else if (stage == 7 && self->index >= 2)
            {
                for (int i = 0; i < 3; ++i)
                {
                    const int base = g_RetainedStage7SpriteBases[i];
                    if (base >= 0)
                    {
                        const int sprite = IntOperand(self) + base;
                        const AnimationVmId id = FindSecondaryAnimationByScript(&self->animationIds[1], g_RetainedStage7ChildScripts[i]);
                        BindAnimationVmSpriteFromId(&id.value, sprite);
                    }
                }
            }
            else
            {
                for (int i = 0; i < 3; ++i)
                {
                    const int base = g_RetainedStageSpriteBases[stage][i];
                    if (base >= 0)
                    {
                        const int sprite = IntOperand(self) + base;
                        const AnimationVmId id = FindSecondaryAnimationByScript(&self->animationIds[1], g_RetainedStageChildScripts[stage][i]);
                        BindTextChild(id.value, sprite);
                        stage = g_StageVariant;
                    }
                }
            }
            break;
        }
        case 11:
            if (self->thirdTime.current < 1)
                SetStageTimer(&self->thirdTime, IntOperand(self));
            AddStageTimerOffset(&self->thirdTime, -1.0f);
            if (!(Input().pressed & 0x80001) && self->thirdTime.current > 0)
            {
                if (!(self->unknown090 & 1) || !(Input().current & 0x200)) return 0;
                SetStageTimer(&self->thirdTime, 0);
                self->unknown094 = 0;
                self->unknown098 = 0;
            }
            else
            {
                QueueMenuSound(0, 0);
                SetStageTimer(&self->thirdTime, 0);
                self->unknown094 = 0;
                self->unknown098 = 0;
            }
            break;
        case 12:
            self->value08c = 1;
            break;
        case 19:
            PlaySessionMusic(1, reinterpret_cast<int>(g_SessionHostAssetTable[14]));
            CreateSceneAnimationVmId(Host()->retainedFile, 2, 23, 0, 0);
            break;
        case 20:
            switch (g_StageVariant)
            {
            case 1: self->animationIds[7] = CreateSceneAnimationVmId(MasterFiles().stage, 17, 23, 0, 0).value; break;
            case 2: self->animationIds[7] = CreateSceneAnimationVmId(MasterFiles().stage, 21, 23, 0, 0).value; break;
            case 3: self->animationIds[7] = CreateSceneAnimationVmId(MasterFiles().stage, 14, 23, 0, 0).value; break;
            case 4: self->animationIds[7] = CreateSceneAnimationVmId(MasterFiles().stage, 23, 23, 0, 0).value; break;
            case 5: self->animationIds[7] = CreateSceneAnimationVmId(MasterFiles().stage, 14, 23, 0, 0).value; break;
            case 6: self->animationIds[7] = CreateSceneAnimationVmId(MasterFiles().stage, 16, 23, 0, 0).value; break;
            case 7: self->animationIds[7] = CreateSceneAnimationVmId(MasterFiles().stage, 16, 23, 0, 0).value; break;
            }
            break;
        case 21:
        {
            StartSessionRetainedCompletion();
            ReleaseSecondaryOptions();
            UpdateSessionOwner43c4Selection();
            const RuntimeSessionStartView *session = reinterpret_cast<const RuntimeSessionStartView *>(g_SecondaryDialogueSession);
            ReplayRecordingWorkspacePrefixView *workspace = g_ReplayRecordingWorkspace;
            const int difficulty = g_SecondaryActorDifficulty;
            if (!session->mode && difficulty != 4)
            {
                ClearCell(workspace, difficulty).available = 1;
                const volatile int &liveDifficulty = g_SecondaryActorDifficulty;
                ClearCell(workspace, liveDifficulty).unknown004 = 1;
            }
            if (g_StageResourceFlags & 0x10)
            {
                OpenCompletedReplayResultMenu();
                break;
            }
            ReplaySessionView *replay = g_ReplaySession;
            if (session->mode && (static_cast<const ReplayStartupPayloadView *>(replay->payload)->flags & 1))
                goto openReplayEndMenu;
            if (g_StageVariant == 6)
            {
                Host()->flags |= 0x20;
                unsigned int bonus = static_cast<unsigned int>(GetRoundedSessionGrazeValue(
                    reinterpret_cast<const SecondaryGrazeSettingsView *>(&g_SessionSettings))) * 100;
                const RetainedCompletionSettings &settings = *reinterpret_cast<const RetainedCompletionSettings *>(&g_SessionSettings);
                switch (g_SecondaryActorDifficulty)
                {
                case 0: bonus += ((settings.lives * 2 + settings.bombs) * 25 + settings.power) * 10000; break;
                case 1: bonus += ((settings.lives * 2 + settings.bombs) * 50 + settings.power) * 10000; break;
                case 2: bonus += ((settings.lives * 2 + settings.bombs) * 100 + settings.power) * 10000; break;
                case 3: bonus += ((settings.lives * 2 + settings.bombs) * 150 + settings.power) * 10000; break;
                case 4: bonus += (settings.lives * 100 + settings.power) * 400000; break;
                }
                reinterpret_cast<SessionScoreView *>(&g_SessionSettings)->AddRawScore(static_cast<int>(bonus));
                SessionHostStorageView *host = Host();
                Completion(host).rawBonus += bonus;
                if (reinterpret_cast<const RetainedReplayMode *>(replay)->mode == 1)
                    goto openReplayEndMenu;
                host->flags |= 0x10;
                Completion(host).finishFrames = 0;
                CountClear(workspace);
            }
            else if (g_StageVariant == 7)
            {
                SessionHostStorageView *host = Host();
                host->flags |= 0x20;
                const unsigned int graze = static_cast<unsigned int>(GetRoundedSessionGrazeValue(
                    reinterpret_cast<const SecondaryGrazeSettingsView *>(&g_SessionSettings)));
                const RetainedCompletionSettings &settings = *reinterpret_cast<const RetainedCompletionSettings *>(&g_SessionSettings);
                const unsigned int bonus = (graze + ((settings.lives * 2 + settings.bombs) * 150 + settings.power) * 100) * 100;
                reinterpret_cast<SessionScoreView *>(&g_SessionSettings)->AddRawScore(static_cast<int>(bonus));
                Completion(host).rawBonus += bonus;
                if (reinterpret_cast<const RetainedReplayMode *>(replay)->mode == 1)
                    goto openReplayEndMenu;
                OpenCompletedReplayResultMenu();
                CountClear(g_ReplayRecordingWorkspace);
            }
            else
            {
                SetNextRuntimeMode(&g_MainRuntime, 12);
                AdvanceSessionStageVariant();
            }
            break;
        openReplayEndMenu:
            ShowReplayEndMenu();
            break;
        }
        case 22:
            QueueSessionMusicFade(g_StageVariant == 6 ? 8.0f : 2.0f);
            break;
        case 27:
        {
            float seconds;
            memcpy(&seconds, self->entry + sizeof(RetainedInstruction), sizeof(seconds));
            QueueSessionMusicFade(seconds);
            break;
        }
        case 0:
        {
            ActorInstructionSettingsView &settings = *reinterpret_cast<ActorInstructionSettingsView *>(&g_SessionSettings);
            if (settings.value) settings.progress = 0;
            settings.value = 0;
            return -1;
        }
        }
        // Event and animation providers can replace the live cursor.
        const RetainedInstruction &consumed = Instruction(self);
        self->entry = reinterpret_cast<const unsigned char *>(&consumed + 1) + consumed.length;
    }
    const int current = clock.current;
    clock.previous = current;
    if (*clock.scale > static_cast<double>(0.99f) && *clock.scale < 1.01f)
    {
        clock.current = static_cast<int>(static_cast<unsigned int>(current) + 1);
        clock.fraction = static_cast<float>(clock.fraction + 1.0);
    }
    else
    {
        const float fraction = *clock.scale + clock.fraction;
        clock.fraction = fraction;
        clock.current = static_cast<int>(fraction);
    }
    return 0;
}
