# Shared archive and replay codecs

The complete TH12 scatter/gather byte transforms and LZSS decoder are now
independently reviewed, maintained source owners. TH11 supplied the original
support implementations; TH10's explicit cursors and bit-reader expansion supply
natural source forms that reproduce TH12's complete VC9 owners. Their original
identifiers, authorship and production TU partition remain indeterminate.

| TH12 entry | Complete extent | Source owner | Canonical status |
| --- | ---: | --- | --- |
| `004639D0` | 284 | ScatterXorBlocks | Exact |
| `00463AF0` | 284 | GatherXorBlocks | Exact |
| `0044C710` | 472 | DecompressArchiveData | Exact |

## Block transforms

Both operations compute signed remainder `size % blockSize`. A remainder smaller
than signed `blockSize / 4` is excluded, together with `size & 1`. These exclusions
are additive: a size-nine input with block size eight processes seven bytes and
leaves two trailing bytes untouched. Copy size is the signed minimum of original
size and limit; allocation failure returns the original pointer unchanged.

A copied temporary buffer separates source and destination. While remaining size
and limit are positive, the block is truncated to remaining size if necessary.
Scatter consumes temporary bytes in order, filling the original block backwards
in two parity passes (end-1, end-3, ...; then end-2, end-4, ...). Gather reads those
positions and emits consecutive bytes. Every processed byte is XORed with the
current byte key, whose byte-sized increment wraps modulo 256. Consuming a block
updates remaining size/limit before publishing the advanced block cursor. This
last bookkeeping order restores four native byte positions in each complete owner.

The native checks do not validate zero/negative block sizes, allocation success
beyond the null branch, or whether a positive limit covers an entire processed
block. No extra bounds policy is inserted. Valid callers supply suitable sizes,
blocks and limits. These byte permutations/XORs are reconstruction operations,
not a cryptographic security interface.

Native key input is AL, with data/size/step/block/limit on the stack and RET20.
Maintained declarations remain ordinary six-argument stdcall; no register-forcing
ABI or extra argument is used. The producer retains real archive-read callers
and independent dynamic calls for both transform directions. Native callers also
include replay/statistics operations whose full owners remain open.

## Decoder and shared state

The decoder consumes bits most-significant first. A one tag emits an eight-bit
literal. A zero tag reads a 13-bit history offset: offset zero terminates the
stream; otherwise four length bits select a copy of length+3. Copies read and
write the ring one byte at a time, preserving overlap and modulo-8192 wrap.
The ring cursor begins at one on every invocation. History bytes are not reset
by the decoder. A caller-supplied destination is used directly; otherwise the
requested output size controls malloc. Output size is not a termination or write
bound. Final bit-position advancement remains part of the full native extent.

At a refill, the native reader fetches the input byte before comparing the signed
packed length. At/past the limit it substitutes zero and stops advancing input.
The maintained source preserves this order. It does not introduce a length-delimited
termination rule or claim to make malformed streams safe.

The history root **004CC550** is the same physical 8192-byte window already bound
by replay compression reset and match search. `ArchiveDecompress.cpp` now supplies
one `g_ReplayCompressionWindow` definition, also used by those existing externs.
The former separate `g_ArchiveHistory` source name would incorrectly split that
shared state when the complete product is linked. Resetting the compression
window must also affect subsequent decoding. This resolves storage identity;
it does not assert an original C++ global name or close all native data owners.

The native output-allocation size enters EAX; input, signed packed length and
destination stay on the stack with RET12. The real archive-read producer recovers
that contract from conventional source. The full 472 bytes include eight bytes
between analyzer body ranges: an unreachable short bridge jump plus six-byte
identity LEA. Those owned bytes are retained, as are the scatter owner's four
alignment bytes. There are no external interior entries or hidden table slices.

## Evidence and verification

All three complete boundaries, CFGs, callers, returns, signed arithmetic, memory
operations and neighbors were reviewed against the attested original image.
Scatter/gather each replay all three malloc/memcpy/free fields. Decoding replays
malloc and all three shared-window fields. Cold pinned VC9 PE/MAP/PDB primary-TU
ownership, current source/header/tool/producer receipts, exhaustive decoded
fields and every native byte agree with zero differences. No Oracle changed.

The initial TH11-shaped contributions were 293/293/473 bytes. The TH10 cursor
forms reach 284/284; consumption bookkeeping order closes their final two-store
ordering mismatch. Expanded bit-reader source reaches all 472 decoder bytes.
All comparisons use full owners; no padding, slices, fake ABI or target payload
is introduced.

Private reviews, CFGs, bindings and cold comparison reports are under
`.analysis/archive-codecs/`, with current images under
`build/match-linked/ByteCipher` and `ArchiveDecompress`.

The bounded source examples are invoked with:

```bash
scripts/repo-python scripts/test-archive-codecs.py
```

They build the actual maintained sources using pinned VC9 i386 and the real CRT,
then run the owned executable in TH12's separate runtime prefix. There are no
diagnostic unresolved-symbol anchors or original game inputs. Fixed vectors
exercise parity placement, key wrap, odd/short tails, whole-block limits, literal
termination, overlapping references, ring wrap, persistent history and allocated
versus supplied output. These examples supplement byte acceptance; they do not
prove original-game dual-runtime equivalence, malformed-input safety or a port.

Five affected exact archive/resource/session/path owners passed explicit cold
whole-owner regression. The three related directory frontiers were rebuilt or
checked in their shared fresh context and retain their 101-byte moved-field,
343/336 and 350/363 rejections. Source-semantic examples, lightweight CI and
diff checks pass.
