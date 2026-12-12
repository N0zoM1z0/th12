#include "LaserDataConstruction.hpp"
#include "LaserLineInitialization.hpp"
#include "SessionObjectPolar.hpp"
#include "SessionLaserFactory.hpp"
#include "AngleMath.hpp"
#include "SoundEffectEnqueue.hpp"

namespace
{
// The line stores edge-enable bits at +0x184 and clears the separate state
// word at +0x430 after a boundary transition.
struct LaserLineBoundaryStateView
{
    unsigned char unknown000[0x168];
    float boundarySpeed;
    unsigned char unknown16c[0x18];
    unsigned int edgeFlags; // top, bottom, left, right; 0x10 suppresses emission
    unsigned char unknown188[0x430 - 0x188];
    unsigned int boundaryState;
};
typedef char LaserLineBoundaryStateLayout[(
    offsetof(LaserLineBoundaryStateView, boundarySpeed) == 0x168 &&
    offsetof(LaserLineBoundaryStateView, edgeFlags) == 0x184 &&
    offsetof(LaserLineBoundaryStateView, boundaryState) == 0x430) ? 1 : -1];

const double kPi = 3.1415927410125732;
const double kLeft = -192.0;
const double kRight = 192.0;
const double kTop = 0.0;
const double kBottom = 448.0;
const double kWidth = 384.0;
const double kHeight = 896.0;

__forceinline bool PointWithinBounds(const CameraVector &point, float margin)
{
    return !(point.x + margin <= kLeft || point.x - margin >= kRight ||
        point.y + margin <= kTop || point.y - margin >= kBottom);
}
}

int LaserLineInf::Slot40()
{
    LaserLineBoundaryStateView &state =
        *reinterpret_cast<LaserLineBoundaryStateView *>(this);
    SessionObjectPolarPair direction;
    direction.SetPolar(angle, length);
    const CameraVector endpoint = {position.x + direction.x, position.y + direction.y, 0.0f};
    // The endpoint has no extent. Unordered components do not by themselves
    // place it outside the rectangle or select a side for emission.
    if (PointWithinBounds(endpoint, 0.0f))
        return 0;

    int crossedBoundary = 0;
    if ((state.edgeFlags & 1) && endpoint.y < kTop)
    {
        if (!(state.edgeFlags & 0x10))
        {
            LaserLineInitialDataView &settings =
                *reinterpret_cast<LaserLineInitialDataView *>(extension.bytes);
            settings.position = endpoint;
            settings.position.y = -settings.position.y;
            settings.angle = -angle;
            settings.speed = state.boundarySpeed;
            reinterpret_cast<const SessionLaserFactorySettingsView *>(&settings)->CreateSessionLaser(0);
        }
        crossedBoundary = 1;
    }
    if ((state.edgeFlags & 2) && endpoint.y > kBottom)
    {
        if (!(state.edgeFlags & 0x10))
        {
            LaserLineInitialDataView &settings =
                *reinterpret_cast<LaserLineInitialDataView *>(extension.bytes);
            settings.position = endpoint;
            settings.position.y = static_cast<float>(kHeight - settings.position.y);
            settings.angle = -angle;
            settings.speed = state.boundarySpeed;
            reinterpret_cast<const SessionLaserFactorySettingsView *>(&settings)->CreateSessionLaser(0);
        }
        crossedBoundary = 1;
    }
    if ((state.edgeFlags & 4) && static_cast<float>(kLeft) > endpoint.x)
    {
        if (!(state.edgeFlags & 0x10))
        {
            LaserLineInitialDataView &settings =
                *reinterpret_cast<LaserLineInitialDataView *>(extension.bytes);
            settings.position = endpoint;
            settings.position.x = static_cast<float>(-settings.position.x - kWidth);
            settings.angle = NormalizeAngle(static_cast<float>(-angle - kPi));
            settings.speed = state.boundarySpeed;
            reinterpret_cast<const SessionLaserFactorySettingsView *>(&settings)->CreateSessionLaser(0);
        }
        crossedBoundary = 1;
    }

    if ((state.edgeFlags & 8) && static_cast<float>(kRight) < endpoint.x)
    {
        if (!(state.edgeFlags & 0x10))
        {
            LaserLineInitialDataView &settings =
                *reinterpret_cast<LaserLineInitialDataView *>(extension.bytes);
            settings.position = endpoint;
            settings.position.x = static_cast<float>(kWidth - settings.position.x);
            settings.angle = NormalizeAngle(static_cast<float>(-angle - kPi));
            settings.speed = state.boundarySpeed;
            reinterpret_cast<const SessionLaserFactorySettingsView *>(&settings)->CreateSessionLaser(0);
        }
        crossedBoundary = 1;
    }

    if (!crossedBoundary)
        return 0;

    int followupSound = reinterpret_cast<const LaserLineInitialDataView *>(extension.bytes)->followupSound;
    state.boundaryState &= ~0x100u;
    if (followupSound >= 0)
        QueueMenuSound(static_cast<int>(state.edgeFlags), followupSound);
    return 1;
}
