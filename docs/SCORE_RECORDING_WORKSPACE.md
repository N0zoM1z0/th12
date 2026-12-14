# Score-recording workspace

`ScoreRecordingWorkspace.cpp` supplies the initialization/creation owners for
the global at004B451C. The original Japanese1.00b factory0043D050 allocates
1EDFCh bytes, invokes0043CF90 and publishes the result only after construction.
Its sole direct caller is0042EAF8 in gameplay startup. The physical layout is:

| Root offset | Extent | Observed storage |
| --- | --- | --- |
| 0 | 8 | Loaded header and decoded payload pointers |
| 8 | 7 ×45F4h | Character/shot-shaped stored records |
| 1E9B4h | 448h | Name and random-word metadata |

The constructor clears the entire allocation, calls the real resource loader
00463C10 with the external filename004A14B0 and `fromDisk=1`, initializes the
metadata, initializes **seven** records, then invokes0043D140. The latter now
has complete source in `ScoreRecordingReader.cpp`; its current nonexact result
is described below. Whole-product/data and runtime closure remain open.

The earlier flag initializer explicitly visits six records. That loop bound
does not establish the allocation count. Seven records are independently bound
by the allocation size, metadata offset and constructor loop. The seventh
record's semantic role is unproved. The source derives the full view from the
existing eight-byte prefix to retain that established interface; original
nominal class hierarchy and TU partition are not established.

## Record and metadata contracts

Each record starts with WORD signature5243h (`CR`), WORD version2, zero DWORD
at4, DWORD byte size45F4h at8 and zero DWORD atC. After a whole-record clear,
0043CE00 sets five difficulty lists of ten entries:

| Record offset | Extent | Observed storage |
| --- | --- | --- |
| 10h | 5 ×10 ×1Ch | Score entries |
| 588h | 4 | Count |
| 58Ch | 4 | Signed frame total |
| 590h | 5 ×4 | Difficulty counts |
| 5A4h | 4 ×6 ×8 | Stage cells: value+0, availability byte+5 |
| 664h | 113 ×90h | Card/stat slots: index+88h, signed category+8Ch |

An entry has unsigned score+0, signed stage/rank bytes+4/+5, nine copied name
bytes+6, packed64-bit timestamp+10h and float metric+18h. The observed nine-byte
copy leaves one alignment byte before the timestamp; original logical name
capacity remains unproved. Default scores descend100000..10000 by10000;
stage is1, rank/timestamp zero. Metric and unspecified bytes retain the clear.
The name source004A14A4 and113 signed category bytes004AF208 remain external
data obligations. No target strings/tables are defined in the source.

Metadata0043CEB0 clears448h bytes, sets signature5453h (`ST`), version2 and
size448h, copies nine bytes from pending-name004A0EE4 to+C, then fills512 WORDs
at+46h using the genuine text RNG004CE568. Unknown+15h..45h and final WORD446h
remain zero. The real `RandomNext16` body preserves conditional critical-section
entry/exit for each word, the seed and the call counter; an independent fake
random provider would not establish this contract.

## Complete codegen and remaining frontier

The selected cold producer uses the real resource-loader graph with its
existing per-TU profiles, plus actual `Random.cpp` under support-only `/Ob2`
and its independent random-context callers. This inlines the actual RNG into
the215-byte metadata owner. Existing accepted Random/Resource recipes are
unchanged. The workspace TU uses pinned VC9 RTM `/O2 /Ob1 /Gy /MT /EHsc /GL`.

| Owner | Native extent | Exhaustive linked fields | Complete result |
| --- | --- | --- | --- |
| Metadata initialization0043CEB0 | 215 | 16 | Zero differences |
| Workspace constructor0043CF90 | 132 | 6 | Zero differences |
| Factory0043D050 | 96 | 5 | Zero differences, including owning EH handler |
| Record initialization0043CE00 | 169 | 5 | 169 candidate bytes,18 differences |
| File reader0043D140 | 405 | 8 | 388 candidate bytes,286 differences |

The three exact units have primary PE/MAP/PDB ownership and complete native
comparisons. Existing reviewed boundaries and indeterminate origins remain.
Raw external E8/E9 scans find only the expected entry calls and no interior
targets. Full-file DWORD-window scans have two apparent interior values:
unaligned windows in the neighboring float constants416 at004A3EBC and414 at
004A3F54. These are not code pointers; their aligned operands have actual
floating-point consumers. Neighboring INT3 gaps are seven/nine/twelve bytes
after the record/metadata/constructor. The factory ends directly before the
separate cleanup entry0043D0B0.

The retained record source uses ordinary indexed entry references. Native
induction is based at entry stage+4; the candidate uses name+6. The resulting
displacements and instruction lengths leave18 full differences despite equal
total size. Strict exhaustive field layout rejects it; it has no exact credit.
Pointer walking across the two-dimensional array instead gave122 differences
and changed the initializer receiver ESI to EDI, causing seven constructor
differences. Indexed access restores the actual constructor's register choices.
Changing the observed name view from ten to nine bytes or using a fixed-nine
aggregate copy does not resolve the remaining18; retain ordinary `memcpy`.
A literal ten-row loop bound instead of the decreasing-score guard lets VC9
fully unroll the ten entries:704/native169 bytes,32 decoded external fields,
695 full differing/extra positions including535 extra bytes. Its initializer
changes to stack/RET4 and the constructor grows to133/native132 with49 full
differences including one extra byte. This discarded trial confirms that the
score-value loop condition is part of the retained source contract.

`TitleNameEntryDrawing.cpp` now consumes this complete physical view. Its932-byte
replay-name owner remains strict exact; score-name retains848/native847,
all40 fields and628 full differing/extra positions. Moving row advancement to
the loop latch and shortening score-pointer lifetimes worsened that result to
709 differences. Geometry alone does not recover the native row allocation.
Other title projections remain valid root-relative views: their18h entry base
includes the eight-byte workspace prefix plus the record's10h prefix.

## File reader and native validation order

Reader0043D140/405 takes a stack workspace pointer and returns zero with RET4
on every reviewed path. The file header is24 bytes: DWORD signature+0,
declared file byte count+4, WORD version+8, unknown WORD+A, unknown DWORD+C, signed packed
length+10h and signed decoded length+14h. Missing or rejected headers are
replaced by an unchecked24-byte allocation, cleared in full, with signature
31324854h, version2 and unknown+C set100h. This fallback leaves any payload
alone. A nonnull rejected header is freed and cleared before allocation.

A signature/version match applies real `ScatterXorBlocks` to header+18h with
key ACh, step35h, block size16 and limit equal to packed length. The reader
allocates **four times** the decoded length, stores that pointer at root+4,
and invokes the real archive decompressor with the original decoded length.
Preserve this allocation factor and the native absence of allocation/result
checks. Declared total file length and packed-length bounds are not validated.

Chunk parsing starts at the decoded payload. The common12-byte prefix is
WORD signature, WORD version, DWORD checksum and DWORD chunk byte size.
Recognized records (`CR`) are processed in this exact order: version2,
`SumPayloadBytes(45F4h)` equals checksum, then declared byte size45F4h. A
passing record copies45F4h bytes into the record index stored at chunk+C;
there is no index range check. Metadata (`ST`) follows the same check order
using448h, then copies the complete448-byte aggregate. The genuine checksum
sums bytes8 through length-1; it does not sum the first eight header bytes.
The writer0043D2E0 independently publishes each record's index at+C and
visits all seven records. Its complete source is now described below.

A recognized but rejected chunk is skipped using its declared size. Subtract
that size from signed remaining bytes, return zero on a negative result, then
advance the pointer and continue while remaining is positive. An unknown
signature returns zero immediately, preserving earlier accepted chunks. A zero
size can fail to advance; no extra guard is added. These are native validation
contracts, not a claim of safe malformed-input handling or runtime parity.

The focused boundary review retains all405 bytes:395 decoded code bytes and
ten skipped alignment bytes, three RET4 exits, eight INT3 bytes before the
entry and eleven after it. Raw external E8/E9 and full-file DWORD-window scans
find only the constructor's entry call0043D009 and no interior references.
Origin remains indeterminate. The new recipe roots the real factory/constructor
with actual reader, checksum, resource, cipher, decompressor and RNG bodies;
no private register ABI or synthetic parser provider is supplied. TH10's real
caller/per-TU profile lessons apply, without transplanting its VC7.1 flags.

The retained first reader source has388/native405 bytes, all eight calls bound
by genuine symbol roles and286 full differing/missing positions, including17
missing bytes. Strict size/PDB ownership rejects it. It recovers the native
stack/RET4 receiver, split register saves and separate fallback path.
Remaining differences include decompressor-argument scheduling, ECX/EDX/EAX
allocation and the native early/shared-exit loop layout. An explicit initial
remaining-length guard with a do/while loop and allocation inside the final
decompressor argument gave387 bytes/292 differences; the allocation schedule
was unchanged. Removing only the reader TU's `/EHsc` retained388/286. Both
trials are discarded; preserve the original profile and ordinary while loop.
An additional switch-dispatch trial, in that unrolled-record support context,
gave386/native405, eight fields and288 differences. It reverses the physical
record/metadata arms and still merges the returns; it is also discarded. Final
comparisons use the restored record and if/else reader sources together.
Later bounded source checks retain these frontiers: a combined invalid-header
guard and early fallback gives390/native405, eight fields/full288 including15
missing bytes. A shared parser-failure label inside an initial nonpositive-length
guard still produces388/full286. Unlike TH10's resource opener,
that common label does not recover TH12's duplicated exits. Stage-before-score
assignment in the record initializer likewise retains169/all5/full18 at the
same differing positions.
All three checks are discarded; the original drawing/workspace bodies and
reader control flow are retained.
In the actual reader context, supporting metadata215/all16, constructor132/all6,
factory96/all5, resource loader466/all36, cipher284/all3, decompressor472/all4
and checksum79/no fields also compare fully with zero differences. These are
read-only supporting-owner checks, without replacing their primary recipes.

Raw cleanup-shaped entries0043D020/45,0043D0B0/76 and0043D100/56 have no direct
E8/E9 or full-file address references in the canonical target. Their shapes
alone do not justify new source mappings, native callback relationships or
exact credit. The gameplay destructor's already sourced inline cleanup remains
the observed consumer; no caller has been invented for these gaps.

Replay only explicitly affected units. All four workspace recipes share one
producer; both name handlers share another. Rebuilding the historical Random
or Resource cohort is unnecessary when their source and recipes are unchanged.
The reader has its own complete producer with the real constructor as support;
the historical workspace recipes retain their declared-reader boundary.
Saving includes the real reader as support; changes to the reader or shared
file format require both explicit `read-score-workspace` and
`save-score-workspace` selectors.

## Saving, compression boundary and file writes

`ScoreRecordingWriter.cpp` supplies639-byte native owner0043D2E0, reached by
runtime-session destruction00422294 and gameplay destruction0042ED51. It
assumes a valid global workspace, returns-1 for a null header, allocates an
unchecked2MiB scratch block and copies the complete24-byte header into it.
It visits seven records in order and serializes each with signature5243h,
without a version check. Publish its zero-based slot at record+C, compute the
genuine45F4h checksum excluding bytes0..7, store it at+4, copy the full record
to the append offset and advance that offset. The final448-byte metadata is
checksummed/copied unconditionally. The ordinary source byte loop naturally
generates the native four independent accumulators and272 groups of four.

The stored decoded length is append offset+430h, equivalent to appended
records plus448h metadata excluding the scratch header. Compressor0044C3F0/795
takes input=scratch+18h, signed length and the header's packed-length cell,
returns allocated output/null in EAX and uses RET12 on both observed exits.
The complete body is now supplied by `ReplayCompression.cpp`, but remains
793/native795 bytes with all27 fields and435 full differences. See
[compression contracts and failed hypotheses](REPLAY_COMPRESSION.md). Set total
file bytes at header+4 to packed length+18h, then invoke genuine gather cipher
with ACh/35h/16 and packed-length limit. `ScoreRecordingFile.hpp` now shares
the observed24-byte header and12-byte chunk prefix with the reader; the
reader's total-length field was previously left unnamed.

Open the external filename through actual `OpenSharedFileForWrite`. Failure
uses the external error string with real `AppendErrorLog`, frees a nonnull
packed block then scratch, and returns-1. Success writes24 header bytes then
the packed payload, closes the shared handle, frees both temporary blocks and
returns zero. The existing helpers do not invalidate the handle after short
writes. Their return statuses are ignored here, so a header short write can
be followed by payload write and repeated close/unlock attempts. Preserve
those actual operations, conditional runtime flag reloads and depth decrements;
no improved error policy or allocation checks are introduced.

The writer recipe uses actual SharedFile/ErrorLog/codec/checksum bodies and
their independent contexts. Only this producer's SharedFile.cpp support uses
`/Ob2` to inline the two writes; historical shared-file recipes are unchanged.
Including the actual reader supplies both checksum lengths and prevents LTCG
from deleting the writer's45F4h argument. With a sole fixed-length caller the
first candidate was637/native639,36/native37 fields and309 full differences,
including two missing bytes. The real reader restores the native argument
and the first411 bytes become fully equal in the complete role-bound
diagnostic. The remaining candidate is still637/native639,36/native37 fields
and224 full differing/missing positions: it caches the WriteFile IAT address
in ESI for two register calls, while native has two direct IAT fields and uses
ESI for payload length. This is not an accepted prefix or exact unit.
Writing the first header block explicitly, or both blocks explicitly, produces
the same637/full224 result in the real-reader context. Those source trials are
discarded; retain the two ordinary `WriteSharedFile` calls. Adding declarations,
volatile accesses or padding to prevent IAT caching would not establish an
original source owner.

The complete boundary review retains636 code bytes and three skipped alignment
bytes, eleven INT3 bytes before the entry and one after it. Raw external E8/E9
scans find only the two expected entry calls and no interior destinations.
Full-file DWORD-window scanning finds only an unaligned window in float424 at
004A3E9C; its actual consumer is culling0040427E, not an interior code pointer.
Boundary review and indeterminate origin remain separate from codegen and
runtime closure. Compressor exact codegen and the final native product remain open.

## December 11: card-category count owner (0040D840)

The 25-byte leaf counts matches in the same 113 signed category bytes
used by the record initializer at 0043CE00. Two title-menu call sites
(00447147 and 004474CA) consume the count in `(count + 9) / 10 + 1`.
The natural indexed C++ loop and bounded page-count caller reproduce the
private EDX input, EAX count and all 25 bytes with the single DIR32 field
replayed. The external table is not replaced or fabricated; its final
product placement remains a separate data obligation.

## Capture the live decoder inputs and chunk extent

The score reader's native prefix at 0043D16C captures packed length once
for both cipher arguments. After the transform it loads the current file
header again, captures its interior packed pointer and allocation length,
then captures the returned allocation and reloads the header for the
decompressor. The allocation multiplication uses the target's 32-bit word
arithmetic. The post-decode chunk traversal still loads the live decoded
length and payload. Capture each chunk's extent once, use it for the
remaining-byte subtraction, and then advance by that same captured word.
The checksum and version gates, copy-before-remaining-sign test, unknown
tag early return and default header path are unchanged.

In the retained-provider diagnostic, the complete previous 388-byte
candidate reproduces 286 differences against the 405-byte target. The
selected capture form preserves the same extent and all eight linked
roles but reduces the differences to 274. Its native input publication
and allocation/cipher/decode register schedule is restored through the
first three call fields. The subsequent loop entry/exit layout remains
open; an explicit early return and do-while form gives 387 bytes and
279 differences, with worse checksum/copy offsets. That form is not
retained. These are complete incremental comparisons, not new cold
receipts or exact credit. The writer's dependent comparison graph is not
rebuilt in this round.

The new focused real VC9 CRT fixture links the maintained reader and
actual payload checksum. Ten cases verify the default header on null,
bad signature and bad version, both record kinds, checksum/version
rejection, duplicate record overwrite, unknown tag termination,
copy-before-remaining-sign ordering, and replacement of the file header
by the cipher boundary followed by a fresh logical length at decode.
Full workspace shadows preserve all unrelated bytes. Cipher/decompressor
boundaries are explicit observation fixtures, not executions of the
original game or a claim of malformed-input safety.

    scripts/repo-python scripts/test-score-recording-reader.py
