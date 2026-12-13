#pragma once
#include "LaserDataConstruction.hpp"
#include "SessionActorEmission.hpp"

// Physical projection of the infinite-family control cursor and its 18
// packed instructions. The nominal extension type and unused words stay open.
struct LaserInfiniteControlFields
{
    unsigned char unknown000[0x42c];
    int controlIndex;
    unsigned int controlFlags;
    unsigned char unknown434[0x44c - 0x434];
    int protection;
    unsigned char unknown450[0x4ac - 0x450];
    SessionActorEmissionControl controls[18];
};
typedef char LaserInfiniteControlLayout[(
    offsetof(LaserInfiniteControlFields, controlIndex) == 0x42c &&
    offsetof(LaserInfiniteControlFields, controlFlags) == 0x430 &&
    offsetof(LaserInfiniteControlFields, protection) == 0x44c &&
    offsetof(LaserInfiniteControlFields, controls) == 0x4ac &&
    offsetof(LaserInfiniteInf, firstVm) + offsetof(SceneAnimationVmView, flags) == 0xadc) ? 1 : -1];
