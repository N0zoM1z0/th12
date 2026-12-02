# Replay input playback and cursor interpretation

ReadFrame43B950/395 and its actual callback43C520/8 now have complete ordinary
source, independent of recording and lifetime ownership. Both remain codegen
frontiers. Existing exact cursor lifetimes and input append units are not
replayed or granted duplicate credit for these new declarations. Original
nominal types, production TUs and authorship remain unknown.

## Physical cursor and playback protocol

The existing24h cursor is now interpretable as recordStart0/currentRecord4,
sampleStart8/currentSampleC, header10 and signed index14, followed by its link18.
Preparation copies start pointers to current pointers and clears index14. The
historical frame/savedFrame/offset/savedOffset identifiers are retained in the
older lifetime view, with a separate typed projection here. Their physical
initialization remains correct; the old names do not establish frame counters.
The playback header's signed recordCount is at4. The complete header/file
allocation and validation domain remain open.

ReadFrame first tests runtime-session4B44E8. If absent it returns1 without using
the receiver or input. Otherwise it tests the selected cursor's index14 before
testing activeStage1D8 for negativity. A negative cursor index clears replay
current118/pressed124/released128 and returns1, preserving previous11C, frame1D0,
pointers and sample1CC. The source preserves this native pre-sign indexing
order; it does not add a stage-domain repair. A bounded negative-stage i386
fixture supplies the physically addressed preceding word, separately from any
portable array-index contract or malformed-file safety claim.

For a nonnegative stage, previous11C receives current118 first. A cursor index
below header.recordCount reads the current six-byte record. Only three words
allFFFF are the end marker: it clears current/pressed/released before calling
native service432850 and returns1 without advancing pointers, index or frame.
That259-byte service now has [complete separate source](REPLAY_END_MENU.md),
provisionally named ShowReplayEndMenu. Its observed body changes a menu owner,
session flag10, animations and audio/timing state. It remains a fixed C++ cdecl
no-argument boundary in this canonical two-TU producer. The CRT test supplies a
named observation fixture; it does not execute or replace that production source.

Other records publish zero-extended16-bit input, pressed and released words.
ActiveStage and its cursor are re-read after each global input write, rather
than cached across possible physical aliasing. The selected sample byte is
read into FPS1CC on every valid record, then record advances six bytes. Sample
advances only when signed frame%30==0, including negative multiples. The cursor
index increments afterward, then frame1D0 increments and return is1. Exhausted
record counts still copy previous, clear the three input words, and advance
index/frame, but do not read or advance record/sample pointers or replace FPS.
Negative activeStage with a nonnegative precheck clears only those three words
and advances frame. Unlike the recorder, a negative frame does not suppress
playback and no repeat-state update runs.

TH10's playback half of ReplayManager::ProcessFrame corroborates separate
record/sample cursors, low16 input publication and30-frame sample stepping.
TH12 has an earlier cursor-index guard, triple-word sentinel and its own menu
service. Its offsets, stages and actual259-byte service come from TH12, without
importing TH10's class, record count or VC7.1 profile.

## Native boundaries and references

The retained reviewed reader boundary has101 instructions covering all395
bytes, begins directly after recorder43B94F and ends with RET43BADA. Five
following INT3 bytes precede the independent43BAE0 gap entry; those bytes do
not extend this owner. Callback43C520 has four instructions/all8 bytes, with9
preceding and8 following INT3 bytes. Its call43C521 reaches the reader. Actual
startup43AE80 publishes the callback in43B35B's immediate43B35E and its context
at43B362 before registering the chain at43B368. No original provenance binds
either body to an author or nominal class.

Whole-file raw exterior-interior scans find no absolute candidate for either
owner. The reader's21 relative coincidences are overlapping noncontrol operands
or opcodes at41B9C1,423D32/DBF/E32,428D82,430A27/36,43A8E0,43B713/74C/76F,
43B7EF/7FF/88C/8C5/8F2/916/93B,43BBCD,44A9E9 and44B63B. The43A8E0 gap
coincidence is the displacement of FLD [EDX+1074] at43A8DE. The callback's two
coincidences are42B995, overlapping42B994's JNP opcode before its real field,
and43C1FC, the opcode of AND EAX,80000003. None establishes an exterior interior
entry. Inventory gaps are not silently classified as padding.

## Selected producer and complete comparison

Only read-replay-input-frame and replay-input-playback-callback share this new
two-TU producer, consisting of playback and a probe with an independent receiver
plus actual ChainElement callback/context publication. ShowReplayEndMenu remains
a fixed native address boundary. The diagnostic anchor image never executes.

The first complete target-bound cold reader gives391/native395/all19/full367,
missing four bytes; strict comparison rejects size. Actual native ECX receiver,
all19 required linked fields, repeated live cursor selection and the sample/
record/index progress operations are supplied naturally. Native entry ECX stack
reservation, EDI save placement and return paths differ; matching local instruction
segments does not grant exact credit. The callback is5/native8/all1/full7, lacking
the native PUSH ECX/CALL/POP ECX form in favor of a tail. No stack placeholder,
volatile field or fabricated ABI is introduced to mimic those instructions.
The later14-TU end-menu graph supplies the actual259-byte provider and leaves
reader391/all19/full367 and callback5/all1/full7 unchanged. Adding that provider
alone is excluded as a solution to the remaining ECX frame/return form. It does
not replay or replace the canonical two-TU producer here.

```bash
scripts/repo-python scripts/build-match-unit.py --unit read-replay-input-frame \
  --unit replay-input-playback-callback
scripts/repo-python scripts/compare-linked-function.py --unit read-replay-input-frame
scripts/repo-python scripts/compare-linked-function.py --unit replay-input-playback-callback
scripts/repo-python scripts/test-replay-input-playback.py
```

## Owned runtime protocols

The two-TU real VC9 i386 CRT driver contains actual playback and a synthetic
menu-service boundary fixture. An input accessor supplies the full134h projection
and16-byte redzones. Full2E0 owner, input, headers, records and sample shadows
constrain the footprint; no game code, diagnostic anchors or original data runs.

All18 cases pass: absent runtime with unused receiver; negative cursor index;
frames0/1/29/30 and negative-30/-29; exhausted/negative record counts with null
record/sample pointers; native INT_MAX-to-INT_MIN index/frame words; triple-FFFF
sentinel and each partial sentinel; callback dispatch; and menu-fixture mutation
of owner/stage/runtime before return. The service fixture observes cleared input
and copied previous before replacing those states, exposing any incorrect
post-service advancement. The negative-stage example preserves native precheck
ordering. The physical input-alias example places current118 on activeStage1D8:
the first record changes stage1 to2, so later words, FPS, record/sample advancement
and index increment must use stage2. This catches caching the initially selected
cursor across global publication. These bounded protocols remain separate from
whole-game equivalence, validated file format, arbitrary stage safety and
portability.
