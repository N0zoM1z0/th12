#include "SecondaryContactClassification.hpp"
#include "SecondaryContact.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SessionHostLifetime.hpp"

int __stdcall ClassifySecondaryContact(const CameraVector *position,float radius)
{
    SecondaryActorReferencesView *owner=g_SecondaryActorReferences;
    SecondaryContactOwnerView *self=reinterpret_cast<SecondaryContactOwnerView *>(owner);
    double dy=static_cast<double>(self->position.y)-position->y;
    double dx=static_cast<double>(self->position.x)-position->x;
    float distanceSquared=static_cast<float>(dx*dx+dy*dy);
    double ownRadius=self->config->radius;
    double inputSquared=static_cast<double>(radius)*radius;
    // Ordered outside tests preserve the native unordered/contact branch.
    if(distanceSquared>=ownRadius*ownRadius+inputSquared)
    {
        float margin=static_cast<float>(radius/2.5);
        if(margin<40.0f) margin=40.0f;
        double nearRadius=static_cast<double>(self->config->radius)+margin;
        if(distanceSquared>=nearRadius*nearRadius+inputSquared) return 0;
        return 2;
    }
    if(g_SessionOwner43e4 && static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->animations)
        return 0;
    if(self->state==2 || self->state==4 || self->state==3) return 0;
    if(self->flags&2) return 0;
    if(self->graceTime.current<=0) EnterSecondaryContactState(owner);
    return 1;
}
