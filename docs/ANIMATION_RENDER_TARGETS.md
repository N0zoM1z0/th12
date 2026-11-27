# Animation render-target lifetime — R03 C1 first batch

Two complete native owners now have maintained natural C++ and cold exact
comparisons. They use existing document/texture/slot and MainRuntime projections;
no shared type or independent accepted producer is changed.

| Owner | Native extent | Bytes | Linked fields | Complete result |
| --- | --- | ---: | ---: | --- |
| ReleaseAnimationRenderTargets | 0044F370..0044F3F6 | 135 | 1 | Cold exact, zero differences |
| RecreateAnimationRenderTargets | 0044F400..0044F4A1 | 162 | 6 | Cold exact, zero differences |

Existing target-bound boundary review covers every instruction and confirms no
external interior entries or inline data. Canonical-byte inspection retains the
complete extents, loop alignment, all global/addend operands and indirect SDK
calls. These ordinary no-argument declarations preserve native RET; callers do
not consume a status. Incidental EAX contents do not establish an original return
type. Names, nominal owner, original authorship and production TU remain unknown;
origin stays indeterminate.

## Captured slots and live rows

Both owners capture the renderer's 32-slot file table once. Changing the global
renderer during a COM call does not redirect later iterations. Null file slots
and signed nonpositive texture counts skip processing. A row is 20 bytes and
flags bit one selects a render target; other texture flags remain intact.

Release additionally requires a nonnull texture. It calls that texture's Release,
then reloads the captured slot's current file and current texture table before
clearing that indexed texture pointer. A callback can replace the file or table:
the newly selected row is cleared while the former row still holds its released
pointer. This is the observed order, not a repaired lifetime policy. Texture
count is live for the next iteration. Reference-count results are ignored.

Recreation captures the selected row after its flag gate, ORs flag one and calls
the live device's CreateTexture. Inputs are the live presentation width/height,
one level, RENDERTARGET usage, presentation format, DEFAULT pool, that row's
texture output cell and no shared handle. It does not release an old texture
before overwriting it, and it does not add a null-output/failure fallback.

After CreateTexture it reloads the presentation format: X8R8G8B8 selects four
bytes per pixel; every other format selects two. This write belongs to the
captured row even if the callback replaced the file's texture table. Later rows
use the current table/count and presentation parameters. The HRESULT is ignored.
These semantics differ from release's post-call slot/table reload.

## Natural lowering and complete acceptance

The initial complete candidates were 130/135 and 176/162, with all 1/6 candidate
fields decoded. The initial strict attempt correctly refused an as-yet unmapped
source owner; it was not accepted as a size or byte comparison. Registering the
reviewed source precedes final acceptance.

The final source advances the slot pointer before decrementing the remaining
counter, matching native iteration order. Its predicates use direct indexed
members; recreation captures its row only after the flag gate. This retains the
native distinction between flag testing, row capture and post-call writes.
VC9 naturally emits the original shared loop instructions and register allocation.
No register declaration, artificial argument, volatile access, padding, copied
instruction or manufactured return is introduced.

Both selected owners now pass complete primary-source PE/MAP/PDB ownership,
current cold producer provenance and exhaustive native-field replay. Their
seven total linked fields bind the actual renderer cell and MainRuntime device/
presentation addends. Every code byte and fixed local destination is compared.
Only the complete zero-difference results enter matches.csv.

## Source protocols and next dependency

The real-CRT VC9 i386 driver contains both actual owners and synthetic SDK/COM
inputs. Examples cover first/last slots, marked/unmarked/null textures, repeated
release suppression, signed nonpositive counts, changing file/table/count after
Release, captured table versus replaced global renderer, old-texture overwrite,
both pixel sizes, changing dimensions/format/table during CreateTexture and
post-call writes to the captured row. E_FAIL creation methods still supply valid
outputs, verifying native ignored-HRESULT flow rather than failed-output safety.
No owned lifetime provider is replaced and no diagnostic anchor image is run.

```bash
scripts/repo-python scripts/build-match-unit.py --unit release-animation-render-targets --unit recreate-animation-render-targets
scripts/repo-python scripts/compare-linked-function.py --unit release-animation-render-targets
scripts/repo-python scripts/compare-linked-function.py --unit recreate-animation-render-targets
scripts/repo-python scripts/test-animation-render-targets.py
```

Generated families remain disposable. Next source the actual surface-capture
owner 431630/194 and baseline pipeline owner 451200/801, then integrate Stage
resources/update/drawing with the actual R02/R03 providers. These two exact
owners alone do not close C1, device reset, native-product or runtime gates.
