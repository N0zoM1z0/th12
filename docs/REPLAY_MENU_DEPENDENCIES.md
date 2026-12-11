# Replay menu restore and animation script lookup

The first state handler4329A0/3428 calls these two owners. Its outer switch
accepts modes1..10; dispatcher mode11 reaches the handler's default return.
The complete native extent has3365 code bytes,56 destination-table bytes and
7 alignment bytes. The later [state-handler checkpoint](REPLAY_PAUSE_STATES.md)
supplies its complete source and retains the open3384/native3428 comparison.

## Restoring a paused session

RestorePausedSession432960/59 is complete cold exact, including all7 linked
fields. The six-TU producer uses actual normal-COFF ResumeSessionSoundEffects,
actual queue/music sources and independent owner/command probes. Its complete
primary PE/MAP/PDB contribution agrees with the native private-ESI member.
The existing2E0h owner only gains an unused method declaration; historical
lifetime/header cohorts are not rebuilt.

The function clears flag10 from the current runtime session's word60, resumes
previously playing sound effects, then queues opcode7/value0/`UnPause`.
Only afterward does it reload the captured receiver's saved time scale2D8 and
loading200 into the globals, in that order. The command is `UnPause`, not a
case-normalized spelling. It does not reset mode, timers or animation IDs.
The actual caller4336B2 has already set mode0. Replaced global menu/session
slots do not replace the receiver or retroactively clear a second session.
Exceptions in either sound boundary prevent restoration of both snapshots.

The reviewed59-byte boundary has15 instructions,13 preceding/five following
INT3 bytes and RET. There is one direct entry call4336B2. Whole-file exterior
interior absolute scans find none; two raw relative coincidences42A965 and
4327A0 overlap TEST/MOV operands rather than control displacements. Original
nominal types, production TU and authorship remain indeterminate.

## Looking up an animation by script

FindSecondaryAnimationByScript462060/75 now has ordinary source. It looks up
the mutable input ID in the actual renderer, then traverses the embedded draw
node at VM+10, including the root VM itself. Each child has a signed16-bit
script word3EA; int selector-1 accepts the first node. First match returns its
ID, exhaustion returns ID0 without clearing an otherwise valid input ID.
The related traversal is not conditional on marker018.

On missing root, the native clears the input ID but still forms the node at
null+10 and dereferences it. There is no safe missing-root return. Do not add
one based on the analyzer's inferred types. A separate bounded source example
catches that access violation after observing the cleared ID; it is not game
runtime equivalence or a malformed-input safety claim.

The final three-TU producer uses actual lookup and an independent dynamic
script/ID/renderer probe. Candidate73/native75/all2 remains strict size
rejection; full normalization finds8 differing/missing bytes at67..74. The
first67 bytes agree. Native success copies the selected VM pointer ECX to EAX
before reading its ID through ECX; VC9 directly loads the ID into EAX here.
An ordinary ID-wrapper copy control produced the same73-byte result and was
reverted. No fake register argument or padding is introduced. Exact credit is
withheld. The actual state-handler context also retains73/native75; better
type/TU evidence is still needed.

The reviewed native75-byte extent has27 instructions,11 preceding/five
following INT3 bytes and both return paths. The first handler has eight real
calls, each publishing the returned ID before event6. Whole-file exterior
interior absolute scans find none. Fourteen raw relative coincidences4353FD,
4430EA,4490EC,4513E1,4513F1,451407,456819,459FF5,45D509,45D543,460DE1,
461BFF,461C22 and4771E5 overlap unrelated opcodes/operands;4430EA starts in
a conditional-jump opcode rather than its displacement. Existing independent
boundary/origin reviews remain authoritative; no original symbol or archive
proves authorship.

## Selected verification

```bash
scripts/repo-python scripts/build-match-unit.py --unit restore-paused-session \
  --unit find-secondary-animation-by-script
scripts/repo-python scripts/compare-linked-function.py --unit restore-paused-session
scripts/repo-python scripts/compare-linked-function.py --unit find-secondary-animation-by-script
scripts/repo-python scripts/test-replay-menu-dependencies.py
```

The script-lookup comparison intentionally rejects the recorded size frontier.
All18 four-TU VC9 i386 real-CRT examples pass:7 restore flag/word/signed-zero/
receiver/reload/exception cases and11 lookup root/child/first-match/exhaustion/
signed-selector/second-list/alias/missing-root cases. Complete receiver/session/
VM/renderer shadows constrain unrelated writes. Sound calls in the restore
examples are explicit observation fixtures; native comparisons use the actual
sound providers. No anchor executable or original game binary/data executes.

## December 11: exact root-inclusive script-ID lookup

The 00462060 owner compares and reads the matched ID directly through
`node->vm`, rather than materializing a separate selected-VM pointer.
This restores the native success return sequence, including the EAX/ECX
transfer before reading the ID and writing the caller's return storage.
The complete selected cold owner is75/native75 bytes (previously73),
with both linked fields replayed and zero differing bytes. The root-inclusive
wildcard rule and native missing-ID behavior are unchanged; the focused
replay-menu dependency fixture passes. The separate 00462020 pointer lookup
is also exact with its distinct root-excluding wildcard behavior.
