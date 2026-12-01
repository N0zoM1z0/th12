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
metadata, initializes **seven** records, then invokes0043D140. The latter is
still declaration-only: it receives a stack pointer, returns with RET4 and
returns zero on the reviewed paths. File validation, decoding/decompression,
fallback allocation and full runtime closure remain open.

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

`TitleNameEntryDrawing.cpp` now consumes this complete physical view. Its932-byte
replay-name owner remains strict exact; score-name retains848/native847,
all40 fields and628 full differing/extra positions. Moving row advancement to
the loop latch and shortening score-pointer lifetimes worsened that result to
709 differences. Geometry alone does not recover the native row allocation.
Other title projections remain valid root-relative views: their18h entry base
includes the eight-byte workspace prefix plus the record's10h prefix.

Replay only explicitly affected units. All four workspace recipes share one
producer; both name handlers share another. Rebuilding the historical Random
or Resource cohort is unnecessary when their source and recipes are unchanged.
