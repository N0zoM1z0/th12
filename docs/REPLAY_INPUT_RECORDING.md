# Replay input recording and update callback

RecordFrame43B7E0/368 now has complete ordinary source. Its actual registered
callback43C510/7 fills a separately reviewed inventory gap. The independent
recording projection preserves the existing2E0 replay lifetime declaration;
native codegen, source protocols, whole-product runtime and portability remain
separate gates. Original nominal types, authorship and production TUs are open.

## Input and recording contract

With no runtime-session singleton4B44E8, RecordFrame returns1 without using the
receiver, input or timing owner. Otherwise it copies replay current118 to
previous11C, then captures only the low16 bits of physical input4D48B8. The
existing134h replay repeat projection shares that input root; it is not a second
input allocation. The old130h physical-input prefix alone does not establish the
complete production global's allocation or every field's nominal meaning.

MainRuntime+200 flag200 selects the following synthesis. A physical bit8 sets
bit400 immediately. Physical bit1 increments unsigned counter114; a result>=8
sets bit8 and clamps the counter to8. Releasing bit1 clears counter114. Unsigned
wrapping occurs before the threshold test. Without flag200, bit400 is synthesized
only when bits1/8 are both present and heldFrames[0]/[3] are each below5. These
tests use the counters before the actual repeat-state update40F690. Other flag
bits do not select this behavior. The native ordering does not turn a synthesized
bit8 into an additional bit400 test in the same frame.

Actual UpdateReplayInputRepeatState runs even when the signed frame counter1D0
is negative. A negative counter then returns1 before sampling, input append or
frame increment. Other frames sample only when frame%30==0: timing singleton
4B43E0's float34 is promoted,0.5 is added as double and values>=256 are clamped
to255; the other branch truncates to an unsigned byte using the native x87
conversion. The byte is written directly through the current chunk's18A0
cursor, which advances by one. This call does not use the independent sample
helper's30-byte return threshold or allocate solely because of that threshold.

The current chunk receives low16 current/pressed/released via actual record
append43C9B0. Its900-record result triggers actual AllocateInputChunk43CBB0 on
the captured receiver, using activeStage1D8. The returned embedded link replaces
currentFrameLinkA0; the signed frame word increments afterward and return is1.
An allocation exception therefore leaves the completed last record, its end
pointer and repeat-state writes visible, while preserving frame1D0/current link.
Allocation may change global owners or activeStage; its already captured stage
argument and receiver still determine the appended channel.

TH10's ReplayManager::ProcessFrame corroborates the input/sampling/rollover
structure and direct FPS cursor write. TH12's input synthesis, negative-frame
guard,900-record block and separate mode-specific recorder come from TH12 bytes.
TH10's input mask, record extent, production TU and VC7.1 profiles are not reused.

## Boundary and origin review

RecordFrame has97 instructions covering all368 bytes, a terminal RET and14
preceding INT3 bytes. The independent playback entry43B950 starts immediately
after it without an intervening gap; it is not recorder padding. Existing
boundary/origin reviews are retained. Callback43C510 has MOV EAX,ECX followed
by a direct tail at43C512 to43B7E0, covering all7 bytes, with7 preceding and9
following INT3 bytes. Actual construction43AE80 publishes its address at
43B0DE's immediate43B0E1 and the replay context at43B0E5, before registration.
This establishes a real chain callback, without proving original authorship.

Whole-file raw exterior/interior review finds three recorder absolute
coincidences: file43446 overlaps444045's short JE and the following MOV ECX,43;
file53699 overlaps454299's INC EAX and MOV ECX,43; fileA3409 crosses aligned
float370.0 atA3408 and the following float-176.0. None establishes a pointer.
All nineteen raw relative candidates are overlapping noncontrol fields or
opcodes:41BC2D,422948,42940B/466/490,42B7AE,42D56F,42D8A3,436D09/91,
43A10C/141/17F,43A888/8A0,43B623/65C/741 and47E312. In particular43A888/
8A0 are displacement bytes of the two FLD [ECX+1078] operations in an inventory
gap, and47E312 is the opcode of an unrelated call47DEEB, not its REL32 field.
Callback has no raw absolute interior candidate; its sole raw relative
coincidence43C42E is the immediate of43C42D's PUSH E1. No established exterior
interior entry follows from these scans.

## Selected native context and source controls

The two selected units share one six-TU producer: recording, actual preparation/
input allocation, actual channel/cursor lifetime, quantized setter, actual replay
repeat and an independent probe. The probe supplies a real receiver and separate
repeat-state input, plus actual ChainElement callback/context publication. The
diagnostic anchor image never executes. Historical preparation and repeat
accepted units are not rebuilt as a cohort merely because they supply this TU.

The first source uses a float FPS temporary and256.0f. It compiles to379/native368,
with an extra float store/reload and a different comparison constant; it cannot
bind the declared native double256.0 field and grants no full comparison credit.
The retained double temporary/0.5/256.0 restores the entire native sample block.
Its complete cold result is369/native368/all24/full225, one extra byte; strict
comparison rejects size. The first unsigned count test loads a reusable constant5
instead of loading the first count into ECX, and append-argument scheduling also
differs. A matching normalized sampling segment does not grant recorder credit.
Callback7/all1 has complete cold primary PE/MAP/PDB zero-difference proof.

Same-image actual repeat137/all0 and record append83/all0 remain zero; actual allocation150/all2
retains the prior nine stack-cleanup/cursor-store scheduling differences. This
actual caller does not resolve that frontier or grant duplicate support credit.
An independent complete six-TU ordinary nested-count/local-chunk control still
gives369/native368/all24/full224. It does not resolve the first count comparison
or extra byte and is discarded. The retained original source fingerprints verify
against its original cold producer after restoration, without receipt refresh.
No volatile loads, fabricated registers or padding are introduced.

```bash
scripts/repo-python scripts/build-match-unit.py --unit record-replay-input-frame \
  --unit replay-input-recording-callback
scripts/repo-python scripts/compare-linked-function.py --unit record-replay-input-frame
scripts/repo-python scripts/compare-linked-function.py --unit replay-input-recording-callback
scripts/repo-python scripts/test-replay-input-recording.py
```

## Owned runtime protocols

The six-TU real VC9 i386 CRT driver runs actual recording, input repeat, record
append and allocation, with owned linked chunks and synthetic globals. Its input
accessor supplies the full134h projection plus16-byte redzones, independently of
the older input prefix. A separate32-counter reference computes full repeat/
pressed/released state; byte shadows constrain the whole input,2E0 replay owner,
replacement owner,18B0 chunk and runtime. It does not execute target bytes,
anchors or a reconstructed game.

All20 cases pass for the retained source: absent runtime with unused receiver;
low16 input capture; flag200 and independent other flags; hold7/8, large counter,
unsigned wrap and release; held-count4/5 edges; negative frame with repeat update
but no timing access; nonsample frames;59.4/59.5 rounding and255.4/255.5/300 caps;
900th-record rollover; receiver/stage/global mutation during new; and throwing
allocation after record append. No sample-only rollover or post-exception frame
increment is invented. The bounded fixture does not establish arbitrary floating
input safety, full-game behavior, original file format or portability.

Actual playback43B950/395 now has [complete source](REPLAY_INPUT_PLAYBACK.md),
remaining nonexact. Next source closure can follow its end-menu provider432850/
259 and larger recording/preparation caller43AE80/1487. Host suspension41D560/1108 and emitter refresh
4385B0/1968 remain independent unsourced runtime dependencies.
