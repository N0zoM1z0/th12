# Replay slot save serialization and USER metadata

SaveReplayMenuSlot43BC10 now has complete natural source for the native1856-byte
owner. The native protocol is fastcall filename/name plus a real stack finish
word, RET4, EAX0 on every normal return. It captures g_ReplaySession once. It
does not report filesystem failure through a different return value.

## Recording finalization and serialization

The name is copied into the captured owner's payload, then padded with spaces
to eight characters. With saved flag1DC bit0 clear and finish nonzero, the current
input chunk receives a triple-FFFF record. Each end-pointer store and the900-record
rollover through actual AllocateInputChunk are retained. Already-saved owners
skip this finalization even if finish is nonzero.

Directory creation precedes `replay/%s` path formatting. Every nonnull one of
eight stage-header pointers contributes A0 header bytes and increments stage count.
Each linked chunk contributes its six-byte input records and sample bytes. While
saved bit0 is clear, stage dataBytes8 is reset, then accumulates both byte streams;
recordCount4 accumulates record counts without an initial reset in this owner.
Already-saved owners retain these counters, while serialization still reads the
current linked data. Repeated save must not append another terminator or add the
same counts again.

The first-stage tracker uses0 as both initial value and a valid stage index:
`if(first==0) first=i`. Thus active indices0 and2 produce first2/last2. Preserve
this observed behavior rather than normalizing it to the minimum active index.

Payload stageCount58 and score14 are updated. Timing object24/2C contains two
doubles with four-byte packing; both physical offsets are asserted. The ratio is
rounded to float, then100 minus that ratio times100 is rounded to float again
before publication at payload54. No denominator guard or rate clamp is added.

The112-byte payload header is copied first. For each active stage, the160-byte
stage header follows, then *all* that stage's chunk record streams, then *all*
its chunk sample streams. These streams are not interleaved per chunk. Actual
CompressReplayData receives the completed serialized extent. The temporary
serialized allocation is freed, then GatherXorBlocks applies7D/3A/40 followed
by5E/E1/800, each limited to the compressed size. Metadata20/1C receive unpacked/
packed sizes, and metadata0C receives packedSize+24, excluding the USER trailers.
The captured owner's payload pointer itself is not replaced by the serialized copy.

## File and USER blocks

OpenSharedFileForWrite's result is ignored. Each write checks the current shared
handle against INVALID_HANDLE_VALUE. WriteFile's Boolean result is ignored;
only its reported byte count controls short-write close and unlock. The handle
cell is not invalidated by that close, so later writes can still attempt the same
closed handle. Lock checks use the fresh input/runtime flags word and the file
critical-section/depth cells. No early failure return is invented.

After writing the24h header and packed data, packed data is freed. A FFFF-byte
zeroed buffer supplies two USER blocks. Each starts with signature52455355,
size at4, type at8 and text atC. Type0 appends title, version, padded name, local
time, character/difficulty names, stage summary, score and slow rate. The stage
summary preserves the variant>7, extra-stage7 and first/last branches. Literal
formats and name tables retain explicit native address bindings; tests supply
synthetic ASCII text rather than original game data.

A terminating zero is included before rounding total USER size to a multiple of4.
The zeroed buffer is reused for type1's comment prompt, including its own zero
and alignment. Both USER blocks are attempted even after open/write failure.
The final shared handle is captured before freeing the USER buffer and is closed
if valid. Only afterward is saved flag bit0 ORed into the captured owner, followed
by return0. Other flag bits are retained.

## Native comparison and source examples

The selected22-TU cold producer includes actual input allocation/lifetime,
compression tree/search/encoder, byte cipher, archive and shared-file sources.
All93 target fields were independently reviewed from native instruction operands;
no candidate-offset inference supplies the manifest. Candidate1855/native1856
has full primary PE/MAP/PDB ownership and93 exhaustively decoded/bound fields.
Strict comparison rejects the size; full normalized comparison across both entire
extents retains1390 differing/missing bytes, including1 missing byte. This is
nonexact and adds no exact-ledger credit. The size gap is not a one-byte-only
code difference. No padding, forced registers or fabricated return path is added.

The independent native boundary review retains563 instructions/1850 code bytes
plus6 internal alignment bytes, four preceding INT3 bytes and the final RET4.
The following reader starts immediately at43C350. Direct calls433444,434459,
43519B and448E4F corroborate the actual inputs. Original nominal types, authorship
and production TU remain indeterminate; existing boundary/origin ledgers are kept.

```bash
scripts/repo-python scripts/build-match-unit.py --unit save-replay-menu-slot
scripts/repo-python scripts/compare-linked-function.py --unit save-replay-menu-slot
scripts/repo-python scripts/test-replay-menu-slot-save.py
```

All10 three-TU VC9 i386 real-CRT source cases pass. Actual writer and shared-file
open code create/read/remove only owned files below build/tests. Compression,
cipher, rollover allocation and logging have explicit observation fixtures;
these are not production substitutes or exact acceptance inputs. Examples check
full serialized stage/record/sample contents, summary branches including0/2,
repeat saves, finish records, packed/unpacked/header lengths, padded USER block
signatures/types/text/termination, timing/score/name fields and open failure that
still sets the saved bit and returns0. Short writes, rollover execution, actual
codec round trips, malformed inputs and original-game runtime equivalence are
not established by these examples. Historical cohorts were not cold-replayed.

The [sourced file services are now integrated](REPLAY_MENU_FILES.md) with the
actual menu caller, including real codec/file round trips. Startup43AE80 and later state bands
remain source obligations. Whole-product runtime and portability remain open.

## Typed USER extent and per-chunk copy checkpoint

The independent [USER header owner](REPLAY_USER_BLOCK.md) supplies the
typed 12-byte trailer prefix. The writer now stores the signature and
type through that view; FinishUserBlock computes the signed remainder,
rounds the end including the terminating zero, stores the resulting
length and returns that same value for the write. This follows the two
native sequences at 43C1F1-43C21A and 43C283-43C2AD without introducing
an extra standalone initializer call. Both chunk serialization loops
capture the chunk before memcpy, then reread that same chunk's cursor
for the offset increment, as at 43BEB4-43BF03 and 43BF10-43BF4A.

All 11 real CRT file-protocol cases pass, including a new multi-chunk
stage with unequal record/sample counts, records preceding all sample
bytes, exact length checks, zero reserved bytes and zero tail padding
in both USER blocks. The selected 22-TU cold command timed out after
the primary and 19 support objects; the remaining two were compiled
and the same graph linked in a private diagnostic without writing an
acceptance receipt. Complete PE/MAP/PDB ownership and exhaustive
normalization give candidate/native 1856/1856, 93/93 bound fields,
1286 differing bytes versus the previous cold 1390 including a missing
byte. This is a nonexact improvement, not an uninterrupted cold result.
The next affected cold replay must recreate the producer and receipt.


## Group the native metadata and compressed writes

The native initial INVALID_HANDLE_VALUE guard at 43BFD1-43BFD9 bypasses
both metadata and compressed writes. Only after the first write does
43C026 reload the shared handle and conditionally attempt the compressed
bytes. Keep the two writes grouped under the initial valid-handle branch;
use the same short-write close and unlock helper, with the handle captured
for each WriteFile and freshly reloaded for CloseHandle. USER writes remain
independent. This restores the observed source-level control flow, although
the selected compiler currently emits the same comparison code as before.

The writer fixture now covers 899 existing records followed by the native
three-word FFFF terminator and rollover at 900, allocation on nonzero stage
3, the new empty linked chunk, recordCount accumulation from a preexisting
5, dataBytes reset, non-saved flags preservation, and a repeated save that
must not append or allocate again. All 13 real CRT cases pass. The allocator
at this test boundary observes the requested stage and uses the intrusive
link protocol; production comparison still uses the actual allocator.

Isolated source experiments on the affected graph (incremental diagnostic,
not cold acceptance) gave the following complete normalized results:

| Variant | Candidate/native | Bound fields | Differences | Field-offset deviation |
| --- | ---: | ---: | ---: | ---: |
| Typed USER baseline | 1856/1856 | 93/93 | 1286 | 455 |
| Joined stage-summary length | 1856/1856 | 93/93 | 1286 | 455 |
| Dual header/list cursor loops | 1871/1856 | 93/93 | 1399 | 785 |
| Grouped native write guard (retained) | 1856/1856 | 93/93 | 1286 | 455 |

The dual-cursor source worsened both extent and alignment and is not retained.
The grouped guard is retained for its native control flow, not an exactness
claim. The affected cold build was interrupted before receipt generation;
no strict exact credit is added and no historical cohort was replayed.


## Restore the writer's native external fastcall boundary

The selected all-LTCG independent caller had silently specialized the writer's
ABI: the name arrived on the stack and the complete owner returned with RET8,
whereas the target uses ECX filename, EDX name, stack finish and RET4. An
actual `UpdateTitleState15` caller graph was also tried; its constant finish=0
specialized away the finish-record path, resulting in only 1745/1856 bytes
and 92/93 linked fields. It cannot be the complete writer comparison graph.

Retain the existing ordinary C++ caller, compiled as a normal COFF support
TU (without /GL), so its actual declared fastcall boundary remains external
to LTCG. No source ABI or artificial register parameter was changed. The
incremental diagnostic now receives both register arguments and returns with
RET4, retaining all branches and all 93 native linked fields. Its complete
extent is 1856/1856; normalized differing bytes decrease 1286 -> 1276 and
sum of corresponding field-offset deviations 455 -> 448. The 120h candidate
frame is still larger than the native 11Ch frame; copy-loop register ownership,
stack homes and remaining instruction scheduling remain open.

This selected recipe is provisional until an uninterrupted affected cold
build produces a fresh receipt. The ordinary source fixture still has 13
passing real CRT cases; no exact ledger credit or full historical replay.

## Recover the native initial summary state and typed disk boundary

The native function initializes the first/last stage summary words before
the name copy, keeps both words across the optional finish-record allocation,
and reuses the zero register before the stage enumeration. Retaining those
initializations at function entry restores the actual 11Ch stack frame and
the first eleven linked field offsets (through the initial malloc). The
record and sample serialization now captures the stage header and uses the
actual record/stage sizes rather than repeated numeric extents. The disk
header names the 32-bit USER-block offset at +0Ch, whose value is the packed
payload length plus the complete 24h-byte disk header, not the total file
length including the trailers.

Complete incremental PE/MAP/PDB diagnostics, with the normal COFF caller,
show the following alternatives:

| Source form | Candidate/native | Bound fields | Differences | Offset deviation |
| --- | ---: | ---: | ---: | ---: |
| Previous selected source | 1856/1856 | 93/93 | 1276 | 448 |
| Early summary state | 1880/1856 | 93/93 | 1216 | 1533 |
| Explicit name copy | 1880/1856 | 93/93 | 1212 | 1533 |
| Separate serialization cursors | 1871/1856 | 93/93 | 1418 | 785 |
| Captured stage and typed disk header (retained) | 1880/1856 | 93/93 | 1216 | 1533 |

Keep ordinary strcpy rather than hand-expanding its copy loop; the native
inlined loop does not prove a handwritten original. The selected source
recovers the initial frame and prefix offsets, but the copy-loop layout
and later field offsets are worse than the former candidate. This is a
frontier improvement in the initial region and source semantics, not an
unqualified global codegen improvement. The diagnostic relink did not
produce a new cold receipt; strict exactness is not claimed.

The real CRT save fixture now covers fifteen cases, including a nonzero
stage with a present header but no chunks, preservation of preexisting
record counts, reset of dataBytes only for an unsaved replay, preservation
of the saved stage counters on a second save, empty/eight-character names
and preservation of both unknown disk-header regions. Reader and writer
fixtures both pass under the pinned VC9 toolchain.

## Keep the captured packed length across the encoder and file writes

The native sequence at 0043BF87 loads the packed output length after
freeing the uncompressed allocation. It retains that value in EDI for
both GatherXorBlocks calls, the packed-size header store, and the
compressed WriteFile call. The USER offset still derives from the
freshly published header field. Keep the compression output word
separate from the captured packed length in ordinary C++.

The complete retained-provider diagnostic preserves the selected
1880/1856-byte extent, all 93 linked fields, the 11Ch stack frame,
1216 differing bytes and linked-offset deviation 1533. Separate
serialization slot/list cursors give 1871 bytes, 1418 differences and
deviation 785; a running byte pointer gives 1840 bytes, 1260
differences and deviation 1605. Neither is selected. No new cold
receipt or exact credit is claimed for the writer.

A new real CRT writer fixture retains the compressor's live output
pointer, changes the original output word from 16 to 8 during the
first cipher observation, and requires both cipher calls, the actual
file payload, packed header and USER offset to keep the captured 16.
The previous source fails this specific assertion in the separate
normal-COFF fixture; the changed source passes all 16 cases. This
boundary observation fixture verifies the native capture protocol,
not a claim that the original compressor mutates the output later.

The affected actual-file integration fixture was relinked with the
changed writer and the previously compiled unchanged providers; all
six replay-menu file/compression/decompression round trips pass,
including multi-chunk, rollover, repeat-save and menu-load cases.
This resolves the earlier interrupted integration test. The original
game and diagnostic anchor images were not executed.

## Keep the captured compressed byte count across transforms

At 0043BF87 the native writer reads the compressor output length once
after freeing the uncompressed allocation. Both gather transforms and
the subsequent disk-header packed length and compressed write use that
same captured integer. Preserve this lifetime explicitly rather than
re-reading the address-escaped compressor size local between calls.
The header's USER offset still uses its freshly published packedSize.

The retained-provider complete diagnostic stays at 1880/1856 bytes,
all 93 linked fields and 1216 differing positions. Offset deviation
remains 1533; this is a source-contract recovery, not a new codegen
match. Pointer-walking serialization controls reached 1871/1856
(deviation 785, 1418 differences) and 1840/1856 (deviation 1605,
1260 differences). Neither is retained. The selected source continues
to require a fresh cold receipt.

The real VC9 CRT fixture now passes sixteen cases, including a cipher
observation hook that changes the still-live compressor output slot
after the first gather. The second gather, disk header and actual file
length must all retain the original compressed byte count. This is a
bounded source-contract fixture, not evidence that the actual cipher
modifies the slot.
