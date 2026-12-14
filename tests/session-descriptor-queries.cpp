#include "SessionDescriptorQueries.hpp"
#include "SessionDistortion.hpp"
#include "SessionActorEmissionFields.hpp"
#include "StageSceneObjects.hpp"
#include <assert.h>
#include <string.h>
#include <limits.h>

StageDistortionGateView *g_StageDistortionGate;
LaserAnimationDescriptorView g_LaserAnimationDescriptors[4];

int main()
{
    SessionDistortionFields gates[2];
    memset(gates, 0xa5, sizeof(gates));
    gates[0].index = -17;
    gates[1].index = INT_MAX;
    unsigned char gateSnapshot[sizeof(gates)];
    memcpy(gateSnapshot, gates, sizeof(gates));
    for (int i = 0; i < 2; ++i)
    {
        g_StageDistortionGate = reinterpret_cast<StageDistortionGateView *>(&gates[i]);
        assert(GetSessionDistortionIndex() == gates[i].index);
    }
    assert(!memcmp(gateSnapshot, gates, sizeof(gates)));
    const int scripts[] = {-1, 0, 71, INT_MIN};
    const unsigned int extents[] = {0x80000000u, 0x41800000u, 0xbf400000u, 0x7fc12345u};
    memset(g_LaserAnimationDescriptors, 0xa5, sizeof(g_LaserAnimationDescriptors));
    for (int i = 0; i < 4; ++i)
    {
        g_LaserAnimationDescriptors[i].script = scripts[i];
        SessionActorEmissionDescriptor &row =
            *reinterpret_cast<SessionActorEmissionDescriptor *>(&g_LaserAnimationDescriptors[i]);
        memcpy(&row.extent, &extents[i], 4);
    }
    unsigned char descriptorSnapshot[sizeof(g_LaserAnimationDescriptors)];
    memcpy(descriptorSnapshot, g_LaserAnimationDescriptors, sizeof(descriptorSnapshot));
    for (int i = 0; i < 4; ++i)
    {
        assert(GetSessionEmissionScript(i) == scripts[i]);
        float extent = GetSessionEmissionExtent(i);
        unsigned int bits;
        memcpy(&bits, &extent, 4);
        assert(bits == extents[i]);
    }
    assert(!memcmp(descriptorSnapshot, g_LaserAnimationDescriptors, sizeof(descriptorSnapshot)));
    return 0;
}
