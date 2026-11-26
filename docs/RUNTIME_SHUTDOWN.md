# Runtime shutdown dependencies

The original Japanese 1.00b target was verified before read-only local Ghidra
and Capstone review. These complete owners now have natural C++ source and
cold VC9 RTM `/O2 /Ob1 /Gy /MT /EHsc /GL` comparisons:

| Native owner | Bytes | Source | Linked fields | Result |
| --- | ---: | --- | ---: | --- |
| `00464C40..00464CA4` | 101 | `RuntimeWorkerView::Stop` | 3 | Exact |
| `0041CA70..0041CACE` | 95 | `ReleasePauseRecordTiming` | 11 | Exact |
| `0042F650..0042F7FE` | 431 | `ShutdownMainRuntime` | 35 | Nonexact; current candidate 439/431 (session/queue graph) |

The two accepted complete primary contributions have PE/MAP/PDB ownership, current producer
receipts, exhaustive decoded fields and zero differences. Their independent
borrowed probes preserve dynamic receiver inputs; no register-forcing ABI,
padding or copied target code is used. The pause context includes the actual
`ChainRemove.cpp` and existing dispatcher contexts, retaining its real private
callee convention. Global runtime fields bind to `g_MainRuntime` plus their
physical offsets, including flags at `+590`, rather than unrelated overlapping
standalone declarations.

Boundary review found 35 and 23 reachable instructions respectively, no external
interior references, and terminal returns followed by CC padding. Origin is
indeterminate: these behaviors and layouts do not establish original class
names, authorship or production TU organization. The worker projection is not
an allocation-size claim. Its constructor and virtual destructor owners now
have exact C++ source in [scene ownership](RUNTIME_SCENE_OWNERS.md); startup
owners remain separate, unsourced candidates.

The later [session cleanup integration](RUNTIME_SESSION_LIFETIME.md) changes the
outer candidate to 439/431: its receiver is stack-passed and all 35 candidate
fields are source-bound. Earlier 431-byte and leading-12-byte observations
below describe the prior producer context, not the current candidate. Worker
Stop and pause exact-unit recipes were not changed by that integration.

## Worker stop protocol

The native receiver arrives in ESI. Its handle is at `+04`, thread ID at `+08`,
stop request at `+0C`, active flag at `+10` and entry field at `+18`.

A null handle skips all writes. Otherwise the owner sets stop request to one
and active to zero, then waits on the current handle for 200 milliseconds.
Only `WAIT_TIMEOUT` repeats: reassert both flags, sleep one millisecond, then
wait again. The repeated writes occur **before Sleep**, not between Sleep and
the next wait. Each wait and the final close reload the handle. No timeout
limit or forced termination is present.

Every non-timeout result, including `WAIT_FAILED`, reaches `CloseHandle`.
The close result is ignored; the receiver's handle and entry fields are then
cleared even if the close callback replaced them. Thread ID, the opaque `+14`
field and the two control flags are not reset afterward. This is a cooperative
stop protocol, not proof that a failed wait means the worker finished.

## Pause record cleanup

The native receiver arrives in EAX. The complete `+0C` field is a chain element
pointer, distinct from the elapsed/limit fields used by score insertion. The
source uses an independent physical projection without changing that existing
timing declaration.

The owner captures its element and the global chain manager before any lock
call. For a non-null element it conditionally enters runtime critical section
zero, increments the byte depth, and calls the actual `UnregisterChainElement`
with those captured pointers. It independently retests runtime flag `8000`
after removal before leaving and decrementing depth. Thus changing that flag
during removal can skip a leave or perform a leave without an earlier enter;
the source preserves this behavior and byte wrapping.

Finally it unconditionally clears `g_PauseRecordTiming`, including the null
element path or a global replacement during removal. It does not free the
enclosing record or clear its `+0C` slot. The native outer cleanup separately
captures and deletes the enclosing allocation after this function returns.

## Outer cleanup at 0042F650

The complete extent `0042F650..0042F7FE` is now boundary reviewed: 431 contiguous
bytes, 148 reachable instructions, terminal RET, CC neighbors and no external
interior references. The sole known caller at `0044FB6E` explicitly supplies
`EBX = 004CE8E8` at `0044FB69`, establishing the input fields as the existing
MainRuntime projection (`DirectInput8 +0C`, keyboard `+20`, joystick `+24`).
No artificial EBX parameter declaration is needed to explain the receiver.

Its reviewed sequence is:

1. Drain `ProcessSoundQueue` until it returns zero, publish phase `2` at
   `004D4770`, stop the worker at runtime `+7F0`, then conditionally free and
   clear runtime `+9A4`.
2. Call the five-owner cleanup at `0042F830`, then conditionally
   release the pause record and delete the captured allocation.
3. Inline the renderer world-buffer Release/clear protocol, enqueue sound
   opcode `4`, value `0`, text `"dummy"`, and release the text surface.
4. Call GDI `DeleteObject` on large Gothic, small Gothic, large Mincho and
   small Mincho fonts, in that order. These are not kernel handle closes;
   import `00498030` is `GDI32!DeleteObject`. The font globals are not cleared.
5. For each non-null input device, Unacquire, reload its owner slot, then
   conditionally Release and clear that slot. Release/clear DirectInput8,
   release the game archive session, then delete and clear runtime VM pointers
   at `+1BC`, `+1C0`, `+1C4`, using their actual generated-vertex cleanup.
   Return zero.

The complete outer owner is now maintained in `MainRuntimeShutdown.cpp`, with
an ordinary receiver declaration. Its new runtime projection retains the three
VM fields, embedded worker and temporary allocation without changing shared
headers or claiming the root's full allocation size. The archive call uses the
existing `g_GameArchive` identity through its independently reviewed Pbg session
projection. The `"dummy"` argument has maintained character-array source.

The world-buffer local is a reference to the captured owning slot. This retains
the native ESI slot address across Release, including clearing a replacement in
that slot while preserving a replacement global renderer. An initial spelling
retained the enclosing renderer base and emitted 429 bytes; the slot reference
emits the native address adjustment and final two-byte clear, giving 431 bytes.
It adds no padding or fabricated input.

The current cold primary PE/MAP/PDB contribution is 431 bytes with all 35
decoded linked fields. It is still **nonexact**. The candidate schedules
`push ebp; push esi; push edi` after the nine-byte sound-drain loop; the native
schedules them before it. Consequently the first REL32 field is at candidate
offset 1 instead of native offset 4, and the canonical exhaustive-field guard
rejects the complete owner. The target field manifest is unchanged.

A separately labelled full-extent diagnostic binds all actual candidate fields
to their genuine source symbols and native destinations. It finds differences
at offsets 0..11 only; the remaining 419 bytes agree after that normalization.
This does not bypass the canonical guard or grant partial/exact credit. The
original TU/caller/compiler context responsible for prologue scheduling remains
open; the source is not given artificial register inputs or stack work.

`ReleaseRuntimeSceneOwners` now has complete nonexact 139/141 source at 42F830
and a fixed native callee binding. The actual dispatcher, ending, title, replay, gameplay and ASCII
destructors are included in the outer producer; only secondary-session cleanup
remains a declared top-level boundary. Gameplay startup and recording output
also remain declared services; see [gameplay lifetime](GAMEPLAY_SCENE_LIFETIME.md). See [scene ownership](RUNTIME_SCENE_OWNERS.md) and
[title lifetime](TITLE_SCENE_LIFETIME.md). Worker startup
owners and native product linkage still need reconstruction. The standalone
world-buffer helper's reachability remains unknown; the inline outer sequence
does not establish a call to it. The outer owner has no `matches.csv` row.

## Verification and retained evidence

`scripts/test-runtime-shutdown.py` compiles actual worker, pause cleanup and
chain removal sources with the real VC9 i386 CRT. Five Win32 entry names are
remapped to deterministic fixtures with the SDK signatures; dllimport is
disabled only in this executable's test compilation. The driver checks null,
success, repeated timeout and failed-wait paths; field replacements; captured
manager/element inputs; real chain unlink/delete; late flag changes; global
replacement; and depth wrapping. The timeout fixture changes both control
flags during Sleep and verifies that no reassertion occurs before the next wait.

These bounded source tests do not run diagnostic anchor PEs, establish real
worker concurrency or prove original/reconstructed game equivalence.
Target-attested reviews, field/CFG inventories, cold build log and frozen full
comparison results are retained privately under `.analysis/runtime-shutdown/`.

`scripts/test-main-runtime-shutdown.py` adds the actual complete outer source,
worker, pause/chain removal and VM construction/destruction, with explicit
sound, five-owner release, archive, text, COM and Win32 fixtures. A test-only
symbol alias provides enough backing for the runtime projection while leaving
the maintained partial root type intact. The test redirects the CRT free
boundary to observe vertex cleanup before deletion, then uses the real CRT to
release memory. It checks the full event order, input reloads after Unacquire,
captured renderer slot, late VM selection, global replacement during deletion,
font order/reloads, ignored failure returns and the all-null resource path.
In particular, pause deletion can replace its global *after* pause cleanup has
cleared it, whereas VM slots are cleared *after* their delete returns.

The current outer producer, complete ownership/field report, strict rejection,
separate full-extent diagnostic and test log are retained privately under
`.analysis/outer-runtime-shutdown/`. Unrelated exact recipes were not rebuilt:
their maintained production inputs did not change.

```bash
scripts/repo-python scripts/build-match-unit.py --unit stop-runtime-worker --unit release-pause-record-timing
scripts/repo-python scripts/compare-linked-function.py --unit stop-runtime-worker
scripts/repo-python scripts/compare-linked-function.py --unit release-pause-record-timing
scripts/repo-python scripts/test-runtime-shutdown.py
# Complete outer source is nonexact; the canonical comparison must reject it.
scripts/repo-python scripts/build-match-unit.py --unit shutdown-main-runtime
scripts/repo-python scripts/compare-linked-function.py --unit shutdown-main-runtime
scripts/repo-python scripts/test-main-runtime-shutdown.py
```
