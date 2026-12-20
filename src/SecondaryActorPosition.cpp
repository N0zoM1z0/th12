#include "SecondaryActorPosition.hpp"
#include "SecondaryMotion.hpp"

void __stdcall UpdateSecondaryActorPosition(SecondaryActorConstructionState *self)
{
    CameraVector position = {
        self->offset.position.x + self->local.position.x,
        self->local.position.y + self->offset.position.y,
        self->local.position.z + self->offset.position.z
    };
    CameraVector &world = self->world.position;
    CameraVector velocity = {
        position.x - world.x,
        position.y - world.y,
        position.z - world.z
    };
    self->world.velocity = velocity;
    ComposeSecondaryMotion(reinterpret_cast<SecondaryMotionView *>(&self->world));
    if (static_cast<unsigned char>(self->flags >> 16) & 1)
    {
        double halfWidth = self->boundWidth * 0.5;
        if (world.x < self->boundX - halfWidth)
            world.x = static_cast<float>(self->boundX - halfWidth);
        else if (world.x > self->boundX + halfWidth)
            world.x = static_cast<float>(self->boundX + halfWidth);
        double halfHeight = self->boundHeight * 0.5;
        if (self->world.position.y < self->boundY - halfHeight)
            self->world.position.y = static_cast<float>(self->boundY - halfHeight);
        else if (self->world.position.y > self->boundY + halfHeight)
            self->world.position.y = static_cast<float>(self->boundY + halfHeight);
        const CameraVector &offset = self->offset.position;
        CameraVector local = {
            world.x - offset.x,
            world.y - offset.y,
            world.z - offset.z
        };
        self->local.position = local;
    }
}
