#include "LaserDataConstruction.hpp"
#include "SessionActorEmissionFields.hpp"
#include <math.h>

namespace
{
struct LaserControlVector : CameraVector
{
    __forceinline LaserControlVector operator*(float scale) const
    {
        LaserControlVector result;
        result.x = x * scale; result.y = y * scale; result.z = z * scale;
        return result;
    }
    __forceinline LaserControlVector &operator+=(const LaserControlVector &other)
    {
        x += other.x; y += other.y; z += other.z;
        return *this;
    }
};
struct LaserVectorControlFields
{
    unsigned char unknown000[0x5c];
    LaserControlVector velocity;
    float angle;
    unsigned char unknown06c[8];
    float speed;
    unsigned char unknown078[0xc];
    SessionActorTimedControl controls[17];
    unsigned char unknown3f8[0x38];
    unsigned int controlFlags;
};
typedef char LaserVectorControlLayout[(
    offsetof(LaserVectorControlFields, controls) == 0x84 &&
    offsetof(LaserVectorControlFields, controlFlags) == 0x430) ? 1 : -1];

}

int LaserLineInf::Slot2c()
{
    LaserVectorControlFields &fields = *reinterpret_cast<LaserVectorControlFields *>(this);
    if (fields.controls[1].time.current >= fields.controls[1].duration)
    {
        fields.controlFlags &= ~4u;
        return 1;
    }
    fields.speed = fields.controls[1].magnitude * g_AnimationTimeScale + fields.speed;
    const LaserControlVector &acceleration =
        reinterpret_cast<const LaserControlVector &>(fields.controls[1].vector);
    LaserControlVector scaled = acceleration * g_AnimationTimeScale;
    fields.velocity += scaled;
    __declspec(align(8)) float scalar = static_cast<float>(fabs(fields.velocity.x));
    if (scalar > static_cast<double>(0.0001f) ||
        (scalar = static_cast<float>(fabs(fields.velocity.y))) > static_cast<double>(0.0001f))
    {
        scalar = atan2f(fields.velocity.y, fields.velocity.x);
        fields.angle = scalar;
    }
    AdvanceStageTimer(&fields.controls[1].time);
    return 0;
}

int LaserCurveInf::Slot2c()
{
    LaserVectorControlFields &fields = *reinterpret_cast<LaserVectorControlFields *>(this);
    if (fields.controls[1].time.current >= fields.controls[1].duration)
    {
        fields.controlFlags &= ~4u;
        return 1;
    }
    fields.speed = fields.controls[1].magnitude * g_AnimationTimeScale + fields.speed;
    const LaserControlVector &acceleration =
        reinterpret_cast<const LaserControlVector &>(fields.controls[1].vector);
    LaserControlVector scaled = acceleration * g_AnimationTimeScale;
    fields.velocity += scaled;
    __declspec(align(8)) float scalar = static_cast<float>(fabs(fields.velocity.x));
    if (scalar > static_cast<double>(0.0001f) ||
        (scalar = static_cast<float>(fabs(fields.velocity.y))) > static_cast<double>(0.0001f))
    {
        scalar = atan2f(fields.velocity.y, fields.velocity.x);
        fields.angle = scalar;
    }
    AdvanceStageTimer(&fields.controls[1].time);
    return 0;
}
