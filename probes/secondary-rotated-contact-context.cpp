#include "SecondaryContactClassification.hpp"

// Independent real logical inputs; non-runnable address-anchor diagnostic.
extern "C" int __stdcall SecondaryRotatedContactProbe(const CameraVector *position,
    float angle,float width,float length)
{
    return ClassifyRotatedSecondaryContact(position, angle, width, length);
}
