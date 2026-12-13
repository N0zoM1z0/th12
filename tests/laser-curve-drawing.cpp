#include "LaserCurveNodeFields.hpp"
#include "SceneAnimationVmDrawing.hpp"
#include "AnimationDrawingViews.hpp"
#include <assert.h>
#include <math.h>
#include <string.h>

RenderBatchView *g_RenderBatch;
namespace
{
RenderBatchView *rendererA = reinterpret_cast<RenderBatchView *>(0x10000);
RenderBatchView *rendererB = reinterpret_cast<RenderBatchView *>(0x20000);
LaserCurveInf *curve;
RenderVertex *expectedVertices;
unsigned int expectedCount;
int stripCalls, tailCalls;

bool Near(float a, float b) { return fabs(a - b) < 0.001f; }
void Examples()
{
    union { double alignment; unsigned char bytes[sizeof(LaserCurveInf)]; } storage;
    memset(&storage, 0, sizeof(storage));
    curve = reinterpret_cast<LaserCurveInf *>(storage.bytes);
    LaserCurveGeometryFields &geometry = *reinterpret_cast<LaserCurveGeometryFields *>(curve);
    LaserCurveNodeView nodes[3];
    RenderVertex vertices[7];
    memset(nodes, 0, sizeof(nodes));
    memset(vertices, 0xa5, sizeof(vertices));
    RenderVertex guard = vertices[6];
    curve->nodes = reinterpret_cast<SessionTransitionNodeView *>(nodes);
    curve->storagefa0 = vertices;
    geometry.stripWidth = 10;
    geometry.nodeCount = 3;
    curve->firstTime.current = 3;
    AnimationDrawVmView &draw = *reinterpret_cast<AnimationDrawVmView *>(&curve->firstVm);
    draw.corners[0].v = 0.25f;
    draw.corners[2].v = 0.75f;
    for (int i = 0; i < 3; ++i)
    {
        nodes[i].position.x = 10.0f * i;
        nodes[i].position.y = 20;
        nodes[i].position.z = 8 + static_cast<float>(i);
        nodes[i].segmentLength = 4;
    }
    expectedVertices = vertices;
    expectedCount = 6;
    g_RenderBatch = rendererA;
    stripCalls = tailCalls = 0;
    assert(curve->LaserCurveInf::Slot0c() == 0);
    assert(stripCalls == 1 && tailCalls == 1);
    for (int i = 0; i < 3; ++i)
    {
        RenderVertex &a = vertices[i * 2], &b = vertices[i * 2 + 1];
        assert(Near(a.x, 224.0f + i * 10) && Near(b.x, a.x));
        assert(Near(a.y, 41) && Near(b.y, 31));
        assert(a.z == 0 && b.z == 0 && a.rhw == 1 && b.rhw == 1);
        assert(a.color == 0xffffffffu && b.color == 0xffffffffu);
        assert(a.u == i * 0.5f && b.u == a.u);
        assert(a.v == 0.25f && b.v == 0.75f);
    }
    assert(!memcmp(&vertices[6], &guard, sizeof(guard)));
    assert(curve->secondVm.position.x == 244 && curve->secondVm.position.y == 36);
    assert(curve->secondVm.position.z == 10);

    // The shortest angular arc straddles +pi/-pi, not the zero-angle seam.
    nodes[0].angle = 2.96705972839f;
    nodes[1].angle = -2.96705972839f;
    geometry.nodeCount = 2;
    curve->firstTime.current = 3;
    expectedCount = 4;
    g_RenderBatch = rendererA;
    stripCalls = tailCalls = 0;
    assert(curve->LaserCurveInf::Slot0c() == 0);
    assert(stripCalls == 1 && tailCalls == 0);
    assert(Near(vertices[2].x, 234) && Near(vertices[2].y, 31));
    assert(Near(vertices[3].x, 234) && Near(vertices[3].y, 41));
    assert(vertices[2].u == 1 && vertices[3].u == 1);

    geometry.nodeCount = 0;
    expectedCount = 0;
    g_RenderBatch = rendererA;
    stripCalls = tailCalls = 0;
    assert(curve->LaserCurveInf::Slot0c() == 0);
    assert(stripCalls == 1 && tailCalls == 0);
}
}
int __stdcall DrawSceneAnimationVertexStrip(RenderBatchView *renderer, SceneAnimationVmView *vm,
    const RenderVertex *vertices, unsigned int count)
{
    assert(renderer == rendererA && vm == &curve->firstVm);
    assert(vertices == expectedVertices && count == expectedCount);
    ++stripCalls;
    g_RenderBatch = rendererB;
    return -1; // The draw owner does not propagate the renderer result.
}
int __stdcall DrawSceneAnimationVm(RenderBatchView *renderer, SceneAnimationVmView *vm)
{
    assert(renderer == rendererB && vm == &curve->secondVm && stripCalls == 1);
    ++tailCalls;
    return -1;
}
int main() { Examples(); return 0; }
