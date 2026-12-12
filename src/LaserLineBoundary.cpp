#include "LaserDataConstruction.hpp"
#include "LaserLineInitialization.hpp"
#include "SessionObjectPolar.hpp"
#include "SessionLaserFactory.hpp"
#include "AngleMath.hpp"
#include "SoundEffectEnqueue.hpp"
#include <string.h>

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

// The polar result occupies the XY prefix of the final endpoint snapshot.
struct LaserBoundaryEndpoint
{
    SessionObjectPolarPair xy;
    float z;
};
typedef char LaserBoundaryEndpointLayout[(
    sizeof(LaserBoundaryEndpoint) == sizeof(CameraVector) &&
    offsetof(LaserBoundaryEndpoint, z) == offsetof(CameraVector, z)) ? 1 : -1];

__forceinline bool PointWithinBounds(const LaserBoundaryEndpoint &point, float margin)
{
    return !(point.xy.x + margin <= kLeft || point.xy.x - margin >= kRight ||
        point.xy.y + margin <= kTop || point.xy.y - margin >= kBottom);
}
}

int LaserLineInf::Slot40()
{
    LaserLineBoundaryStateView &state =
        *reinterpret_cast<LaserLineBoundaryStateView *>(this);
    LaserBoundaryEndpoint endpoint;
    endpoint.xy.SetPolar(angle, length);
    endpoint.xy.x = position.x + endpoint.xy.x;
    endpoint.xy.y = position.y + endpoint.xy.y;
    endpoint.z = 0.0f;
    // The endpoint has no extent. Unordered components do not by themselves
    // place it outside the rectangle or select a side for emission.
    if (PointWithinBounds(endpoint, 0.0f))
    {
    noBoundary:
        return 0;
    }

    int crossedBoundary = 0;
    if ((state.edgeFlags & 1) && endpoint.xy.y < kTop)
    {
        if (!(state.edgeFlags & 0x10))
        {
            LaserLineInitialDataView &settings =
                *reinterpret_cast<LaserLineInitialDataView *>(extension.bytes);
            memcpy(&settings.position, &endpoint, sizeof(endpoint));
            settings.position.y = -settings.position.y;
            settings.angle = -angle;
            settings.speed = state.boundarySpeed;
            reinterpret_cast<const SessionLaserFactorySettingsView *>(&settings)->CreateSessionLaser(0);
        }
        crossedBoundary = 1;
    }
    if ((state.edgeFlags & 2) && endpoint.xy.y > kBottom)
    {
        if (!(state.edgeFlags & 0x10))
        {
            LaserLineInitialDataView &settings =
                *reinterpret_cast<LaserLineInitialDataView *>(extension.bytes);
            memcpy(&settings.position, &endpoint, sizeof(endpoint));
            settings.position.y = static_cast<float>(kHeight - settings.position.y);
            settings.angle = -angle;
            settings.speed = state.boundarySpeed;
            reinterpret_cast<const SessionLaserFactorySettingsView *>(&settings)->CreateSessionLaser(0);
        }
        crossedBoundary = 1;
    }
    if ((state.edgeFlags & 4) && static_cast<float>(kLeft) > endpoint.xy.x)
    {
        if (!(state.edgeFlags & 0x10))
        {
            LaserLineInitialDataView &settings =
                *reinterpret_cast<LaserLineInitialDataView *>(extension.bytes);
            memcpy(&settings.position, &endpoint, sizeof(endpoint));
            settings.position.x = static_cast<float>(-settings.position.x - kWidth);
            settings.angle = NormalizeAngle(static_cast<float>(-angle - kPi));
            settings.speed = state.boundarySpeed;
            reinterpret_cast<const SessionLaserFactorySettingsView *>(&settings)->CreateSessionLaser(0);
        }
        crossedBoundary = 1;
    }

    if ((state.edgeFlags & 8) && static_cast<float>(kRight) < endpoint.xy.x)
    {
        if (!(state.edgeFlags & 0x10))
        {
            LaserLineInitialDataView &settings =
                *reinterpret_cast<LaserLineInitialDataView *>(extension.bytes);
            memcpy(&settings.position, &endpoint, sizeof(endpoint));
            settings.position.x = static_cast<float>(kWidth - settings.position.x);
            settings.angle = NormalizeAngle(static_cast<float>(-angle - kPi));
            settings.speed = state.boundarySpeed;
            reinterpret_cast<const SessionLaserFactorySettingsView *>(&settings)->CreateSessionLaser(0);
        }
    }
    else if (!crossedBoundary)
        goto noBoundary;

    int followupSound = reinterpret_cast<const LaserLineInitialDataView *>(extension.bytes)->followupSound;
    state.boundaryState &= ~0x100u;
    if (followupSound >= 0)
        QueueMenuSound(static_cast<int>(state.edgeFlags), followupSound);
    return 1;
}
