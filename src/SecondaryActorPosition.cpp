#include "SecondaryActorPosition.hpp"
#include "SecondaryMotion.hpp"

void __stdcall UpdateSecondaryActorPosition(SecondaryActorConstructionState *self)
{
    CameraVector position = {
        self->offset.position.x + self->local.position.x,
        self->offset.position.y + self->local.position.y,
        self->offset.position.z + self->local.position.z
    };
    CameraVector velocity = {
        position.x - self->world.position.x,
        position.y - self->world.position.y,
        position.z - self->world.position.z
    };
    self->world.velocity = velocity;
    ComposeSecondaryMotion(reinterpret_cast<SecondaryMotionView *>(&self->world));
    if (self->flags & 0x10000)
    {
        double halfWidth = self->boundWidth * 0.5;
        if (self->world.position.x < self->boundX - halfWidth)
            self->world.position.x = static_cast<float>(self->boundX - halfWidth);
        else if (self->world.position.x > self->boundX + halfWidth)
            self->world.position.x = static_cast<float>(self->boundX + halfWidth);
        double halfHeight = self->boundHeight * 0.5;
        if (self->world.position.y < self->boundY - halfHeight)
            self->world.position.y = static_cast<float>(self->boundY - halfHeight);
        else if (self->world.position.y > self->boundY + halfHeight)
            self->world.position.y = static_cast<float>(self->boundY + halfHeight);
        CameraVector local = {
            self->world.position.x - self->offset.position.x,
            self->world.position.y - self->offset.position.y,
            self->world.position.z - self->offset.position.z
        };
        self->local.position = local;
    }
}
