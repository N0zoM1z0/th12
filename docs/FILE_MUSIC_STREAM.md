# File-backed music stream construction

This supplies the previously unmapped4537B0/214-byte initialization path and
reviews the existing CreateFileMusicStream body against4657A0/713. Boundary,
origin, source presence, code generation and runtime behavior are separate.
Both native boundaries already have reviewed records; original nominal names,
authorship and TU partition remain indeterminate. The713-byte extent includes
703 code bytes and ten compiler alignment bytes; compare the complete extent.

## Initialization and publication

The actual call at42EAC1 belongs to the separately reviewed340-byte loader
thread, whose source remains open. After
FileExists succeeds, main-runtime byte+200 bit10h clear selects this file path.
Native receives the passed manager in EAX and returns0/-1 with plain RET.

Copy the constant archive path at4A07E8 into passed manager+516C first, including
on the disabled path. Require both device owner+10 and borrowed device+0, then
call the actual ClosePreparedMusic with that passed manager in ESI. Reload the
first soundtrack-record pointer at+1984 after close, then cache that record and
its unsigned WORD block alignment and DWORD sample rate.

Notification bytes use the low32-bit sample-rate/block-align product, doubled
twice before unsigned shift4: `(rate * alignment * 4U) / 16U`. Preserve wrapping;
`rate * alignment / 4` is not equivalent for large products. CreateEventA with
four zero inputs and publish+5270. Create MusicStreamingThread with the
main-runtime+58 context, passed-manager+14 thread-ID output and zero flags;
publish the thread handle at+18. Round notification bytes down by subtracting
their unsigned remainder modulo cached alignment, without a zero guard.

Call the real file-stream creator using controller output+526C, the sixteen-byte
algorithm at49C11C, notification bytes, current event and cached first record.
Read owner+10 as the actual member-call receiver, after preparing its arguments;
an earlier explicit owner snapshot produces an extra stack spill. Convert
nonnegative HRESULT to0 and negative to-1. No handle-validation or uniform
cleanup is added: event/thread and partial state survive a later failure.

This is distinct from StartPreparedMusicFile453890/69, which configures the
decoder of an existing controller, and from memory-preloaded music startup.

## Creator, decoder and buffer lifetimes

The logical member inputs are output, algorithm GUID, notification stride,
event and track record. Native uses ECX output, with receiver, GUID16, stride,
event and record on the stack, EAX HRESULT and RET20h. There is no invented
unused formal to select those registers.

A null owner device returns800401F0h. Allocate the9Ch decoder and preserve its
four initialized fields; set memory mode0 and close-on-stop1. The real
OpenMusicDecoderFile receives ESI decoder, EDI archive path and EBX track.
Only S_OK is success. Any other result deletes that decoder, including its
conditional CloseHandle/INVALID_HANDLE_VALUE write, and returns E_FAIL.

Zero the36-byte description; use size36, flags18188h, algorithm and the decoder
record's format at+20. Retain a separate computed buffer-length snapshot for
both the description and the later controller constructor. Native keeps that
length across COM calls; re-reading description.bytes there is a different
lifetime because the external CreateSoundBuffer call received its address.

Create the buffer and query notification interface49981C. Either negative
HRESULT returns E_FAIL without releasing the already allocated decoder or
buffer. Allocate sixteen8-byte notification positions; allocation failure
returns E_OUTOFMEMORY with those earlier resources retained. Fill each offset
with `stride * (index + 1) - 1` using low32-bit arithmetic and copy the supplied
event. SetNotificationPositions failure releases/nulls a nonnull notification
interface, deletes the position array and returns E_FAIL. Success performs
that same interface/array cleanup before allocating the7Ch controller.

Construct with the captured buffer, captured buffer length, decoder and stride.
Publish its pointer, copy the complete current description to controller+38,
then publish device owner+5C, event+74 and busy0 at+78. Native does not add a
null guard before these stores. The actual compiler-generated EH handler is
bound by owner-qualified MAP static identity; it is not an arbitrary anchor.
That constructor-unwind path does not create general cleanup for all earlier
raw pointers.

The actual call at465A0F establishes constructor EDX self, EAX decoder and ECX
buffer bytes, plus stack buffer/stride and RET8. The earlier ledger reversed
the EAX/ECX logical labels. Full48-byte constructor comparison remains separate
from correcting those labels or comparing its caller.

## Selected producer and acceptance scope

The new graph supplies the actual214-byte initializer, the real713-byte creator,
independent music/decoder/close inputs, the actual streaming thread, close and
decoder-open providers. Debug traces remain normal support so the real RET-only
calls stay present. Synthetic linked images are never run as games.

```bash
scripts/repo-python scripts/build-match-unit.py --unit initialize-file-music-stream \
  --unit create-file-music-stream
scripts/repo-python scripts/compare-linked-function.py --unit initialize-file-music-stream
scripts/repo-python scripts/compare-linked-function.py --unit create-file-music-stream
```

Both are selected after their shared creator/setup context changes. Changes to
an existing provider additionally select that provider's actual affected unit;
the historical music cohort is not rebuilt merely for a shared header or TU.
Only complete cold zero-difference primary contributions may enter matches.csv.
Fixed native destinations, all actual fields, private conventions and complete
ownership stay mandatory. Source presence and support diagnostics grant no
additional exact credit or whole-product/runtime closure.

The creator now passes a cold complete713-byte primary PE/MAP/PDB comparison,
all15 linked fields including its actual owner-qualified EH static, with zero
differences. The real decoder-open164/all5, close154/all4, streaming-thread177/
all7 and stream-stop129/all1 support owners remain completely zero-difference
in both new producer graphs. Constructor48/all2 still has27 full differences;
base-constructor116/119/all3 and refill569/570/all8 remain frontiers, not new
accepted support. Whole playback/runtime and their dependency gates stay open.

The first creator source gave675/713/all15/full636 including38 missing bytes.
Ordinary local `DWORD notificationCount = 16` supplies description length,
array allocation, fill bound and notification count. Together with the captured
buffer length, it restores native checked array-size multiplication, induction,
frame/register lifetimes and all713 bytes. No extra formal, register declaration
or hand-written overflow/check bytes are needed. VC9 actually lowers this POD
array's allocation/deletion through scalar operator symbols; the strict field
guard rejected the initially inferred array-operator names. The recipe now
binds the actual producer symbols to the same fixed native CRT entries, without
aliasing a missing symbol or weakening comparison.

The initialization source initially gave233/214/all11/full224 including19
extra bytes. Preparing the actual owner receiver at the call expression removes
its premature snapshot/spill and gives222/214/all11/full29 including8 extra.
The remaining difference was the combined entry guard's distant shared failure
exit and final status/epilogue order. Separate ordinary owner/device guards,
as observed natively and in TH10's analogous initializer, recover the early
failure return and native final scheduling. Initialization now passes its
complete214-byte primary PE/MAP/PDB comparison with all11 fields and zero
differences, and is accepted exact. The creator713/all15 and four exact support
owners remain completely zero-difference after this selected cold replay.

The next constructor finding is a read boundary, separate from these accepted
parents. Immediately after its base call, native captures the stack notification
stride in ECX before zeroing fields+60/+64/+68/+6C, then writes the derived vtable
and stride+70. The current candidate reads that stack word later into EAX,
after those zero stores, and writes stride before the derived vtable. Inspect a
real post-base/early stride snapshot before changing interfaces or introducing
register controls. Keep the constructor's48-byte extent and actual EAX decoder/
ECX bytes input labels separate from this internal stride temporary.

The subsequent early-stride snapshot and full member-initializer trials both
leave48/all2/full27 unchanged and were discarded. See the retained
[playback exclusions](MUSIC_PLAYBACK.md#receiver-and-reader-register-follow-up)
before repeating them. The neighboring memory startup277/all29 and creator
665/all11 are now complete exact; their shared-source follow-up also cold
preserves both canonical file owners and the43-byte binding/177-byte streaming
thread. See [memory cache and construction contracts](MEMORY_MUSIC_STREAM.md).
