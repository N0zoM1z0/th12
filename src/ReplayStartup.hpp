#pragma once
#include "ReplaySessionPreparation.hpp"
#include "ReplaySettingsSnapshot.hpp"
#include "SessionValueQueue.hpp"

struct ReplayStartupMetadataView
{
    unsigned int signature;
    unsigned short version,unknown006;
    unsigned int unknown008,unknown00c,flags10,unknown014,unknown018,unknown01c,unknown020;
    ReplayStartupMetadataView()
    {
        memset(this,0,sizeof(*this));
        signature=0x72323174u;version=4;flags10=0x100;
    }
};
#pragma pack(push,4)
struct ReplayStartupPayloadView
{
    char name[9];
    unsigned char unknown009,flags,unknown00b;
    __int64 timestamp;
    int score;
    ReplaySettingsSnapshotView settings;
    float slowRate;
    int stageCount,primarySelection,secondarySelection,difficulty,variant;
    unsigned int continueCount;
    ReplayStartupPayloadView(){memset(this,0,sizeof(*this));}
};
#pragma pack(pop)
struct ReplayStartupStageView
{
    unsigned short index,seed;
    int recordCount;
    unsigned int dataBytes;
    int score;
    short power,unknown012;
    int value14;
    short lives,lifeFragments,bombs,bombFragments;
    int value20,value24,value28,value2c;
    SecondaryQuantizedReferencePosition position;
    int continueCount,extendIndex;
    unsigned int referenceValue;
    int value44;
    unsigned int unknown048,sequence[20],flags;
    ReplayStartupStageView(){memset(this,0,sizeof(*this));}
};
struct ReplayStartupSettingsView
{
    int highScore,score,power;
    SessionValueQueueView values;
    unsigned char unknown028[0x38-0x28];
    int value38;
    unsigned char unknown03c[0x58-0x3c];
    int lives,lifeFragments,bombs,bombFragments;
    unsigned char unknown068[0x84-0x68];
    int continueCount,highScoreContinueCount,adjustment,powerLimit,step,extendIndex,value9c;
};
typedef char ReplayStartupLayout[(
    sizeof(ReplayStartupMetadataView)==0x24 &&
    offsetof(ReplayStartupPayloadView,settings)==0x18 &&
    offsetof(ReplayStartupPayloadView,primarySelection)==0x5c &&
    offsetof(ReplayStartupPayloadView,continueCount)==0x6c &&
    sizeof(ReplayStartupPayloadView)==0x70 &&
    offsetof(ReplayStartupStageView,position)==0x30 &&
    offsetof(ReplayStartupStageView,sequence)==0x4c &&
    offsetof(ReplayStartupStageView,flags)==0x9c &&
    sizeof(ReplayStartupStageView)==0xa0 &&
    offsetof(ReplayStartupSettingsView,values)==0x0c &&
    offsetof(ReplayStartupSettingsView,value38)==0x38 &&
    offsetof(ReplayStartupSettingsView,lives)==0x58 &&
    offsetof(ReplayStartupSettingsView,powerLimit)==0x90 &&
    sizeof(ReplayStartupSettingsView)==sizeof(ReplayPreparationSettingsView))?1:-1];

int __stdcall StartReplaySession(ReplaySessionView *self,int mode,const char *filename);
ReplaySessionView *__stdcall CreateReplaySession(int mode);
extern char g_ReplaySessionFilename[256];
