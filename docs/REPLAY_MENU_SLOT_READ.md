# Replay slot disk and resource reader

ReadReplayMenuSlot43C350 owns the complete441-byte/136-instruction reader.
Its independent physical view preserves the existing2E0h allocation: metadata18,
payload1C, eight24h playback cursorsA8, temporary unpacked allocation1C8 and
256-byte filename1E0. Original nominal types and unused fields remain unknown.

## Disk and resource paths

The caller's filename is copied into owner1E0 before any file access or flag
check. With resource flag20 clear, the reader formats `replay/%s` in a256-byte
stack path, checks FileExists, then requires OpenSharedFileForRead to return0.
Either failure returns-1 without publishing metadata or closing a new reader.
It reads24h bytes and immediately publishes metadata18. Signature72323174 and
version4 are two separate failure checks: either closes the shared reader and
returns-1, leaving the published header for the caller's destructor. There is
no extra null/short-read guard. Success reads packedSize bytes from header1C,
then closes before allocation or decoding.

With flag20 set, LoadResourceFile receives the original filename, a real size
output word and mode0. The size output is otherwise unused. This is not a call
with an uninitialized path: the pointer at native ESP+10 after pushing mode0
addresses the size word, while filename remains in EAX. Metadata is published
and compressed data begins at metadata+24. This path does not validate the disk
signature/version. Do not add the disk-path guard to the resource branch.

## Decode, publication and stage cursors

Malloc(header20) is published at owner1C8 before either transform. ScatterXorBlocks
runs first with key5E/stepE1/block800, then key7D/step3A/block40; each size and
limit uses a fresh packedSize1C. The decompressor receives fresh unpackedSize20,
packed data/size and the current1C8 destination. Transform and decompressor
return values are ignored. Only afterward is payload1C assigned from a fresh
owner1C8 load. No allocation/decompress failure fallback is manufactured.

Stage records start at payload+70. Signed count58 is re-read for each iteration:
values>=8 use6, while7 still uses7 and negative counts execute no records. This
is not a conventional clamp to8. Each stage's signed16-bit index selects a
cursor; the reader writes only header10, recordStart0 and sampleStart8. It leaves
current pointers, index, link and all unrelated cursor bytes untouched. Header
points at that stage, recordStart at stage+A0, sampleStart at recordStart plus
six-byte recordCount4 records. The next stage advances by A0 plus the data-byte
span at8, which includes records and samples. Duplicate indices overwrite the
same three words in file order. No bounds normalization is added.

At the end, a fresh resource flag20 decides ownership of the packed buffer. A
clear bit and nonnull pointer call free; a set bit retains it. Resource buffers
are interior pointers into metadata, while disk buffers are separately allocated.
Callbacks that change the flag can therefore change cleanup; do not snapshot it
at entry. Normal completion returns0, including a null decompressor return.
Metadata and unpacked payload ownership remain with the replay owner.

## Boundary and origin

The reader immediately follows the save writer's RET4 without INT3 separation;
seven INT3 bytes follow its complete RET8 extent. Actual entry calls43B1D2,
43B439 and43B774 bind startup and the exact slot factory. Existing complete
boundary/origin reviews remain authoritative; the original author, nominal
classes and production TU are indeterminate.

Whole-file raw exterior/interior scans find no genuine interior reference.
Unaligned absolute coincidences4A4195/4A4261 cross floating-constant encodings,
not pointer cells. Thirteen raw relative coincidences426C48,42944D,42994F,
42C3AF,433624,436816,436822,43B5EC,43B6A4,43B6B9,43B8D5,43C336 and43C349
overlap unrelated opcodes/operands.426C48 begins a JMP opcode rather than its
relative field;42994F and433624 are conditional opcode bytes.42C3AF is the10000
OR immediate in an inventory gap, not evidence for a new reviewed function.

## Selected verification

```bash
scripts/repo-python scripts/build-match-unit.py --unit read-replay-menu-slot
scripts/repo-python scripts/compare-linked-function.py --unit read-replay-menu-slot
scripts/repo-python scripts/test-replay-menu-slot-read.py
```

The20-TU producer reuses actual factory/lifetime, normal-COFF FileExists,
shared-file open/read/close, resource/archive read, both cipher and decompressor
sources with independent probes. No diagnostic anchor PE executes. Historical
provider/menu cohorts are not replayed for these separate new source files.

All14 two-TU VC9 i386 real-CRT source examples cover disk early exits and retained
header, resource validation asymmetry, counts0/1/7/8/9/negative, duplicate indices,
packed/unpacked size reloads between callbacks, fresh cleanup flag and ignored
transform/decompressor results. Full2E0h owner shadows constrain unrelated writes.
File and codec boundaries are explicit observation fixtures; heap allocation and
normal free are real CRT operations. One disk fixture sets resource flag20 during
decode, after which test cleanup frees the retained packed buffer. These bounded
examples do not establish malformed-input safety, original-game runtime equivalence,
whole-product closure or portability.

## Complete comparison and open register frontier

Final cold441/all18 has complete primary PE/MAP/PDB ownership, exhaustive decoded
fields and strict full replay with6 differences at192/194/201/213/236/239. They
are EAX/ECX/EDX register choices around the allocation-size load and metadata
reloads before the two transforms. Every other normalized byte agrees. This is
nonexact and receives no exact-ledger credit; matching size is not acceptance.
The initial combined signature/version guard produced the same441 bytes with
46 differences and different close/error-block ordering. Separate natural
failure checks recover the native block order and all18 field locations. The
combined-guard control is excluded. No volatile fields, forced registers,
synthetic ABI arguments or inert stack words are added to close the remaining6.
The actual integrated caller contexts and original nominal types remain open.
The [save writer now has separate source](REPLAY_MENU_SLOT_SAVE.md); startup
remains unsourced.

## Exact closure: independent allocation and cipher-size captures

The native allocation at 0043C40C first loads the unpacked length, calls
malloc, then reloads metadata and publishes the returned pointer. Each
cipher call consumes one freshly captured packed size for both its size
and limit arguments. Preserve the two distinct captures across the cipher
calls instead of retaining one header or size snapshot throughout decoding.
The decompressor continues to read the live header and destination after
both transforms; the final payload publication remains unchanged.

The ordinary C++ locals for allocation size, returned allocation, and
first/second cipher sizes reproduce the native register schedule. The
fresh selected 20-TU cold producer has a verified receipt and full
441-byte primary PE/MAP/PDB ownership. Strict complete comparison binds
all 18 linked fields and reports zero byte differences, closing the
previous six register-byte differences at 192/194/201/213/236/239.
No compiler recipe change, inline assembly, artificial padding or
register-forcing declaration is used. All 14 existing real CRT reader
fixtures pass, including live size reloads and cleanup ownership. The
larger integrated replay-menu-file fixture was interrupted during its
build in this round and is not claimed as a passing result.
