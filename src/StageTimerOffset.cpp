#include "StageSceneDrawing.hpp"

void __stdcall AddStageTimerOffset(StageTimerView *self, float amount)
{
    self->previous = self->current;
    // The near-unit path reads the fraction first. Both paths then reload
    // the fraction after its float store before truncating to the current frame.
    const volatile float &storedFraction = self->fraction;
    if (*self->scale > static_cast<double>(0.99f) && *self->scale < 1.01f)
    {
        self->fraction = storedFraction + amount;
        self->current = static_cast<int>(storedFraction);
        return;
    }
    amount = *self->scale * amount;
    self->fraction = amount + self->fraction;
    self->current = static_cast<int>(storedFraction);
}
