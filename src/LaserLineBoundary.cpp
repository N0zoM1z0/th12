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

const float kPi = 3.1415927410125732f;
const double kLeft = -192.0;
const double kRight = 192.0;
const double kTop = 0.0;
const double kBottom = 448.0;
const double kWidth = 384.0;
const double kHeight = 896.0;
}

int LaserLineInf::Slot40()
{
    LaserLineBoundaryStateView &state =
        *reinterpret_cast<LaserLineBoundaryStateView *>(this);
    LaserLineInitialDataView &settings =
        *reinterpret_cast<LaserLineInitialDataView *>(extension.bytes);

    SessionObjectPolarPair direction;
    direction.SetPolar(angle, length);
    const float endX = position.x + direction.x;
    const float endY = position.y + direction.y;
    // Only strict interior points are untouched. The edge flags select which
    // reflected/translated copy is emitted when the endpoint crosses a side.
    if (endX > kLeft && endX < kRight && endY > kTop && endY < kBottom)
        return 0;

    bool crossedBoundary = false;
    if ((state.edgeFlags & 1) && endY < kTop)
    {
        if (!(state.edgeFlags & 0x10))
        {
            settings.position.x = endX;
            settings.position.y = -endY;
            settings.position.z = 0.0f;
            settings.angle = -angle;
            settings.speed = state.boundarySpeed;
            reinterpret_cast<const SessionLaserFactorySettingsView *>(&settings)->CreateSessionLaser(0);
        }
        crossedBoundary = true;
    }
    if ((state.edgeFlags & 2) && endY > kBottom)
    {
        if (!(state.edgeFlags & 0x10))
        {
            settings.position.x = endX;
            settings.position.y = static_cast<float>(kHeight - endY);
            settings.position.z = 0.0f;
            settings.angle = -angle;
            settings.speed = state.boundarySpeed;
            reinterpret_cast<const SessionLaserFactorySettingsView *>(&settings)->CreateSessionLaser(0);
        }
        crossedBoundary = true;
    }
    if ((state.edgeFlags & 4) && endX < kLeft)
    {
        if (!(state.edgeFlags & 0x10))
        {
            settings.position.x = static_cast<float>(-endX - kWidth);
            settings.position.y = endY;
            settings.position.z = 0.0f;
            settings.angle = NormalizeAngle(-angle - kPi);
            settings.speed = state.boundarySpeed;
            reinterpret_cast<const SessionLaserFactorySettingsView *>(&settings)->CreateSessionLaser(0);
        }
        crossedBoundary = true;
    }

    if ((state.edgeFlags & 8) && endX > kRight)
    {
        if (!(state.edgeFlags & 0x10))
        {
            settings.position.x = static_cast<float>(kWidth - endX);
            settings.position.y = endY;
            settings.position.z = 0.0f;
            settings.angle = NormalizeAngle(-angle - kPi);
            settings.speed = state.boundarySpeed;
            reinterpret_cast<const SessionLaserFactorySettingsView *>(&settings)->CreateSessionLaser(0);
        }
        crossedBoundary = true;
    }

    if (!crossedBoundary)
        return 0;

    state.boundaryState &= ~0x100u;
    if (settings.followupSound >= 0)
        QueueMenuSound(static_cast<int>(state.edgeFlags), settings.followupSound);
    return 1;
}
