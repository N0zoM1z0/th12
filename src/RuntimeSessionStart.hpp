#pragma once
#include "RuntimeSessionWorker.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "RuntimeSessionUpdate.hpp"
#include "AnimationVmEvents.hpp"
#include "SceneAnimationVm.hpp"
#include "SessionValueQueue.hpp"

struct RuntimeSessionStartView
{
    unsigned int stateFlags,assetWord;
    ChainElement *updateChain,*drawChain;
    StageTimerView time;
    unsigned int snapshot[15];
    unsigned int flags;
    unsigned char unknown064[0x10];
    int mode;
};
struct RuntimeSessionStartMainView
{
    unsigned char unknown000[0x1bc];
    AnimationEventVmView *animation;
    unsigned char unknown1c0[8];
    unsigned int snapshot[15];
    unsigned char unknown204[0x360];
    unsigned int newSession;
};
struct RuntimeSessionStartSettingsView
{
    int highScore,score,power;
    SessionValueQueueView values;
    unsigned char unknown028[0x10];
    int value38;
    SceneVmTimer time;
    unsigned char unknown050[8];
    int lives,lifeFragments,bombs,bombFragments;
    unsigned char unknown068[0x10];
    int value78;
    unsigned int transition7c,transition80;
    int continueCount,highScoreContinueCount,adjustment,powerLimit,step,extendIndex,value9c;
    unsigned char unknown0a0[0x0c];
    int livesSetting,valueb0,valueb4;

    // Independent scalar settings operations.
    void AdjustmentValue(int value);
    void LivesValue(int value);
    void LifeFragmentsValue(int value);
    void BombFragmentsValue(int value);
    void ScoreValue(int value);
    void Value9cValue(int value);
    void ContinueCountValue(int value);

};
#pragma pack(push,4)
struct RuntimeSessionStartPauseView
{
    unsigned char unknown000[0x24];
    double elapsed,limit;
};
#pragma pack(pop)
typedef char RuntimeSessionStartLayout[(
    sizeof(RuntimeSessionStartView)==sizeof(SecondaryDialogueSessionView) &&
    offsetof(RuntimeSessionStartView,snapshot)==0x24 &&
    offsetof(RuntimeSessionStartView,flags)==0x60 &&
    offsetof(RuntimeSessionStartView,mode)==0x74 &&
    offsetof(RuntimeSessionStartMainView,animation)==0x1bc &&
    offsetof(RuntimeSessionStartMainView,snapshot)==0x1c8 &&
    offsetof(RuntimeSessionStartMainView,newSession)==0x564 &&
    offsetof(RuntimeSessionStartSettingsView,time)==0x3c &&
    offsetof(RuntimeSessionStartSettingsView,value78)==0x78 &&
    offsetof(RuntimeSessionStartSettingsView,transition7c)==0x7c &&
    offsetof(RuntimeSessionStartSettingsView,livesSetting)==0xac &&
    sizeof(RuntimeSessionStartSettingsView)==0xb8 &&
    offsetof(RuntimeSessionStartPauseView,limit)==0x2c &&
    sizeof(RuntimeSessionStartPauseView)==0x34)?1:-1];

extern const int g_SessionStartupValueB0[],g_SessionStartupValueB4[];
extern int g_SecondaryActorDifficulty;
extern unsigned int g_EndingAuxiliary;
int __cdecl ResetSecondaryMasterSchedule();
int __cdecl QueueSessionDummyMusic();
void __stdcall UpdateSessionHostBombs(void *host,int bombs,int fragments);
