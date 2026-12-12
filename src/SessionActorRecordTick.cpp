#include "SessionActorRecordTick.hpp"
#include "SessionActorEmissionFields.hpp"
#include "AnimationVmDirectEvent.hpp"
#include "AnimationVmExecutionState.hpp"
#include "MainRuntime.hpp"
#include "SceneAnimationFactory.hpp"
#include "SecondaryContactClassification.hpp"
#include "SecondaryContactRectangle.hpp"
#include "SecondaryGraze.hpp"
#include "StageSceneDrawing.hpp"

int __fastcall IsSessionActorRectangleOutsideExtended(const CameraVector *position,
    float width, float height);

typedef char SessionActorRecordTickViewLayout[(
    offsetof(SessionActorRecordEmissionFields, width) == 0x4dc &&
    offsetof(SessionActorRecordEmissionFields, height) == 0x4e0 &&
    offsetof(SessionActorRecordEmissionFields, vm) + offsetof(SceneAnimationVmView, sprite) == 0x3fc &&
    offsetof(SessionActorRecordEmissionFields, vm) + offsetof(AnimationVmExecutionView, integers) == 0x404 &&
    offsetof(SessionActorRecordEmissionFields, timed) + 5 * sizeof(SessionActorTimedControl) == 0x804) ? 1 : -1];

namespace
{
__forceinline void FrameVelocity(CameraVector &out, const CameraVector &velocity)
{
    out.x = velocity.x * g_AnimationTimeScale;
    out.y = velocity.y * g_AnimationTimeScale;
    out.z = velocity.z * g_AnimationTimeScale;
}

__forceinline void HalfStep(CameraVector &out, const CameraVector &velocity)
{
    out.x = static_cast<float>(velocity.x * 0.5);
    out.y = static_cast<float>(velocity.y * 0.5);
    out.z = static_cast<float>(velocity.z * 0.5);
}

__forceinline int RecordContact(SessionActorRecordEmissionFields &self)
{
    if (!(self.flags & 0x10))
    {
        const SecondaryContactExtent *extent = reinterpret_cast<const SecondaryContactExtent *>(&self.width);
        return ClassifySecondaryContactRectangle(&self.position, extent);
    }
    return ClassifySecondaryContact(&self.position, self.width);
}

__forceinline SceneAnimationVmView *PrepareContactAnimation(SceneAnimationFileView *file,
    const CameraVector *position)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++file->unknown130;
    SceneAnimationVmView *vm = AllocateSceneAnimationVm();
    vm->flags2 |= 1;
    vm->layer = 23;
    if (position)
    {
        vm->offset.x = static_cast<float>(position->x + 32.0 + 192.0);
        vm->offset.y = static_cast<float>(position->y + 16.0);
        vm->offset.z = position->z;
    }
    else
    {
        const CameraVector zero = {0.0f, 0.0f, 0.0f};
        vm->offset = zero;
    }
    return vm;
}

__forceinline void DecrementLiveFilter(SessionActorRecordEmissionFields &self)
{
    if (self.filter)
        self.filter = static_cast<int>(static_cast<unsigned int>(self.filter) - 1u);
}
}

int __stdcall TickSessionActorRecord(SessionActorFileRecordView *record)
{
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    SceneAnimationFileView *hitFile;
    SceneAnimationVmView *hitVm;
    int hitScript;
    if (self.flags & 8)
    {
    recycle:
        RecycleSessionActorRecord(record);
        return -1;
    }

    switch (self.state)
    {
    case 3:
    {
        CameraVector velocity, step;
        FrameVelocity(velocity, self.velocity);
        HalfStep(step, velocity);
        self.position.x = step.x + self.position.x;
        self.position.y = step.y + self.position.y;
        self.position.z = step.z + self.position.z;
        break;
    }
    case 2:
    {
        CameraVector velocity, step;
        FrameVelocity(velocity, self.velocity);
        HalfStep(step, velocity);
        CameraVector &position = self.position;
        position.x = position.x + step.x;
        position.y = step.y + position.y;
        position.z = step.z + position.z;
        if (self.firstTime.current >= 8 && (self.flags & 2))
        {
            int contact = RecordContact(self);
            if (contact == 1)
            {
                self.state = 3;
                NotifyAnimationVmDirectEvent(reinterpret_cast<AnimationEventVmView *>(&self.vm), 1);
                hitScript = self.cleanupScript;
                if (hitScript < 0) goto finish;
                hitFile = reinterpret_cast<SceneAnimationFileView *>(g_SecondaryActorFiles->file);
                hitVm = PrepareContactAnimation(hitFile, &self.position);
                goto publishHit;
            }
            if (contact == 2 && !(self.flags & 4))
            {
                RegisterSecondaryGraze(&self.position);
                self.flags |= 4;
            }
        }
        if (!reinterpret_cast<AnimationVmExecutionView *>(&self.vm)->integers[0]) break;
        self.state = 1;
    }
        // An opening record can run the active path on its promotion frame.
    case 1:
    {
    stepControls:
        UpdateSessionActorRecordControls(record);
        if (self.controlFlags)
        {
            int finished = 0;
            if (self.controlFlags & 1) finished = StepSessionActorRecordControl01(record);
            if (self.controlFlags & 4) finished += StepSessionActorRecordControl04(record);
            if (self.controlFlags & 0x20000000) finished += StepSessionActorRecordControl20000000(record);
            if (self.controlFlags & 8) finished += StepSessionActorRecordControl08(record);
            if (self.controlFlags & 0x10) finished += StepSessionActorRecordControl10(record);
            if (self.controlFlags & 0x40) finished += StepSessionActorRecordControl40(record);
            if (self.controlFlags & 0x20) finished += StepSessionActorRecordControl20(record);
            if (self.controlFlags & 0x100) finished += BounceSessionActorRecord(record);
            if (self.controlFlags & 0x800000) finished += StepSessionActorRecordControl800000(record);
            if (self.controlFlags & 0x2000000) finished += StepSessionActorRecordControl2000000(record);
            if (self.controlFlags & 0x8000000) finished += StepSessionActorRecordControl8000000(record);
            if (self.controlFlags & 0x400) finished += StepSessionActorRecordControl400(record);
            if (self.controlFlags & 0x1000)
            {
                if (self.timed[5].time.current <= 0)
                {
                    self.controlFlags ^= 0x1000u;
                    ++finished;
                }
                else AddStageTimerOffset(&self.timed[5].time, -1.0f);
            }
            DecrementLiveFilter(self);
            if (finished) goto stepControls;
        }
        CameraVector step;
        FrameVelocity(step, self.velocity);
        self.position.x = self.position.x + step.x;
        self.position.y = step.y + self.position.y;
        self.position.z = self.position.z + step.z;
        if (self.flags & 2)
        {
            int contact = RecordContact(self);
            if (contact == 1)
            {
                self.state = 3;
                AnimationVmEventCallback callback = self.vm.callback;
                if (callback) callback(reinterpret_cast<AnimationEventVmView *>(&self.vm), 1);
                self.vm.event = 1;
                hitScript = self.cleanupScript;
                if (hitScript < 0) goto finish;
                hitFile = reinterpret_cast<SceneAnimationFileView *>(g_SecondaryActorFiles->file);
                hitVm = PrepareContactAnimation(hitFile, &self.position);
                goto publishHit;
            }
            if (contact == 2 && !(self.flags & 4))
            {
                RegisterSecondaryGraze(&self.position);
                self.flags |= 4;
            }
        }
        break;
    }
    }
    goto finish;

publishHit:
    hitFile->BindScript(hitVm, hitScript);
    PublishSceneVmPrimaryBack(hitVm);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }

finish:
    if (self.vm.sprite)
    {
        if (self.controlFlags & 0x20000) StepSessionActorRecordControl20000(record);
        if (self.controlFlags & 0x40000) StepSessionActorRecordControl40000(record);
        if (!(self.controlFlags & 0x400) && self.protection < 1 &&
            IsSessionActorRectangleOutsideExtended(&self.position,
                self.vm.sprite->width, self.vm.sprite->height))
            goto recycle;
    }
    DecrementLiveFilter(self);
    if (self.protection > 0) --self.protection;
    if (ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&self.vm))) goto recycle;
    return 0;
}
