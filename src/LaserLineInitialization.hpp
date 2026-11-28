#pragma once
#include "LaserDataConstruction.hpp"

struct LaserLineInitialDataView
{
    CameraVector position;
    float angle;
    unsigned int unknown010;
    float length;
    unsigned int unknown018;
    float value01c, speed;
    short descriptor, variant;
    float offsetDistance;
    unsigned char unknown02c[0x1e0 - 0x2c];
    int sound;
    unsigned int unknown1e4;
};
typedef char LaserLineInitialDataLayout[(
    sizeof(LaserLineInitialDataView) == 0x1e8 &&
    offsetof(LaserLineInitialDataView, length) == 0x14 &&
    offsetof(LaserLineInitialDataView, speed) == 0x20 &&
    offsetof(LaserLineInitialDataView, descriptor) == 0x24 &&
    offsetof(LaserLineInitialDataView, variant) == 0x26 &&
    offsetof(LaserLineInitialDataView, offsetDistance) == 0x28 &&
    offsetof(LaserLineInitialDataView, sound) == 0x1e0) ? 1 : -1];
