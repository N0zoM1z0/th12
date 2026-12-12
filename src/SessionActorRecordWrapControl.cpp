#include "SessionActorRecordTick.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SoundEffectEnqueue.hpp"
#include "StageSceneDrawing.hpp"

int __fastcall IsSessionActorRectangleOutside(const CameraVector *position, float width, float height);

namespace
{
typedef char WrapControlLayout[(
    offsetof(SessionActorRecordEmissionFields, timed) + 6 * sizeof(SessionActorTimedControl) == 0x838 &&
    offsetof(SessionActorRecordEmissionFields, timed) + 7 * sizeof(SessionActorTimedControl) == 0x86c &&
    offsetof(AnimationSpriteView, height) == 0x34 &&
    offsetof(AnimationSpriteView, width) == 0x38) ? 1 : -1];
}

int StepSessionActorRecordControl20000(SessionActorFileRecordView *record)
{
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    const AnimationSpriteView *sprite = self.vm.sprite;
    CameraVector &position = self.position;
    if (IsSessionActorRectangleOutside(&position, sprite->width, sprite->height))
    {
        if (position.x < -192.0f)
        {
            position.x = static_cast<float>(position.x + (sprite->width + 384.0));
            AddStageTimerOffset(&self.timed[6].time, -1.0f);
            if (self.followupSound >= 0) QueueMenuSound(0, self.followupSound);
        }
        else if (position.x > 192.0f)
        {
            position.x = static_cast<float>(position.x - (sprite->width + 384.0));
            AddStageTimerOffset(&self.timed[6].time, -1.0f);
            if (self.followupSound >= 0) QueueMenuSound(0, self.followupSound);
        }

        if (self.timed[6].time.current <= 0)
        {
            self.controlFlags ^= 0x20000u;
            return 1;
        }
    }
    return 0;
}

int StepSessionActorRecordControl40000(SessionActorFileRecordView *record)
{
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    const AnimationSpriteView *sprite = self.vm.sprite;
    if (IsSessionActorRectangleOutside(&self.position, sprite->width, sprite->height))
    {
        if (self.position.y < 0.0f)
        {
            self.position.y = static_cast<float>(self.position.y + (sprite->height + 448.0));
            AddStageTimerOffset(&self.timed[7].time, -1.0f);
            if (self.followupSound >= 0) QueueMenuSound(0, self.followupSound);
        }
        else if (self.position.y > 448.0)
        {
            self.position.y = static_cast<float>(self.position.y - (sprite->height + 448.0));
            AddStageTimerOffset(&self.timed[7].time, -1.0f);
            if (self.followupSound >= 0) QueueMenuSound(0, self.followupSound);
        }

        if (self.timed[7].time.current <= 0)
        {
            self.controlFlags ^= 0x40000u;
            return 1;
        }
    }
    return 0;
}
