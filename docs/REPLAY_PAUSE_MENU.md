# Replay menu dispatch and pause entry

The [expanded canonical producer](REPLAY_MENU_ALL_BANDS.md) now binds all three
actual state bands and retains zero differences for the dispatcher/callback.
The earlier context and independent boundary examples below remain historical
evidence; their band fixtures do not describe the new integration executable.

UpdateReplayMenu432040/171 and its registered callback432700/10 are complete
cold exact. The dispatcher proof includes128 code bytes, a16-byte destination
table and the complete27-byte index map. OpenPauseMenu432720/299 now has complete
ordinary source but remains nonexact. These source views reuse the existing2E0
menu owner; original nominal types, authorship and production TUs remain open.

## Complete dispatcher and pause gates

The dispatcher switches on unsigned mode4. Mode0 can enter pause; modes1..11,
12..19 and20..26 call three separate native stdcall owner boundaries at4329A0,
433BB0 and434900. Other words, including27 andFFFFFFFF, skip handlers. These
are the actual byte-map ranges, not assumed equal-sized bands. The first handler
now has [complete source](REPLAY_PAUSE_STATES.md); its own switch accepts1..10,
with11 default. The later two bodies remain unsourced. Their fixed addresses and
stack-owner/RET4 protocols are kept without optional callbacks or return stubs.

Mode0 tests StageResourceFlags4B0CE0 bit20 first. If clear, input pressed4D48C4
bit100 or MainRuntime flag590 bit10 can request pause. Actual query4358C0 must
then find state flag2, and the fresh runtime-session timer current14 must be>=30
as a signed word. Source preserves the short-circuit order: blocked resource or
input paths do not dereference a runtime-session singleton through the query.
Unrelated flag/input bits do not request pause. The query's own null-state guard
is preserved; the dispatcher does not invent a null-session guard.

Every normally returning mode path advances first timer10 and second timer24,
in that order, then returns1. Entering pause changes mode to1 without dispatching
that new mode again in the same update. A state handler can change mode or replace
the global menu slot; the captured receiver's two timers still advance. A handler
exception propagates before timer advancement. The actual AdvanceStageTimer
provider remains separately nonexact, with its established source protocol.

The callback receives the published ECX context, preserves EDI while invoking
the actual private-EDI member and forwards EAX. It is an ordinary fastcall C++
wrapper, without a forced register declaration or invented result.

## Entering pause on the actual receiver

OpenPauseMenu receives the menu object rather than recapturing4B4510. It sets
mode1, lazily initializes/resets timers10/24 to previous=-1/current0/fraction0,
and ORs runtime-session flag60 with10. Initialized timer scale pointers and
unrelated flags are preserved; inactive timers acquire4B2ED0 and flag1.

It creates script4B from MainRuntime+588, stores ID1EC before actual capture
preparation, then reloads owner43E4's file6D44 and saves it at menu2DC. A fresh
runtime-session selector74 chooses script67 for any nonzero value or66 for zero,
using that second file. ID1E8 is published before event3. Actual sound-stop then
menu sound14 precede the queue's opcode6/value0/`Pause` command. Only afterward
are current animation time scale and runtime-loading words snapshotted at2D8/
200, with globals set to1.0f/0. The original receiver remains the destination
across replaced menu, session and file-source globals.

This differs from end-menu432850: mode1 rather than2, a fresh selector chooses
66/67 rather than fixed68, and sound14 is requested before the Pause command.
Both paths now have source; the shared factory and capture contracts remain in
[end-menu](REPLAY_END_MENU.md) and [capture requests](REPLAY_MENU_CAPTURE.md).

## Boundaries, tables and origin

The retained dispatcher boundary has36 instructions/all128 code bytes, four
absolute destination words at4320C0 and27 map bytes at4320D0. Guard26, register
flow, all27 indexes, all four fixed local destinations and the complete tail are
part of the strict comparison. Three preceding/five following INT3 bytes separate
the whole171-byte owner from its neighbors. The299-byte pause entry has88
instructions/all code, nine preceding/five following INT3 bytes and RET.

Callback432700 fills a reviewed inventory gap: five instructions/all10 bytes,
15 preceding and6 following INT3 bytes, with an actual direct member call at
432703. Native initialization431D70 publishes it at431DAF's immediate431DB2.
The independent following draw callback432710 is not included as padding.
No original symbol/archive establishes authorship from this registration.

Whole-file raw exterior/interior absolute scans find no candidate for these
three owners. Pause entry's six relative coincidences4226F5,42A7A9,42DB56,
431DAA,438E0F and443441 overlap noncontrol operands or opcodes;443441 is an
unrelated JMP443338 opcode rather than its displacement. Dispatcher's six
coincidences42103C,427C05,43215A,432174,4321BA and479F50 are also overlapping
MOV/ADD fields, including two FFFFFFFF-style immediates in4320F0. Callback has
no exterior interior relative candidate. Existing dispatcher/pause boundary and
indeterminate-origin reviews are retained separately from exact acceptance.

## Selected native producer and remaining frontiers

The three units share one19-TU producer with actual end-menu/factory, capture/
lookup, events, sound-stop/queue/music/menu-sound, VM allocation/reset/binding/
publication, runtime-state query and timer sources plus independent probes.
Actual script binding remains normal COFF, following the prior TH12 context;
other sources retain the explicit /GL profiles. The root supplies independent
receiver, sound/factory inputs and actual ChainElement callback/context publication.
The diagnostic address-anchor image never executes.

Final cold dispatcher171/all17 and callback10/all1 have complete primary
PE/MAP/PDB ownership and zero differences; both enter the exact ledger. The
entire171-byte dispatch extent is compared, including all43 data bytes. The first
source draft's inferred band limits were corrected by enumerating the native
map before the final producer; no result from those incorrect limits receives
credit or survives as a recipe/source checkpoint.

Pause entry is299/all19/full27 and remains strict field-layout rejection. Its
first231 normalized bytes agree. Offset231 differs in the equivalent sound14
LEA base/immediate selection; the remaining26 differences at262..295 concern
final snapshot loads/stores and return scheduling. No volatile field, inert stack
word or fabricated ABI is added. The two new member declarations preserve class
size/layout; historical lifetime/header cohorts are not replayed for unused
declarations.

Same-image capture103/all0 and query27/all1 still agree completely. Shared factory
176/all11/full11, capture preparation99/native101/all7/full92, end-menu259/all17/
full20, timer83/all4/full12 and menu sound134/native135/all9/full114 retain their
prior nonexact results. Providing this actual pause caller does not resolve those
frontiers or grant duplicate credit. Their canonical historical recipes remain
unchanged; only the selected new units are cold-built here.

```bash
scripts/repo-python scripts/build-match-unit.py --unit open-replay-pause-menu \
  --unit update-replay-menu --unit session-replay-owner-update-callback
scripts/repo-python scripts/compare-linked-function.py --unit open-replay-pause-menu
scripts/repo-python scripts/compare-linked-function.py --unit update-replay-menu
scripts/repo-python scripts/compare-linked-function.py --unit session-replay-owner-update-callback
scripts/repo-python scripts/test-replay-pause-menu.py
```

## Owned source protocols

All52 six-TU VC9 i386 real-CRT cases pass. Actual pause/dispatch/callback, state
query and timer advance run, with the easing/angle dependencies needed to link
that timer TU. Animation/capture/event/audio and the three large state handlers
have explicit observation fixtures, not production placeholders. Full2E0 original/
replacement owner, both runtime-session, runtime, input and sound shadows constrain
unrelated bytes. No diagnostic anchor, original game code or data executes.

Seven direct pause examples cover selector0/nonzero/negative, all timer flag
combinations, a different published menu owner, replacement session/file globals
during capture, signed-zero/fresh-loading snapshots, and exceptions at first/
second animation creation. The latter preserve only native-prefix writes: mode/
timers/session flags, and the first ID/second-file publication when appropriate.

All modes0..30 andFFFFFFFF cover every map entry, band edge and default. Handlers
replace mode/global owner before return, exposing stale receiver substitutions
and accidental redispatch. Eleven idle-gate cases cover resource/input short
circuiting, null state, flag2, frame29/30/negative, runtime fallback and unrelated
bits, through direct and registered-callback calls. Two final cases check handler
exception before timers and aliased timer scales: first fraction becomes28,
then second45, exposing reversed advancement. These bounded examples remain
separate from the unsourced state handlers, full menu data, malformed inputs,
whole-product runtime equivalence and portability.
