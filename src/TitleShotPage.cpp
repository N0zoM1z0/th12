#include "TitleShotPage.hpp"
#include "TitleMenuState.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "TitleAnimationSlotCreation.hpp"
#include "TitleAnimationSlotControl.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmFlagBit.hpp"
#include "AnimationVmScriptLookup.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "MainRuntime.hpp"
#include "SessionHostState.hpp"
#include "SessionMusicFade.hpp"
#include "SceneTransitionCreation.hpp"
#include "SoundEffectEnqueue.hpp"

extern int g_SecondaryActorDifficulty;
extern const char *g_SessionHostAssetTables[8][16];

namespace
{
struct ShotClearFlags
{
    unsigned char unknown000[0x1e9d0];
    unsigned char flags[6];
};
__forceinline unsigned int &Slot(TitleSceneView *scene, int index)
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8)[index];
}
__forceinline int ClampRow(int value, int count)
{
    if (value >= count) return count - 1;
    const int nonnegativeMask = value < 0 ? 0 : -1;
    return value & nonnegativeMask;
}
__forceinline void SetRow(MenuSelectionView &selection, int value)
{
    const int count = selection.position.count;
    if (count) selection.position.current = ClampRow(value, count);
    else selection.position.current = value;
}
// The animation services take the stored word by reference as an id.
__forceinline const AnimationVmId &VmId(const unsigned int &value)
{
    return reinterpret_cast<const AnimationVmId &>(value);
}
__forceinline bool MenuInputActive(unsigned int buttons)
{
    return (g_InputState.pressed & buttons) || (g_InputState.repeat & buttons);
}
// Up and down move the cursor; returns whether the row changed.
__forceinline bool NavigateList(MenuSelectionView &selection)
{
    selection.position.previous = selection.position.current;
    if (MenuInputActive(0x10))
        MoveMenuSelection(&selection, -1);
    if (MenuInputActive(0x20))
        MoveMenuSelection(&selection, 1);
    return selection.position.previous != selection.position.current;
}
__forceinline AnimationVmId RelatedId(unsigned int &id, int script)
{
    SceneAnimationVmView *root = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch, VmId(id)));
    if (!root) id = 0;
    for (SceneVmNodeView *node = &root->drawNode; node; node = node->next)
        if (node->vm->scriptId == script)
            return reinterpret_cast<const AnimationVmId &>(node->vm->id);
    return AnimationVmId(0);
}
__forceinline void RememberShot(MenuSelectionView &selection)
{
    g_SessionHostSecondarySelection = selection.position.current;
    g_TitleSavedShotIndex = selection.position.current;
}
}

int __stdcall UpdateTitleState7(TitleSceneView *scene)
{
    int baseSlot = g_SecondaryActorDifficulty == 4 ? 178 : 175;
    MenuJoystickView *menu = reinterpret_cast<MenuJoystickView *>(scene);
    switch (menu->state)
    {
    case 0:
    {
        scene->selection.position.count = 2;
        if (g_SecondaryActorDifficulty == 4)
        {
            const ShotClearFlags *stored =
                reinterpret_cast<const ShotClearFlags *>(g_ReplayRecordingWorkspace);
            if (!(stored->flags[g_SessionHostPrimarySelection * 2] & 0x10))
            {
                if (scene->selection.position.current == 0) SetRow(scene->selection, 1);
                scene->selection.excluded[scene->selection.excludedCount++] = 0;
            }
            if (!(stored->flags[g_SessionHostPrimarySelection * 2 + 1] & 0x10))
            {
                if (scene->selection.position.current == 1) SetRow(scene->selection, 0);
                scene->selection.excluded[scene->selection.excludedCount++] = 1;
            }
        }
        {
            const AnimationVmId id = static_cast<SceneAnimationFileView *>(scene->menuFile)->CreateVmId(112, 0, 23, 0);
            Slot(scene, 112) = id.value;
        }
        int slot = baseSlot + g_SessionHostPrimarySelection;
        SignalSecondaryAnimationEvent(VmId(Slot(scene, slot)), 1);
        Slot(scene, slot) = 0;
        CreateTitleAnimationSlot(scene, baseSlot + g_SessionHostPrimarySelection);
        SignalAndExecuteAnimationEvent(VmId(Slot(scene, baseSlot + g_SessionHostPrimarySelection)), 3);
        SignalSecondaryAnimationEvent(VmId(Slot(scene, baseSlot + g_SessionHostPrimarySelection)),
            static_cast<short>(scene->selection.position.current + 17));
        SetConfigurationMenuState(menu, 1);
        ScoreRecordingWorkspaceView *workspace =
            static_cast<ScoreRecordingWorkspaceView *>(g_ReplayRecordingWorkspace);
        if (!workspace->records[g_SessionHostPrimarySelection * 2].difficultyCounts[g_SecondaryActorDifficulty])
        {
            AnimationVmId id = RelatedId(Slot(scene, baseSlot + g_SessionHostPrimarySelection), 168);
            ClearSecondaryAnimationFlagBit1(&id.value);
        }
        if (!workspace->records[g_SessionHostPrimarySelection * 2 + 1].difficultyCounts[g_SecondaryActorDifficulty])
        {
            AnimationVmId id = RelatedId(Slot(scene, baseSlot + g_SessionHostPrimarySelection), 169);
            ClearSecondaryAnimationFlagBit1(&id.value);
        }
        // The opening delay runs on the setup frame as well.
    }
    case 1:
        if (scene->time.current > 6)
            SetConfigurationMenuState(menu, 2);
        break;
    case 2:
        if (NavigateList(scene->selection))
        {
            QueueMenuSound(0, 10);
            SignalAndExecuteAnimationEvent(VmId(Slot(scene, baseSlot + g_SessionHostPrimarySelection)), 3);
            SignalSecondaryAnimationEvent(VmId(Slot(scene, baseSlot + g_SessionHostPrimarySelection)),
                static_cast<short>(scene->selection.position.current + 7));
        }
        if (g_InputState.pressed & 0x102)
        {
            SetConfigurationMenuState(menu, 4);
            QueueMenuSound(0, 9);
        }
        else if (g_InputState.pressed & 0x80001)
        {
            SetConfigurationMenuState(menu, 3);
            QueueMenuSound(0, 7);
            SignalSecondaryAnimationEvent(FindSecondaryAnimationByScript(
                &Slot(scene, baseSlot + g_SessionHostPrimarySelection),
                144 + g_SessionHostPrimarySelection * 4 + scene->selection.position.current), 6);
            if (!(g_StageResourceFlags & 0x10))
                QueueSessionMusicFade(1.0f);
        }
        break;
    case 3:
        if (scene->time.current == 10)
        {
            if (!(g_StageResourceFlags & 0x10))
            {
                ShowSessionTransitionOverlay(480.0f, 392.0f);
                CreateStageTransition(5, 32, 0, 0, 0, 64);
            }
            else
            {
                RememberShot(scene->selection);
                PushMenuSelection(&scene->selection);
                RetireTitleAnimationSlot(scene, 112);
                SetConfigurationMenuPage(menu, 8);
            }
        }
        if (scene->time.current >= 40)
        {
            RememberShot(scene->selection);
            PushMenuSelection(&scene->selection);
            if (!(g_StageResourceFlags & 0x10))
            {
                SetConfigurationMenuPage(menu, 2);
                SessionMainRuntimePrefixView *runtime =
                    reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime);
                if (g_SecondaryActorDifficulty < 4)
                {
                    runtime->mode = 7;
                    g_SessionHostAssetTable = g_SessionHostAssetTables[1];
                    g_StageVariant = g_NextStageVariant = 1;
                }
                else
                {
                    g_StageVariant = g_NextStageVariant = 7;
                    runtime->mode = 7;
                    g_SessionHostAssetTable = g_SessionHostAssetTables[7];
                }
            }
            else
            {
                RetireTitleAnimationSlot(scene, 112);
                SetConfigurationMenuPage(menu, 8);
            }
        }
        break;
    case 4:
        if (scene->time.current >= 6)
        {
            RememberShot(scene->selection);
            RetireTitleAnimationSlot(scene, baseSlot + g_SessionHostPrimarySelection);
            RetireTitleAnimationSlot(scene, 112);
            SetConfigurationMenuPage(menu, 6);
            PopMenuSelection(&scene->selection);
        }
        break;
    }
    return 1;
}
