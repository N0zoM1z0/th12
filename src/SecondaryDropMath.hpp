#pragma once

// Distinct eight-byte math prefixes used by actual drop/item producers.
// These views do not establish their enclosing allocation or nominal class.
struct SecondaryDropEllipse
{
    float x,y;
    void Set(float angle,float width,float height);
};
struct SecondaryItemVelocity
{
    float x,y;
    void Set(float angle,float speed);
};
typedef char SecondaryDropMathSize[(sizeof(SecondaryDropEllipse)==8 && sizeof(SecondaryItemVelocity)==8)?1:-1];
