#include "SecondarySpecialDamageDispatch.hpp"

int __stdcall ComputeSecondarySpecialDamage(const CameraVector *position,
    const CameraVector *size)
{
    const SessionVmOwner43c4View *session=
        static_cast<const SessionVmOwner43c4View *>(g_SessionOwner43c4);
    if(!session->selectionGate) return 0;
    const SecondarySpecialDamageSettingsView &settings=
        *reinterpret_cast<const SecondarySpecialDamageSettingsView *>(&g_SessionSettings);
    const SecondarySpecialDamageView *damage=
        reinterpret_cast<const SecondarySpecialDamageView *>(session);
    switch(settings.secondary+settings.primary*2u)
    {
    case 0:
    case 1:
    case 5:
        return 0;
    case 2:
        return damage->RectangleDamage(position,size);
    case 3:
        return damage->SweepDamage(position);
    case 4:
        return SecondaryNonnegativeYDamage(position);
    default:
        return 0;
    }
}
