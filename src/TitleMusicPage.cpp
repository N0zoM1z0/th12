// The owner compares and converts under the fast x87 model (fiadd operands).
#pragma float_control(precise, off)
#include "TitleMusicPage.hpp"
#include "TitleMusicData.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "TitleAnimationSlotCreation.hpp"
#include "TitleAnimationSlotControl.hpp"
#include "TitleMusicCommentLines.hpp"
#include "AsciiSceneLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneAnimationVm.hpp"
#include "AnimationVmDirectEvent.hpp"
#include "AnimationVmPositionTweenSetup.hpp"
#include "ResourceFile.hpp"
#include "GameplaySceneLifetime.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "MainRuntime.hpp"
#include "MusicWaveRequest.hpp"
#include "SoundQueue.hpp"
#include "SoundEffectEnqueue.hpp"
#include <math.h>

extern const char g_TitleMusicWaveFilename[];
int __stdcall PlaySessionMusic(int track, int index);

namespace
{
struct MusicRoomFields
{
    unsigned char unknown000[0x6b0];
    unsigned int trackIds[20];
    unsigned int commentIds[8];
    unsigned int unknown720;
    int trackCount, commentLine, commentTrack, lockedPreview;
    char filenames[32][64];
    char titles[32][66];
    char comments[32][8][66];
    int firstVisible;
};
struct MusicRoomStoredFields
{
    unsigned char unknown000[0x1e9da];
    unsigned char heard[32];
};
struct MusicRoomRuntimeFields
{
    unsigned char unknown000[0x588];
    void *textFile;
};
typedef char MusicRoomLayout[(offsetof(MusicRoomFields, trackIds) == 0x6b0 &&
    offsetof(MusicRoomFields, commentIds) == 0x700 &&
    offsetof(MusicRoomFields, trackCount) == 0x724 &&
    offsetof(MusicRoomFields, filenames) == 0x734 &&
    offsetof(MusicRoomFields, titles) == 0xf34 &&
    offsetof(MusicRoomFields, comments) == 0x1774 &&
    offsetof(MusicRoomFields, firstVisible) == 0x5974 &&
    offsetof(MusicRoomRuntimeFields, textFile) == 0x588) ? 1 : -1];

__forceinline unsigned char *HeardTracks()
{
    return reinterpret_cast<MusicRoomStoredFields *>(g_ReplayRecordingWorkspace)->heard;
}
__forceinline int ClampRow(int value, int count)
{
    if (value >= count) return count - 1;
    const int nonnegativeMask = value < 0 ? 0 : -1;
    return value & nonnegativeMask;
}
__forceinline void ResetSelection(MenuSelectionView &selection)
{
    const int count = selection.position.count;
    if (count) selection.position.current = ClampRow(0, count);
    else selection.position.current = 0;
}
__forceinline SceneAnimationVmView *TrackVm(unsigned int &id)
{
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch, reinterpret_cast<const AnimationVmId &>(id)));
    if (!vm) id = 0;
    return vm;
}
__forceinline void SetTrackVisible(SceneAnimationVmView *vm, int track, int first)
{
    if (track < first || track >= first + 10)
        vm->flags.value &= ~2u;
    else
        vm->flags.value |= 2;
}
__forceinline void TweenTrack(SceneAnimationVmView *vm, const CameraVector &position)
{
    ConfigureAnimationPositionTween(reinterpret_cast<AnimationVmExecutionView *>(vm),
        4, 0, &position, &vm->position);
}
__forceinline void StepComment(TitleSceneView *scene, MusicRoomFields *room)
{
    if (scene->time.current % 2 == 0 && room->commentLine < 8)
    {
        SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(
            ClearMissingAnimationId(&room->commentIds[room->commentLine]));
        if (!HeardTracks()[room->commentTrack] && room->lockedPreview)
            vm->FormatPositionedText(0, 0x8080ff, 0, 0, 0,
                g_TitleMusicLockedComments[room->commentLine]);
        else
            vm->FormatPositionedText(0, 0xffffff, 0, 0, 0,
                room->comments[room->commentTrack][room->commentLine]);
        NotifyAnimationVmDirectEvent(reinterpret_cast<AnimationEventVmView *>(vm), 2);
        ++room->commentLine;
    }
}
}

int __stdcall UpdateTitleState13(TitleSceneView *scene)
{
    MenuJoystickView *menu = reinterpret_cast<MenuJoystickView *>(scene);
    MusicRoomFields *room = reinterpret_cast<MusicRoomFields *>(scene);
    MenuSelectionView &selection = scene->selection;
    SessionMainRuntimePrefixView *runtime =
        reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime);

    switch (menu->state)
    {
    case 0:
        if (scene->time.current == 1)
        {
            scene->selection.position.count = 6;
            ResetSelection(selection);
            if (!scene->exitVmId)
            {
                const AnimationVmId id = static_cast<SceneAnimationFileView *>(
                    g_AsciiScene->transitionFile)->CreateVmId(20, 0, 23, 0);
                scene->exitVmId = id.value;
            }
            CreateTitleAnimationSlot(scene, 115);
            unsigned int size;
            char *cursor = reinterpret_cast<char *>(LoadResourceFile(
                g_TitleMusicCommentFilename, &size, 0));
            scene->pendingStorage = cursor;
            int tracks = 0;
            if (!cursor) goto CloseMusicRoom;
            int remaining = static_cast<int>(size);
            while (remaining > 0)
            {
                if (*cursor == '@')
                {
                    cursor = ReadTitleMusicCommentLine(cursor + 1, &remaining, room->filenames[tracks]);
                    cursor = ReadTitleMusicCommentLine(cursor, &remaining, room->titles[tracks]);
                    for (int line = 0; line < 8; ++line)
                        cursor = ReadTitleMusicCommentLine(cursor, &remaining, room->comments[tracks][line]);
                    ++tracks;
                }
                else
                    cursor = SkipTitleMusicCommentLine(cursor, &remaining);
            }
            scene->selection.position.count = tracks;
            ResetSelection(selection);
            room->firstVisible = 0;
            room->trackCount = tracks;
            for (int line = 0; line < 8; ++line)
            {
                const AnimationVmId id = static_cast<SceneAnimationFileView *>(
                    reinterpret_cast<MusicRoomRuntimeFields *>(&g_MainRuntime)->textFile)
                    ->CreateVmId(41 + line, 0, 23, 0);
                room->commentIds[line] = id.value;
            }
            room->commentLine = 0;
            room->commentTrack = 0;
            room->lockedPreview = 0;
        }
        if (scene->time.current < 10)
        {
            const double top = 96.0 - room->firstVisible * 20.0;
            CameraVector position = {64.0f,
                static_cast<float>(top + (scene->time.current * 40 - 40)), 0.0f};
            for (int track = scene->time.current * 2 - 2; track < scene->time.current * 2; ++track)
            {
                if (track >= room->trackCount) break;
                const AnimationVmId id = static_cast<SceneAnimationFileView *>(scene->menuFile)
                    ->CreateVmId(211 + track, 0, 23, 0);
                room->trackIds[track] = id.value;
                SceneAnimationVmView *vm = TrackVm(room->trackIds[track]);
                if (HeardTracks()[track])
                    vm->FormatPositionedText(0, 0xffffff, 0, 0, 0, room->titles[track]);
                else
                    vm->FormatPositionedText(0, 0xffffff, 0, 0, 0, g_TitleMusicLockedTrackFormat, track + 1);
                SetTrackVisible(vm, track, room->firstVisible);
                if (track == selection.position.current) position.x -= 4.0;
                TweenTrack(vm, position);
                if (track == selection.position.current) position.x += 4.0;
                position.y += 20.0;
                vm->Notify(static_cast<short>(track == selection.position.current ? 2 : 3));
            }
        }
        if (scene->time.current >= 10)
        {
            menu->state = 1;
            scene->time.SetFrame(-1);
            return 0;
        }
        break;
    case 1:
        StepComment(scene, room);
        if (scene->time.current > 4)
            SetConfigurationMenuState(menu, 2);
        break;
    case 2:
        StepComment(scene, room);
        selection.position.previous = selection.position.current;
        if ((g_InputState.pressed & 0x10) || (g_InputState.repeat & 0x10))
            MoveMenuSelection(&scene->selection, -1);
        if ((g_InputState.pressed & 0x20) || (g_InputState.repeat & 0x20))
            MoveMenuSelection(&scene->selection, 1);
        if (selection.position.previous != selection.position.current)
        {
            QueueMenuSound(0, 10);
            if (selection.position.current < room->firstVisible)
                room->firstVisible = selection.position.current;
            else if (selection.position.current >= room->firstVisible + 10)
                room->firstVisible = selection.position.current - 9;
            CameraVector position = {64.0f,
                static_cast<float>(96.0 - room->firstVisible * 20.0), 0.0f};
            for (int track = 0; track < room->trackCount; ++track)
            {
                SceneAnimationVmView *vm = TrackVm(room->trackIds[track]);
                SetTrackVisible(vm, track, room->firstVisible);
                if (track == selection.position.current) position.x -= 4.0;
                float distance = static_cast<float>(fabs(vm->position.y - position.y));
                if (!(distance < 40.0f))
                    vm->position = position;
                else
                    TweenTrack(vm, position);
                if (track == selection.position.current) position.x += 4.0;
                position.y += 20.0;
                vm->Notify(static_cast<short>(track == selection.position.current ? 2 : 3));
            }
            if (room->commentLine >= 8)
                room->lockedPreview = 0;
        }
        if (g_InputState.pressed & 0x80001)
        {
            for (int line = 0; line < 8; ++line)
                SignalSecondaryAnimationEvent(reinterpret_cast<const AnimationVmId &>(room->commentIds[line]), 3);
            room->commentTrack = selection.position.current;
            room->commentLine = 0;
            scene->time.SetFrame(-1);
            if (!HeardTracks()[room->commentTrack] && !room->lockedPreview)
            {
                if (runtime->settings & 0x10)
                {
                    EnqueueSoundCommand(&g_SoundManagerQueue, 4, 0, "dummy");
                    room->lockedPreview = 1;
                    return 0;
                }
                EnqueueSoundCommand(&g_SoundManagerQueue, 3, 0, "dummy");
                room->lockedPreview = 1;
                return 0;
            }
            QueueMusicWaveRequest(0, room->filenames[selection.position.current]);
            if (runtime->settings & 0x10)
                EnqueueSoundCommand(&g_SoundManagerQueue, 4, 0, "dummy");
            EnqueueSoundCommand(&g_SoundManagerQueue, 2, 0, "dummy");
            // The native music room marks entry zero, not the selected track.
            HeardTracks()[0] = 1;
            room->lockedPreview = 0;
            return 0;
        }
        if (g_InputState.pressed & 0x102)
        {
        CloseMusicRoom:
            if (scene->pendingStorage)
                free(scene->pendingStorage);
            scene->pendingStorage = 0;
            PopMenuSelection(&selection);
            for (int track = 0; track < room->trackCount; ++track)
                SignalSecondaryAnimationEvent(reinterpret_cast<const AnimationVmId &>(room->trackIds[track]), 1);
            for (int line = 0; line < 8; ++line)
                SignalSecondaryAnimationEvent(reinterpret_cast<const AnimationVmId &>(room->commentIds[line]), 1);
            QueueMenuSound(0, 9);
            menu->state = 3;
            scene->time.SetFrame(-1);
            return 0;
        }
        break;
    case 3:
        if (scene->time.current >= 10)
        {
            RetireTitleAnimationSlot(scene, 115);
            SignalSecondaryAnimationEvent(reinterpret_cast<const AnimationVmId &>(scene->exitVmId), 1);
            scene->exitVmId = 0;
            SetConfigurationMenuPage(menu, 1);
            QueueMusicWaveRequest(0, g_TitleMusicWaveFilename);
            PlaySessionMusic(0, 0);
            PopMenuSelection(&selection);
        }
        break;
    }
    return 0;
}
