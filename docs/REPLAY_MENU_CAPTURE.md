# Replay menu capture requests

EnqueueRenderCapture4356D0/103 is complete cold exact, with ordinary source,
complete primary PE/MAP/PDB ownership and an exhaustive empty linked-field
inventory. PrepareReplayMenuAnimation435750/101 now has complete source but
remains nonexact. The request consumer, actual GPU copy and original class/
authorship remain separate obligations; diagnostic anchor images never execute.

## Queue and descriptor protocol

The renderer's firstA0h bytes contain four28h requests. Each request stores a
texture pointer at0, texture index4, source rectangle words8/C/10/14 and
destination rectangle words18/1C/20/24. The names describe the observed packet;
the eventual consumer must establish every coordinate/extent convention.

The queue scans indices0..3 and selects the first texture word that is negative
as a signed i386 word. Null counts as occupied. A selected packet receives the
texture/index, destination x/y and width/height arguments, and source constants
32/16/384/448. Other slots and surrounding bytes are untouched. Both successful
and full-queue paths return0; a full queue silently drops the request. A negative
incoming texture word remains available to the next scan. Source does not add
capacity growth, null repair, an overflow return or an immediate texture copy.
The native EDX renderer/six stack words/RET24 interface follows naturally from
ordinary logical arguments in the selected caller graph.

Preparation captures g_RenderBatch once, resolves the by-value ID through actual
FindAnimationVmById and clears its local ID copy if lookup fails. It then uses
the VM's sprite3F4 and texture descriptor3F8. A missing VM still reaches the
native null dereference; no invented early return is supplied. The owned runtime
examples supply valid IDs rather than execute that faulting path.

The sprite contributes signed textureIndex4 and float leftC/top10/width38/height34.
The texture descriptor contributes its texture pointer0. Preparation truncates
height, width, top and left with four actual __ftol2_sse calls, pushes them in
the corresponding native right-to-left argument order and calls the queue on
the captured renderer. Argument values must be read before packet writes, even
when sprite storage aliases a queued request. Queue exhaustion still performs
ID resolution and conversion but does not change any request bytes.

## Boundary and origin review

The retained queue boundary has30 instructions covering all103 bytes, RET24,
ten preceding and nine following INT3 bytes. Its sole established direct call
is4357A9 from preparation. The next gap getter435740/10 reads VM3F4 then its
texture index4 and returns; six following INT3 bytes separate preparation435750.
That getter remains an independently unaccepted entry hypothesis, not queue or
preparation padding. Preparation's38 instructions cover all101 bytes, RET4 and
eleven following INT3 bytes before factory4357C0. Its four actual callers are
4327A4,4328DB,4337D8 and433926. Existing reviewed boundaries and indeterminate
origins are retained; these physical behaviors do not prove original authorship.

Whole-file exterior/interior absolute scans find no candidate for either owner.
Queue's seven raw relative coincidences409045,42CA69,43372E,434E72,43542E,
435612 and43561F overlap opcodes or noncontrol operands. In particular409045
is an unrelated CALL409310 opcode,42CA69 is the second opcode of JNE42CA68
before its real REL32 field, and435612/61F are D4 displacements of the MOV/INC
operations in the435610 inventory gap. Preparation's sole relative coincidence
4354B0 overlaps4354AD's byte-store displacement. No established exterior
interior entry follows from these scans.

## Selected native producer

Only enqueue-render-capture and prepare-replay-menu-animation share this new
three-TU producer: capture, actual lookup and a probe with independent renderer,
queue arguments, ID and lookup inputs. Historical menu, renderer, binding and
playback cohorts are not rebuilt merely because these sources use their views.

Queue103/all0 has zero differences in the first selected cold image and again
in the final complete target-bound producer. Its final strict ownership/byte
comparison enters the exact ledger. Preparation is99/native101/all7/full92,
strict size rejection: renderer stays in EBX instead of native EBP, and texture
index is loaded after the conversion calls rather than retained in EBX. This
avoids native EBP save/restore and changes argument scheduling. The source's
explicit index capture plus independent lookup probe preserve the same result;
they do not justify forcing private registers. Same-image actual lookup79/all0
remains completely zero-difference. No preparation or duplicate lookup credit
is granted.

```bash
scripts/repo-python scripts/build-match-unit.py --unit enqueue-render-capture \
  --unit prepare-replay-menu-animation
scripts/repo-python scripts/compare-linked-function.py --unit enqueue-render-capture
scripts/repo-python scripts/compare-linked-function.py --unit prepare-replay-menu-animation
scripts/repo-python scripts/test-replay-menu-capture.py
```

The existing14-TU end-menu context still treats preparation as a fixed native
boundary; these new sources are not silently claimed as integrated into that
historical producer. Actual caller432720/299 now has [complete source](REPLAY_PAUSE_MENU.md),
with preparation99/101 and queue103 unchanged in its19-TU graph. The surrounding menu/state/
renderer product and the request consumer remain open.

## Owned source protocols

All14 three-TU real VC9 i386 CRT cases pass with actual queue, preparation and
lookup, synthetic renderer/VM/sprite/texture storage and real CRT conversions.
Four cases select each free slot with full packet/redzone comparisons; a null-
occupied full queue stays unchanged. Two calls verify a negative incoming
texture remains the first reusable slot. Seven preparation cases cover all four
free slots, exhaustion, sprite/request aliasing and signed-zero dimensions.
The lookup fixture searches a decoy first-list ID before the valid second-list
ID. Fractional negative/positive positions truncate toward zero; one case changes
the FPU rounding control upward and verifies truncation plus control restoration.

Full renderer, VM, sprite, texture and node shadows constrain the footprint.
The explicit queue receiver differs from the global renderer in direct examples,
and sprite aliasing catches reads after destination overwrite. No graphics API,
game files, original executable code or diagnostic anchors run in the fixture.
These bounded examples do not establish valid production ID/texture lifetimes,
the renderer initializer/consumer, malformed input safety or game equivalence.
