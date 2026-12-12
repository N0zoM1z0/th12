#include "LaserDataConstruction.hpp"
#include "LaserLineInitialization.hpp"
#include "SessionLaserFactory.hpp"
#include "SoundEffectEnqueue.hpp"
#include <assert.h>
#include <float.h>
#include <math.h>
#include <string.h>

float g_AnimationTimeScale = 1.0f;

namespace
{
struct LaserLineBoundaryStateView
{
    unsigned char unknown000[0x168];
    float boundarySpeed;
    unsigned char unknown16c[0x18];
    unsigned int edgeFlags;
    unsigned char unknown188[0x430 - 0x188];
    unsigned int boundaryState;
};
LaserLineInitialDataView g_Captured[8];
int g_Families[8];
int g_Creatures;
int g_Sounds[8];
int g_SoundCount;
unsigned int *g_DisableRightAfterSpawn;

bool Near(float a, float b) { return fabsf(a - b) < 0.002f; }

union LaserLineStorage
{
    unsigned int alignment;
    unsigned char bytes[sizeof(LaserLineInf)];
};

void Reset(LaserLineInf *laser, float x, float y, float angle, float length,
           unsigned int flags, float speed, int followupSound = -1)
{
    memset(laser, 0, sizeof(LaserLineInf));
    laser->position.x = x;
    laser->position.y = y;
    laser->position.z = 0.0f;
    laser->angle = angle;
    laser->length = length;
    LaserLineBoundaryStateView &state =
        *reinterpret_cast<LaserLineBoundaryStateView *>(laser);
    state.boundarySpeed = speed;
    state.edgeFlags = flags;
    state.boundaryState = 0x1ff;
    LaserLineInitialDataView &settings =
        *reinterpret_cast<LaserLineInitialDataView *>(laser->extension.bytes);
    memset(&settings, 0, sizeof(settings));
    settings.descriptor = 17;
    settings.variant = 9;
    settings.followupSound = followupSound;
    g_Creatures = 0;
    g_SoundCount = 0;
    g_DisableRightAfterSpawn = 0;
}

void CheckSpawn(int index, float x, float y, float angle, float speed)
{
    assert(index < g_Creatures);
    assert(g_Families[index] == 0);
    assert(Near(g_Captured[index].position.x, x));
    assert(Near(g_Captured[index].position.y, y));
    assert(Near(g_Captured[index].position.z, 0.0f));
    assert(Near(g_Captured[index].angle, angle));
    assert(Near(g_Captured[index].speed, speed));
    assert(g_Captured[index].descriptor == 17);
    assert(g_Captured[index].variant == 9);
}

void InsideAndUnselectedEdges()
{
    LaserLineStorage storage;
    LaserLineInf *laser = reinterpret_cast<LaserLineInf *>(storage.bytes);
    Reset(laser, 0.0f, 10.0f, 0.0f, 20.0f, 0x0f, 4.0f);
    assert(laser->LaserLineInf::Slot40() == 0);
    assert(g_Creatures == 0 && g_SoundCount == 0);

    Reset(laser, 0.0f, 440.0f, 1.57079632679f, 20.0f, 0, 4.0f);
    assert(laser->LaserLineInf::Slot40() == 0);
    assert(g_Creatures == 0 && g_SoundCount == 0);
    LaserLineBoundaryStateView &state =
        *reinterpret_cast<LaserLineBoundaryStateView *>(laser);
    assert(state.boundaryState == 0x1ff);
}

void ExactEdgesDoNotWrap()
{
    LaserLineStorage storage;
    LaserLineInf *laser = reinterpret_cast<LaserLineInf *>(storage.bytes);
    LaserLineBoundaryStateView &state =
        *reinterpret_cast<LaserLineBoundaryStateView *>(laser);

    Reset(laser, -192.0f, 100.0f, 0.0f, 0.0f, 4, 5.0f);
    assert(laser->LaserLineInf::Slot40() == 0);
    assert(g_Creatures == 0 && state.boundaryState == 0x1ff);

    Reset(laser, 192.0f, 100.0f, 0.0f, 0.0f, 8, 5.0f);
    assert(laser->LaserLineInf::Slot40() == 0);
    assert(g_Creatures == 0 && state.boundaryState == 0x1ff);

    Reset(laser, 0.0f, 0.0f, 0.0f, 0.0f, 1, 5.0f);
    assert(laser->LaserLineInf::Slot40() == 0);
    assert(g_Creatures == 0 && state.boundaryState == 0x1ff);

    Reset(laser, 0.0f, 448.0f, 0.0f, 0.0f, 2, 5.0f);
    assert(laser->LaserLineInf::Slot40() == 0);
    assert(g_Creatures == 0 && state.boundaryState == 0x1ff);
}

void UnorderedCoordinateDoesNotMaskOtherEdges()
{
    LaserLineStorage storage;
    LaserLineInf *laser = reinterpret_cast<LaserLineInf *>(storage.bytes);
    const unsigned int nanBits = 0x7fc12345u;
    float nan;
    memcpy(&nan, &nanBits, sizeof(nan));

    Reset(laser, nan, 10.0f, 0.0f, 0.0f, 0xf, 4.0f);
    assert(laser->LaserLineInf::Slot40() == 0);
    assert(g_Creatures == 0);

    Reset(laser, nan, -10.0f, 0.0f, 0.0f, 0xf, 4.0f);
    assert(laser->LaserLineInf::Slot40() == 1);
    assert(g_Creatures == 1 && _isnan(g_Captured[0].position.x));
    assert(g_Captured[0].position.y == 10.0f && g_Captured[0].position.z == 0.0f);

    Reset(laser, 200.0f, nan, 0.0f, 0.0f, 0xf, 4.0f);
    assert(laser->LaserLineInf::Slot40() == 1);
    assert(g_Creatures == 1 && _isnan(g_Captured[0].position.y));
    assert(g_Captured[0].position.x == 184.0f && g_Captured[0].position.z == 0.0f);
}

void FourEdges()
{
    LaserLineStorage storage;
    LaserLineInf *laser = reinterpret_cast<LaserLineInf *>(storage.bytes);
    Reset(laser, 0.0f, 10.0f, -1.57079632679f, 20.0f, 1, 7.5f);
    assert(laser->LaserLineInf::Slot40() == 1);
    assert(g_Creatures == 1);
    CheckSpawn(0, 0.0f, 10.0f, 1.57079632679f, 7.5f);

    Reset(laser, 0.0f, 440.0f, 1.57079632679f, 20.0f, 2, 8.5f);
    assert(laser->LaserLineInf::Slot40() == 1);
    assert(g_Creatures == 1);
    CheckSpawn(0, 0.0f, 436.0f, -1.57079632679f, 8.5f);

    Reset(laser, 0.0f, 100.0f, 3.14159265359f, 200.0f, 4, 9.5f);
    assert(laser->LaserLineInf::Slot40() == 1);
    assert(g_Creatures == 1);
    CheckSpawn(0, -184.0f, 100.0f, 0.0f, 9.5f);

    Reset(laser, 0.0f, 100.0f, 0.0f, 200.0f, 8, 10.5f);
    assert(laser->LaserLineInf::Slot40() == 1);
    assert(g_Creatures == 1);
    CheckSpawn(0, 184.0f, 100.0f, -3.14159265359f, 10.5f);
}

void CornerReloadsFlagsAfterEmission()
{
    LaserLineStorage storage;
    LaserLineInf *laser = reinterpret_cast<LaserLineInf *>(storage.bytes);
    Reset(laser, 0.0f, 20.0f, -0.78539816339f, 300.0f, 0x09, 11.5f);
    LaserLineBoundaryStateView &state = *reinterpret_cast<LaserLineBoundaryStateView *>(laser);
    g_DisableRightAfterSpawn = &state.edgeFlags;
    assert(laser->LaserLineInf::Slot40() == 1);
    assert(g_Creatures == 1 && state.edgeFlags == 1 && state.boundaryState == 0xff);
    CheckSpawn(0, 212.132f, 192.132f, 0.78539816339f, 11.5f);
}

void CornerAndSuppression()
{
    LaserLineStorage storage;
    LaserLineInf *laser = reinterpret_cast<LaserLineInf *>(storage.bytes);
    Reset(laser, 0.0f, 20.0f, -0.78539816339f, 300.0f, 0x09, 11.5f);
    assert(laser->LaserLineInf::Slot40() == 1);
    assert(g_Creatures == 2);
    CheckSpawn(0, 212.132f, 192.132f, 0.78539816339f, 11.5f);
    CheckSpawn(1, 171.868f, -192.132f, -2.35619449019f, 11.5f);

    Reset(laser, 0.0f, 100.0f, 0.0f, 200.0f, 0x18, 12.5f, 23);
    assert(laser->LaserLineInf::Slot40() == 1);
    assert(g_Creatures == 0);
    assert(g_SoundCount == 1 && g_Sounds[0] == 23);
    LaserLineBoundaryStateView &state =
        *reinterpret_cast<LaserLineBoundaryStateView *>(laser);
    assert(state.boundaryState == 0xff);

    Reset(laser, 0.0f, 100.0f, 0.0f, 200.0f, 0x18, 12.5f, -1);
    assert(laser->LaserLineInf::Slot40() == 1);
    assert(g_Creatures == 0 && g_SoundCount == 0);
}
}

unsigned int SessionLaserFactorySettingsView::CreateSessionLaser(int family) const
{
    const void *settings = this;
    assert(g_Creatures < 8);
    g_Families[g_Creatures] = family;
    g_Captured[g_Creatures] = *static_cast<const LaserLineInitialDataView *>(settings);
    if (g_DisableRightAfterSpawn)
    {
        *g_DisableRightAfterSpawn &= ~8u;
        g_DisableRightAfterSpawn = 0;
    }
    return static_cast<unsigned int>(++g_Creatures);
}

void __fastcall QueueMenuSound(int ignoredContext, int sound)
{
    (void)ignoredContext;
    assert(g_SoundCount < 8);
    g_Sounds[g_SoundCount++] = sound;
}
void __stdcall QueueMenuSound(int sound)
{
    QueueMenuSound(0, sound);
}

int main()
{
    InsideAndUnselectedEdges();
    ExactEdgesDoNotWrap();
    UnorderedCoordinateDoesNotMaskOtherEdges();
    FourEdges();
    CornerReloadsFlagsAfterEmission();
    CornerAndSuppression();
    return 0;
}
