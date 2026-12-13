#pragma once
#include "LaserDataConstruction.hpp"
#include "SessionObjectTransition.hpp"

// Physical view of the live curve nodes. The last float is initialized from
// speed and subsequently consumed as the segment length by contact tests.
struct LaserCurveNodeView
{
    CameraVector position;
    float angle, segmentLength;
};
struct LaserCurveGeometryFields
{
    unsigned char unknown000[0x464];
    float stripWidth;
    unsigned char unknown468[8];
    int nodeCount;
};
typedef char LaserCurveNodeLayout[(sizeof(LaserCurveNodeView) == sizeof(SessionTransitionNodeView) &&
    offsetof(LaserCurveNodeView, angle) == 0xc &&
    offsetof(LaserCurveNodeView, segmentLength) == 0x10 &&
    offsetof(LaserCurveGeometryFields, stripWidth) == 0x464 &&
    offsetof(LaserCurveGeometryFields, nodeCount) == 0x470) ? 1 : -1];
