#include "TitleDifficultyPage.hpp"
#include "TitleMenuState.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "TitleAnimationSlotCreation.hpp"
#include "TitleAnimationSlotControl.hpp"
#include "AsciiSceneLifetime.hpp"
#include "AnimationVmFlagBit.hpp"
#include "AnimationVmScriptLookup.hpp"
#include "SceneAnimationFactory.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "SessionHostState.hpp"
#include "SoundEffectEnqueue.hpp"

extern int g_SecondaryActorDifficulty, g_TitleMainDifficulty;

namespace
{
struct DifficultyPageFields
{
    unsigned char unknown000[0x598c];
    int savedDifficulty;
};
__forceinline unsigned int &Slot(TitleSceneView *scene, int index)
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8)[index];
}
// The animation services take the stored word by reference as an id.
__forceinline const AnimationVmId &VmId(const unsigned int &value)
{
    return reinterpret_cast<const AnimationVmId &>(value);
}
__forceinline AnimationVmId RelatedId(unsigned int &rootId, int script)
{
    SceneAnimationVmView *root = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch, VmId(rootId)));
    if (!root) rootId = 0;
    for (SceneVmNodeView *node = &root->drawNode; node; node = node->next)
        if (node->vm->scriptId == script)
            return reinterpret_cast<const AnimationVmId &>(node->vm->id);
    return AnimationVmId(0);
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
__forceinline AnimationVmId ConfirmedRankId(unsigned int &rootId, int row)
{
    if (g_SecondaryActorDifficulty < 4)
        return FindSecondaryAnimationByScript(&rootId, 121 + row);
    return RelatedId(rootId, 125);
}
__forceinline bool AllShotsCleared(ScoreRecordingWorkspaceView *workspace, int rank)
{
    return workspace->records[0].difficultyCounts[rank] &&
        workspace->records[1].difficultyCounts[rank] &&
        workspace->records[2].difficultyCounts[rank] &&
        workspace->records[3].difficultyCounts[rank] &&
        workspace->records[4].difficultyCounts[rank] &&
        workspace->records[5].difficultyCounts[rank];
}
__forceinline void HideIncompleteRank(unsigned int &rootId,
    ScoreRecordingWorkspaceView *workspace, int rank)
{
    if (!AllShotsCleared(workspace, rank))
    {
        AnimationVmId id = RelatedId(rootId, 170 + rank);
        ClearSecondaryAnimationFlagBit1(&id.value);
    }
}
}

int __stdcall UpdateTitleState5(TitleSceneView *scene)
{
    int slot = 131 + (g_SecondaryActorDifficulty >= 4);
    MenuJoystickView *menu = reinterpret_cast<MenuJoystickView *>(scene);
    switch (menu->state)
    {
    case 0:
    {
        if (!scene->exitVmId)
        {
            const AnimationVmId id = static_cast<SceneAnimationFileView *>(g_AsciiScene->transitionFile)->CreateVmId(20, 0, 23, 0);
            scene->exitVmId = id.value;
        }
        const int rank = g_TitleMainDifficulty;
        scene->selection.position.count = rank < 4 ? 4 : 1;
        g_SecondaryActorDifficulty = rank;
        SignalSecondaryAnimationEvent(VmId(Slot(scene, slot)), 1);
        Slot(scene, slot) = 0;
        CreateTitleAnimationSlot(scene, slot);
        SignalAndExecuteAnimationEvent(VmId(Slot(scene, slot)), 3);
        SignalSecondaryAnimationEvent(VmId(Slot(scene, slot)),
            static_cast<short>(scene->selection.position.current + 17));
        {
            const AnimationVmId id = static_cast<SceneAnimationFileView *>(scene->menuFile)->CreateVmId(110, 0, 23, 0);
            Slot(scene, 110) = id.value;
        }
        SetConfigurationMenuState(menu, 1);
        if (g_SecondaryActorDifficulty < 4)
        {
            ScoreRecordingWorkspaceView *workspace =
                static_cast<ScoreRecordingWorkspaceView *>(g_ReplayRecordingWorkspace);
            HideIncompleteRank(Slot(scene, slot), workspace, 0);
            HideIncompleteRank(Slot(scene, slot), workspace, 1);
            HideIncompleteRank(Slot(scene, slot), workspace, 2);
            HideIncompleteRank(Slot(scene, slot), workspace, 3);
        }
        else
        {
            ScoreRecordingWorkspaceView *workspace =
                static_cast<ScoreRecordingWorkspaceView *>(g_ReplayRecordingWorkspace);
            HideIncompleteRank(Slot(scene, slot), workspace, 4);
        }
        // Opening delay also runs on the setup frame.
    }
    case 1:
        if (scene->time.current > 6)
            SetConfigurationMenuState(menu, 2);
        break;
    case 2:
        if (g_SecondaryActorDifficulty < 4)
        {
            if (NavigateList(scene->selection))
            {
                QueueMenuSound(0, 10);
                ExecuteTitleAnimationSlotEvent3(slot, scene);
                SignalSecondaryAnimationEvent(VmId(Slot(scene, slot)),
                    static_cast<short>(scene->selection.position.current + 7));
            }
        }
        if (g_InputState.pressed & 0x102)
        {
            SetConfigurationMenuState(menu, 4);
            QueueMenuSound(0, 9);
            RetireTitleAnimationSlot(scene, slot);
        }
        else if (g_InputState.pressed & 0x80001)
        {
            unsigned int &rootId = Slot(scene, slot);
            SignalSecondaryAnimationEvent(VmId(rootId), 6);
            SignalSecondaryAnimationEvent(
                ConfirmedRankId(rootId, scene->selection.position.current), 2);
            SetConfigurationMenuState(menu, 3);
            QueueMenuSound(0, 7);
        }
        break;
    case 3:
        if (scene->time.current >= 14)
        {
            RetireTitleAnimationSlot(scene, 110);
            SetConfigurationMenuPage(menu, 6);
            if (g_SecondaryActorDifficulty < 4)
                g_SecondaryActorDifficulty = scene->selection.position.current;
            g_TitleMainDifficulty = g_SecondaryActorDifficulty;
            PushMenuSelection(&scene->selection);
            int character = g_TitleSavedCharacterIndex;
            scene->selection.wrapEnabled = 1;
            scene->selection.position.count = 3;
            scene->selection.position.SelectMenuItem(character);
            g_SessionHostPrimarySelection = character;
        }
        break;
    case 4:
        if (scene->time.current >= 6)
        {
            RetireTitleAnimationSlot(scene, 110);
            SignalSecondaryAnimationEvent(VmId(scene->exitVmId), 1);
            scene->exitVmId = 0;
            SetConfigurationMenuPage(menu, 1);
            g_SecondaryActorDifficulty = g_SecondaryActorDifficulty < 4 ?
                scene->selection.position.current : reinterpret_cast<DifficultyPageFields *>(scene)->savedDifficulty;
            g_TitleMainDifficulty = g_SecondaryActorDifficulty;
            PopMenuSelection(&scene->selection);
        }
        break;
    }
    return 1;
}
