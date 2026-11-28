#include "SessionActorEmission.hpp"
#include <string.h>

SessionActorEmissionRequest::SessionActorEmissionRequest()
{
    memset(this, 0, sizeof(*this));
    followupSound = -1;
}
