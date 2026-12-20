#include "TitleMainPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "TitleAnimationSlotCreation.hpp"
#include "TitleAnimationSlotEvents.hpp"
#include "SceneAnimationVm.hpp"
#include "AnimationVmRelatedScript.hpp"
#include "AnimationVmBindings.hpp"
#include "GameplaySceneLifetime.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "StageTween.hpp"
#include "SoundEffectEnqueue.hpp"

extern int g_SecondaryActorDifficulty;
int g_TitleMainDifficulty = 1;
int __cdecl HasStoredClearFlag10();

namespace
{
struct MainMenuFields
{
    unsigned char unknown000[0x14];
    void *file, *verticalFile;
    int page, previousPage, state;
    unsigned char unknown028[0x720 - 0x28];
    unsigned int verticalVmId;
    unsigned char unknown724[0x598c - 0x724];
    int savedDifficulty;
    unsigned char unknown5990[0x5c18 - 0x5990];
    unsigned int flags;
};
typedef char MainMenuLayout[(offsetof(MainMenuFields, verticalFile) == 0x18 &&
    offsetof(MainMenuFields, state) == 0x24 &&
    offsetof(MainMenuFields, verticalVmId) == 0x720 &&
    offsetof(MainMenuFields, savedDifficulty) == 0x598c &&
    offsetof(MainMenuFields, flags) == 0x5c18) ? 1 : -1];

__forceinline unsigned int &Slot(TitleSceneView *scene, int index)
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8)[index];
}

// Native main menu sometimes calls the general VM services and sometimes
// inlines the two registry-list searches and the related-script traversal.
__forceinline SceneAnimationVmView *LookupMenuVm(unsigned int id)
{
    if (!id) return 0;
    SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    SceneVmNodeView *node = registry->first;
    while (node && node->vm->id != id) node = node->next;
    if (!node)
    {
        node = registry->second;
        while (node && node->vm->id != id) node = node->next;
    }
    return node ? node->vm : 0;
}
__forceinline SceneAnimationVmView *LookupRelated(SceneAnimationVmView *root, int script)
{
    for (SceneVmNodeView *node = &root->drawNode; node; node = node->next)
        if (node->vm->scriptId == script || (script == -1 && node->vm != root))
            return node->vm;
    return 0;
}
__forceinline SceneAnimationVmView *FindMainRelated(TitleSceneView *scene, int script)
{
    unsigned int &id = Slot(scene, 0);
    SceneAnimationVmView *root = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch, AnimationVmId(id)));
    if (!root) id = 0;
    return FindRelatedAnimationVmByScript(root, script);
}
__forceinline SceneAnimationVmView *FindMainRelatedInline(TitleSceneView *scene, int script)
{
    unsigned int &id = Slot(scene, 0);
    SceneAnimationVmView *root = LookupMenuVm(id);
    if (!root) id = 0;
    return LookupRelated(root, script);
}
__forceinline SceneAnimationVmView *FindMainRelatedWithLookup(TitleSceneView *scene, int script)
{
    unsigned int &id = Slot(scene, 0);
    SceneAnimationVmView *root = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch, AnimationVmId(id)));
    if (!root) id = 0;
    return LookupRelated(root, script);
}
__forceinline void NotifyAndRun(SceneAnimationVmView *vm, short event)
{
    vm->Notify(event);
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm));
}
__forceinline bool ExtraLocked()
{
    struct ClearFlags { unsigned char unknown000[0x1e9d0], flags[6]; };
    ClearFlags *stored = reinterpret_cast<ClearFlags *>(g_ReplayRecordingWorkspace);
    return !(stored->flags[0] & 0x10) && !(stored->flags[1] & 0x10) &&
        !(stored->flags[2] & 0x10) && !(stored->flags[3] & 0x10) &&
        !(stored->flags[4] & 0x10) && !(stored->flags[5] & 0x10);
}
__forceinline void RetireMainSideAnimations(TitleSceneView *scene, MainMenuFields *fields)
{
    SignalSecondaryAnimationEvent(AnimationVmId(Slot(scene, 106)), 1);
    Slot(scene, 106) = 0;
    SignalSecondaryAnimationEvent(AnimationVmId(Slot(scene, 107)), 1);
    Slot(scene, 107) = 0;
    SignalSecondaryAnimationEvent(AnimationVmId(fields->verticalVmId), 1);
}
}

int __stdcall UpdateTitleState1(TitleSceneView *scene)
{
    MainMenuFields *fields = reinterpret_cast<MainMenuFields *>(scene);
    MenuJoystickView *menu = reinterpret_cast<MenuJoystickView *>(scene);
    switch (fields->state)
    {
    case 0:
        scene->selection.position.count = 8;
        if (!HasStoredClearFlag10())
            scene->selection.excluded[scene->selection.excludedCount++] = 1;
        if (g_StageResourceFlags & 0x10)
        {
            // Publish the restored choice before consuming the practice flag.
            int count = scene->selection.position.count;
            volatile int &choice = scene->selection.position.current;
            if (!count) choice = 2;
            else if (count > 2) choice = 2;
            else choice = count - 1;
            static_cast<volatile unsigned int &>(g_StageResourceFlags) &= ~0x10u;
        }
        SetConfigurationMenuState(menu, 1);
        if (fields->flags & 2)
        {
            CreateTitleAnimationSlot(scene, 99);
            CreateTitleAnimationSlot(scene, 106);
            fields->flags &= ~2u;
        }
        else
        {
            if (!FindAnimationVmById(g_RenderBatch, AnimationVmId(Slot(scene, 99))))
            {
                CreateTitleAnimationSlot(scene, 99);
                SignalAndExecuteAnimationEvent(AnimationVmId(Slot(scene, 99)), 2);
            }
            if (fields->previousPage != 3)
                SignalAndExecuteAnimationEvent(AnimationVmId(Slot(scene, 99)), 2);
            RenderBatchView *renderer = g_RenderBatch;
            if (!FindAnimationVmById(renderer, AnimationVmId(Slot(scene, 106))) &&
                !FindAnimationVmById(renderer, AnimationVmId(Slot(scene, 107))))
                CreateTitleAnimationSlot(scene, 107);
            SetStageTimer(&scene->time, 180);
        }
        // The opening state is also processed on the initialization frame.
    case 1:
        if (scene->time.current == 180)
        {
            AnimationVmId rootId = static_cast<SceneAnimationFileView *>(fields->file)->CreateVmId(0, 0, 23, 0);
            Slot(scene, 0) = rootId.value;
            if (!FindAnimationVmById(g_RenderBatch, AnimationVmId(fields->verticalVmId)))
            {
                fields->verticalVmId = 0;
                AnimationVmId verticalId = static_cast<SceneAnimationFileView *>(fields->verticalFile)->CreateVmId(0, 0, 23, 0);
                fields->verticalVmId = verticalId.value;
            }
            int item = 0;
            for (; item < scene->selection.position.current; ++item)
            {
                NotifyAndRun(FindMainRelated(scene, item + 3), 30);
                NotifyAndRun(FindMainRelated(scene, item + 11), 30);
            }
            if (item + 1 < 8)
            {
                int script = item + 12;
                do
                {
                    NotifyAndRun(FindMainRelatedInline(scene, script - 8), 31);
                    NotifyAndRun(FindMainRelatedInline(scene, script), 31);
                    ++script;
                } while (script < 19);
            }
            if (ExtraLocked())
            {
                FindMainRelatedWithLookup(scene, 4)->Notify(29);
                FindMainRelatedWithLookup(scene, 12)->Notify(29);
            }
        }
        if (scene->time.current > 190)
        {
            fields->state = 2;
            scene->time.SetFrame(-1);
            SignalAndExecuteAnimationEvent(AnimationVmId(Slot(scene, 0)), 3);
            SignalSecondaryAnimationEvent(AnimationVmId(Slot(scene, 0)),
                static_cast<short>(scene->selection.position.current + 17));
            int item = 0;
            for (; item < scene->selection.position.current; ++item)
            {
                NotifyAndRun(FindMainRelatedInline(scene, item + 3), 30);
                NotifyAndRun(FindMainRelatedInline(scene, item + 11), 30);
            }
            if (item + 1 < 8)
            {
                int script = item + 12;
                do
                {
                    NotifyAndRun(FindMainRelatedInline(scene, script - 8), 31);
                    NotifyAndRun(FindMainRelatedInline(scene, script), 31);
                    ++script;
                } while (script < 19);
            }
            if (ExtraLocked())
            {
                FindMainRelatedInline(scene, 4)->Notify(29);
                FindMainRelatedInline(scene, 12)->Notify(29);
            }
        }
        break;
    case 2:
    {
        int sound;
        scene->selection.position.previous = scene->selection.position.current;
        // Sample upward repeat separately from the later downward input.
        if ((g_InputState.pressed & 0x10) ||
            (static_cast<const volatile unsigned int &>(g_InputState.repeat) & 0x10))
            MoveMenuSelection(&scene->selection, -1);
        if ((g_InputState.pressed & 0x20) || (g_InputState.repeat & 0x20))
            MoveMenuSelection(&scene->selection, 1);
        if (scene->selection.position.previous != scene->selection.position.current)
        {
            QueueMenuSound(0, 10);
            SignalAndExecuteAnimationEvent(AnimationVmId(Slot(scene, 0)), 3);
            SignalSecondaryAnimationEvent(AnimationVmId(Slot(scene, 0)),
                static_cast<short>(scene->selection.position.current + 7));
            int item = 0;
            for (; item < scene->selection.position.current; ++item)
            {
                SignalAndExecuteTitleSlotRelatedAnimation(scene, 0, item + 3, 30);
                SignalAndExecuteTitleSlotRelatedAnimation(scene, 0, item + 11, 30);
            }
            if (item + 1 < 8)
            {
                int script = item + 12;
                do
                {
                    NotifyAndRun(FindMainRelatedWithLookup(scene, script - 8), 31);
                    NotifyAndRun(FindMainRelatedWithLookup(scene, script), 31);
                    ++script;
                } while (script < 19);
            }
            if (ExtraLocked())
            {
                SignalTitleRootRelatedAnimation(scene, 4);
                SignalTitleRootRelatedAnimation(scene, 12);
            }
        }
        if (g_InputState.pressed & 0x102)
        {
            if (scene->selection.position.current == 7)
            {
                goto ExitMain;
            }
            QueueMenuSound(0, 9);
            // Cancel publishes the Exit row without the normal lower clamp.
            const int count = scene->selection.position.count;
            volatile int &choice = scene->selection.position.current;
            if (count)
            {
                if (count <= 7) choice = static_cast<int>(static_cast<unsigned int>(count) - 1);
                else choice = 7;
            }
            else choice = 7;
            SignalAndExecuteAnimationEvent(AnimationVmId(Slot(scene, 0)), 3);
            SignalSecondaryAnimationEvent(AnimationVmId(Slot(scene, 0)),
                static_cast<short>(scene->selection.position.current + 7));
            int item = 0;
            for (; item < scene->selection.position.current; ++item)
            {
                NotifyAndRun(FindMainRelatedWithLookup(scene, item + 3), 30);
                NotifyAndRun(FindMainRelatedWithLookup(scene, item + 11), 30);
            }
            if (item + 1 < 8)
            {
                int script = item + 12;
                do
                {
                    NotifyAndRun(FindMainRelatedInline(scene, script - 8), 31);
                    NotifyAndRun(FindMainRelatedInline(scene, script), 31);
                    ++script;
                } while (script < 19);
            }
            if (ExtraLocked())
            {
                FindMainRelatedInline(scene, 4)->Notify(29);
                FindMainRelatedInline(scene, 12)->Notify(29);
            }
        }
        if (g_InputState.pressed & 0x80001)
        {
            SignalSecondaryAnimationEvent(AnimationVmId(Slot(scene, 0)), 6);
            switch (scene->selection.position.current)
            {
            case 0: case 1: case 2: case 3: case 4:
                QueueMenuSound(0, 7);
                RetireMainSideAnimations(scene, fields);
                SetConfigurationMenuState(menu, 4);
                return 1;
            case 5:
                QueueMenuSound(0, 7);
                RetireMainSideAnimations(scene, fields);
                SetConfigurationMenuState(menu, 4);
                QueueMenuSound(0, 7);
                return 1;
            case 6:
                sound = 7;
                break;
            case 7:
            ExitMain:
                sound = 9;
                break;
            default:
                return 1;
            }
            QueueMenuSound(0, sound);
            SetConfigurationMenuState(menu, 4);
            return 1;
        }
        break;
    }
    case 3:
        break;
    case 4:
        if (scene->time.current < 20) break;
        switch (scene->selection.position.current)
        {
        case 0:
            g_StageResourceFlags &= ~0x10u;
            goto StartNormal;
        case 1:
        {
            g_StageResourceFlags &= ~0x10u;
            SignalAndExecuteAnimationEvent(AnimationVmId(Slot(scene, 99)), 3);
            SetConfigurationMenuPage(menu, 5);
            PushMenuSelection(&scene->selection);
            // Save the actor difficulty before publishing the Extra settings.
            static_cast<volatile int &>(fields->savedDifficulty) = g_SecondaryActorDifficulty;
            static_cast<volatile int &>(g_TitleMainDifficulty) = 4;
            static_cast<volatile int &>(g_SecondaryActorDifficulty) = 4;
            const int count = scene->selection.position.count;
            if (!count)
            {
                static_cast<volatile int &>(scene->selection.position.current) = 0;
                return 1;
            }
            if (count < 0)
            {
                static_cast<volatile int &>(scene->selection.position.current) =
                    static_cast<int>(static_cast<unsigned int>(count) - 1);
                return 1;
            }
            static_cast<volatile int &>(scene->selection.position.current) = 0;
            return 1;
        }
        case 2:
            g_StageResourceFlags |= 0x10;
        StartNormal:
            SignalAndExecuteAnimationEvent(AnimationVmId(Slot(scene, 99)), 3);
            SetConfigurationMenuPage(menu, 5);
            PushMenuSelection(&scene->selection);
            {
                int difficulty = g_TitleMainDifficulty;
                if (difficulty >= 4)
                {
                    difficulty = 1;
                    g_TitleMainDifficulty = difficulty;
                    // Publish the clamp before updating the selection.
                    static_cast<volatile int &>(g_SecondaryActorDifficulty) = difficulty;
                }
                SelectMenuItem(difficulty, &scene->selection.position);
                g_SecondaryActorDifficulty = difficulty;
            }
            break;
        case 3:
            SignalAndExecuteAnimationEvent(AnimationVmId(Slot(scene, 99)), 3);
            SetConfigurationMenuPage(menu, 11);
            PushMenuSelection(&scene->selection);
            break;
        case 4:
            SignalAndExecuteAnimationEvent(AnimationVmId(Slot(scene, 99)), 3);
            SetConfigurationMenuPage(menu, 10);
            PushMenuSelection(&scene->selection);
            break;
        case 5:
            SignalAndExecuteAnimationEvent(AnimationVmId(Slot(scene, 99)), 3);
            SetConfigurationMenuPage(menu, 13);
            PushMenuSelection(&scene->selection);
            break;
        case 6:
            SetConfigurationMenuPage(menu, 3);
            PushMenuSelection(&scene->selection);
            break;
        case 7:
            SetConfigurationMenuPage(menu, 2);
            break;
        }
        break;
    }
    return 1;
}
