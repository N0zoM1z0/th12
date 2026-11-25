#pragma once

// By-value wrapper preserves the observed four-byte argument representation.
struct AnimationVmId
{
    unsigned int value;
    AnimationVmId(unsigned int id) : value(id) {}
};
typedef char AnimationVmIdSize[(sizeof(AnimationVmId) == 4) ? 1 : -1];
