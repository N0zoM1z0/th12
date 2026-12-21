#include "SecondaryItemEndingTransition.hpp"
#include "SecondaryEndingController.hpp"

// Each eligible movement path in the item worker calls this separate transition.
__declspec(noinline) int __stdcall TrySecondaryItemEndingTransition(SecondaryItemView *item)
{
    SecondaryEndingControllerView *controller = static_cast<SecondaryEndingControllerView *>(g_SessionOwner4534);
    if (controller->time.current >= 60)
    {
        switch (controller->mode)
        {
        case 0: return 0;
        case -1: case 1: case 2: case 3:
            if (item->type == 1 || item->type == 2)
            {
                item->state = 7;
                item->velocity.x = 0.0f;
                item->velocity.y = 0.0f;
                // The 9BCh field is a float in the movement paths of 00425C20.
                *reinterpret_cast<float *>(&item->unknown9bc) = 0.0f;
                return 1;
            }
            break;
        }
    }
    return 0;
}
