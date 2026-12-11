#include "TitleDifficultyPage.hpp"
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
extern int g_TitleSavedCharacterIndex;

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
__forceinline unsigned int RelatedId(unsigned int &rootId, int script)
{
    SceneAnimationVmView *root = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch, AnimationVmId(rootId)));
    if (!root) rootId = 0;
    for (SceneVmNodeView *node = &root->drawNode; node; node = node->next)
        if (node->vm->scriptId == script)
            return node->vm->id;
    return 0;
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
        unsigned int id = RelatedId(rootId, 170 + rank);
        ClearSecondaryAnimationFlagBit1(&id);
    }
}
}

int __stdcall UpdateTitleState5(TitleSceneView *scene)
{
    int slot = 131 + (g_SecondaryActorDifficulty >= 4);
    MenuJoystickView *menu = reinterpret_cast<MenuJoystickView *>(scene);
    MenuSelectionView &selection = scene->selection;
    switch (menu->state)
    {
    case 0:
    {
        if (!scene->exitVmId)
            scene->exitVmId = CreateSceneAnimationVmId(g_AsciiScene->transitionFile, 20, 23, 0, 0).value;
        int rank = g_TitleMainDifficulty;
        selection.position.count = rank >= 4 ? 1 : 4;
        g_SecondaryActorDifficulty = rank;
        SignalSecondaryAnimationEvent(AnimationVmId(Slot(scene, slot)), 1);
        Slot(scene, slot) = 0;
        CreateTitleAnimationSlot(scene, slot);
        SignalAndExecuteAnimationEvent(AnimationVmId(Slot(scene, slot)), 3);
        SignalSecondaryAnimationEvent(AnimationVmId(Slot(scene, slot)),
            static_cast<short>(selection.position.current + 17));
        Slot(scene, 110) = CreateSceneAnimationVmId(scene->menuFile, 110, 23, 0, 0).value;
        SetConfigurationMenuState(menu, 1);
        ScoreRecordingWorkspaceView *workspace =
            static_cast<ScoreRecordingWorkspaceView *>(g_ReplayRecordingWorkspace);
        if (g_SecondaryActorDifficulty < 4)
        {
            HideIncompleteRank(Slot(scene, slot), workspace, 0);
            HideIncompleteRank(Slot(scene, slot), workspace, 1);
            HideIncompleteRank(Slot(scene, slot), workspace, 2);
            HideIncompleteRank(Slot(scene, slot), workspace, 3);
        }
        else
            HideIncompleteRank(Slot(scene, slot), workspace, 4);
        // Opening delay also runs on the setup frame.
    }
    case 1:
        if (scene->time.current > 6)
            SetConfigurationMenuState(menu, 2);
        break;
    case 2:
        if (g_SecondaryActorDifficulty < 4)
        {
            selection.position.previous = selection.position.current;
            if ((g_InputState.pressed & 0x10) || (g_InputState.repeat & 0x10))
                MoveMenuSelection(&selection, -1);
            if ((g_InputState.pressed & 0x20) || (g_InputState.repeat & 0x20))
                MoveMenuSelection(&selection, 1);
            if (selection.position.previous != selection.position.current)
            {
                QueueMenuSound(0, 10);
                ExecuteTitleAnimationSlotEvent3(slot, scene);
                SignalSecondaryAnimationEvent(AnimationVmId(Slot(scene, slot)),
                    static_cast<short>(selection.position.current + 7));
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
            SignalSecondaryAnimationEvent(AnimationVmId(rootId), 6);
            unsigned int id;
            if (g_SecondaryActorDifficulty < 4)
                id = FindSecondaryAnimationByScript(&rootId, 121 + selection.position.current).value;
            else
                id = RelatedId(rootId, 125);
            SignalSecondaryAnimationEvent(AnimationVmId(id), 2);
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
                g_SecondaryActorDifficulty = selection.position.current;
            g_TitleMainDifficulty = g_SecondaryActorDifficulty;
            PushMenuSelection(&selection);
            int character = g_TitleSavedCharacterIndex;
            selection.wrapEnabled = 1;
            selection.position.count = 3;
            SelectMenuItem(character, &selection.position);
            g_SessionHostPrimarySelection = character;
        }
        break;
    case 4:
        if (scene->time.current >= 6)
        {
            RetireTitleAnimationSlot(scene, 110);
            SignalSecondaryAnimationEvent(AnimationVmId(scene->exitVmId), 1);
            scene->exitVmId = 0;
            SetConfigurationMenuPage(menu, 1);
            g_SecondaryActorDifficulty = g_SecondaryActorDifficulty < 4 ?
                selection.position.current : reinterpret_cast<DifficultyPageFields *>(scene)->savedDifficulty;
            g_TitleMainDifficulty = g_SecondaryActorDifficulty;
            PopMenuSelection(&selection);
        }
        break;
    }
    return 1;
}
