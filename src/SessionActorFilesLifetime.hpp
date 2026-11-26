#pragma once
#include "SceneAnimationVm.hpp"
#include "SecondaryProgramExtension.hpp"

// Complete observed record stride and nontrivial members. Other ranges remain
// opaque; their original nominal types and behavior are not established.
struct SessionActorRecordTimerPartition
{
    SceneVmTimer time;
    unsigned char unknown014[0x20];
};
struct SessionActorFileRecordView
{
    unsigned char unknown000[8];
    SceneAnimationVmView vm;
    unsigned char unknown4bc[0x28];
    SceneVmTimer firstTime, secondTime;
    unsigned char unknown50c[0x26];
    unsigned short state532;
    unsigned char unknown534[0x1cc];
    SessionActorRecordTimerPartition timers[13];
    unsigned char unknown9a4[0x34];
    SceneVmTimer lastTime;
    unsigned char unknown9ec[0x0c];
    SessionActorFileRecordView();
    ~SessionActorFileRecordView();
};
struct SessionActorFilesStorageView
{
    unsigned int stateFlags, unknown004;
    ChainElement *updateChain, *drawChain;
    SessionActorFileRecordView *nextRecord;
    unsigned char unknown014[0x50];
    SessionActorFileRecordView records[2001];
    AnimationFileView *file;
    SessionActorFilesStorageView();
    ~SessionActorFilesStorageView();
};
typedef char SessionActorFilesLayout[(
    sizeof(SessionActorFileRecordView)==0x9f8 &&
    offsetof(SessionActorFileRecordView,vm)==8 &&
    offsetof(SessionActorFileRecordView,firstTime)==0x4e4 &&
    offsetof(SessionActorFileRecordView,secondTime)==0x4f8 &&
    offsetof(SessionActorFileRecordView,state532)==0x532 &&
    sizeof(SessionActorRecordTimerPartition)==0x34 &&
    offsetof(SessionActorFileRecordView,timers)==0x700 &&
    offsetof(SessionActorFileRecordView,lastTime)==0x9d8 &&
    offsetof(SessionActorFilesStorageView,records)==0x64 &&
    offsetof(SessionActorFilesStorageView,file)==offsetof(SecondaryHostFilesView,file) &&
    sizeof(SessionActorFilesStorageView)==0x4debe0) ? 1 : -1];

extern const char g_SessionActorAnimationFilename[], g_SessionActorAnimationError[];
int __fastcall SessionActorFilesUpdateCallback(void *);
int __fastcall SessionActorFilesDrawCallback(void *);
int __stdcall InitializeSessionActorFiles(SessionActorFilesStorageView *);
void __cdecl ResetSessionActorFiles();
SessionActorFilesStorageView *__cdecl CreateSessionActorFiles();
void __cdecl ReleaseSessionActorFiles();
