# Replay and score compression

`ReplayCompression.cpp` supplies native0044C3F0/795, shared by replay saving
at0043BF72 and score serialization at0043D408. The source now implements the
complete operation; original nominal names, authorship and TU partition remain
unproved. Existing compression-tree sources keep their own accepted recipes.
The new producer roots the real score writer with reader, codecs, file/log
owners and tree bodies. The older borrowed encoder probe is not part of it.

## Bit stream and state

The dictionary contains8192 unsigned bytes and8193 three-DWORD tree nodes.
Node fields are parent, left and right. Root004CC548 is the physical alias of
node8192.right, relative to node base004B4540; dictionary bytes start004CC550.
The source declares those views and reuses the real dictionary definition from
`ArchiveDecompress.cpp`. Their complete native storage/alias ownership remains
a separate obligation; the anchored diagnostic images are not runnable games.

Allocate twice the input size using the native low32-bit size word. On success,
capture input/output cursors, clear the output-size cell and reset the
dictionary/tree. Allocation failure returns null without clearing the caller's
size cell or resetting the shared state. Prefetch up to18
bytes at dictionary positions1..18, stopping at the signed input limit, then
publish root1 with parent8192 and empty children. The source retains unsigned
byte reads and the integer EOF sentinel; FFh is data, not EOF.

| Item | Most-significant-bit-first encoding |
| --- | --- |
| Literal | Flag1, then8 data bits |
| Match | Flag0,13-bit nonzero dictionary offset,4-bit length minus3 |
| End | Flag0,13 zero offset bits |

Cap the match length to remaining lookahead. Lengths0..2 emit one literal;
longer matches emit3..18 bytes. The bytes consumed by that item are fixed
before the dictionary-advance loop, independently of subsequent match searches.
For each byte, remove the node18 positions ahead, read another input byte or
decrement lookahead, advance the dictionary head modulo8192 and search again
if any lookahead remains. Missing child paths share one contraction operation;
the two-child path finds the rightmost node of the left subtree, invokes the
real recursive deletion owner and invokes real node replacement.

The accumulator is committed only when its eight-bit mask reaches zero. The
final partial byte is deliberately not flushed after the end marker. Publish
the number of complete bytes as output-cursor minus allocation-base and return
the allocation base. Do not introduce a new final-byte write, EOF treatment,
allocation minimum or reset policy to make this more convenient to round-trip.

## Owner and comparison requirements

The reviewed native extent contains768 code bytes and27 internal alignment
bytes, including both RET12 exits. The immediate preceding region is an
untracked four-byte accessor-shaped body0044C3E0 (`EAX` receiver, field+8),
followed by twelve INT3 bytes. It has no raw direct/address references; no
semantic owner, source mapping or exact credit is inferred from that shape.
Five INT3 bytes follow the compressor. The inventory denominator remains open.

Raw E8/E9 scans find only the two expected entry calls and no interior targets.
A full-file DWORD-window scan finds one apparent interior value44C5E8h at
file offset6DB43h. It is the opcode/displacement window of the real CALL at
0046E743 to00472C0D, not an interior function pointer. Existing high-confidence
boundary review and indeterminate origin remain distinct from exact codegen.

The codegen gate requires every795 byte and all27 fields: allocation/reset,
dictionary/tree storage, recursive delete, replacement and match-search bindings.
Correct size, matching wire format, bit-stream tests or matching helper sizes
cannot substitute for a complete zero-difference primary PE/MAP/PDB comparison.

## Current codegen and rejected hypotheses

The final cold primary in the actual saving graph is **793/native795 bytes,
all27 decoded fields bound,435 full differing/missing positions including two
missing bytes**. The complete role-bound diagnostic preserves candidate-local
destinations. Strict comparison rejects the size; this is a source checkpoint,
not an accepted exact unit. Startup saves, stack/longest-match allocation and
packing/register scheduling remain open. `config/matches.csv` is unchanged.

| Discarded source/context | Candidate/native | Complete diagnostic |
| --- | --- | --- |
| Direct delete call, TreeOps support `/Ob2` | 940/795 | 44 fields;855 differences including145 extra bytes |
| Direct call, primary `/Ob2`, TreeOps `/Ob1` | 602/795 | 11 fields;706 differences including193 missing bytes |
| Forced-inline contraction helper, late input snapshot | 795/795 | 27 fields;404 differences |
| Forced-inline helper, early input snapshot | 795/795 | 27 fields;393 differences |
| Independent consumed count and ascending index | 793/795 | 27 fields;431 differences |
| Tree initialized before match locals, shared bit counter | 793/795 | 27 fields;435 differences |

All forced-inline helpers and the independent synthetic input probe were
discarded. An ordinary inline-helper variant also introduced an unbound call;
it has no complete normalization/difference claim. Unsigned head/bit state,
fresh inner index and explicit EOF if/else do not close the final frontier.
Retain the natural hot-loop first-level deletion and genuine recursive delete/
replacement calls; do not tune fake source ABIs or pad to recover795 bytes.

All six complete tree support owners compare with zero differences in the
final compressor image: reset52/all4fields, search416/all19, delete79/all7,
splice80/all8, replace134/all15 and predecessor49/all3. Search has only two
meaningful source arguments (`__stdcall` position/output pointer); linked EDX
plus one stack output pointer is RET4. Incoming ECX is not an argument. Logical
splice/replace signatures likewise remain ordinary two-argument `__stdcall`,
with separate LTCG private ESI/EDX and EAX/EDX inputs. Historical accepted
helper recipes are unchanged; these support controls are not new acceptance.

The actual saver remains637/native639,36/native37 fields/full224. Its first411
bytes agree, but its cached WriteFile IAT/register choices differ. The actual
reader remains388/native405/all8/full286. New compressor source changes select
its own primary and the saver; common compression/file-header changes also
select the reader. No historical helper cohort rebuild is required solely for
the new header, which their source files do not include.

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/build-match-unit.py --unit compress-replay-data --unit save-score-workspace
scripts/repo-python scripts/compare-linked-function.py --unit compress-replay-data
scripts/repo-python scripts/compare-linked-function.py --unit save-score-workspace
```

These strict comparisons currently reject. Generated images, reports, receipts
and private experiments are disposable and removed for transfer. Recreate only
the selected unit before its next comparison; retain findings here and in Git.
