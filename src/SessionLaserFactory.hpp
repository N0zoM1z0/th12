#pragma once

// Natural source-level view of the settings record consumed by the factory.
// This does not encode the native private EDI register convention.
struct SessionLaserFactorySettingsView
{
    unsigned int CreateSessionLaser(int family) const;
};
