#include "SecondarySpecialDamageDispatch.hpp"

// Real data inputs for the actual caller/callees. Never execute this diagnostic
// image: unresolved external data are address anchors, not initialized owners.
extern "C" int __stdcall SecondarySpecialDamageDispatchProbe(void *session,
    unsigned int primary,unsigned int secondary,const CameraVector *position,
    const CameraVector *size)
{
    g_SessionOwner43c4=session;
    SecondarySpecialDamageSettingsView &settings=
        *reinterpret_cast<SecondarySpecialDamageSettingsView *>(&g_SessionSettings);
    settings.primary=primary;settings.secondary=secondary;
    return ComputeSecondarySpecialDamage(position,size);
}
