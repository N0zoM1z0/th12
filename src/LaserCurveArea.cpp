#include "LaserDataConstruction.hpp"
#include "SessionObjectTransition.hpp"
#include "SessionObjectGeometry.hpp"
#include "LaserAreaEmission.hpp"
#include <string.h>

int LaserCurveInf::ApplyArea(const CameraVector *center, float radius,
    unsigned int flags, int respectProtection)
{
    if (respectProtection && protection) return 0;
    SessionObjectTransitionView &object = *reinterpret_cast<SessionObjectTransitionView *>(this);
    unsigned char selected[256];
    memset(selected, 0, sizeof(selected));
    radius *= radius;
    SessionTransitionNodeView *node = nodes;
    int count = 0, hits = 0;
    for (; count < object.nodeCount; ++count, ++node)
    {
        CameraVector at = node->position;
        float dx = center->x - at.x, dy = center->y - at.y;
        float squared = dx * dx + dy * dy;
        if (!(radius < squared))
        {
            ++hits;
            selected[count] = 1;
            if (count % 3 == 0)
            {
                if (flags && !IsSessionObjectPositionOutside(&at, 32.0f, 32.0f))
                    EmitAreaItem(at);
                EmitAreaEffect(at, object.nodeScript * 2 + 4);
            }
        }
    }
    if (!hits) return 0;
    if (hits >= count)
    {
        reinterpret_cast<unsigned char *>(this)[0x7c] = 1;
        return hits;
    }

    int index = 0;
    while (index < count && selected[index]) ++index;
    if (!index)
    {
        int kept = 0;
        while (index < count && !selected[index]) { ++index; ++kept; }
        if (index >= count || !kept) return hits;
        while (index < count && selected[index]) ++index;
        if (index >= count)
        {
            object.nodeCount = kept;
            return hits;
        }
        for (int prefix = 0; prefix < kept; ++prefix)
        {
            CameraVector at = nodes[prefix].position;
            if (prefix % 3) continue;
            if (flags && !IsSessionObjectPositionOutside(&at, 32.0f, 32.0f))
                EmitAreaItem(at);
            EmitAreaEffect(at, object.nodeScript * 2 + 4);
        }
    }
    for (int destination = 0; destination < object.nodeCount - index; ++destination)
        nodes[destination] = nodes[destination + index];
    object.nodeCount -= index;
    return hits;
}
