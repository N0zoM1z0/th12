# Runtime configuration loading

Complete reviewed owner42FEB0/542, an actual main-loop startup call,
now uses the existing exact ReplaySettingsSnapshotView::Initialize
provider on the global runtime+1C8h 3Ch-byte block. Read th12.cfg via
the real disk resource provider, copy all60 bytes before the length
check, release the buffer, and validate the six byte bounds, version
120001h and length3Ch. Valid input copies the actual18-byte joystick
bindings. Missing or invalid input emits the corresponding CP932 log
and reapplies defaults. Preserve native unchecked short-file copy;
this is original behavior reconstruction, not malformed-input hardening.
The stack receiver selects flags/window mode and its refresh override
57Ch reset. Log options4,1,Windowed,2,8,10h,20h,40h in native order;
bit20h sets the global refresh override. Always write the complete
configuration through the actual WriteWholeFile provider. On write
failure emit both original errors and return -1, otherwise0.

Initial candidate543 bytes uses one register for two error literals.
Expressing the two actual direct log calls separately gives542 bytes,
62/62 role-bound fields and zero positional differences. Fresh selected
cold build passes strict complete extent and all62 linked fields. Actual
defaults, resource, whole-file and log providers participate. No game
configuration file or original runtime execution has been attempted.
No assembly or artificial padding.
