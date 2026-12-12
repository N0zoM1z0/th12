#include "SessionActorRecordTick.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SecondaryActorInstructionHooks.hpp"
#include "RecordPolarPairs.hpp"
#include "StageSceneDrawing.hpp"

int __fastcall IsSessionActorRectangleOutside(const CameraVector *position,
    float width, float height);

typedef char SessionActorTravelControlLayout[(
    offsetof(SessionActorRecordEmissionFields, timed) + 12 * sizeof(SessionActorTimedControl) == 0x970 &&
    offsetof(SessionActorTimedControl, duration) == 0x28) ? 1 : -1];

namespace
{
template<bool Right, bool Bottom>
__forceinline void ProjectCorner(const AnimationSpriteView *sprite, const CameraVector &position,
    float originY, const PolarPair0040D4D0 &direction, float &side, float &forward)
{
    // The corners expand the field by half the sprite extent. Use the
    // record's position as origin before normalization and projection.
    double x = Right ? (sprite->width + 384.0) * 0.5 : (-384.0 - sprite->width) * 0.5;
    double y = Bottom ? (sprite->height + 448.0) * 0.5 : (-448.0 - sprite->height) * 0.5;
    ActorInstructionPair ray = {static_cast<float>(x - position.x),
        static_cast<float>(y + 224.0 - originY)};
    D3DXVec2Normalize(&ray, &ray);
    side = direction.x * ray.y - direction.y * ray.x;
    forward = direction.y * ray.y + direction.x * ray.x;
}
}

int StepSessionActorRecordControl400(SessionActorFileRecordView *record)
{
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    AddStageTimerOffset(&self.timed[12].time, -1.0f);
    if (!self.timed[12].duration) goto countdown;
    {
        const CameraVector &position = self.position;
        if (!IsSessionActorRectangleOutside(&position, self.vm.sprite->width, self.vm.sprite->height))
            goto countdown;
        PolarPair0040D4D0 direction;
        direction.SetPolar(self.angle, 1.0f);
        // Separate side and forward arrays in field-corner order (TL, TR, BL, BR).
        float side[4], forward[4];
        ProjectCorner<false, false>(self.vm.sprite, position, self.position.y, direction, side[0], forward[0]);
        ProjectCorner<true, false>(self.vm.sprite, position, self.position.y, direction, side[1], forward[1]);
        ProjectCorner<false, true>(self.vm.sprite, position, self.position.y, direction, side[2], forward[2]);
        ProjectCorner<true, true>(self.vm.sprite, position, self.position.y, direction, side[3], forward[3]);

        // Each half-plane needs a corner on or ahead of the heading. A
        // corner exactly on the heading may qualify on both sides.
        float negative = -999.0f;
        if (side[0] <= 0.0f && forward[0] > -999.0 && forward[0] >= 0.0f)
            negative = forward[0];
        if (side[1] <= 0.0f && forward[1] > negative && forward[1] >= 0.0f)
            negative = forward[1];
        if (side[2] <= 0.0f && forward[2] > negative && forward[2] >= 0.0f)
            negative = forward[2];
        if (side[3] <= 0.0f && forward[3] > negative && forward[3] >= 0.0f)
            negative = forward[3];

        float positive = -999.0f;
        if (side[0] >= 0.0f && forward[0] > -999.0 && forward[0] >= 0.0f)
            positive = forward[0];
        if (side[1] >= 0.0f && forward[1] > positive && forward[1] >= 0.0f)
            positive = forward[1];
        if (side[2] >= 0.0f && forward[2] > positive && forward[2] >= 0.0f)
            positive = forward[2];
        if (side[3] >= 0.0f && forward[3] > positive && forward[3] >= 0.0f)
            positive = forward[3];
        if (negative < -998.0 || positive < -998.0) goto finish;
    }
countdown:
    if (self.timed[12].time.current > 0) return 0;

finish:
    self.controlFlags ^= 0x400u;
    return 1;
}
