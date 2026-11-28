#include "SecondarySpecialDamage.hpp"

struct SpecialDamageRectangle
{
    float left,top,right,bottom;
};

static inline bool OverlapsSpecialDamage(const SpecialDamageRectangle &target,
    const SpecialDamageRectangle &area)
{
    // The native x87 branches reject ordered separation only. Touching and
    // unordered bounds therefore survive these tests.
    return !(target.right<area.left || area.top>target.bottom ||
        area.right<target.left || area.bottom<target.top);
}

int SecondarySpecialDamageView::RectangleDamage(const CameraVector *position,
    const CameraVector *size) const
{
    if(time.current==time.previous || time.current%4!=0) return 0;

    SpecialDamageRectangle target={
        static_cast<float>(position->x-size->x*0.5),
        static_cast<float>(position->y-size->y*0.5),
        static_cast<float>(position->x+size->x*0.5),
        static_cast<float>(position->y+size->y*0.5)};
    SpecialDamageRectangle area;
    area.left=static_cast<float>(x-16.0);
    area.right=static_cast<float>(x+16.0);
    area.top=static_cast<float>(y-480.0);
    area.bottom=static_cast<float>(y+32.0);
    int damage=0;
    if(OverlapsSpecialDamage(target,area)) damage=30;
    area.left=static_cast<float>(x-64.0);
    area.right=static_cast<float>(x+64.0);
    area.top=static_cast<float>(y-448.0);
    area.bottom=y;
    if(OverlapsSpecialDamage(target,area)) damage+=20;
    area.left=static_cast<float>(x-128.0);
    area.right=static_cast<float>(x+128.0);
    area.top=static_cast<float>(y-416.0);
    area.bottom=static_cast<float>(y-32.0);
    if(OverlapsSpecialDamage(target,area)) damage+=20;
    return damage;
}

int SecondarySpecialDamageView::SweepDamage(const CameraVector *position) const
{
    int damage=0;
    if(time.current<30) return 0;
    float threshold;
    if(time.current<90)
        threshold=static_cast<float>(448.0-(time.fraction-30.0)*448.0/60.0);
    else threshold=0;
    if(threshold<=position->y) damage=16;
    return damage;
}

int __stdcall SecondaryNonnegativeYDamage(const CameraVector *position)
{
    int damage=0;
    if(position->y>=0.0f) damage=14;
    return damage;
}
