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

## Typed USER trailer and multi-chunk regression

Use the shared `ReplayUserBlockHeaderView` for both trailers, including the
four-byte rounded size and reserved bytes. The chunk traversal retains separate
record and sample passes and explicitly names the current chunk. The real CRT
fixture now checks both USER extents, the zero terminators and alignment bytes,
and two chunks with distinct record and sample streams (11 cases pass).

An incremental diagnostic on this source produced 1856/1856 bytes, all 93
linked fields bound and 1286 normalized differing bytes (previous 1390 including
one missing byte). This is not exact. The selected cold rebuild was interrupted
before linking/receipt creation; the incremental diagnostic is not a cold
acceptance result. No exact ledger entry is added.
