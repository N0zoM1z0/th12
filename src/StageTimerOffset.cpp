#include "StageSceneDrawing.hpp"

void __stdcall AddStageTimerOffset(StageTimerView *self,float amount)
{
    self->previous=self->current;
    if(*self->scale>static_cast<double>(0.99f) && *self->scale<1.01f)
    { self->fraction=self->fraction+amount;self->current=static_cast<int>(self->fraction);return; }
    amount=*self->scale*amount;
    self->fraction=amount+self->fraction;
    self->current=static_cast<int>(self->fraction);
}
