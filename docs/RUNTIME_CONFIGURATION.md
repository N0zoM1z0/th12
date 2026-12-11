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


## Focused disk configuration execution

`scripts/test-runtime-configuration.py` builds the actual configuration,
defaults, disk resource, whole-file writer, shared-file and logging code
with the pinned VC9 i386 CRT. The fixture runs in its own ignored
build/tests/runtime-configuration directory and never touches the user's
configuration. It checks missing-file initialization, valid 60-byte data
and updated joystick bindings, all six rejected byte boundaries, invalid
version, extra-byte length rejection, distinct stack/global receiver
semantics, exact 60-byte output, error logging on a directory in place of
the filename and all twelve critical-depth balances. The deliberately
unchecked short-file copy is not exercised. Trace and unused archive
access are test-only boundaries; the archive path asserts if entered.
The focused source fixture passes; no original-game runtime claim.
