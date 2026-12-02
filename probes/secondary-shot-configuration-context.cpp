#include "SecondaryShotConfiguration.hpp"
#include "ResourceFile.hpp"

// Independent real resource inputs keep the shared loader's size/mode paths.
// This diagnostic anchor image must never be executed as a game.
extern "C" int __stdcall SecondaryShotConfigurationProbe(
    SecondaryShotConfigurationOwner *owner,const char *filename,
    const char *other,unsigned int *size,int mode)
{
    int result = LoadSecondaryShotConfiguration(owner,filename);
    return result + (LoadResourceFile(other,size,mode)!=0);
}
