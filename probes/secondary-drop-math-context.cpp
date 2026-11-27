#include "SecondaryDropMath.hpp"

// Independent actual geometry/motion inputs. This anchor image is never run.
extern "C" void __stdcall SecondaryDropMathProbe(int operation,SecondaryDropEllipse *ellipse,
    SecondaryItemVelocity *velocity,float angle,float width,float height)
{
    if(operation)ellipse->Set(angle,width,height);
    else velocity->Set(angle,width);
}
