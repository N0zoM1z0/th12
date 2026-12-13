#include "LaserCurveNodeFields.hpp"
#include "SceneAnimationVmDrawing.hpp"
#include "AnimationDrawingViews.hpp"
#include "SessionObjectPolar.hpp"
#include "AngleMath.hpp"

namespace
{

// Each edge normal is normalized separately; averaging the raw node angles
// would change the strip at the +/-pi seam.
__forceinline float BlendCurveEdge(float current, const LaserCurveNodeView *previousNode, bool positive)
{
    current = NormalizeAngle(current);
    float previous = NormalizeAngle(positive ?
        static_cast<float>(previousNode->angle + static_cast<double>(1.5707963267948966f)) :
        static_cast<float>(previousNode->angle - static_cast<double>(1.5707963267948966f)));
    float delta = previous - current;
    if (delta > static_cast<double>(3.1415926535897932f))
        delta = static_cast<float>(previous - (current + static_cast<double>(6.2831853071795864f)));
    else if (current - previous > static_cast<double>(3.1415926535897932f))
        delta = static_cast<float>(previous - (current - static_cast<double>(6.2831853071795864f)));
    delta = NormalizeAngle(delta);
    delta = NormalizeAngle(static_cast<float>(delta * 0.5));
    return static_cast<float>(delta + current);
}
__forceinline void PlaceCurveVertex(RenderVertex &vertex, const LaserCurveNodeView &node,
    float angle, float halfWidth)
{
    reinterpret_cast<SessionObjectPolarPair *>(&vertex)->SetPolar(angle, halfWidth);
    vertex.x = node.position.x + vertex.x;
    vertex.y = node.position.y + vertex.y;
    vertex.x = static_cast<float>(vertex.x + 32.0 + 192.0);
    vertex.y = static_cast<float>(vertex.y + 16.0);
    vertex.z = 0.0f;
}
}

int LaserCurveInf::Slot0c()
{
    LaserCurveGeometryFields &geometry = *reinterpret_cast<LaserCurveGeometryFields *>(this);
    RenderVertex *vertex = static_cast<RenderVertex *>(storagefa0);
    LaserCurveNodeView *node = reinterpret_cast<LaserCurveNodeView *>(nodes);
    AnimationDrawVmView &draw = *reinterpret_cast<AnimationDrawVmView *>(&firstVm);
    float u = 0.0f;
    for (int index = 0; index < geometry.nodeCount; ++index, ++node)
    {
        vertex->color = 0xffffffffu;
        vertex->rhw = 1.0f;
        vertex->u = u;
        vertex->v = draw.corners[0].v;
        float edge = static_cast<float>(static_cast<double>(1.5707963267948966f) + node->angle);
        if (index)
            edge = BlendCurveEdge(edge, node - 1, true);
        edge = NormalizeAngle(edge);
        PlaceCurveVertex(*vertex, *node, edge, static_cast<float>(geometry.stripWidth * 0.5));
        ++vertex;

        vertex->color = 0xffffffffu;
        vertex->rhw = 1.0f;
        vertex->u = u;
        vertex->v = draw.corners[2].v;
        edge = static_cast<float>(node->angle - static_cast<double>(1.5707963267948966f));
        if (index)
            edge = BlendCurveEdge(edge, node - 1, false);
        edge = NormalizeAngle(edge);
        PlaceCurveVertex(*vertex, *node, edge, static_cast<float>(geometry.stripWidth * 0.5));
        ++vertex;
        u = static_cast<float>(1.0 / (geometry.nodeCount - 1) + u);
    }
    RenderBatchView *volatile &renderer = g_RenderBatch;
    DrawSceneAnimationVertexStrip(renderer, &firstVm,
        static_cast<RenderVertex *>(storagefa0), geometry.nodeCount * 2);
    if (firstTime.current <= geometry.nodeCount)
    {
        const LaserCurveNodeView &tail = reinterpret_cast<LaserCurveNodeView *>(nodes)[geometry.nodeCount - 1];
        secondVm.position.x = static_cast<float>(tail.position.x + 32.0 + 192.0);
        secondVm.position.y = static_cast<float>(tail.position.y + 16.0);
        secondVm.position.z = tail.position.z;
        DrawSceneAnimationVm(renderer, &secondVm);
    }
    return 0;
}
