# Replay stage preparation and input-block ownership

Complete ordinary source now supplies preparation43C590/415, allocation43CBB0/150,
record append43C9B0/83 and byte-sample append43CA10/37. The sample helper fills
an independently reviewed inventory gap. Native codegen, source protocols,
data/file ownership and whole-product runtime remain separate gates; diagnostic
anchor images never execute. Original nominal classes, production TUs and
authorship remain unestablished.

## Preparation and snapshot contract

Preparation captures the current2E0h replay owner once and pauses its update,
auxiliary and draw chains in that order, guarding each pointer. Mode10=0 records
stage state; mode1 restores playback; other modes only pause and clear frame1D0.
Completed14 is preserved except playback of stage3, which writes1.

Recording captures channelBuffers[stage] before actual ClearInputChannel. It then
reloads the global stage for actual allocation, stores the returned intrusive
link atA0 and tests runtime4CEE4C (MainRuntime+564). A zero runtime word copies
score, low16 power/life/fragment/bomb words and the observed settings values into
the captured stage header. A nonzero word preserves those fields. Unknown header
bytes, including12/13 next to the16-bit power, are preserved in either case.
Position988/98C and extend index98 are always captured from current references
and settings after allocation. A current-stage header receives the reference
wordC598 at40, separately from the earlier captured header; activeStage1D8 uses
that freshly read stage. Frame1D0 is zeroed before and after this final write.

Playback's header comes from cursor+10, rooted at ownerB8+stage*24, not the cursor
link.value at+18. It publishes activeStage before actual quantized-position
restore, then reloads the reference singleton for C598. It tests the current
stage for3, copies record/sample start pointers into the selected cursor's
current pointers, zeros cursor14 and clears frame1D0. The historical frame/
offset identifiers are physical aliases; [playback](REPLAY_INPUT_PLAYBACK.md)
establishes their pointer use. The original48h header minimum and full file
format remain data obligations. C598 is a retained reference word; calling it a
random seed or importing TH10's option-mode meaning would exceed current evidence.

The independent settings projection reaches9C/A0 without redefining its historical
88h prefix. The cursor stage pointer is independently projected over unknown010,
leaving historical cursor construction/lifetime declarations intact. The test
uses distinct decoys at runtime55C versus564 and at cursor link.value versus10.

## Input block and list contract

The native allocation is18B0h. Its first1518h bytes are900 six-byte records,
each three16-bit input words. recordEnd1518 starts at records[0]. The byte area
151C..189F contains900 reserved bytes, with cursor18A0 initially at151C. An
embedded intrusive link occupies18A4/18A8/18AC and initially stores this/null/null.
The constructor clears the complete allocation before setting those pointers.
No source bytes are copied from target code; all operations are ordinary typed
record, pointer and linked-list operations with compile-time layout checks.

Allocation constructs one block, forms its link before traversal, walks the
requested channel to its tail, inserts the new link, increments chunkCountA4
and returns the link rather than the payload. It does not reset the count on
clear, recapture the global replay owner or return a substitute null on failure.
The native null-allocation branch still forms offset18A4 and then uses it;
the owned CRT examples test throwing allocation rather than execute that invalid
null-object path. No error repair is added to obtain agreement.

Record append writes all three words through the live recordEnd, advances six
bytes and returns whether the signed record count has reached900. Byte append
writes the current byte, increments its cursor and returns whether its offset
from151C has reached30. The logical30-sample boundary does not shrink the900-byte
reserved area. The actual recorder43B7E0 samples a bounded float every30 frames
and appends input records, allocating another block when the record helper fills.

TH10's BeginStage/ReplayStageHelpers corroborate the broad snapshot/list/cursor
operations and typed six-byte records. TH12 has900 records and30 logical samples,
different metadata, offsets and completion rules. TH10's3600-record extent and
VC7.1 profiles are not transplanted. Its ordinary record-end field-pointer
initialization is a directed source spelling retained here without forcing ABI
registers, stack slots or padding.

## Boundary and origin review

Preparation's109 instructions cover all415 bytes; allocation's40 cover150,
including the executed seven-byte LEA ESP loop alignment. Record append's21
instructions cover83 bytes; sample append's ten cover37. Existing reviewed
boundaries/origins for the first three remain separate from source and exactness.
The sample entry has13 preceding/11 following INT3 bytes and an independent next
getter at43CA40. It has no established entry reference or exterior interior raw
absolute/relative candidate. No original symbol/archive proves authorship.

Whole-file raw absolute/relative exterior-interior candidates are independently
reviewed. Record append's sole relative coincidence43CAAD is within43CAAB's
MOV immediate, not a control field. Preparation's absolute coincidence at file
A2F59 overlaps the float396.0 atA2F58 followed by a zero byte, rather than a pointer
to43C600. Its sixteen relative candidates are overlapping operands/instruction
bytes, including43C553's MOV displacement and43C565's MOV opcode. Allocation's
six relative candidates are also noncontrol encodings, including a PUSH immediate,
43CA40's MOV opcode and43CB9B/43CBA5 zero-store displacement/immediates.

The separate outlined initializer43CB70/63 is a further unaccepted entry
hypothesis, with the same pointer/link initialization and distinct store scheduling.
Its ownership/origin and full boundary gates need their own review; it is not
silently included as padding before the allocator or granted constructor credit.

## Selected native contexts and directed observations

All four units share one four-TU producer: preparation/allocator/appends, actual
channel/cursor lifetime, actual quantized-position setter and an independent root.
The root supplies real owner/index/record/sample/position inputs. The historical
large replay/session lifetime cohorts are not rebuilt merely because their shared
header now describes the input block. Actual old providers are reviewed within
this new selected image, and the existing small real-CRT lifetime driver is rerun.

```bash
scripts/repo-python scripts/build-match-unit.py --unit prepare-runtime-session-replay \
  --unit allocate-replay-input-chunk --unit append-replay-input-record \
  --unit append-replay-input-sample
scripts/repo-python scripts/compare-linked-function.py --unit prepare-runtime-session-replay
scripts/repo-python scripts/compare-linked-function.py --unit allocate-replay-input-chunk
scripts/repo-python scripts/compare-linked-function.py --unit append-replay-input-record
scripts/repo-python scripts/compare-linked-function.py --unit append-replay-input-sample
scripts/repo-python scripts/test-replay-session-preparation.py
scripts/repo-python scripts/test-replay-session-lifetime.py
```

The first selected cold preparation412/native415/all25/full224 and allocator
151/native150/all2/full137 both fail strict size comparison. Moving the actual
new-node pointer before traversal and sharing the stage-header role restores
the allocator's native EBX owner/EDI stage/RET interface and150-byte extent,
leaving18 constructor scheduling differences. Preparation becomes411/415/all25/
full378: native entry/exit ECX preservation and stage reload/cursor scheduling
remain open. Matching total allocation size or private registers grants no credit.

A complete four-TU cold diagnostic sets recordEnd through its actual field
pointer. The allocator narrows to150/all2/full9, solely the ADD ESP,12 versus
cursor-store order at45..53. No volatile field or fabricated ABI keeps the store.
A second complete diagnostic changes only the primary /EHsc to/EHs, retaining
support profiles; it leaves both frontiers and the two append bodies unchanged
and is excluded. Diagnostic families have no receipt or exact eligibility.
The final canonical four-unit cold producer retains preparation411/native415/
all25/full378, strict size rejection, and allocator150/all2/full9, strict byte
rejection. Only offsets45..53 differ in allocation; source presence and equal
extent do not grant exact credit.

The independent record and sample operations naturally reproduce native EAX/DX
and EAX/DL interfaces from ordinary members. Record83/all0 first agrees in the
three-unit selected cold image; sample37/all0 agrees in the subsequent complete
diagnostic. The final complete target-bound canonical cold comparisons confirm
record83/all0 and sample37/all0 with zero differences and complete primary
PE/MAP/PDB ownership. These two independently reviewed units enter the exact
ledger; the preparation and allocation frontiers do not.

Same-image actual channel cleanup93/all1 and cursor construction51/all0/
destruction37/all0 still agree completely. Actual quantized-position setter
110/all2 retains its52 differences. These support observations establish this
selected context, without replaying or duplicating historical accepted units.

## Owned source protocols

The four-TU VC9 i386 real-CRT driver runs all four actual source owners plus actual
clear and quantized-position providers. Allocation/deallocation are observation
fixtures backed by owned malloc/free; a stable test settings accessor provides
A0h backing for its older prefix declaration. There are no diagnostic anchors,
game files or original executable code in the runnable fixture.

Recording examples cover copied and preserved metadata, low16 truncation,
captured old header/owner, cleared-channel unlinking, existing two-node tail
insertion, and throwing allocation after clearing. During deletion the stage and
global replay owner change; during allocation the stage changes again and the
reference owner changes. The original owner still allocates on the argument's
channel, writes the captured header, publishes the fresh active stage and stores
the retained reference word through the current header. All unrelated payload
bytes and the replacement replay owner remain unchanged.

Playback0/3/7 checks the actual position restore, eight refresh flags, C598,
completion rule, saved cursor words and preserved Z. Other modes with null chains
still clear only frame1D0 after pausing present chains. Separate receiver allocation,
first/900th record, and first/30th byte examples cover return thresholds, all input
bits, pointer increments and untouched neighboring storage. Full replay/reference/
header/settings byte shadows and settings redzones constrain the footprint.
All14 cases pass with the final source; the existing four-TU replay-session
lifetime driver also passes after the shared chunk-layout change. These bounded
examples remain separate from whole-game equivalence, malformed input safety
and portability.


## Retain the recording index and reload the live playback stage

Native recording captures the stage index once before clearing the frame
counter and publishing activeStage; the same captured index selects the
header for the retained reference word. Playback instead captures the
initial stage to find its header, then separately reloads the live stage
for the completion test and the subsequent cursor snapshot. The previous
source allowed LTCG to eliminate both latter loads, since the selected
position setter has no visible stage mutation. Retain the actual live
reads and the single recording capture explicitly.

The complete selected cold preparation contribution is **410/415**,
all **27/27** native external field roles (previously 25/27), no unbound
fields and summed field-offset deviation 21. The first live-stage-only
control gave 416 bytes with one redundant recording read; explicit
recording capture removes that extra field. A separate qualified reference
pointer control produced 409 bytes with deviation 26 and was not selected.
The current frame/exit scheduling and five-byte extent gap remain open.
Strict extent rejects; no exact promotion.

The same affected cold producer confirms the 150-byte allocation owner
with its unchanged nine instruction differences and both exact record
and sample append owners (83 and 37 bytes). The complete real CRT replay
preparation fixture passes, including recording mutation, allocation failure,
playback and cursor preservation. No original game or address-anchor image
is executed.

## Complete the actual input-chunk allocation owner

The chunk constructor initializes two independently typed cursors, the record
end and the sample end. Express both stores through the corresponding actual
member pointers, retaining the native initialization order and the existing
intrusive link initialization. This restores the cursor-store-before-stack-
cleanup schedule in the inlined new/constructor path. Reversing the source
stores produced nine different instruction bytes and was discarded.

The selected complete cold producer now yields **150/150 exact** for
0043CBB0, both native linked fields and zero byte differences. The actual
83-byte record append and 37-byte sample append remain cold exact in the same
graph. Preparation remains 410/415 with all 27 roles and strict extent
rejection; no exact claim for that owner. The bounded real VC9 CRT preparation
and lifetime fixtures both pass. Only the affected comparison graph was cold
rebuilt, not every historical context that includes the shared layout.

## Restore conditional playback stage reload

The target reads the live stage once after restoring the reference value.
When this captured index is 3, it sets the completion flag and reads the
live stage again; otherwise the original capture directly selects the
cursor. The earlier unconditional second read was not equivalent to the
observed native control flow. Use a local index and reload only within
the completion branch. Express the final frame counter clear as shared
source after the mode dispatch (the compiler emits separate native exits).

The selected cold complete contribution is **409/415**, all 27 linked
field roles in native order, with summed field-offset deviation 26
(previously 21). The total extent gap grows by one byte, but the native
reference publication order, conditional stage load, indexed cursor
calculation and snapshot sequence now agree instruction for instruction
from the post-position call through the final snapshot store. The
entry save set and recording publication scheduling remain open.
Strict extent comparison rejects; no exact credit.

Actual allocation 150/150 and record/sample append 83/83 and 37/37
remain strict cold exact. The real VC9 CRT replay preparation and lifetime
fixtures both pass. Only the selected shared graph was rebuilt.
