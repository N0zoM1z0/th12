#pragma once
#include "SecondaryProgramExtension.hpp"
#include "SecondaryCounter.hpp"
#include "CameraVector.hpp"

struct SecondaryActorConstructionView;
struct VmBindingBlockView;

// Actor member construction clears only the timer's initialization flag.
// ResetFrame is the observed member reset, distinct from SetStageTimer.
struct SecondaryConstructionTimer : StageTimerView
{
    SecondaryConstructionTimer() { flags &= ~1u; }
    void ResetFrame(int frame)
    {
        if (!(flags & 1))
        {
            fraction = 0.0f;
            current = 0;
            previous = -999999;
            scale = &g_AnimationTimeScale;
            flags |= 1;
        }
        current = 0;
        fraction = 0.0f;
        previous = frame;
    }
};
struct SecondaryConstructionMotion
{
    CameraVector position, velocity;
    float speed, angle, radius, radialVelocity, tilt, ellipseRatio;
    unsigned int flags;
};
struct SecondaryConstructionVectorTween
{
    CameraVector initial, target, control1, control2;
    SecondaryConstructionTimer time;
    int duration, mode;
};
struct SecondaryConstructionPairTween
{
    float initial[2], target[2], control1[2], control2[2];
    SecondaryConstructionTimer time;
    int duration, mode;
};
struct SecondaryConstructionRecord
{
    unsigned char unknown000[0x208];
    int sentinel;
    unsigned char unknown20c[8];
    SecondaryConstructionRecord() { memset(this, 0, sizeof(*this)); sentinel = -1; }
};
struct SecondaryConstructionNode
{
    SecondaryActorConstructionView *actor;
    SecondaryConstructionNode *next, *previous;
};
struct SecondaryConstructionEffect
{
    int id;
    unsigned char unknown004[0x50 - 4];
    float width, height;
};
struct SecondaryConstructionSlot
{
    int lifeThreshold, frameLimit;
    const char *lifeScript, *frameScript;
};

// Physical state shared by construction, update and instruction owners.
// Field names are reconstruction roles; original nominal declarations and
// whole actor/runtime closure remain open. See the maintained owner ledgers.
struct SecondaryActorConstructionState
{
    typedef int (SecondaryActorConstructionState::*InstructionHook)();
    SecondaryActorConstructionState();
    // Native 4154D0 owner; full source exists with an open exact/runtime gate.
    int ExecuteInstruction();
    int ReadIntArgument(int index);
    int *IntDestination();
    float ReadFloatArgument(int index);
    float *FloatDestination(int index);
    int ResolveIntArgument(int index,int value);
    float ResolveFloatArgument(int index,float value);
    int PullNearbyRecords();
    int ComputeRingDamage();
    int CheckHookContact();
    int PublishHookScore();
    int SplitLaserRecords();
    int CreateLinesFromRecords();
    int ScatterLaserRecords();
    int TrackRecordScale();
    SecondaryConstructionMotion snapshot, world, local, offset;
    float extentX, extentY, extentZ, unknown0dc;
    unsigned int animationIds[16];
    unsigned char unknown120[0x1e0 - 0x120];
    unsigned int values1e0[16];
    unsigned char unknown220[0x22c - 0x220];
    int scriptBase, direction, unknown234, enabled;
    unsigned char unknown23c[0x26c - 0x23c];
    SecondaryConstructionTimer frame;
    SecondaryConstructionNode node;
    SecondaryConstructionVectorTween localTween, offsetTween;
    SecondaryConstructionPairTween pairTweens[6];
    SecondaryConstructionRecord records[8];
    unsigned char unknown152c[0x15ec - 0x152c];
    float hitWidth, hitHeight, boundX, boundY, boundWidth, boundHeight;
    unsigned int unknown1604;
    SecondaryCounterView counter;
    SecondaryConstructionEffect effect;
    unsigned char unknown1678[12];
    int flashFrames;
    unsigned int unknown1688;
    int unknown168c;
    SecondaryConstructionTimer timer1690, timer16a4;
    unsigned int flags;
    int script16bc, script16c0, index, unknown16c8;
    SecondaryConstructionSlot slots[8];
    SecondaryActorConstructionView *owner;
    VmBindingBlockView *mesh;
    float meshLimit, meshProgress;
    unsigned int meshColor;
    float meshPhaseX, meshPhaseY;
    InstructionHook hook1768, hook176c, hook1770;
};

struct SecondaryActorConstructionView : SecondaryManager
{
    SecondaryActorConstructionView(const char *name);
    // The destructor, four global overrides and instruction adapter have owners.
    // The complete state instruction dispatcher retains codegen/runtime frontiers.
    virtual ~SecondaryActorConstructionView();
    virtual int ExecuteInstruction();
    virtual int ReadGlobalInt(int reference);
    virtual int *GlobalIntPointer(int reference);
    virtual float ReadGlobalFloat(int reference);
    virtual float *GlobalFloatPointer(int reference);
    unsigned int unknown103c;
    SecondaryActorConstructionState state;
    unsigned int unknown27b4;
};

typedef char ConstructionMotionSize[(sizeof(SecondaryConstructionMotion) == 0x34) ? 1 : -1];
typedef char ConstructionRecordSize[(sizeof(SecondaryConstructionRecord) == 0x214) ? 1 : -1];
typedef char ConstructionEffectSize[(sizeof(SecondaryConstructionEffect) == 0x58) ? 1 : -1];
typedef char ConstructionStateSize[(sizeof(SecondaryActorConstructionState) == 0x1774) ? 1 : -1];
typedef char ConstructionHookSize[(sizeof(SecondaryActorConstructionState::InstructionHook) == 4) ? 1 : -1];
typedef char ConstructionActorSize[(sizeof(SecondaryActorConstructionView) == 0x27b8) ? 1 : -1];
typedef char ConstructionStateOffset[(offsetof(SecondaryActorConstructionView, state) == 0x1040) ? 1 : -1];
typedef char ConstructionFrameOffset[(offsetof(SecondaryActorConstructionState, frame) == 0x26c) ? 1 : -1];
typedef char ConstructionIdsOffset[(offsetof(SecondaryActorConstructionState, animationIds) == 0xe0) ? 1 : -1];
typedef char ConstructionSentinelsOffset[(offsetof(SecondaryActorConstructionState, values1e0) == 0x1e0) ? 1 : -1];
typedef char ConstructionNodeOffset[(offsetof(SecondaryActorConstructionState, node) == 0x280) ? 1 : -1];
typedef char ConstructionRecordsOffset[(offsetof(SecondaryActorConstructionState, records) == 0x48c) ? 1 : -1];
typedef char ConstructionCounterOffset[(offsetof(SecondaryActorConstructionState, counter) == 0x1608) ? 1 : -1];
typedef char ConstructionFlagsOffset[(offsetof(SecondaryActorConstructionState, flags) == 0x16b8) ? 1 : -1];
typedef char ConstructionOwnerOffset[(offsetof(SecondaryActorConstructionState, owner) == 0x174c) ? 1 : -1];
