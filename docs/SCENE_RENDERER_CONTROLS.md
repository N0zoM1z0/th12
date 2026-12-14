# Independent renderer and animation-scale controls

Three previously unlisted complete straight-line owners have adjacent INT3
boundaries and ordinary C++ implementations. The renderer global is the
existing live `g_RenderBatch` at 004CE8CC. The byte at +4B5644 is the same
stage layer flag projected by StageLayerRenderFlagView. The adjacent tint
control stores enable=1 before the caller's complete packed color into
+88ED4C; the independent animation scale setter writes 004B2ED0.

| Native entry | Operation | Complete candidate/native | Relocations |
| --- | --- | --- | --- |
| 00406420 | Enable scene layer flag | 13/13 exact | 1 |
| 00406590 | Enable renderer tint and assign color | 22/22 exact | 1 |
| 004066A0 | Set shared animation time scale | 13/13 exact | 1 |

Cold pinned VC9 normal COFF compares every byte and the three real global
relocations. The tint color arrives in ECX and the scale is a stacked float
with RET4. Mapped executable relative call/jump and whole-image absolute reference
scans found no entry or interior references. Original nominal declarations,
standalone callers and provenance remain unverified; no speculative caller is added.

The VC9 CRT fixture checks the full renderer allocation for unintended
changes, repeated tint updates (including zero), and ordinary, negative,
negative-zero and quiet-NaN animation scale values. The test is source
behavior evidence rather than original-game runtime equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit enable-scene-layer-render-flag --unit enable-scene-renderer-tint --unit set-shared-animation-time-scale
scripts/repo-python scripts/compare-coff-function.py --unit enable-scene-renderer-tint
scripts/repo-python scripts/test-scene-renderer-controls.py
```
