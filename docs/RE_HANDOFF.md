# TH12 reconstruction handoff — 2026-12-01

Read [AGENTS.md](../AGENTS.md), this handoff, then the selected topic and ledger
rows. The current operator explicitly requests progress commits and pushes with
the prefix `gpt-6.1-sol:`. This supersedes the previous checkpoint's local-only
publication instruction for this work. Compare affected units only. No compiler,
analyzer or test job is left running at transfer, and no uncommitted source
experiment is retained.

## State and authority

[Generated progress](PROGRESS.md) is the count authority; regenerate it from
the ledgers rather than copying totals into this handoff.
Source presence, exact codegen, dependency gates, native-product closure, runtime
semantics and portability are separate. `config/build.toml` is still a skeleton:
the reconstructed game is not runnable. Diagnostic address-anchor images must
never be executed as games. Bounded source tests do not establish original-game
parity. Boundaries and origins of all tracked candidates are reviewed. Executable
gaps, the provisional inventory denominator and indeterminate authorship remain
open.

| Fact | Authority |
| --- | --- |
| Native extents and source owners | `config/functions.csv` |
| Boundary / origin review | `config/function-boundaries.csv`, `config/function-origins.csv` |
| Source mappings | `config/implemented.csv`, `config/reccmp-functions.csv` |
| Accepted complete exact units | `config/matches.csv` |
| Compiler profiles, sources and bindings | `config/match-units.toml` |
| Native product status | `config/build.toml` |

## Latest checkpoint

Complete first source for saving0043D2E0/639 in `ScoreRecordingWriter.cpp`,
retaining the historical `SaveReplayRecording` name for score-record
serialization. Its full cold primary is **637/native639,36/native37 fields,
224 full differing/missing positions including two missing bytes**. First411
bytes agree in the complete role-bound diagnostic; strict size/PDB rejects.
No prefix or exact credit. `ScoreRecordingFile.hpp` shares the real24-byte file
header and12-byte chunk prefix with the reader. Header+4 is declared total
file bytes, published as packed length+18h; the reader does not validate it.

The actual reader in this producer preserves both genuine checksum lengths.
Without it, constant propagation deletes the writer's45F4h argument and the
first candidate gives637/639,36 fields/full309. With it, serialization,
four-accumulator metadata checksum, compression/cipher and open-failure cleanup
all recover the complete native first411 bytes. Remaining I/O code caches the
WriteFile IAT in ESI and puts payload length in EBX; native uses two direct IAT
fields and ESI length. Explicit first-header/both write blocks retain637/full224;
keep ordinary shared-file calls. Do not force registers, cache barriers or fields.

The writer iterates seven signature-selected records, publishes indices and
checksums, appends metadata, compresses and encrypts, then writes header/payload.
It preserves ignored short-write returns and repeated close/unlock operations.
Compressor0044C3F0/795 remains a three-stack-argument RET12 declaration; its
actual body is the next meaningful dependency. Read [saving contracts](SCORE_RECORDING_WORKSPACE.md#saving-compression-boundary-and-file-writes).

Actual writer support checksum79/no fields, gather284/all3, scatter284/all3,
decompressor472/all4, open180/all17, write88/all8 and error-log207/all11 compare
completely with zero differences. SharedFile.cpp `/Ob2` is support-only for
this producer; historical shared-file profiles/recipes remain unchanged.
Reader primary and writer-support copies retain388/405/all8/full286. Its
actual supporting metadata215, constructor132, factory96 and resource466 also
remain fully zero-difference. No title source/header changes were needed.

Top-level invalid-header guard gives reader390/405/all8/full288; a shared
failure label at the nonpositive-length guard retains388/full286. TH10's
shared-label experience does not close these TH12 exits. Stage-before-score
assignment retains record169/all5/full18 at the same differing positions.
All three bounded checks are discarded. Related final cold builds ran serially
on one CPU at low priority. Lightweight CI, generated progress and diff checks
passed; masked duplicate scanning still finds only40A20E's ten-byte shape.
Source/recipe checkpoint `f0e22d2` is committed and pushed. Build families,
receipts and private experiments were removed after terminal jobs. No compiler,
analyzer or test job remains live; operational tools/state are preserved.

## Previous checkpoint (stored-score reader)

Complete first source for stored-score file reader0043D140/405 in
`ScoreRecordingReader.cpp`, rooted at its actual factory/constructor with real
cipher, decompressor, checksum, resource and RNG bodies. The retained complete
primary is **388/native405, all8 fields,286 full differing/missing positions
including17 missing bytes**. Strict PDB/size comparison rejects; no exact credit.
Native stack/RET4, split saves, full parsing and fallback paths are recovered.

The native reader allocates four times decoded length; checks recognized chunks
in version/checksum/fixed-size order; copies record index+C without bounds;
and advances rejected known chunks by their declared size. Unknown signatures
return zero, retaining prior updates. No allocation/result/range guards are
invented. Missing/rejected headers get a cleared24-byte fallback with signature
31324854h, version2 and+C=100h. Whole-product/data/runtime closure stays open.
Read [native reader contracts](SCORE_RECORDING_WORKSPACE.md#file-reader-and-native-validation-order).

The actual supporting metadata215/all16, constructor132/all6, factory96/all5,
resource466/all36, cipher284/all3, decompressor472/all4 and checksum79/no fields
also compare completely with zero differences in the new graph. Their primary
recipes are unchanged. No title drawing source/header changes were needed.

Guard/do-while plus embedded allocation gives387/full292; removing only the
reader TU's EH option leaves388/full286. Retain the first while/profile. The
remaining reader frontier is the native early/shared-exit loop layout and
argument/register scheduling. Raw cleanup-shaped45/76/56-byte entries at
43D020/43D0B0/43D100 have no direct/address references; no callers are fabricated.

A literal ten-row bound fully unrolls record initialization to704/native169,
32 external fields and695 full differences including535 extra bytes. It also
changes the initializer to stack/RET4 and the constructor to133/native132,
full49 including one extra byte. Retain the decreasing-score condition.
A reader switch in that discarded support context gives386/405/all8/full288,
reverses record/metadata arm order and still merges exits. Both sources are
restored before final selected cold comparisons; do not repeat these trials.

Final selected cold comparisons confirm the retained reader388/405/all8/full286,
record169/169/all5/full18, and strict zero-difference metadata215, constructor132
and factory96. The actual seven supporting provider extents above also compare
completely. Only the reader and related workspace contexts were rebuilt,
serially on one CPU at low priority; no historical cohort replay. Lightweight
CI, generated progress and diff checks passed. The masked duplicate scan still
finds only40A20E's ten-byte shape with its unsupplied real provider.
Source/recipe checkpoint `05f1b72` is committed and pushed. Complete successful
and failed comparison families, receipts, raw views and private experiments
were removed after terminal jobs. No compiler/analyzer/test job remains live.

## Previous checkpoint (workspace geometry and creation)

Three new complete cold primary PE/MAP/PDB exact owners in
`ScoreRecordingWorkspace.cpp`:

- Stored-score metadata initialization0043CEB0:215 bytes, all16 linked fields.
- Workspace construction0043CF90:132 bytes, all6 fields.
- Workspace creation0043D050:96 bytes, all5 fields including its owning EH static.

The actual allocation is1EDFCh: eight-byte header/payload prefix, **seven**
45F4h records and448h metadata at1E9B4h. Earlier flag initialization visits
six records only; the seventh role remains unproved. Concrete records contain
five ten-entry score lists at10h, count588h, frames58Ch, counts590h, stage cells
5A4h and113 card/stat slots of90h bytes at664h. Earlier drawing projections include
the root's eight-byte prefix. Nine bytes are copied into names, leaving an
alignment byte before the64-bit timestamp; logical capacity remains unproved.
Read [workspace contracts and codegen](SCORE_RECORDING_WORKSPACE.md).

The record initializer0043CE00 remains169/169 with all5 fields bound in the
complete diagnostic and18 differences. Native induction uses the stage field;
candidate uses the name field. Indexed access fixes the actual ESI receiver
and closes the constructor. Pointer walking gave122 differences and seven
constructor differences; nine-byte views and fixed-nine aggregate copies do
not close18. Strict field-layout binding rejects this frontier.

The constructor includes the real resource-loader graph and actual RNG body,
with preserved Resource support profiles and support-only Random.cpp `/Ob2`.
Accepted Resource/Random recipes remain unchanged. Reader0043D140/405 is only
a stack/RET4 declaration; decoding, data and runtime closure remain open.
The full workspace view is shared by the two name handlers. Replay-name932/
all49 remains strict exact; score-name848/native847/all40/full628 remains its
frontier. Row-latch and branch-local score-pointer variants gave709 and are
discarded. Other affected title frontiers retain their measured results below.

Only affected producers were cold-built, serially on one CPU at low priority.
The normal-COFF update callback source is unaffected and was not rebuilt.
The linked draw callback remains7/all1 exact. Complete current dispatch140/
all14/full60, score644/native673/all30/full643, replay1212/native1180/all51/
full1096 and stage411/all19/six retain their frontiers. The actual resource
loader in the new workspace context also compares466/all36 with zero differences;
its accepted primary recipe is unchanged. The masked duplicate scan still
finds only40A20E's ten-byte callback shape with its unsupplied real provider.
Lightweight CI, generated progress and diff checks passed. Source/recipe
checkpoint `a43ef87` is committed and pushed. Complete successful/failed build
families, receipts and private experiments were removed after terminal jobs.
No compiler/analyzer/test job remains live; preserved operational state is
listed below.

## Previous checkpoint (replay-name drawing)

New cold complete primary PE/MAP/PDB exact owner: replay-save/name drawing
00448FB0, **932 bytes, all49 linked fields**, source `TitleNameEntryDrawing.cpp`.
Native stack/RET4, full raw interior scans and the existing925-code/seven-align
boundary are reviewed; origin remains indeterminate. No data/runtime credit.

- The header and editor need separate position lifetimes, with one physical
  stack slot. ASCII reads belong at loop heads. The final keyboard owner is
  captured once and reused for white, style0 and white stores. Re-fetching the
  global between those stores gives930 bytes and290 complete differences;
  the single owner snapshot recovers every byte and all register choices.
- Score-name drawing00448690 now has complete **848/native847, all40 fields,
  628 full differing/extra positions including1 extra byte** source. Native
  stack/RET4 and10h locals are recovered. Score-entry addressing, row-offset
  advancement across formatter calls and register allocation remain open.
- All five drawing switch targets now have source. In the new exact producer,
  complete dispatch140/all14/full60, score644/673/all30/full643,
  replay1212/1180/all51/full1096 and stage411/all19/six remain their frontiers.
  Source return declarations for states14/15 are now correctly integer.

Preserve the native asymmetry: score-name leaves ASCII style1, and its committed
list also keeps the last gradient color. Replay-save phase3 does not enable
style1; its common reset clears style before white. The editable string's
physical span does not establish its logical capacity. Tables/formats remain
extern-only. Read [name-entry contracts and exactness](TITLE_SCENE_LIFETIME.md#name-entry-and-replay-save-drawing).

The initial826/847 (38 fields)/917/932 (47 fields) sources lose native owner
reloads. Loop-head reloads recover all40/49 fields. The slot iterator and
loop-latch row forms retain the same930-byte intermediate; neither annotation
nor compiler profile changes are needed. Keep the captured reset owner and
separate positions; do not repeat the failed forms. The masked duplicate scan
still yields only40A20E's ten-byte thunk shape with its unsupplied real provider.

Cold comparisons cover both new primary owners and all affected dispatch,
score, replay and stage extents. The update/draw callbacks remain seven-byte
exact in fresh selected producers. The actual formatter80/all4 and queue207/
zero-field support owners also compare completely with zero differences in
the new exact image; their primary recipes are unchanged. Only related units
were rebuilt, serially on one CPU at low priority. Lightweight CI, generated
progress and diff checks passed. No compiler/analyzer/test job remains live.
Source/recipe checkpoint `243471a` is committed and pushed.

## Previous checkpoint (score source and shared title frames)

Complete first source for score-list/statistics drawing00447E10/673:

- Packed1Ch entries, five difficulty lists of ten entries, signed stage/rank,
  an earlier ten-byte name projection (the initializer copies nine),64-bit
  timestamp and float metric. Root-relative rows end at+590;
  count/frames/five difficulty counts end at5A8, before stage cells+5AC.
- Cold score primary **644/native673, all30 fields, 643 full diagnostic
  differing/missing positions including29 missing bytes**. Native stack/RET4
  versus candidate EDI/RET is open; native reuses its incoming slot for the row number.
- The actual score dependency recovers the drawing dispatcher's native aligned
  EBP frame and replay's native plain18h frame/EBP loop counter. Native case
  order11/10/14/15/8 now gives dispatch **140/140/all14 fields, 60 differences**.
  Fixed fields/local targets reject it: the score call lacks its native PUSH.
  Replay is **1212/native1180/all51 fields, 1096 full differences including32
  extra bytes**, superseding the previous120/140 and1237/1180 contexts.

All three actual stage/replay/score drawing sources are included in the
selected title producers, preserving the ASCII support's own `/Oi` profile.
The score return is correctly declared integer; no ABI-forcing wrapper,
register annotation, padding or target edit is added. Read
[score contracts and complete frontiers](TITLE_SCENE_LIFETIME.md#score-list-drawing-and-stored-record-layout).

The selected score/update-callback/draw-callback/stage/replay producers were
cold-built serially on one CPU at low priority. Both callbacks remain complete
seven-byte exact; stage-list remains411/all19 fields/six differences. All four
nonexact drawing extents received full native comparisons with complete
primary PE/MAP/PDB ownership, source receipts and every decoded field. No new
exact ledger entry or historical-cohort replay. Lightweight CI, generated
progress and diff checks passed.
Source/recipe checkpoint `0482e15` is committed and pushed.

Before score integration, combining stage8/state11 in a real graph or one TU
retained every previous result. A shared replay position local retained1237;
const settings references retained stage-list411/six. These bounded private
checks are discarded, as is the initial score if-guard644/full640 variant;
retained switch source gives644/full643. Do not repeat these hypotheses.
The masked duplicate scan still finds40A20E/10 versus an existing chain thunk,
but its real265-byte provider40A020 is unsupplied; masking gives no exact credit.

## Previous checkpoint (replay source and CRT time identity)

Complete first source for replay-selection drawing00446C20/1180:

- Retained cold primary **1237/native1180, all51 fields, 1198 full diagnostic
  differing/extra positions including57 extra bytes**. Strict size comparison
  rejects; no exact ledger addition. The full25-entry list, animated header,
  stage values, metadata snapshots and global reloads are present.
- Actual source naturally recovers its EDI receiver and the caller's EDI save.
  Drawing dispatch is now **120/native140, all14 fields, 112 full differing/
  missing positions including20 missing bytes**, superseding116/123/24 below.
  The native aligned caller frame remains open; real provider visibility
  explains the register but not the frame.
- Metadata time at+C is **64-bit, packed to four-byte alignment**. Native
  wrapper46D8E4 calls secure body46D62C, which reads both DWORDs. VC9's39-byte
  localtim.obj/loctim64.obj wrappers have identical unrelocated code and different
  secure-call relocations. The old masked32-bit fingerprint note is corrected;
  library exclusion remains, without CRT exact credit.

The affected update/draw callbacks cold-compare seven-byte exact again. The
stage-list owner remains411/all19 fields/six differences. Only these affected
contexts and the new replay/dispatch producers were rebuilt. No historical
cohort replay. Lightweight CI, generated-progress and diff checks passed.
Source/recipe checkpoint `3f3a08c` is committed and pushed. See
[complete replay contracts and failed profiles](TITLE_SCENE_LIFETIME.md#replay-selection-drawing-and-time-identity).

Private cdecl/stdcall declarations give the same1237-byte body. `/fp:fast`
retains its64-byte-aligned frame and introduces reciprocal multiplication;
`/Os` gives1113/native1180, all51 fields and1136 full differences including67
missing bytes, plus a68-byte support dispatcher. These are discarded. Keep
the retained `/O2` profile and actual graph. TH10's graph-completeness and
per-TU-profile lessons remain useful; its VC7.1 profiles are not transplanted.

## Previous checkpoint (initializer, callbacks and stage list)

Two new complete cold exact owners:

- Title update chain thunk0043FC90: **seven-byte normal COFF, one relocation**,
  ECX context pushed to the updater's reviewed stack/RET4 boundary.
- Title draw chain thunk0043FCA0: **seven-byte primary PE/MAP/PDB, one field**,
  native ECX-to-EAX transfer and tail jump. Its address must escape through the
  actual initializer; a direct-call-only probe lets LTCG shorten it to5 bytes.

Three new complete source frontiers:

- Title initializer0043F3D0: **275/275, all15 fields, two differences at184/235**.
  Actual registration/acquisition/log graph; EAX acquisition slot versus native
  ECX is the only gap. Failure uses ordinary AppendLog and preserves published
  chains; the maintained acquisition interface is unchanged.
- Drawing dispatch0043FC00: **116/native140, all14 fields, 123 full diagnostic
  differing/missing positions including24 missing bytes**. Candidate-local
  destinations retain their relative offsets; strict size comparison rejects.
- Stage-list drawing004463C0: **411/411, all19 fields, six diagnostic differences
  at127/133/139/246/252/258**. Strict bindings reject four transposed settings
  reads; two associated LEA operands differ. Session-settings ownership,
  phase switch and direct value access recover the native reloads, size and
  address shape. Final source keeps the normal character/shot record view and
  explicit selection snapshots; neither these nor sum commutation closes6.

Drawing dispatch and both callback entries were missing from the provisional
inventory and now have explicit boundary/origin reviews. All five affected
source owners received complete native comparisons. New shared-TU callback
changes were replayed explicitly; historical header cohorts were not replayed.
Pre-existing recipes and document interfaces are unchanged. Lightweight CI
and diff checks passed. Read [title contracts](TITLE_SCENE_LIFETIME.md#initialization-and-callback-dispatch)
and [stage-list ownership](TITLE_SCENE_LIFETIME.md#stage-list-drawing-and-settings-ownership).

Private acquisition hypotheses are discarded: filename-first gives273 bytes,
all15 fields and91 full differing/missing positions, retaining EAX slot;
ordinary cdecl gives275/two. The first scalar-alias stage reader gave406 bytes.
Do not repeat those variants, swap native field bindings or mask the six bytes.

## Previous checkpoint (laser drawing, title creation and loader)

Five new complete cold primary PE/MAP/PDB exact owners:

- Host timed-animation reset 00421430: **126 bytes, four fields**. Real event
  service context, two event1 signals, flag200h clear and lazy timer reset.
- Line/infinite laser drawing 00429AF0/0042B100: **182 bytes, twelve fields
  each**. A normal first-VM pointer retains its lifetime across AddAngles and
  recovers the native EDI base and full schedule. The actual drawing service
  graph is present; that provider remains a separate nonexact owner.
- Title creation/worker start 0043F6B0: **106 bytes, seven fields**. Real title
  constructor and worker bodies, preserved per-TU profiles.
- Title loader thread 0043F320: **165 bytes, twelve fields**. This owner was
  missing from the provisional inventory. All 47 instructions, both returns,
  the reachable NOP, neighboring INT3 gaps and external references are now
  reviewed. It consumes no context and uses plain RET; the creation source
  explicitly casts its no-argument cdecl entry to the thread API callback type.

In the loader's combined producer, separate read-only full owner/field reviews
also confirm actual creation106/all7 and constructor201/all4 with zero byte
differences. Their accepted primary recipes remain unchanged. See
[title creation/loading](TITLE_SCENE_LIFETIME.md#creation-and-loader-entry),
[laser drawing](KNOWLEDGE_BASE.md#laser-family-vtable-slots) and
[host reset](KNOWLEDGE_BASE.md#host-counters-and-quantized-reference-input).

The counter indexed-postincrement experiment fixes fragment address/event
allocation but moves the increment before the callback: life210 retains twelve
differences. An inline next-slot helper retains the original21. Both were
discarded; unchanged source cold-compares again at21/24 differences. No
historical header cohort was replayed. All five new owners passed complete
strict comparisons, lightweight CI and diff checks.

## Previous checkpoint (stored flags, ending release and host frontiers)

Two new complete cold exact owners:

- Stored-flag initialization 0043F1E0: normal COFF, all 99 bytes and its sole
  relocation. Six records contain four groups of six eight-byte flag cells;
  the separate 16-byte initialization spans workspace+1E9CA..1E9D9.
- Ending singleton release 004110E0: complete 27-byte primary PE/MAP/PDB owner,
  all three linked fields. Its real 405-byte destructor is present in the same
  context; a separate complete owner/field review confirms all 36 fields and
  every byte with zero differences. The older destructor recipe is unchanged.

Three new complete source frontiers:

- Host life/bomb icon updates 0041CE60/0041CF40: **210/210 and 213/213 bytes,
  exhaustive zero linked fields, 21/24 differences**, confined to fragment-slot
  address/event scheduling. Filled and empty loops match. The genuine
  `SpendSessionBomb` caller is included; its older accepted recipe is unchanged.
- Quantized reference input 0043ADD0: **110/110 bytes, two uniquely bound fields,
  52 full diagnostic differences**. Native coefficient field +30 versus
  candidate +24 fails the strict field-layout gate. Natural stdcall source
  acquires the native private ECX input through LTCG.

The new inline `SceneAnimationVmView::Notify` calls the callback before storing
the event, with no interpreter execution or layout change. Its separate private
25-byte owner 0040D6E0 still needs the actual record-update caller context.
Only selected affected comparisons ran; historical header cohorts were not
replayed. Lightweight CI and diff checks passed. Read
[stored flags and release](KNOWLEDGE_BASE.md#stored-flags-and-ending-singleton-release)
and [counter/setter contracts](KNOWLEDGE_BASE.md#host-counters-and-quantized-reference-input).

The rectangle contacts still have four differences after a declaration-order
check; `/fp:strict` produces 308 bytes and is rejected. Setter inline helpers,
aggregate copies and strict floating mode do not close its scheduling gap;
`/O1` gives 108 bytes with the wrong input register. The retained profiles are
restored to `/O2`. Counter event temporaries and free/member Notify variants do
not close the fragment block; modifying the fragment formal parameter gives
209 bytes and was discarded. Do not repeat these variants or mask their gaps.

## Previous checkpoint (rectangle contacts and memory seek)

Four new complete source owners, all still explicitly nonexact:

- Line/infinite/curve rectangle contacts 0042AA60/0042C080/0042E5B0:
  **278/278 bytes each, three bound fields, four differences** at
  +88/+94/+102/+108. These are cosine/X and sine/Y operand-load order, not
  missing paths or unbound calls. The native aligned 24h frame is recovered.
- Memory-file Seek 0044CE10: 113/native109, zero linked fields, 17 complete
  differing/extra positions including four extra bytes. The ESI save is
  shrink-wrapped and the case-0 failure exit duplicated instead of shared.

The laser `Slot24` declarations now take a position pointer and float radius,
replacing two opaque integers. All 21 accepted base-default owners from the
affected TU cold-compare exactly. Other historical header cohorts were not
replayed. No new exact ledger rows were added. All four new owners had complete
native comparisons; lightweight CI and diff checks passed. See
[typed rectangle contacts](KNOWLEDGE_BASE.md#typed-laser-rectangle-contact-overrides)
and [memory-file seek](KNOWLEDGE_BASE.md#complete-memory-file-seek-source).

A fresh cold sound-provider audit establishes 134/native135 with all nine
fields, 114 full diagnostic differences including one missing byte. The
candidate's integer-index loop bound and folded counts address differ from
native pointer LFTR, in addition to its ECX-versus-EDX sound input. Real-pan,
global-member and TH10-style while/active-ID private hypotheses did not close
the tested contexts and were discarded; the production sound source is
unchanged. See [the audit](KNOWLEDGE_BASE.md#sound-queue-cold-context-audit).

## Previous checkpoint (startup, ASCII and laser controls)

Four new complete cold normal-COFF exact owners:

- Frame-clock/power-settings startup 0044FFB0/100, eight relocations.
- ASCII update callback 004014B0/22, one fixed aging-callee relocation.
- Centered rectangle outside test 004086B0/123, one half-width constant.
- Sound-manager initialization 00454B30/80, six relocations. The full owner is
  52A0h bytes; the public queue view still ends at 5274h. Canonical storage must
  cover the full extent before product execution.

New source frontiers: ASCII queue aging 004022A0/124 (100-byte COFF, no fields,
117 full differing/missing positions); line/curve vector controls
00429520/0042D890 (225/native231 each, all five fields, 211 full differences);
line/curve deceleration controls 00429400/0042D6E0 (**279/279 each, all five
fields, only two differences at +27/+33**). The latter are entirely the
`QueueMenuSound` ECX-versus-native-EDX input. Read the knowledge base sections
[startup and vector controls](KNOWLEDGE_BASE.md#frame-clock-startup-ascii-queue-aging-and-laser-vector-controls)
and [deceleration and sound initialization](KNOWLEDGE_BASE.md#laser-deceleration-slots-and-sound-manager-initialization).

The sound-provider source is unchanged. Two private loop variants (local slot
inside an indexed loop and direct array indexing) retained the same ABI gap and
were discarded. Existing exact source contexts were not modified or replayed.
All new owners had complete affected comparisons; lightweight CI and diff
checks passed. These static results add no native-product/runtime closure.

## Earlier checkpoint (64 new exact owners)

Findings are in the knowledge base sections
[duplicate bodies, trace hooks and leaves](KNOWLEDGE_BASE.md#duplicate-body-owners-trace-hooks-and-standard-abi-leaves),
[gameplay startup and wall bounce](KNOWLEDGE_BASE.md#gameplay-scene-startup-and-record-wall-bounce)
and [STL instantiations and the second leaf batch](KNOWLEDGE_BASE.md#stl-instantiations-and-second-leaf-batch).
In summary:

- Every physical polar-pair owner is the inline `__asm` FSINCOS primitive. This
  closed the seven old FCOS/FSIN frontiers and three new copies.
- RET-only callees that still receive format arguments are empty `__cdecl`
  trace hooks. They live in their own TU (`src/DebugTraces.cpp`).
- Masked duplicate bodies are exact owners: angle differences, chain pauses,
  playfield tests and singleton releases.
- The game's own `std::basic_string<char>`, `bad_alloc` and `char_traits`
  COMDATs come from a plain explicit instantiation (`src/StlStringInstances.cpp`).
- `FirstMusicBuffer` is `MusicSoundBaseView::GetBuffer(0)`, with the constant
  index propagated by LTCG.
- Also exact: `InitializeGameplayScene` with both chain thunks, the four record
  wall reflections, the curve laser `Unlink` and `Slot50`, sound manager start,
  music requests and several standard-ABI session leaves.

Frontiers opened this session, with source, recipes and notes retained: score
publication 00431B30, arc shot 0043AB60, bounce driver 0040BEF0, gameplay loading
bodies 0042EEA0/0042EF00, curve `Slot30` 0042D800, selection follow-up 00406ED0
and `std::_Allocate<char>` 0044F0A0. `src/SecondaryContactRectangle.cpp` (437810)
is drafted source without a unit; it belongs to the record-update package below.

## Next work

0. **Close score serialization and its real compression dependency.** Saving
   637/639 matches bytes0..410 in the full diagnostic but needs two direct WriteFile IAT
   calls and native register choices; there is no partial exact credit. Keep
   actual reader support so the checksum's length stays dynamic. Explicit I/O
   blocks already retain637/full224. Compressor0044C3F0/795 has only a verified
   declaration, with actual callers at43BF72 and43D408. Recover its real body
   and genuine compression-tree inputs; never supply a stand-in ABI. Reader
   changes and shared file-format changes must select both reader and saver.
   **Reader and record initialization:** Reader388/native405
   has17 missing bytes and286 full differences, with all8 calls accounted for.
   Follow the native early/shared exits and argument scheduling; guard/do-while
   and reader-only EH removal are already discarded. The actual supporting
   providers remain exact. Avoid fabricating callers for the three unreferenced
   cleanup shapes. **Stored-record initialization:** The169-byte initializer has18
   differences from stage-versus-name induction. Preserve indexed entries and
   the three exact owners sharing its producer. The reader has complete source
   in a separate producer and as saving support. Metadata geometry is complete;
   the seventh record's semantic role is not established.
   Do not change real RNG/Resource bodies or their historical profiles to tune
   this caller. See [the workspace topic](SCORE_RECORDING_WORKSPACE.md).
1. **Close the shared acquisition input.** The complete
   title initializer has only the provider's slot EAX-versus-native-ECX gap.
   Acquire0045FE60 still takes filename in EBX. Read the actual provider and
   [resource-context results](SCRIPT_RESOURCES.md); filename-first/cdecl private
   variants did not fix it. Recover a real provider/source-context change and
   compare affected owners with explicit selectors.
2. **Finish title drawing ownership.** Stage-list411 needs the two native
   secondary-first/primary-second load pairs and LEA operands. Trace field-load
   liveness before further algebraic variations; const field references do not
   fix it. Score drawing644/native673 needs native stack/RET4 rather than its
   current EDI input, and native row/address allocation. Score-name848/native847
   has all40 fields but still needs native record addressing/row advancement
   and register choices. Replay-name932/all49 is exact; it shares that source
   TU, so changes there must explicitly cold-replay both name units. Dispatch
   140/140 has its frame but still lacks the score stack argument; fixed fields
   reject60 differences. Replay1212/native1180 has the native frame and EDI
   receiver, leaving header remainder/register scheduling and layout. All five
   drawing handlers now have source. Main updater1184 (typed stack/RET4) remains
   unsupplied; keep source, ABI and codegen frontiers separate.
3. **Finish the new standard-ABI frontiers.** The three complete rectangle
   contact slots have only four operand-load differences. Basic commutation,
   product promotion, free/member rotation helpers and coefficient-object
   forms are already recorded; do not repeat them or mask the four bytes.
   Seek's complete source still needs its native save/shared-exit layout.
   The life/bomb counters need only their fragment-block schedule. The new
   quantized input setter and the earlier 00412570 quantizer share an unresolved
   integer/FPU/refresh-store schedule; recover real callers rather than forcing
   spills, volatile access or a register ABI.
4. **Close the shared sound ABI and body.** `QueueMenuSound` 00453D90 takes native EDX,
   current ECX. It is the only remaining difference in both 279-byte laser
   deceleration slots and the record bounce driver. The provider itself is
   134/native135 and has loop/address-shape differences too. Do not repeat the
   discarded loop/signature variants above or force a register declaration.
   A real source/context change must replay its affected accepted contexts with
   explicit selectors.
5. **Cheap independent owners.** These need no private callee ABI:
   - Rerun the masked duplicate scan after every batch.
   - Run the CFG standard-ABI scan for unsourced functions whose callees are all
     exact or CRT.
   - Check vtable/table slots: virtual and table callbacks keep standard ABIs.
     Remaining laser family slots are listed by vtable in the knowledge base.
     The line/infinite182 drawing siblings are now exact. Curve drawing911
     remains unsourced; rectangle278/vector231/deceleration279 siblings have
     complete source and explicit frontiers.
   - Several size-matched frontiers are one register or schedule away. They are
     listed with their exact difference in the knowledge base.
6. **Record update package.** 004099E0 (1586 bytes) dispatches control handlers
   0040B670-0040C480. Each handler takes the record in a different register
   (EDX/EAX/EDI), so they can only match inside the real caller. It also needs
   409350, 40D6E0 (out-of-line VM `Notify` copy; inline operation now in
   `SceneAnimationVm.hpp`), 409900 (exact), the rectangle
   contact classifier 437810 and an inlined `CreateSceneAnimationVmId` path.
   Fixing `QueueMenuSound` (native EDX; signed `jl` loop bound from LFTR) also
   closes the bounce driver.
7. **Actor package (previous queue).** Seven nonexact instruction callbacks:
   see [the callback topic](ACTOR_INSTRUCTION_HOOKS.md). Then the laser
   override/data dependencies and the dispatcher/updater private-ABI contexts:
   see [construction](LASER_CONSTRUCTION.md) and [the roadmap](RE_ROADMAP.md),
   which remains at **R04 C**.

## Practical workflow notes

- New units start with `frontier = true`. `validate-tracking.py` requires every
  non-frontier unit to be in `matches.csv`.
- A linked comparison needs the inventory row to name the unit's source first.
  It also needs every linkage symbol to be a real source symbol, not an anchor
  name: map anchors back through `link-aliases.rsp`.
- Never edit a source, probe, header or manifest that a running build or replay
  reads. The builder aborts with "inputs changed during cold compilation".
- Put new definitions in new TUs when existing exact contexts link the symbol
  as an unresolved anchor. Defining it inside such a context changes that
  context (LTCG may inline or re-ABI the callee).
- Private callee ABIs (EAX/ECX/EDX/ESI/EBX arguments, constant-propagated
  priorities) come from the callee's real link context. Include its real callers
  or independent probe callers; a sole probe caller invites constant propagation.
- If CPU0 is saturated, restrict the parent launch to another single allowed
  CPU; the wrapper inherits that affinity. Keep nice10 and serialized builds.
- Link `AngleMath.cpp` as a normal (non-`/GL`) support object when a unit binds
  `__real` pi constants; under `/GL` LTCG reuses AngleMath's internal `kPi`.

Optional private helpers (ignored, not maintained tools) are kept in
`.analysis/helpers/`. Run them from the repository root with
`scripts/repo-python`:

| Helper | Purpose |
| --- | --- |
| `tdis.py` | Disassemble native addresses |
| `xref.py` | List callers and references |
| `dupes.py` | Masked duplicate-body scan |
| `abi2.py` | CFG standard-ABI scan |
| `vtables.py` | Table and vtable slot scan |
| `lnkdis.py UNIT` | Linked candidate disassembly, decoded fields, raw diff |
| `frontier.py UNIT` | Complete diagnostics for simple nonexact linked owners; not acceptance |
| `objdis.py`, `objcmp.py`, `expdis.py` | COFF candidate views |
| `setsource.py`, `setlinks.py`, `setrelocs.py`, `accept.py` | Ledger and recipe editing; run `accept.py` only after a zero-difference compare |
| `batch.sh UNIT...` | Build and compare, logging to `build/diag-*` |

They are conveniences, not acceptance authority. Linkage-edit helpers infer
targets at offsets and are unsafe when instruction layouts differ. Review native
and candidate instructions before saving fields; equal sizes do not establish
matching field offsets.

## Important retained contracts

- Callback members receive the state in ECX. VC9 verifies four-byte member
  pointers, 1774h state/27B8h actor sizes and observed table runs at 4AF0FC/
  4AF118/4AF120. Original nominal declarations/full data bounds remain unproved.
- Vector 4CE8D0 and pair 4CE8DC are distinct; both 19-byte pair reset owners
  remain exact. Do not merge their symbols or initializers.
- List services 428670/428750 save next+8 before virtual calls. Callback split/
  scatter instead reload the global owner and follow its live cursor after
  Transition. These are different native iteration contracts.
- The polar primitive writes only XY. Unestablished third stack components in
  ring/contact/laser callbacks must not be replaced with invented zero Z.
- Canonical score values/format/table placement and laser descriptors remain
  data obligations. Synthetic test inputs are not canonical data owners.
- RTTI names the runtime worker `ThreadInf` (`RuntimeWorkerView` in source); the
  worker start is inlined in the gameplay startup and out of line at 00464CB0.
- Several referenced code addresses lie outside the provisional inventory:
  - loader thread 0042E9B0
  - sound manager thread 004530E0
  - shot table entry 0043A810
  - `bad_alloc` destructor 0044D2A0

## Verification and recovery

Only the original Japanese 1.00b `resources/th12.exe` is the target. Verify it
before target-dependent work. Use:

- `scripts/repo-python` (Capstone 5.0.6);
- pinned VC9 RTM 15.00.21022.08;
- TH12's own compiler and runtime Wine prefixes.

Compiler and Ghidra work is serialized at nice 10, one CPU, with bounded Java
heap. No REA, MCP/Factory routing ceremony or sub-agents unless requested. Use
the repository-local Ghidra frontend read-only. See
[shared tools](SHARED_TOOLS.md).

```bash
git status --short --branch
git log -5 --oneline
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/progress.py --check
scripts/repo-python scripts/ci.py
# Recreate only the selected owner(s) before comparing:
scripts/repo-python scripts/replay-exact-units.py --unit title-scene-update-callback
scripts/repo-python scripts/replay-exact-units.py --unit title-scene-draw-callback
# Dispatch shares the latter producer; strict fields reject the score-argument gap.
scripts/repo-python scripts/compare-linked-function.py --unit draw-title-scene
scripts/repo-python scripts/build-match-unit.py --unit initialize-title-scene
scripts/repo-python scripts/compare-linked-function.py --unit initialize-title-scene
scripts/repo-python scripts/build-match-unit.py --unit draw-title-stage-selection
# Strict member-field binding rejects the known stage-list transpose.
scripts/repo-python scripts/compare-linked-function.py --unit draw-title-stage-selection
scripts/repo-python scripts/build-match-unit.py --unit draw-title-replay-selection
# Strict size comparison rejects the complete1212/native1180 frontier.
scripts/repo-python scripts/compare-linked-function.py --unit draw-title-replay-selection
scripts/repo-python scripts/build-match-unit.py --unit draw-title-score
# Score remains644/native673 with all30 fields bound in the complete diagnostic.
scripts/repo-python scripts/compare-linked-function.py --unit draw-title-score
# Saving also includes the actual reader. Select both after reader/format changes.
scripts/repo-python scripts/build-match-unit.py --unit read-score-workspace --unit save-score-workspace
# Strict size comparison rejects637/native639; all37 native fields stay required.
scripts/repo-python scripts/compare-linked-function.py --unit save-score-workspace
# Strict size comparison rejects388/native405; compare the entire diagnostic extent.
scripts/repo-python scripts/compare-linked-function.py --unit read-score-workspace
# Workspace owners share one producer; select the affected family explicitly.
scripts/repo-python scripts/build-match-unit.py --unit initialize-stored-character --unit initialize-stored-score-metadata --unit construct-score-workspace --unit create-score-workspace
scripts/repo-python scripts/compare-linked-function.py --unit initialize-stored-score-metadata
scripts/repo-python scripts/compare-linked-function.py --unit construct-score-workspace
scripts/repo-python scripts/compare-linked-function.py --unit create-score-workspace
# Strict field layout rejects the169-byte/18-difference record frontier.
scripts/repo-python scripts/compare-linked-function.py --unit initialize-stored-character
# Both name owners share one producer; select both after this TU changes.
scripts/repo-python scripts/build-match-unit.py --unit draw-title-score-name --unit draw-title-replay-name
scripts/repo-python scripts/compare-linked-function.py --unit draw-title-score-name
scripts/repo-python scripts/compare-linked-function.py --unit draw-title-replay-name
```

## Storage at transfer

All `build/` outputs (match objects, linked PE/MAP/PDB families, receipts and
diagnostic logs) were deleted. Private decompiler dumps, logs, staged recipes and
Python caches under `.analysis/` were also deleted. Missing caches are
intentional: cold-build an explicit `--unit` before comparing. Accepted ledger
entries remain verified results; no receipts were refreshed by hand.
This includes the save/read/record-index/workspace/name-entry experiments, complete
successful and failed comparison families, their receipts, source backups,
private scripts and raw native/CRT disassemblies. Earlier profile/same-TU
families remain absent; findings are kept in the title topic/knowledge base.

Preserved:

- canonical/private game inputs, `game/` and manuals;
- immutable tool selections and both TH12 Wine prefixes;
- the analyzer project;
- operational `.analysis/factory-runtime/` state;
- the small helpers in `.analysis/helpers/`.

See [the artifact policy](RE_ARTIFACTS.md). Never use `git clean -fdx`.
