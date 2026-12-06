#pragma once
#include "LaserDataConstruction.hpp"

struct LaserInfiniteInitialDataView
{
    CameraVector position;
    unsigned char unknown00c[0xc];
    float angle;
    unsigned int unknown01c;
    float value020, length;
    unsigned int unknown028;
    float speed;
    unsigned char unknown030[0x10];
    int sound;
    unsigned int unknown044, id;
    float offsetDistance;
    short descriptor, variant;
    unsigned char unknown054[0x208 - 0x54];
};
struct LaserCurveInitialDataView
{
    CameraVector position;
    float angle, value010, speed;
    short descriptor, variant;
    int nodeCount;
    float offsetDistance;
    unsigned int flags;
    unsigned char unknown028[0x1d8 - 0x28];
    int sound;
    int followupSound;
};
typedef char LaserFamilyInitialDataLayout[(
    sizeof(LaserInfiniteInitialDataView) == 0x208 &&
    offsetof(LaserInfiniteInitialDataView, angle) == 0x18 &&
    offsetof(LaserInfiniteInitialDataView, length) == 0x24 &&
    offsetof(LaserInfiniteInitialDataView, speed) == 0x2c &&
    offsetof(LaserInfiniteInitialDataView, sound) == 0x40 &&
    offsetof(LaserInfiniteInitialDataView, id) == 0x48 &&
    offsetof(LaserInfiniteInitialDataView, descriptor) == 0x50 &&
    sizeof(LaserCurveInitialDataView) == 0x1e0 &&
    offsetof(LaserCurveInitialDataView, descriptor) == 0x18 &&
    offsetof(LaserCurveInitialDataView, nodeCount) == 0x1c &&
    offsetof(LaserCurveInitialDataView, offsetDistance) == 0x20 &&
    offsetof(LaserCurveInitialDataView, flags) == 0x24 &&
    offsetof(LaserCurveInitialDataView, sound) == 0x1d8 &&
    offsetof(LaserCurveInitialDataView, followupSound) == 0x1dc) ? 1 : -1];
