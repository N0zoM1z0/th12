#include "LaserCurveNodeFields.hpp"
#include "SessionObjectPolar.hpp"
#include "SecondaryContactClassification.hpp"
#include "SecondaryReferenceState.hpp"
#include "SecondaryGraze.hpp"
#include "StageSceneDrawing.hpp"

namespace
{
struct CurveUpdateFields
{
    unsigned char unknown000[0x5c];
    CameraVector velocity;
    float angle, length, width, speed;
    unsigned char unknown078[0x188 - 0x78];
    StageTimerView wait;
    unsigned char unknown19c[0x430 - 0x19c];
    unsigned int controlFlags;
};
typedef char CurveUpdateLayout[(offsetof(CurveUpdateFields, velocity) == 0x5c &&
    offsetof(CurveUpdateFields, width) == 0x70 &&
    offsetof(CurveUpdateFields, wait) == 0x188 &&
    offsetof(CurveUpdateFields, controlFlags) == 0x430) ? 1 : -1];
}

int LaserCurveInf::Slot08()
{
    CurveUpdateFields &fields = *reinterpret_cast<CurveUpdateFields *>(this);
    LaserCurveGeometryFields &geometry = *reinterpret_cast<LaserCurveGeometryFields *>(this);
    CameraVector scratch;
    // The planar contact provider consumes X/Y; keep a defined Z lane.
    scratch.z = 0.0f;
    float scalar;
Decode:
    Slot00();
    if (fields.controlFlags)
    {
        int completed = 0;
        if (fields.controlFlags & 1) completed = Slot28();
        if (fields.controlFlags & 4) completed += Slot2c();
        if (fields.controlFlags & 8) completed += Slot30();
        if (fields.controlFlags & 0x10) completed += Slot34();
        if (fields.controlFlags & 0x40) completed += Slot38();
        if (fields.controlFlags & 0x20) completed += Slot3c();
        if (fields.controlFlags & 0x100) completed += Slot40();
        if (fields.controlFlags & 0x20000) completed += Slot44();
        if (fields.controlFlags & 0x40000) completed += Slot48();
        if (fields.controlFlags & 0x800000) completed += Slot4c();
        if (fields.controlFlags & 0x400) completed += Slot50();
        if (fields.controlFlags & 0x1000)
        {
            StageTimerView &wait = fields.wait;
            if (wait.current <= 0)
            {
                fields.controlFlags ^= 0x1000;
                ++completed;
            }
            else
            {
                wait.previous = wait.current;
                if (*wait.scale > static_cast<double>(0.99f) && *wait.scale < 1.01f)
                    wait.fraction = static_cast<float>(wait.fraction - 1.0);
                else
                {
                    scalar = static_cast<float>(*wait.scale * 1.0);
                    wait.fraction -= scalar;
                }
                wait.current = static_cast<int>(wait.fraction);
            }
        }
        if (protection) --protection;
        if (completed) goto Decode;
    }

    LaserCurveNodeView *head = reinterpret_cast<LaserCurveNodeView *>(nodes);
    for (int index = geometry.nodeCount - 1; index > 0; --index)
        head[index] = head[index - 1];
    head->position.x += fields.velocity.x;
    head->position.y = fields.velocity.y + head->position.y;
    head->position.z = fields.velocity.z + head->position.z;
    position = head->position;
    head->angle = angle;
    head->segmentLength = fields.speed;

    if (protectionTime.current <= 0 && !(fields.controlFlags & 0x400))
    {
        LaserCurveNodeView *node = reinterpret_cast<LaserCurveNodeView *>(nodes);
        bool visible = false;
        for (int index = 0; index < geometry.nodeCount; ++index, ++node)
        {
            reinterpret_cast<SessionObjectPolarPair *>(&scratch)->SetPolar(angle, length);
            scratch.x = position.x + scratch.x;
            scratch.y = position.y + scratch.y;
            scratch.z += position.z;
            float halfWidth = fields.width;
            float halfHeight = fields.width;
            if (!(node->position.x + halfWidth <= -192.0) &&
                !(node->position.x - halfWidth >= 192.0) &&
                !(node->position.y + halfHeight <= 0.0) &&
                !(node->position.y - halfHeight >= 448.0))
            {
                visible = true;
                break;
            }
        }
        if (!visible) return 1;
    }
    else
    {
        protectionTime.previous = protectionTime.current;
        if (*protectionTime.scale > static_cast<double>(0.99f) && *protectionTime.scale < 1.01f)
            protectionTime.fraction = static_cast<float>(protectionTime.fraction - 1.0);
        else
        {
            scalar = static_cast<float>(*protectionTime.scale * 1.0);
            protectionTime.fraction -= scalar;
        }
        protectionTime.current = static_cast<int>(protectionTime.fraction);
    }

    LaserCurveNodeView *node = reinterpret_cast<LaserCurveNodeView *>(nodes);
    float traversed = 0.0f;
    bool grazed = false;
    for (int index = 0; index < geometry.nodeCount - 1; ++index, ++node)
    {
        scalar = static_cast<float>(node->segmentLength * 0.5);
        reinterpret_cast<SessionObjectPolarPair *>(&scratch)->SetPolar(node->angle, scalar);
        scratch.x = node->position.x + scratch.x;
        scratch.y = node->position.y + scratch.y;
        scratch.z = node->position.z + scratch.z;
        traversed += node->segmentLength;
        if (traversed > 16.0f)
        {
            scalar = static_cast<float>(fields.width * 0.5);
            int contact = ClassifyRotatedSecondaryContact(&scratch, node->angle, scalar, node->segmentLength);
            if (contact == 1)
            {
                CameraVector bounds = {32.0f, 32.0f, 0.0f};
                Slot18(&reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences)->position,
                    &bounds, 0, 1);
            }
            else if (contact == 2 && !grazed && secondTime.current % 3 == 0)
            {
                RegisterSecondaryGraze(&reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences)->position);
                grazed = true;
            }
        }
    }
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&secondVm));
    secondTime.previous = secondTime.current;
    if (*secondTime.scale > static_cast<double>(0.99f) && *secondTime.scale < 1.01f)
    {
        secondTime.current = static_cast<int>(static_cast<unsigned int>(secondTime.current) + 1u);
        secondTime.fraction = static_cast<float>(secondTime.fraction + 1.0);
    }
    else
    {
        scalar = *secondTime.scale + secondTime.fraction;
        secondTime.fraction = scalar;
        secondTime.current = static_cast<int>(scalar);
    }
    return 0;
}
