#include "SecondaryPositionAccess.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
int main()
{
    SecondaryReferenceStateView *references = static_cast<SecondaryReferenceStateView *>(calloc(1, sizeof(*references)));
    SecondaryActorConstructionView *actor = static_cast<SecondaryActorConstructionView *>(calloc(1, sizeof(*actor)));
    assert(references && actor);
    assert(GetSecondaryReferencePosition(references) == &references->position);
    assert(GetSecondaryActorWorldPosition(actor) == &actor->state.world.position);
    GetSecondaryReferencePosition(references)->x = 12.5f;
    GetSecondaryActorWorldPosition(actor)->z = -8.0f;
    assert(references->position.x == 12.5f && actor->state.world.position.z == -8.0f);
    assert(actor->state.snapshot.position.z == 0 && actor->state.local.position.z == 0);
    CameraVector first = {12.5f, -7.0f, 9.0f}, second = {3.5f, 2.0f, -1.0f}, result;
    assert(SubtractCameraVectors(&result, &first, &second) == &result);
    assert(result.x == 9.0f && result.y == -9.0f && result.z == 10.0f);
    CameraVector alias = first;
    assert(SubtractCameraVectors(&alias, &alias, &second) == &alias);
    assert(!memcmp(&alias, &result, sizeof(alias)));
    alias = second;
    assert(SubtractCameraVectors(&alias, &first, &alias) == &alias);
    assert(!memcmp(&alias, &result, sizeof(alias)));
    assert(SubtractCameraVectors(&alias, &alias, &alias) == &alias);
    assert(alias.x == 0 && alias.y == 0 && alias.z == 0);
    free(actor); free(references);
    return 0;
}
