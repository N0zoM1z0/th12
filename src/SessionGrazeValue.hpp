#pragma once

struct SecondaryGrazeSettingsView;

// The signed graze-derived setting is scaled by 100 and truncated to a
// multiple of ten, retaining C++ signed remainder semantics.
int __stdcall GetRoundedSessionGrazeValue(
    const SecondaryGrazeSettingsView *settings);
