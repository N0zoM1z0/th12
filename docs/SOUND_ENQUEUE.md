# Shared sound-effect request producers

TH12 now has complete source for the zero-pan entry currently named
QueueMenuSound, the positioned request entry and the stop-request owner. The
first entry serves gameplay as well as the recovered menu. TH11's
MeshEffects::QueueMeshEffectSound supplied a structural reference; TH12's
complete bodies, fields, COM calls and producer/consumer storage were
independently reviewed.

| Native entry | Owner | Native bytes | Retained linked candidate |
| --- | --- | ---: | ---: |
| 00453D90 | QueueMenuSound | 135 | 134 |
| 00453E20 | QueuePositionedSound | 164 | 168 |
| 00453F10 | RequestSoundEffectStop | 133 | 131 |

All three are nonexact frontiers. Complete native bodies decode to41/51/52
instructions; every instruction is reachable, with no external interior entries,
inline data or escaping branches. Neighboring CC padding is excluded. Original
names, nominal classes, authorship and production TU organization remain unknown.

## Existing physical owners

All request and runtime fields reuse the existing SoundManagerQueueView rooted
at004CF4E8. The queue owns twelve IDs at+20, twelve signed counts at+50 and twelve
rows of128 signed pan samples at+80. An ID below zero marks an empty slot. The
existing playback records are24 bytes rooted at manager+1988 (`004D0E70`).
No separate duplicate queue or runtime-value array is introduced.

The descriptor producer stride is **20 bytes** at004AE5A0, with a signed WORD
at+0A. Its independently consumed volume+8 and playback flags+C agree with the
existing definition prefix. The source keeps the unnamed final DWORD and the
observed stride, without claiming the descriptor's original class or fixed
array count.

New requests sign-extend descriptor+0A into **runtime record+4**, currently
named unknown004. This is not saved pan+10 or saved playing state+14. TH11's
8-byte source-record stride and independent4-byte destination array were not
transplanted. The producer does not otherwise alter the buffer, definition,
pan or saved playback fields.

## Queue and pan protocol

Both play entries scan from slot0, stopping at the first negative ID or matching
ID. They do not search beyond a gap for a later duplicate. A match appends one
sample at the current count and increments count when count<128. A full row is
unchanged. The descriptor-derived runtime value is not refreshed for duplicate
requests.

For a free slot, the owner writes the ID, writes the first pan sample, increments
the existing count and installs the descriptor-derived runtime value. It does
not reset a stale count or the remaining samples. If all twelve IDs are occupied
and none matches, it drops the request. Existing requests can still match the
last slot. There is no enable, volume or device-availability gate in these
producers.

QueueMenuSound uses pan0. QueuePositionedSound computes
`int(double(horizontalOffset) * 1000.0 / 192.0)` with truncation toward zero.
The multiplication/division retain the observed x87 intermediates rather than
storing an intervening float. For example, the represented float0.576f produces2;
rounding its product with1000 to float first would produce3. No centering,
clamping to1000, validation of nonfinite input or bounds check on the sound ID
is added. Caller coordinate interpretation remains separate from this formula.

The append guard has only an upper bound. A pending stop count of-1 is therefore
not filtered by a subsequent play request: the native sample address precedes
that row, then count increments to zero. A bounded pinned-VC9 example exercises
slot1's write to row0 sample127. This is an observed Windows/i386 behavior,
not a portable C++ indexing guarantee or a new hardening policy.

## Queued stop and immediate all-stop

A nonnegative stop request uses the same first-match/first-empty scan. It writes
count=-1 for an existing request, or inserts the sound with count=-1 at the
first empty slot. It leaves pan samples and descriptor-derived values alone,
performs no buffer call, and drops a missing request when all slots are occupied.
The existing ProcessSoundQueue consumer handles that negative-count marker.

Any negative sound ID takes the immediate all-stop branch over exactly**60**
existing runtime records. Each record's saved-playing flag is cleared first.
A nonnull buffer receives GetStatus, then the flag becomes status&1 and the
record's **reloaded** buffer receives Stop. Both HRESULTs are ignored. The
status local is not preinitialized; no new failed-status guard is added.
The driver uses deterministic API-written status even on failure.

A GetStatus implementation can replace the record's buffer pointer, and Stop
then targets that replacement. Null records still have saved-playing cleared.
The loop does not touch record60, descriptor values or saved pans. Immediate
all-stop does **not** clear request IDs/counts/samples; pending requests and later
appends remain possible. It is not a queue flush.

## Compiler graph and remaining work

The retained source uses one real input for zero-pan/stop and the two actual
inputs for positioned requests. Native receives sound in EDX for zero-pan,
EAX plus a stack float for positioned requests, and EAX for stop. No unused
receiver, register-forcing ABI or manufactured return was introduced.

All three complete primary-source PE/MAP/PDB owners are compared in the actual
joystick-page graph. The source's zero-pan candidate uses ECX for sound and a
counter-based loop condition, versus native EDX and pointer-end comparison.
Positioned and stop currently have no reconstructed incoming call in this page
graph; ordinary source argument boundaries remain. Strict complete-size guards
reject all three candidates. All native fields and real source symbols remain
declared for future comparison; close sizes grant no exact credit.

Existing menu, assignment, display/highlight and sprite-binding contexts now
include the actual queue source. Their ten affected linked units are explicitly
replayed, including the three previously accepted owners. Other sound-dispatch
contexts and raw keyboard snapshot are unchanged. Private CFG/field reviews,
current compiler receipts and comparisons are under `.analysis/sound-enqueue/`.
Superseded menu producer binaries were pruned during handoff cleanup; current
recipes and retained analysis reports remain available. See
[artifact retention](RE_ARTIFACTS.md).

```bash
scripts/repo-python scripts/test-sound-effect-enqueue.py
scripts/repo-python scripts/test-menu-joystick-display.py
```

The first real VC9 i386 CRT driver checks new/repeated/full/gapped requests,
last-slot handling, signed descriptor values, untouched neighboring runtime
fields, stale counts, pan precision and row saturation. Stop examples cover
positive markers, full queues, immediate60-record traversal, ignored API errors,
buffer-pointer replacement, request retention and the record60 canary.

The existing full menu-animation driver now links the actual queue owner rather
than a sound-call fixture. It checks the10/7/9 request IDs and counts during
navigation, binding assignment and saving, alongside actual digit/highlight,
lookup/event and sprite-binding bodies. Scene creation, animation execution and
raw button polling remain explicit service fixtures. Original-game runtime
comparison, actual audio output and complete product closure remain open.
