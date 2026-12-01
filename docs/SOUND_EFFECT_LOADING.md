# Exact sound-effect buffer loading

`LoadSoundEffect` at00454580 has complete source in `SoundEffectLoad.cpp`.
Its reviewed owner spans796 bytes, including three native alignment bytes;
origin remains indeterminate. Its actual setup caller is45336A. The logical
inputs are a runtime record and a diagnostic filename; native receives the
record in ESI and the filename on the stack, returning EAX with RET4.

The filename does not select or open data here. An independently populated
raw-data table supplies the bytes. Canonical descriptors, filenames and audio
data remain separate product obligations.

## Storage and reuse

The code reuses the existing manager rooted at004CF4E8:

| Field | Observed use |
| --- | --- |
| Manager+10 | Global enabled gate |
| Manager+0 | DirectSound device pointer |
| Manager+1988 | Sixty24-byte runtime records |
| Manager+1F28 | Raw wave-data pointer table |
| Manager+5288 | Stop/cancel state; this owner cancels only on2 |
| Record+0 | Sound buffer |
| Record+8 | Descriptor pointer |
| Record+C | Ordinal, compared as signed in the earlier-record scan |
| Descriptor+4 | Asset index for reuse and raw-data lookup |

The cleanup owner453500 independently walks49 raw-data pointer slots from
004D1410 to004D14D4 and60 runtime records. This establishes those physical
runs, not the complete original nominal declarations. The source creates no
second manager, duplicate table or canonical data definition.

With the global enabled gate clear, return0 without touching the record.
Otherwise release an existing buffer and clear its slot. Search earlier runtime
records up to the passed record's signed ordinal, matching descriptor asset
indices. A match calls the real device's DuplicateSoundBuffer and returns0,
ignoring its HRESULT. Do not add a source-buffer null check, clamp the ordinal,
free raw data or report duplicate failure on this path.

With no reusable buffer, wait while the current asset's raw-data slot is null.
Each iteration sleeps10ms, then returns0 if the stop state is exactly2. Reload
the descriptor/index and table on subsequent tests. No cancellation test is
added when data was already available; stop state1 is not a cancellation here.

## Parsing and buffer creation

Compare RIFF and WAVE through the actual four-byte `strncmp` entry0046DC03.
After the twelve-byte prefix, pass the RIFF length field minus12 to both calls
of the exact `FindSoundWaveChunk`00453620. Both searches start from the same
chunk-list pointer and full observed window. Do not substitute standard RIFF
window arithmetic or even-byte padding.

Copy all18 bytes of the found format into the existing packed sound-format
view without checking the declared fmt chunk size. Find the data chunk and use
its published size as the buffer/lock length. Zero the36-byte description, set
size36 and flags80C8h, point it at that local format and call CreateSoundBuffer.
Lock with offset0/flags0 and both region/length outputs. Copy the first region
unconditionally, the second only when its returned length is nonzero, then
unlock both. No region-length validation, Restore retry or HRESULT check on
Unlock is added.

A bad RIFF logs through `AppendLog`, not `AppendErrorLog`. A bad WAVE or missing
fmt/data chunk uses the other observed format with the same diagnostic filename.
Create/Lock failure joins the same cleanup without adding a log. Cleanup captures
the raw-data pointer once, frees that pointer if nonnull, then re-reads the
descriptor/index before nulling the current table slot. It does not release or
clear a buffer left by a failed Create/Lock call. The manager's later cleanup
owns the retained buffer; this function is not changed into an RAII transaction.

Successful raw-data loading performs the same file-data cleanup and calls the
actual RET-only `TraceSoundQueue`, then returns0. Failures return-1. The disabled,
reuse and cancellation paths do not emit that trace.

## Complete comparison checkpoint

The retained primary PE/MAP/PDB owner now cold-compares all796 bytes and
all39 fixed linked fields with zero differences. The parser's retained logical
source argument order is data/output-size/remaining/tag. These are the same four
meaningful inputs; the native callee ABI remains ECX data/EAX remaining/EDI
output plus one stack tag. Its complete71-byte owner remains zero-difference,
and the two real loader call sites now prepare their EAX/EDI values in the
native order. Original nominal names/interface remain hypotheses; exact callee
code alone did not establish the source parameter order needed by its caller.

The earlier data/remaining/tag/output source order retained an exact71-byte
callee but left the complete loader with12 differing positions at323..328 and
388..393. Explicitly decrementing a saved RIFF length changed the loader to
777/796 with748 complete differing/missing positions, including19 missing;
that local-lifetime variant is discarded. The retained source keeps the real
RIFF length snapshot and passes its observed minus12 window at each call.

Parser71/all1 and AppendLog211/all12 also compare completely with zero
differences in this actual producer. The trace body is supplied as a normal
support object so LTCG does not erase the native call.

Ordinary inline cleanup initially remained a physical call, giving767 bytes
and an ECX receiver. The native inlined operation recovers ESI and808 bytes;
capturing the actual data pointer before the null test removes two redundant
table reads and recovers796. No register declaration, volatile spill, padding
or compiler-profile change is used.

```bash
scripts/repo-python scripts/build-match-unit.py --unit load-sound-effect
scripts/repo-python scripts/compare-linked-function.py --unit load-sound-effect
```

Both current canonical owners pass strict comparison. After editing the
parser source, select both `find-sound-wave-chunk` and
`load-sound-effect`; unchanged historical sound/VM contexts need no replay.
Generated families are removed after terminal verification. Static source and
codegen comparisons do not establish original-game audio/runtime parity.
