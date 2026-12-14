# Main runtime loop

The complete reviewed normal control-flow owner44F560/2117 has natural
C++ source in RuntimeMainLoop.cpp. Its actual CRT startup caller46E7AD
passes four WinMain arguments; only the instance is consumed, and the
native function returns0 with RET16. The original nominal declarations
remain unproved. Layout projections reuse the existing runtime and window
roots; the known frame-clock-origin cell is used directly, not a second
independent timing field.

Initial startup sets the multimedia timer period, allocates the actual
four-byte zero cell, initializes the twelve critical sections, logs the
original CP932 header and obtains the single-instance mutex. Duplicate
instance and launch/config failures route to device cleanup. The real
clock/power setup runs before config loading; Shift or configuration
bit100h selects the actual options dialog. The startup options determine
whether to proceed. The mode bits are updated before the image checksum
service. On each restart construct the chain manager, create the D3D9
interface, call the actual window/input/sound/device setup services and
construct the renderer. Initialize the clock samples, foreground the
window and invoke scene initialization.

The message loop dispatches actual Win32 messages, otherwise checks D3D9
cooperative level. Normal frames invoke one of the three recovered frame
schedulers according to mode/interval/skip, retaining the native result
mapping and runtime flag clear. Device-not-reset or resize triggers the
native parameters update, releases surfaces and animation render targets,
resets the device, recreates state/targets, updates reset state3 and
applies the fullscreen or scaled window styles/cursor/IME state. A lost
reset loops; other failed resets leave the scene. Recapture surfaces and
clear resize bit2 only after successful recovery.

On scene exit update the configured window mode and position; call actual
runtime shutdown and chain teardown, then release chain storage. Common
cleanup stops/releases sound, destroys the renderer and releases three
surfaces/device/interface, destroys the window and restores cursor.
Result2 resets log text, pumps sixty messages and returns to the native
restart point. Otherwise save the actual60-byte th12.cfg block, end the
multimedia period, save the log, delete critical sections, restore the
saved three power settings and IME, and delete the startup cell. Native
unconditional/unchecked API and early-failure behaviors retained rather
than inventing a more defensive new owner.

Five direct source dependencies remain open, explicitly declared at the
reviewed native boundaries: InspectRuntimeLaunchContext451530,
LoadRuntimeConfiguration42FEB0, ComputeRuntimeImageChecksum4516A0,
RuntimeOptionsDialog4518C0 and InitializeRuntimeScene42F8C0. The selected
producer includes the other actual direct service bodies; further
transitive and external anchors are diagnostic only. The normal control
flow is implemented, not a claim of complete executable or exception-path
closure, and there has been no actual game/window execution.

The 25-support affected cold build compiled every object but the outer
command deadline interrupted anchor/link processing before a receipt.
Resuming the link from those objects yielded complete2183/native2117
PE/MAP/PDB ownership. The native has no primary EH state frame; using the
ordinary no-EH-option primary profile (support profiles retained) removes
that extra compiler frame. A genuine ordinary-COFF WinMain caller retains
all four native stack arguments rather than LTCG removing unused ones.
Final selected incremental candidate2128/native2117 restores the native
8-byte stack alignment,12Ch locals and RET16. It has203/205 role-bound
candidate fields against202 native, with2007 shifted positional diagnostic
differences. No official completed cold receipt, no strict exact credit.
The native decoded field recipe is complete; unresolved dependencies and
layout/register scheduling remain frontiers. No ASM or artificial padding.

The LoadRuntimeConfiguration42FEB0 dependency is now independently
recovered and strict exact (542 bytes,62 fields); see
RUNTIME_CONFIGURATION.md. The previous main-loop comparison used the
older unresolved context and is not a fresh comparison with this owner.

The image checksum4516A0 dependency also has complete source and selected
cold246/246, all9 fields,13 differences; see RUNTIME_IMAGE_CHECKSUM.md.
The main-loop match graph has not yet been refreshed with these two
newly maintained dependencies.

The ComputeRuntimeImageChecksum4516A0 dependency is also sourced and
cold-compared independently (246/246 bytes,9 fields,13 register-encoding
differences). See RUNTIME_IMAGE_CHECKSUM.md. Three direct startup owners
remain unsourced: launch context, options dialog and scene initialization.

## Actual configuration/checksum integration

The maintained main-loop recipe now includes the actual RuntimeConfiguration,
RuntimeImageChecksum, ReplaySettingsSnapshot and ResourceFile providers.
Selected incremental link recompiled the main primary and reused retained
real supports and freshly compiled dedicated configuration/checksum
objects. The first link hit the tool deadline; resuming the link succeeded
with actual named source contributions for both direct dependencies,
not unresolved aliases. The main contribution remains2128/native2117,
203/205 fields role-bound vs202 native,2007 shifted positions. Its two
new direct providers generate540 and238 bytes in this different LTCG
graph; their independent strict matching receipts remain separate.
Three direct startup owners remain open. This is incremental diagnostic
evidence, not fresh complete cold acceptance or executable closure.

RuntimeOptionsDialog4518C0 now has a complete independent **416-byte exact**
owner and 22 replayed linked fields; see RUNTIME_OPTIONS_DIALOG.md. The
selected main-loop comparison graph has not yet been refreshed with this
actual callback body.


## Cold integrate all five direct startup providers

The selected main-loop recipe now links the maintained actual owners for
InspectRuntimeLaunchContext, LoadRuntimeConfiguration,
ComputeRuntimeImageChecksum, RuntimeOptionsDialog and InitializeRuntimeScene.
Add the real normal-COFF FileExists provider and the existing chain registration,
scene draw, scene update, resource initialization, archive and sound-update
source bodies to support the scene initializer. The restart chain manager
allocation explicitly separates the raw allocation from placement construction,
as the native null branch at +154h--+195h does. No new error handling is
introduced, and the downstream diagnostic anchors are not executable surrogates.

The complete affected cold build emits 2128/native 2117 bytes, 205 decoded
fields versus 202 native, 203 role-bound fields, and the native aligned 12Ch
frame. The tool call reached its outer deadline but the finished PE/MAP/PDB
and linked receipt are present and the strict comparator reaches extent
rejection. This is the same extent as the earlier incremental graph; it
does not establish any reduction in codegen differences. The independently
named launch inspector (356 bytes), shortcut reader (264), options dialog
(416), scene initialization (713), resource callback (327), update callback
(164), configuration loader (542) and checksum (246) are real PDB contributions
from their corresponding maintained TUs. The real FileExists (141 bytes)
and two chain registration owners (147 bytes each) also exist. The independent
exact receipts are separate from these size observations.

The existing real CRT launch-context and options-dialog fixtures are rerun
successfully. No full main/window/game execution is attempted, and no exact
credit for the main loop is assigned. Remaining transitive anchors, primary
register allocation, field layout and the full executable remain open.

## Retain the reset option byte and presentation publication

The native cooperative-level result at 0044F868 captures the low option
byte. The no-resize frame selection and the windowed reset branch use
that same value. The fullscreen branch instead reloads the low byte
after GetWindowRect and the saved presentation copy. It derives the
interval and color format, publishes 60 Hz, the interval, Windowed=0
and the format. The windowed branch uses the captured bit 10h, the
display format and the 60 Hz test, without another option load. Retain
these actual value lifetimes and the four-field updates. The inline
reset-presentation helpers are used directly by the main owner; they
are not additional native owners or claims of independent exact code.

The complete retained-provider diagnostic improves from 2128/2117
to 2115/2117, 205 to 204 decoded fields (203 to 202 role-bound),
2007 to 1973 differing/missing positions and corresponding external
field-offset deviation 5681 to 5226. The aligned 12Ch frame is
unchanged. The redundant MainRuntime+B40h field is gone. The two
ambiguous anchor-address fields and other missing/extra field
occurrences remain; the diagnostic is not a strict replay. Extracting
the inline helpers preserves all these metrics. No compiler flag,
ABI declaration or anchor manifest is changed.

The real VC9 CRT fixture calls these exact production helpers for
32 fullscreen and 96 windowed parameter combinations, including
noncanonical option/color bytes, refresh rates on either side of
60, complete parameter/guard shadows and display mode preservation.
All 128 cases pass. This does not execute the main message loop,
the D3D reset, GetWindowRect or the original game. A fresh selected
cold main-loop build remains pending; no new exact credit.

    scripts/repo-python scripts/test-runtime-reset-presentation.py

The selected cold run-main-runtime producer subsequently completed with
a verified receipt. The outer tool connection timed out, but the complete
PE/MAP/PDB family, build log and comparison outputs were recovered and
checked. The full diagnostic reproduces 2115/2117, 204 decoded fields,
202 role-bound, 1973 differing/missing positions, deviation 5226 and the
aligned 12Ch frame. Strict comparison still rejects the two-byte extent
gap; the two ambiguous fields and missing/extra field occurrences
remain unresolved. Only the selected main-runtime graph was rebuilt.
No new exact credit or complete executable/runtime equivalence is claimed.
