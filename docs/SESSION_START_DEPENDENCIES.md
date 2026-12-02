# Session startup draw, presentation and replay reuse dependencies

The complete [outer startup review](RUNTIME_SESSION_START_REVIEW.md) identified
four unsourced direct dependencies. They now have ordinary source and explicit
selected recipes. Existing reviewed extents and indeterminate origins remain
separate from source presence and codegen acceptance. The omitted43-byte draw
callback has a new independently reviewed candidate/boundary/origin record.

| Owner | Native | Selected primary | Required/candidate fields | Full differences | Status |
| --- | --- | --- | --- | --- | --- |
|RuntimeSessionDrawCallback422BE0 |43 |43 |1/1 |0 | Cold exact |
|FinishRuntimeLoadingPresentation4306C0 |93 |93 |11/11 |0 | Cold exact |
|CancelRuntimeLoadingPresentation430840 |92 |92 |11/11 |0 | Cold exact |
|ReuseReplaySessionStage43C730 |396 |380 |35/32 |326 differing/missing | Nonexact; strict size rejection |

## Draw callback boundary and behavior

Native startup instruction422064 publishes the draw callback in field422067.
Target-attested read-only span review422BE0..422C0A and independent recursive
CFG cover10 instructions/43 code bytes, no alignment or external interior entry.
Six preceding/five following INT3 bytes, whole-PE pointer/interior and fixed
REL32 scans, plus31 neighboring functions/1700 decoded instructions, retain
the boundary. The sole entry-address field is422067. Neither the analyzer
project nor mapped bytes were changed. Nominal names, authorship and production
TU remain indeterminate.

The actual one-input fastcall callback receives session context in ECX. It
tests context flags60 mask4h directly, without reading a session singleton.
When that bit is clear it captures g_RenderBatch once, then clears DWORDs
A4,A8,A0,AC in that order. Otherwise it never reads the renderer. Both paths
return1 with plain RET. AC is the existing draw-call count; the other field
meanings remain open. The independent B0h renderer projection adds no allocation
or storage definition and leaves the established renderer owner unchanged.

## Loading presentation success and cancellation

The main-runtime prefix ends at93Ch; a separate asserted940h view names state93C.
Only exact state1 sends events. Finish sends event1 to three current IDs at
4B44FC/4B4500/4B4504, then clears all three words and writes state0. Cancel sends
event2, clears the same words and writes state2. Each ID is read immediately
before its own actual SignalSecondaryAnimationEvent461970 call, so a callback
can replace later IDs. No word or state reset happens until all three calls
return. An exception preserves the completed event prefix and skips resets.
Callback changes to receiver state are overridden after successful completion.

Both methods finally test the separate DWORD at4CE8A4 and clear it when nonzero,
including paths whose state is not1. Its full owner and original meaning remain
open; g_RuntimeLoadingGate is a source label. A thrown event skips this clearing.
The native receivers are EDI for Finish and ESI for Cancel; ordinary member
syntax plus the actual event/lookup producer recovers these inputs naturally.
No ignored ABI argument, manufactured result or frame padding is introduced.

The three source owners share a four-TU producer with actual AnimationVmEvents,
AnimationVmLookup and a probe that publishes the real draw callback through
ChainElement::SetCallback. Every complete primary PE/MAP/PDB contribution and
all23 combined linked fields replay zero. This accepts those three owners only.
The address-anchor executable is not a runnable game.

All30 two-TU real-CRT service examples pass. The event service is an explicit
observation boundary for ID replacement, receiver/gate mutation and throwing
calls1/2/3. Complete940h runtime,78h session and renderer prefix plus guards,
the three IDs and gate are compared. Cases also cover inactive states, signed
extrema, success/cancel outcomes, draw flag bits and null renderer under mask4h.
Actual event/lookup bodies are separately present in the native producer.

## Replay stage reuse43C730

This no-input, no-observed-result helper captures g_ReplaySession once. It is
distinct from startup43AE80 and preparation43C590. It does not publish the replay
singleton, read a file, change selections, copy a3Ch settings snapshot, pause or
register chains, activate a stage, reset frameCounter or restore value9C.

Mode0 allocates and zeroes oneA0h stage header, publishes it under a fresh stage
index, selects that channel header, writes text-RNG seed/index words, clears
only RNG calls+4, and replaces header flags9C bit0 from runtime564 bit0. The other
stage bytes stay zero. Existing stage storage is not deleted. Allocation/callback
changes to globals do not replace the captured replay receiver.

Mode1 restores the selected cursor's current record/sample pointers and index=-1,
then captures its header. Seed/call count, score, signed16-bit power, value38,
lives and life fragments restore first. Upper bound90 wins before lower94 when
bounds are inverted. Adjustment and continue count follow, then a fresh stage
lookup restores extendIndex3C **before** bombs/fragments and all queue calls.

It clears exactly the queue's first five integers: values2,1,0, count and phase.
Reset14 and lastMatch18 are retained at this point. It then invokes actual Push
three times on the same queue for header20/24/28. Nonpositive inputs retain reset
and lastMatch; positive values can fill, match, differ or rotate animations.
Callback modifications, including extendIndex changes, survive after these calls.
There is no post-queue stage restoration here. Other modes have no writes.

The selected32-TU producer links actual queue/rotation, animation interpreter
and established providers. Its complete380-byte owner has all32 fields decoded
and bound against35 required native fields. Three native g_StageVariant fields
are folded: the recording lookup/index and playback's later index reuse earlier
values. Register allocation and instruction scheduling also differ. The full
396/380 extents retain326 differing/missing bytes, so no exact row is added.
Do not use volatile fields, fake registers or inert locals to force those reads.

All31 three-TU real-CRT reuse protocols pass with actual reuse and queue/rotation
source. The interpreter is an explicit observation boundary. Complete2E0h replay
owners, settingsA0h with guards, animation host, runtime and all source headers
are checked; recording allocations are compared over their fullA0h. Cases cover
seed unknown-word preservation, fresh allocation stage/global replacement,
throwing allocation, signed/inverted power bounds, all queue outcomes and
nonpositive reset retention, callbacks changing queue/extend/stage/singleton,
and execution exceptions1/2/3. The settings getter is a synthetic storage adapter,
absent from the native producer. These examples do not prove original-game
runtime or whole native product closure.

```bash
scripts/repo-python scripts/build-match-unit.py --unit runtime-session-draw-callback --unit reuse-replay-session-stage
scripts/repo-python scripts/compare-linked-function.py --unit runtime-session-draw-callback
scripts/repo-python scripts/compare-linked-function.py --unit finish-runtime-loading-presentation
scripts/repo-python scripts/compare-linked-function.py --unit cancel-runtime-loading-presentation
scripts/repo-python scripts/compare-linked-function.py --unit reuse-replay-session-stage
scripts/repo-python scripts/test-session-startup-services.py
scripts/repo-python scripts/test-replay-stage-reuse.py
```

Build each producer once, compare its complete selected owners, and retain
source/recipe findings before deleting complete generated families. Do not
replay historical header/provider cohorts. The outer startup still needs its
remaining direct factories and reference initializer before its own source and
complete comparison can be credited.
