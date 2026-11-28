#include "SecondaryContactClassification.hpp"
#include "SecondaryContact.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SessionHostLifetime.hpp"
#include <math.h>

namespace
{
struct RotatedContactReferenceFields
{
    unsigned char unknown000[0x9e4];
    float extentX, extentY;
};
typedef char RotatedContactReferenceLayout[(
    offsetof(RotatedContactReferenceFields, extentX) == 0x9e4 &&
    offsetof(RotatedContactReferenceFields, extentY) == 0x9e8 &&
    sizeof(RotatedContactReferenceFields) < sizeof(SecondaryContactOwnerView)) ? 1 : -1];
}

int __stdcall ClassifyRotatedSecondaryContact(const CameraVector *position,
    float angle,float width,float length)
{
    SecondaryActorReferencesView *owner = g_SecondaryActorReferences;
    SecondaryContactOwnerView *self = reinterpret_cast<SecondaryContactOwnerView *>(owner);
    RotatedContactReferenceFields &reference = *reinterpret_cast<RotatedContactReferenceFields *>(owner);
    float dx = self->position.x - position->x;
    float dy = self->position.y - position->y;
    float negativeAngle = -angle;
    float sine = sin(negativeAngle);
    float cosine = cos(negativeAngle);
    float x = static_cast<float>(static_cast<double>(dx) * cosine - static_cast<double>(sine) * dy);
    float y = static_cast<float>(static_cast<double>(dx) * sine + static_cast<double>(dy) * cosine);
    float marginX = static_cast<float>(reference.extentX * 16.0);
    float marginY = static_cast<float>(reference.extentY * 16.0);
    float lowerX = x - marginX, lowerY = y - marginY;
    float upperX = x + marginX, upperY = y + marginY;
    double halfWidth = width * 0.5;
    // Every native rejection is ordered. Unordered coordinates proceed to the
    // same inner state gates, rather than becoming an artificial outside hit.
    if (length < lowerX || lowerY > halfWidth || upperX < 0.0 || upperY < -halfWidth)
        return 0;
    lowerX = x - reference.extentX; lowerY = y - reference.extentY;
    upperX = x + reference.extentX; upperY = y + reference.extentY;
    if (lowerX > length || lowerY > halfWidth || upperX < 0.0 || upperY < -halfWidth)
        return 2;
    if (g_SessionOwner43e4 && static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->animations)
        return 0;
    if (self->state == 2 || self->state == 4 || self->state == 3 || (self->flags & 2))
        return 0;
    if (self->graceTime.current > 0) return 0;
    EnterSecondaryContactState(owner);
    return 1;
}
