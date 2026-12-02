#include "SecondaryShotConfiguration.hpp"
#include "ResourceFile.hpp"

int __stdcall LoadSecondaryShotConfiguration(SecondaryShotConfigurationOwner *owner,
    const char *filename)
{
    owner->data = reinterpret_cast<SecondaryShotConfiguration *>(
        LoadResourceFile(filename,0,0));
    if (!owner->data) return -1;
    for (int group=0; group<owner->data->groupCount; ++group)
    {
        SecondaryShotConfigurationGroup &entry = owner->data->groups[group];
        entry.shots = reinterpret_cast<SecondaryShotDescriptor *>(
            reinterpret_cast<unsigned char *>(owner->data) +
            reinterpret_cast<unsigned int>(entry.shots));
        SecondaryShotDescriptor *shot = owner->data->groups[group].shots;
        for (; shot->interval>=0; ++shot)
        {
            shot->create = g_SecondaryShotCreateCallbacks[
                reinterpret_cast<unsigned int>(shot->create)];
            shot->update = g_SecondaryShotUpdateCallbacks[
                reinterpret_cast<unsigned int>(shot->update)];
            shot->otherCallback = g_SecondaryShotOtherCallbacks[
                reinterpret_cast<unsigned int>(shot->otherCallback)];
            shot->hit = g_SecondaryShotHitCallbacks[
                reinterpret_cast<unsigned int>(shot->hit)];
        }
    }
    return 0;
}
