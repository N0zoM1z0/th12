#include "SessionDescriptorQueries.hpp"
#include "SessionDistortion.hpp"
#include "SessionActorEmissionFields.hpp"
#include "StageSceneObjects.hpp"

int __stdcall GetSessionDistortionIndex()
{
    return reinterpret_cast<const SessionDistortionFields *>(g_StageDistortionGate)->index;
}

int __stdcall GetSessionEmissionScript(int index)
{
    return g_LaserAnimationDescriptors[index].script;
}

float __stdcall GetSessionEmissionExtent(int index)
{
    return EmissionDescriptor(index).extent;
}
