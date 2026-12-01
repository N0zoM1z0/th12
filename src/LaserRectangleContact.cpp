#include "LaserDataConstruction.hpp"
#include <math.h>

namespace
{
struct LaserContactVector : CameraVector
{
    LaserContactVector(float xValue, float yValue, float zValue)
    { x = xValue; y = yValue; z = zValue; }
    __forceinline LaserContactVector operator+(const LaserContactVector &other) const
    { return LaserContactVector(x + other.x, y + other.y, z + other.z); }
    __forceinline LaserContactVector operator-(const LaserContactVector &other) const
    { return LaserContactVector(x - other.x, y - other.y, z - other.z); }
};
__forceinline LaserContactVector ApplyLaserContactRotation(float cosine, float sine,
    const LaserContactVector &v)
{
    return LaserContactVector(cosine * v.x - sine * v.y,
        sine * v.x + cosine * v.y, v.z);
}
struct LaserContactExtents
{
    unsigned char unknown000[0x6c];
    float length, width;
};
typedef char LaserContactExtentLayout[(
    offsetof(LaserContactExtents, length) == 0x6c &&
    offsetof(LaserContactExtents, width) == 0x70) ? 1 : -1];
}

// Circle against the oriented laser rectangle. Every rejection is ordered.
int LaserLineInf::Slot24(const CameraVector *center, float radius)
{
    const LaserContactExtents &extents = *reinterpret_cast<const LaserContactExtents *>(this);
    LaserContactVector relative(center->x - position.x, center->y - position.y, center->z - position.z);
    double negativeAngle = -angle;
    float sine = sinf(static_cast<float>(negativeAngle));
    float cosine = cosf(static_cast<float>(negativeAngle));
    relative = ApplyLaserContactRotation(cosine, sine, relative);
    LaserContactVector margin(radius, radius, radius);
    LaserContactVector lower = relative - margin;
    LaserContactVector upper = relative + margin;
    if (lower.x > extents.length) return 0;
    if (lower.y > extents.width * 0.5 || upper.x < 0.0f || upper.y < -extents.width * 0.5)
        return 0;
    return 2;
}

// Circle against the oriented laser rectangle. Every rejection is ordered.
int LaserInfiniteInf::Slot24(const CameraVector *center, float radius)
{
    const LaserContactExtents &extents = *reinterpret_cast<const LaserContactExtents *>(this);
    LaserContactVector relative(center->x - position.x, center->y - position.y, center->z - position.z);
    double negativeAngle = -angle;
    float sine = sinf(static_cast<float>(negativeAngle));
    float cosine = cosf(static_cast<float>(negativeAngle));
    relative = ApplyLaserContactRotation(cosine, sine, relative);
    LaserContactVector margin(radius, radius, radius);
    LaserContactVector lower = relative - margin;
    LaserContactVector upper = relative + margin;
    if (lower.x > extents.length) return 0;
    if (lower.y > extents.width * 0.5 || upper.x < 0.0f || upper.y < -extents.width * 0.5)
        return 0;
    return 2;
}

// Circle against the oriented laser rectangle. Every rejection is ordered.
int LaserCurveInf::Slot24(const CameraVector *center, float radius)
{
    const LaserContactExtents &extents = *reinterpret_cast<const LaserContactExtents *>(this);
    LaserContactVector relative(center->x - position.x, center->y - position.y, center->z - position.z);
    double negativeAngle = -angle;
    float sine = sinf(static_cast<float>(negativeAngle));
    float cosine = cosf(static_cast<float>(negativeAngle));
    relative = ApplyLaserContactRotation(cosine, sine, relative);
    LaserContactVector margin(radius, radius, radius);
    LaserContactVector lower = relative - margin;
    LaserContactVector upper = relative + margin;
    if (lower.x > extents.length) return 0;
    if (lower.y > extents.width * 0.5 || upper.x < 0.0f || upper.y < -extents.width * 0.5)
        return 0;
    return 2;
}
