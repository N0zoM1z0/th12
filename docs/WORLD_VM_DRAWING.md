# World VM state, matrices and draw wrappers

TH11's renderer sources provide a structural reference for six further TH12
owners. Boundaries, call inputs, physical fields, x87 operations, D3D protocol
and origin were independently reviewed against the private Japanese 1.00b PE.
Original names, nominal classes, authorship and production TU remain unknown.
Addresses, field offsets and flag masks below are hexadecimal.

| Owner | Complete native extent | Native interface |
| --- | --- | --- |
| World state | `459A60..459CE7`, 648 bytes | EAX renderer, stack VM, RET4 |
| Adaptive wrapper | `45B1B0..45B1DC`, 45 bytes | EAX VM, stack renderer, RET4 |
| Adaptive unrounded wrapper | `45B1E0..45B20C`, 45 bytes | EAX VM, stack renderer, RET4 |
| Billboard wrapper | `45B5E0..45B600`, 33 bytes | ESI VM, stack renderer, RET4 |
| Projected wrapper | `45BA90..45BABF`, 48 bytes | EAX VM, ESI renderer, RET |
| World drawing | `45BCE0..45C142`, 1123 bytes | Stack renderer/VM, RET8 |

World state previously had a 617-byte analyzer code span. It also owns the
three-byte skipped LEA at `459CC9` and seven-entry absolute table at `459CCC`.
The complete owner ends at `459CE7`; eight following CC bytes precede the
separate draw-state owner at `459CF0`. All seven apparent foreign data
references originate in this table. Its 190 executable instructions and the
other five owners' full CFGs are reachable; no other exterior interior entries
were found. The native manifests retain 23/6/6/2/6/21 linked fields.

## World-state protocol

The existing renderer member declaration now has an actual body. Blend is
selected from VM flags bits 5..7. A cache difference flushes the receiver,
reloads the live VM flags and stores the new blend before applying this table.

| Mode | Source blend | Destination blend | Operation |
| --- | --- | --- | --- |
| 0 | SRCALPHA | INVSRCALPHA | ADD |
| 1 | SRCALPHA | ONE | ADD |
| 2 | SRCALPHA | ONE | REVSUBTRACT |
| 3 | ONE | ZERO | ADD |
| 4 | INVDESTCOLOR | INVSRCALPHA | ADD |
| 5 | DESTCOLOR | ZERO | ADD |
| 6 | INVSRCCOLOR | INVSRCALPHA | ADD |
| 7 | No state writes after caching | | |

Color uses the alternate packed word when flag `10000` is set. Enabled tint
scales each channel with unsigned multiply, shift right seven and saturation
at 255. Texture factor at renderer `4B5638` is captured before its cache-change
flush and then written to D3D. Point filtering comes from VM `flags2` bit 1;
the value is reloaded after flushing and applied to both MAG/MIN filters.
Applications at `A8` increment on every call. Cache equality suppresses the
corresponding flush and device writes.

TH12 mode 2 explicitly sets reverse subtraction. TH11's zero/inverse-source
blend rule and missing blend-operation update do not carry over. Alternate
color and filter bits also moved; ordinary 2D draw state remains its separate
reviewed owner.

## World matrices and texture cache

World drawing first checks active, visible and primary-alpha gates, then
flushes a nonempty receiver batch. With rebuild override `8000` clear and either
dirty bit `0C` set, it copies the base matrix at VM `2FC` into saved matrix
`33C`, scales `_11/_22`, clears flag `08`, applies nonzero X/Y/Z rotations in that
order through D3DX, and finally clears flag `04`. Each multiply aliases output and
left operand. Override retains the cached matrix and dirty bits.

The copied world matrix receives X/Y translation using flags bits 19..20 and
21..22. Mode zero uses offset + position + extra offset, modes one/two subtract
or add the absolute float-rounded half extent, and mode three retains the
copied matrix component. Z is first assigned offset + position. World state is
then applied; Z is reloaded with extra offset before `SetTransform(WORLD)`.
X/Y remain the earlier captured values when a state service mutates the VM.

Receiver texture at `4B563C` and cached sprite at `4B5648` are updated through
their native protocols. Texture matrix `37C` is copied when the sprite differs,
U offset is nonzero, or either UV scale at `50/54` differs from one. Native
checks offset U at `60` twice; V at `64` alone does not invalidate the cache.
The resulting `_31/_32` use UV corner zero plus U/V offsets, and `_11/_22`
receive the UV scales. TH12's added scale predicates and matrix scaling are
retained.

Geometry mode 2 binds receiver vertex buffer `4B564C`, stride 20 and FVF `102`,
sets ALPHAARG2/COLORARG2 to texture factor, and caches geometry 2. The texture-stage
operation cache at `4B5647` belongs to the live global renderer; its final write
reloads that global after D3D calls. Submission is a two-primitive triangle
strip starting at vertex zero. Successful drawing returns zero.

The buffer's actual initializer at 45EB30/487 and independent release helper
at 431910/37 now have cold exact source; see
[SCENE_RENDERER_WORLD_BUFFER.md](SCENE_RENDERER_WORLD_BUFFER.md). The initializer
uploads an 80-byte, four-vertex XYZ/UV quad spanning -128 to 128, using the same
20-byte stride and FVF 102. Its separate 24-byte global template is not the
uploaded format. The world driver now exercises the actual initializer and
release protocol, including drawing with the created buffer. Wider resource
shutdown and original-game runtime equivalence remain open.

## Wrappers and verification

Both adaptive wrappers always call the rotated quad builder and submit flags
zero, including at zero rotation. The TH11 zero-angle branch is absent.
Billboard creation failure returns `-1` without submission; success propagates
submission status. The projected wrapper calls transform preparation, submits flags
zero, restores all four global quad RHW fields to one and preserves submission
status. It does not introduce a new preparation-status branch.

`scripts/repo-python scripts/test-world-vm-drawing.py` builds an owned CRT-linked
VC9 i386 program using actual world state/drawing/wrappers, dispatch, fog and
2D draw state. Explicit batch, D3D, D3DX, lower geometry and submission fixtures
exercise all blend modes, tint saturation, cache suppression and capture/reload
ordering, dirty/override flags, rotation sequence, anchoring, deferred Z reads,
the V-only cache behavior, UV scales, receiver/global identity, fog/world
integration and wrapper status/RHW rules. D3DX marker matrices verify call and
alias protocols, not original D3DX numerical results. The test passed with
real Windows i386 CRT; original resources, original-game runtime equivalence
and complete rendering closure remain open. Actual billboard construction and
projected transform preparation are now described in
[projected VM drawing](PROJECTED_VM_DRAWING.md).

Current cold comparisons use complete public primary-TU PE/MAP/PDB ownership,
current pinned tool/source/producer receipts and exhaustive decoded fields.

| Owner | Candidate / native bytes | Strict result |
| --- | --- | --- |
| World state | 624 / 648 | Size rejection; 22 candidate fields versus 23 native |
| Adaptive wrapper | 47 / 45 | Size rejection; six candidate fields |
| Adaptive unrounded wrapper | 47 / 45 | Size rejection; six candidate fields |
| Billboard wrapper with actual geometry | 39 / 33 | Size rejection; two candidate fields |
| Projected wrapper with actual preparation | 48 / 48 | Seven byte differences after full replay; six candidate fields |
| World drawing | 1123 / 1123 | Exact, zero differences, all 21 linked fields |
| Existing strip | 309 / 294 | Size rejection; 11 candidate fields |
| Existing fan | 246 / 246 | Exact retained, zero differences, all ten fields |
| Dispatcher with actual primitive graph | 1396 / 1264 | Size rejection; 57 candidate fields |
| Position composition | 91 / 115 | Size rejection; no linked fields |
| Actual Stage layer | 724 / 728 | Size rejection; 29 candidate fields |

Every candidate field inventory is complete. World drawing acceptance includes
its actual maintained world-state callee binding and every D3DX import thunk;
the callee's own different codegen remains a separate frontier. The state
candidate omits native EBX preservation and merges one absolute device field.
Wrappers retain different genuine builder/submission register placement; the
projected candidate passes flags in BL instead of the native stack byte.
The newer geometry/preparation replay is detailed in
[projected VM drawing](PROJECTED_VM_DRAWING.md).
Actual primitive ownership retains dispatcher eight-byte alignment, but its locals
are `0x64` bytes versus native `0x24`. The prior dispatcher context was 1276
bytes with an unaligned `0x54` frame. Superseded compiled snapshots were pruned
for handoff; source/recipe history is in Git and current reports remain local.
See [artifact retention](RE_ARTIFACTS.md). No byte credit, cropped extent,
padding or artificial ABI input compensates for these differences.
