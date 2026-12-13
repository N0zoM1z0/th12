#include "LaserDataConstruction.hpp"
#include "SessionObjectTransition.hpp"
#include "SessionObjectGeometry.hpp"
#include "LaserAreaEmission.hpp"
#include <string.h>

// Slot +18 selects by an axis-aligned rectangle, unlike the adjacent radius
// operation. The second input supplies full width and height.
int LaserCurveInf::Slot18(const CameraVector *center, const CameraVector *size,
    unsigned int itemFlags, int respectProtection)
{
    int hits = 0;
    if (respectProtection && protection) goto Finish;
    {
        SessionObjectTransitionView &object = *reinterpret_cast<SessionObjectTransitionView *>(this);
        unsigned char selected[256];
        memset(selected, 0, sizeof(selected));
        SessionTransitionNodeView *node = nodes;
        float halfWidth = static_cast<float>(size->x * 0.5);
        float halfHeight = static_cast<float>(0.5 * size->y);
        float left = center->x - halfWidth;
        float top = center->y - halfHeight;
        float right = center->x + halfWidth;
        float bottom = halfHeight + center->y;
        int count = 0;
        for (; count < object.nodeCount; ++count, ++node)
        {
            CameraVector at = node->position;
            if (!(left > at.x) && !(right < at.x) &&
                !(top > at.y) && !(bottom < at.y))
            {
                ++hits;
                selected[count] = 1;
                if (count % 3 == 0)
                {
                    if (itemFlags != static_cast<unsigned int>(count % 3) &&
                        !IsSessionObjectPositionOutside(&at, 32.0f, 32.0f))
                        EmitAreaItem(at);
                    EmitAreaEffect(at, object.nodeScript * 2 + 4);
                }
            }
        }
        if (!hits) goto Finish;
        if (hits >= count)
        {
            reinterpret_cast<unsigned char *>(this)[0x7c] = 1;
            goto Finish;
        }

        int index = 0;
        while (index < count && selected[index]) ++index;
        if (index)
        {
            for (int destination = 0; destination < object.nodeCount - index; ++destination)
                nodes[destination] = nodes[destination + index];
            object.nodeCount -= index;
            goto Finish;
        }

        int kept = 0;
        while (index < count && !selected[index]) { ++index; ++kept; }
        if (index >= count || !kept) goto Finish;
        while (index < count && selected[index]) ++index;
        if (index >= count)
        {
            object.nodeCount = kept;
            goto Finish;
        }
        // A hole with a surviving right tail also consumes the retained prefix.
        for (int prefix = 0; prefix < kept; ++prefix)
        {
            CameraVector at = nodes[prefix].position;
            if (prefix % 3 == 0)
            {
                if (itemFlags != static_cast<unsigned int>(prefix % 3) &&
                    !IsSessionObjectPositionOutside(&at, 32.0f, 32.0f))
                    EmitAreaItem(at);
                EmitAreaEffect(at, object.nodeScript * 2 + 4);
            }
        }
        for (int destination = 0; destination < object.nodeCount - index; ++destination)
            nodes[destination] = nodes[destination + index];
        object.nodeCount -= index;
    }
Finish:
    return hits;
}
