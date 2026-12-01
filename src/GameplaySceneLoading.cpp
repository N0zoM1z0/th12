#include "GameplaySceneLoading.hpp"
#include "AsciiSceneLifetime.hpp"
#include "MainRuntime.hpp"
#include "MusicStream.hpp"
#include "ResourceFile.hpp"
#include "FileSystem.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "ErrorLog.hpp"
#include <new>
#include <string.h>

extern const char g_GameplaySignAnimationFilename[], g_GameplayAsciiLoadError[];
extern const char g_GameplayTextAnimationFilename[], g_GameplayMusicMetadataFilename[];
extern const char g_GameplayMusicLoadError[];
int __cdecl LoadGameplayDocuments();
int __stdcall ResetSoundManagerEffects(SoundManagerQueueView *);
int __stdcall InitializeFileMusicStream(SoundManagerQueueView *);

unsigned __stdcall GameplaySceneLoadThread()
{
    GameplaySceneView *scene = g_GameplayScene;
    {
        GameplaySceneLoadFieldsView *load = reinterpret_cast<GameplaySceneLoadFieldsView *>(scene);
        load->signFile = AcquireAnimationDocument(1, g_GameplaySignAnimationFilename);
        if (!load->signFile)
            goto failed;
        scene->drawChain->flags |= 2;
        load->signStage = 1;

        AsciiSceneView *ascii = new AsciiSceneView;
        if (ascii->Initialize())
        {
            delete ascii;
            ascii = 0;
        }
        if (!ascii)
        {
            AppendLog(&g_RuntimeLog.buffer, g_GameplayAsciiLoadError);
            goto failed;
        }

        load->textStage = 1;
        GameplayLoaderRuntimeView *runtime = reinterpret_cast<GameplayLoaderRuntimeView *>(&g_MainRuntime);
        runtime->textFile = AcquireAnimationDocument(0, g_GameplayTextAnimationFilename);
    }
    if (!reinterpret_cast<GameplayLoaderRuntimeView *>(&g_MainRuntime)->textFile)
    {
failed:
        reinterpret_cast<GameplayLoaderRuntimeView *>(&g_MainRuntime)->mode = 3;
        scene->updateChain->flags |= 2;
        return 0;
    }

    SoundManagerQueueView *manager = &g_SoundManagerQueue;
    manager->records = reinterpret_cast<SoundTrackRecord *>(
        LoadResourceFile(g_GameplayMusicMetadataFilename, 0, 0));
    if (!manager->records)
        AppendLog(&g_RuntimeLog.buffer, g_GameplayMusicLoadError);
    ResetSoundManagerEffects(manager);
    if (FileExists(g_MusicArchiveFilename))
    {
        if (!(reinterpret_cast<GameplayLoaderRuntimeView *>(&g_MainRuntime)->settings & 0x10))
            InitializeFileMusicStream(manager);
        else
            memcpy(manager->archiveFilename, g_MusicArchiveFilename, sizeof("thbgm.dat"));
    }
    LoadGameplayDocuments();
    scene->updateChain->flags |= 2;
    CreateScoreRecordingWorkspace();
    return 0;
}
