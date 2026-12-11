#include "SecondaryShotSteeringUpdate.hpp"
#include "SecondaryShotMath.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "SecondaryInstructionPresentation.hpp"
#include "StageSceneObjects.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

SecondaryMasterView *g_SecondaryMaster;
MainRuntimeView g_MainRuntime = {0};
RenderBatchView *g_RenderBatch;
RandomStateView g_TextRandomState;

namespace
{
void Near(float actual, float expected)
{
    assert(fabs(static_cast<double>(actual) - expected) < 0.00001);
}

void InitShot(SecondaryShotView &shot, float speed, int frame)
{
    memset(&shot, 0, sizeof(shot));
    shot.motion.speed = speed;
    shot.time.current = frame;
}
}

int main()
{
    SecondaryMasterView *master = static_cast<SecondaryMasterView *>(calloc(1, sizeof(SecondaryMasterView)));
    SecondaryActorConstructionView *actor = static_cast<SecondaryActorConstructionView *>(calloc(1, sizeof(SecondaryActorConstructionView)));
    assert(master && actor);
    SecondaryMasterActorNodeView node;
    node.actor = reinterpret_cast<SecondaryActorDeleteView *>(actor);
    node.next = 0;
    master->first = &node;
    actor->unknown27b4 = 73;
    actor->state.world.position.x = 100.0f;

    SecondaryShotView shot;
    InitShot(shot, 9.0f, 0);
    shot.state = 2;
    shot.trackedActor = actor;
    shot.trackedSerial = 73;
    SecondaryShotView before = shot;
    assert(UpdateSecondarySteeringShot(0, &shot) == 0);
    assert(memcmp(&shot, &before, sizeof(shot)) == 0);

    // No master clears only the cached pointer and applies the ordinary cap.
    InitShot(shot, 15.95f, 0);
    shot.trackedActor = actor;
    shot.trackedSerial = 73;
    assert(UpdateSecondarySteeringShot(0, &shot) == 0);
    assert(!shot.trackedActor && shot.trackedSerial == 73);
    Near(shot.motion.speed, 16.0f);
    Near(shot.motion.angle, 0.0f);

    g_SecondaryMaster = master;
    InitShot(shot, 8.0f, 0);
    assert(UpdateSecondarySteeringShot(0, &shot) == 0);
    assert(shot.trackedActor == actor && shot.trackedSerial == 73);
    Near(shot.motion.speed, 8.2f);
    Near(shot.motion.angle, 0.0f);

    // Serial membership failure invalidates both fields, without reselecting.
    shot.trackedSerial = 74;
    assert(UpdateSecondarySteeringShot(0, &shot) == 0);
    assert(!shot.trackedActor && !shot.trackedSerial);
    Near(shot.motion.speed, 8.3f);

    // An ineligible cached actor preserves its serial.
    shot.trackedActor = actor;
    shot.trackedSerial = 73;
    actor->state.flags = 0x20;
    assert(UpdateSecondarySteeringShot(0, &shot) == 0);
    assert(!shot.trackedActor && shot.trackedSerial == 73);
    Near(shot.motion.speed, 8.4f);
    actor->state.flags = 0;

    // Strict search radius: the boundary is not acquired.
    InitShot(shot, 6.0f, 0);
    actor->state.world.position.x = 256.0f;
    assert(UpdateSecondarySteeringShot(0, &shot) == 0);
    assert(!shot.trackedActor);
    Near(shot.motion.speed, 6.1f);

    // Middle angular band preserves speed but updates the angle.
    actor->state.world.position.x = 100.0f;
    actor->state.world.position.y = 50.0f;
    InitShot(shot, 8.0f, 59);
    assert(UpdateSecondarySteeringShot(0, &shot) == 0);
    Near(shot.motion.speed, 8.0f);
    Near(shot.motion.angle, 0.03709181f);

    // Large negative angular difference decelerates and keeps its sign.
    actor->state.world.position.x = 0.0f;
    actor->state.world.position.y = -100.0f;
    InitShot(shot, 4.05f, 59);
    assert(UpdateSecondarySteeringShot(0, &shot) == 0);
    Near(shot.motion.speed, 4.0f);
    Near(shot.motion.angle, -0.12566371f);

    // Frame 60 deliberately does not clamp speed or change the angle.
    InitShot(shot, 16.0f, 60);
    shot.motion.angle = 0.25f;
    assert(UpdateSecondarySteeringShot(0, &shot) == 0);
    Near(shot.motion.speed, 16.2f);
    Near(shot.motion.angle, 0.25f);

    SecondaryMotionPair pair = {3.0f, 4.0f};
    Near(SecondaryShotPairLength(&pair), 5.0f);
    Near(SecondaryShotPairAngle(&pair), 0.92729522f);
    SecondaryMotionView motion;
    memset(&motion, 0, sizeof(motion));
    motion.position.x = 200.0f;
    motion.velocity.x = -5.0f;
    motion.velocity.y = 12.0f;
    motion.velocity.z = 300.0f;
    Near(SecondaryShotVelocityLength(&motion), 13.0f);

    g_SecondaryMaster = 0;
    free(actor);
    free(master);
    return 0;
}
