#include "LaserDataConstruction.hpp"
#include "StageSceneDrawing.hpp"
#include "AngleMath.hpp"

namespace
{
struct LaserDrawStateFields
{
    unsigned char unknown000[0x78];
    float value078;
};
typedef char LaserDrawStateLayout[(offsetof(LaserDrawStateFields, value078) == 0x78) ? 1 : -1];
}

int LaserLineInf::Slot0c()
{
    firstVm.position.x = static_cast<float>(position.x + 32.0 + 192.0);
    firstVm.position.y = static_cast<float>(position.y + 16.0);
    firstVm.position.z = position.z;
    SceneAnimationVmView *vm = &firstVm;
    vm->rotation.z = AddAngles(angle, 1.5707964f);
    vm->flags.value |= 4;
    DrawSceneAnimationVm(g_RenderBatch, vm);
    if (reinterpret_cast<LaserDrawStateFields *>(this)->value078 == 0.0f)
    {
        secondVm.position.x = static_cast<float>(position.x + 32.0 + 192.0);
        secondVm.position.y = static_cast<float>(position.y + 16.0);
        secondVm.position.z = position.z;
        DrawSceneAnimationVm(g_RenderBatch, &secondVm);
    }
    return 0;
}

int LaserInfiniteInf::Slot0c()
{
    firstVm.position.x = static_cast<float>(position.x + 32.0 + 192.0);
    firstVm.position.y = static_cast<float>(position.y + 16.0);
    firstVm.position.z = position.z;
    SceneAnimationVmView *vm = &firstVm;
    vm->rotation.z = AddAngles(angle, 1.5707964f);
    vm->flags.value |= 4;
    DrawSceneAnimationVm(g_RenderBatch, vm);
    if (reinterpret_cast<LaserDrawStateFields *>(this)->value078 == 0.0f)
    {
        secondVm.position.x = static_cast<float>(position.x + 32.0 + 192.0);
        secondVm.position.y = static_cast<float>(position.y + 16.0);
        secondVm.position.z = position.z;
        DrawSceneAnimationVm(g_RenderBatch, &secondVm);
    }
    return 0;
}
