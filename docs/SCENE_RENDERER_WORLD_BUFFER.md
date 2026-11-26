# Renderer world-quad buffer upload and release

Two independently reviewed native owners now have complete source and cold
VC9 primary-TU PE/MAP/PDB zero-difference comparisons:

| Entry | Owner | Complete bytes | Linked fields |
| --- | --- | ---: | ---: |
| `45EB30` | InitializeSceneRendererWorldBuffer | 487 | 25 |
| `431910` | ReleaseSceneRendererWorldBuffer | 37 | 1 |

The initializer's full `45EB30..45ED16` body contains 115 reachable instructions,
no branches, no external interior entries and no inline data. The native caller
at `42F5BD` ignores EAX and immediately calls another service. Its larger caller
extent is still unreviewed. The initializer uses an ordinary no-argument cdecl
void declaration, rather than inventing a status result from the last device call.

The release helper was absent from the initial analyzer inventory. Its independent
`431910..431934` span contains twelve reachable instructions and adjacent CC
padding. Read-only Ghidra review found no entry or interior references. Complete
mapped-text E8/E9 opcode scanning found no direct entry candidate, and the file
contains no absolute entry constant. Indirect reachability remains unknown; it
is not connected to a production caller speculatively. Both owners' original
names, authorship, nominal class and production TU remain indeterminate.

## Quad storage and device sequence

`SceneWorldQuadBufferView` projects the existing renderer, without changing its
complete construction view or unrelated drawing headers:

| Offset | Observed field |
| --- | --- |
| `4B564C` | IDirect3DVertexBuffer9 pointer used by world geometry mode 2 |
| `4B5650` | Four 20-byte position/UV records, 80 bytes in total |

The quad is a triangle strip with Z zero:

| Vertex | X | Y | U | V |
| --- | ---: | ---: | ---: | ---: |
| 0 | -128 | -128 | 0 | 0 |
| 1 | 128 | -128 | 1 | 0 |
| 2 | -128 | 128 | 0 | 1 |
| 3 | 128 | 128 | 1 | 1 |

Position triples and UVs are also published to four **24-byte** records at
`4D4858`, named `g_WorldQuadTemplate`. Their word at +C is untouched, not inferred
to be color or RHW. This array is distinct from both `g_AnimationQuad` at `4D47E8`
and the constructor's 24-byte templates at `4D4788`. Its other consumers remain
unreviewed. The initializer's global snapshot precedes every device/buffer call.

The renderer is captured once from `g_RenderBatch`. The initial device pointer
is captured before the UV-copy sequence. It receives CreateVertexBuffer with
length 80, usage zero, FVF `D3DFVF_XYZ | D3DFVF_TEX1` (102 hex), MANAGED pool,
the captured renderer's buffer slot and no shared handle. The helper does not
release a previous value before overwriting that slot.

The buffer field is then loaded for Lock(0,0,&data,0). All 80 bytes are copied
from the captured renderer's quad to the returned pointer, then the field is
loaded again for Unlock. Finally, both that field and the live runtime device
are reloaded for SetStreamSource(0,buffer,0,20). It performs no SetFVF call here;
[world drawing](WORLD_VM_DRAWING.md) supplies the later geometry-state protocol.

The global renderer can change without redirecting these operations to another
receiver. Buffer callbacks can change the captured receiver's buffer field:
Lock, Unlock and stream binding can therefore observe distinct buffer pointers.
The upload data is read after Lock, whereas the global template was copied before
CreateVertexBuffer. Preserve these different observation times. None of the
four HRESULTs is checked. No null-output or failed-lock fallback is introduced.

## Release ownership

ReleaseSceneRendererWorldBuffer also captures the current renderer once. A null
buffer skips the call; otherwise it invokes that pointer's Release and clears
the captured receiver's slot afterward. It does not reload the global renderer
or release a second pointer that a callback placed in the same slot. The returned
reference count is ignored. No null-renderer guard is present.

A separate cleanup owner with reviewed extent and complete nonexact source at
`42F650..42F7FE` (see [runtime shutdown](RUNTIME_SHUTDOWN.md)) contains the same
release/clear protocol at `42F6A9..42F6C7`. This establishes actual outer cleanup
of the world buffer beyond the renderer destructor's VM-only body, without
claiming that the standalone helper is called there. The larger shutdown source
retains its leading instruction-scheduling frontier; its five-owner resource
cleanup and native product closure remain future work.

## Compiler and source verification

The first pointer-local quad spelling emitted 381 bytes, with short ESI-relative
member accesses. Natural direct renderer-member references recovered the native
fixed receiver offsets and 486 bytes. Explicitly retaining the observed initial
device capture before UV publication recovered the final byte and native call
scheduling. The final cold comparisons cover both entire owners and every field;
no equal-size, shifted-tail or masked result is credited. Unrelated accepted
recipes were not rebuilt: their production inputs did not change.

`scripts/repo-python scripts/test-world-vm-drawing.py` now links the actual
initializer/release source alongside the maintained world state/drawing owners.
Real VC9 i386 CRT runs the existing examples plus bounded buffer cases. Explicit
D3D/buffer fixtures verify every creation/lock/stream argument, both vertex formats,
the untouched template word, the exact 80-byte upload with guard words, no release
of an overwritten old buffer and actual world drawing consuming the new buffer.

The callback case replaces the global renderer and device, mutates quad data
before upload and replaces the buffer field before Unlock/stream submission.
Global template data retain their earlier values. E_FAIL methods still supply
valid outputs to verify the native unchecked sequence; this is not failed-output
safety acceptance. Release cases cover null suppression, a changed global renderer
and a replaced original slot, confirming the final clear belongs to the captured
receiver. These are owned-source/device-fixture semantics, not original-game or
GPU/D3DX runtime equivalence.

The shared current family is `build/match-linked/SceneRendererWorldBuffer/`.
Read-only boundary/caller review, native CFG/fields, initial and final complete
owner summaries and driver logs are under `.analysis/renderer-quad-buffer/`.
Diagnostic address-anchor PEs are never executed. The native product remains a
skeleton; broader shutdown, production linking and runtime closure remain open.
