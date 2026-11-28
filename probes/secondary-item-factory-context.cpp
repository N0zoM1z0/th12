#include "SecondaryItemFactory.hpp"

// Independent actual creation inputs. This address-anchor image is never run.
extern "C" SecondaryItemView *__stdcall SecondaryItemFactoryProbe(int type,
    const CameraVector *position,float angle,float speed)
{
    return CreateSecondaryItem(type,position,angle,speed);
}
