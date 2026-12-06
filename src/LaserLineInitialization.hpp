#pragma once
#include "LaserDataConstruction.hpp"

struct LaserLineInitialDataView
{
    CameraVector position;
    float angle;
    float value010;
    float length;
    float value018;
    float value01c, speed;
    short descriptor, variant;
    float offsetDistance;
    unsigned int flags;
    unsigned char unknown030[0x1e0 - 0x30];
    int sound;
    int followupSound; // signed -1 sentinel; played after a boundary transition
};
typedef char LaserLineInitialDataLayout[(
    sizeof(LaserLineInitialDataView) == 0x1e8 &&
    offsetof(LaserLineInitialDataView, length) == 0x14 &&
    offsetof(LaserLineInitialDataView, speed) == 0x20 &&
    offsetof(LaserLineInitialDataView, descriptor) == 0x24 &&
    offsetof(LaserLineInitialDataView, variant) == 0x26 &&
    offsetof(LaserLineInitialDataView, offsetDistance) == 0x28 &&
    offsetof(LaserLineInitialDataView, flags) == 0x2c &&
    offsetof(LaserLineInitialDataView, sound) == 0x1e0 &&
    offsetof(LaserLineInitialDataView, followupSound) == 0x1e4) ? 1 : -1];
