#include "LaserDataConstruction.hpp"
#include "StageTween.hpp"
#include <assert.h>
#include <math.h>
#include <string.h>

float g_AnimationTimeScale = 1.0f;

namespace
{
union Storage
{
    double alignment;
    unsigned char bytes[sizeof(LaserCurveInf)];
};
float &FloatAt(LaserCurveInf &laser, unsigned int offset)
{
    return *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(&laser) + offset);
}
int &IntAt(LaserCurveInf &laser, unsigned int offset)
{
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&laser) + offset);
}
StageTimerView &TimerAt(LaserCurveInf &laser, unsigned int offset)
{
    return *reinterpret_cast<StageTimerView *>(reinterpret_cast<unsigned char *>(&laser) + offset);
}
void Run()
{
    Storage storage;
    memset(&storage, 0, sizeof(storage));
    LaserCurveInf &laser = *reinterpret_cast<LaserCurveInf *>(storage.bytes);
    IntAt(laser, 0x430) = 0x48;
    IntAt(laser, 0x114) = 3;
    FloatAt(laser, 0x100) = 4;
    FloatAt(laser, 0x104) = 0.5f;
    FloatAt(laser, 0x74) = 2;
    FloatAt(laser, 0x64) = 23;
    StageTimerView &turn = TimerAt(laser, 0xec);
    SetStageTimer(&turn, 0);
    g_AnimationTimeScale = 0.5f;
    assert(laser.LaserCurveInf::Slot30() == 0);
    assert(laser.angle == 0.25f && FloatAt(laser, 0x74) == 4);
    assert(fabs(FloatAt(laser, 0x5c) - 4 * cos(0.25)) < 0.00001);
    assert(fabs(FloatAt(laser, 0x60) - 4 * sin(0.25)) < 0.00001);
    assert(FloatAt(laser, 0x64) == 23);
    assert(turn.current == 0 && turn.fraction == 0.5f && IntAt(laser, 0x430) == 0x48);
    SetStageTimer(&turn, 3);
    Storage saved = storage;
    assert(laser.LaserCurveInf::Slot30() == 1);
    *reinterpret_cast<int *>(saved.bytes + 0x430) = 0x40;
    assert(memcmp(saved.bytes, storage.bytes, sizeof(storage.bytes)) == 0);

    StageTimerView &wait = TimerAt(laser, 0x2f4);
    // The control-12 timer starts at 0x84 + 12*0x34 = 0x2f4.
    SetStageTimer(&wait, 2);
    IntAt(laser, 0x430) = 0x440;
    g_AnimationTimeScale = 1;
    assert(laser.LaserCurveInf::Slot50() == 0 && wait.current == 1 && IntAt(laser, 0x430) == 0x440);
    assert(laser.LaserCurveInf::Slot50() == 1 && wait.current == 0 && IntAt(laser, 0x430) == 0x40);
}
}
int main() { Run(); return 0; }
