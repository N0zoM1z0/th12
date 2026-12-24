# Actual GDI-to-texture prerequisites for start text

These complete owners consume the [pixel helpers](TEXT_SURFACE_PIXELS.md),
existing TextSurface/resources and real Win32/D3DX/COM interfaces. Their sole
native consumer is sprite adapter4606B0/172; right-aligned formatter460800/225 and
start40E060/1400 follow it. No fabricated text service closes those consumers.

| Native owner | Logical source | Private native inputs |
| --- | --- | --- |
| 44E660/631 | RenderOutlinedTextSurface | EAX font, ECX text, EDX x (source order font, x, text); destination/height/foreground/shadow/texture/spacing stack; RET24, void |
| 44E8E0/392 | RenderSolidTextSurface | EAX font; destination/x/height/color/text/texture stack; RET24, void |

The API declarations express the real logical values and let genuine callers
constrain private registers. Original nominal class/function declarations and
production TU partition remain unknown.

## Fonts, draw protocols and upload

Font0 selects large Gothic,1 large Mincho,2 small Gothic and every other integer
(including negative) small Mincho. Clamp height only to a signed minimum17.
Font selection is distinct from height. **Formatter argument3 is font choice,
not a Y coordinate**: native460800 passes it through adapter EDI into GDI EAX.
Actual text Y coordinates below are constants in the scratch bitmap.

Outlined rendering clears the entire imageBytes workspace, captures the live DC,
selects its font, inverts alpha over height*2+6 rows and sets transparent background.
Spacing0 measures byte strlen, draws shadow at `(x*2+2,4)`, `(x*2-2,4)`,
`(x*2+2,0)`, `(x*2-2,0)`, then foreground at `(x*2,2)` in that order.

Nonzero spacing instead visits ceil(byteLength/2) two-byte chunks, starting
at x*2-2. Each shadow uses x+4/x and Y4/0, foreground x+2/Y2, then advances x by
spacing*2. TextOutA always receives count2, including the terminating NUL byte
for an odd byte length. A three-byte local pair has a zero terminator. This is
raw byte-pair behavior, not Unicode parsing or one-byte character spacing.

Solid rendering first fills every two-byte workspace word with the packed low
RGB nibbles `((color>>20)&F)<<8 | ((color>>12)&F)<<4 | ((color>>4)&F)`, alpha zero.
The byte-count loop is signed and **remains16-bit even if a different surface
format is selected**. It selects the font, inverts alpha, sets transparent mode,
measures byte length and draws one TextOutA at `(x*2,0)` with the original color.
Do not replace the prefill with a format-dependent memset or D3D color macro.

Both paths restore the saved font, invert alpha again, fill transparent RGB,
then restore that same font a second time. Keep the captured DC for these calls.
Source-only font/upload helpers are not assigned invented native addresses.

Construct source RECT `(0,0,(destination.right-left)*2+22,height*2+2)`, limiting
right only to a signed maximum1024. Get actual texture surface level0, call
D3DXLoadSurfaceFromMemory with destination RECT, live workspace pixels/format/
pitch, null palettes, filter4 and color key0, then release a nonnull surface.
Native HRESULTs are ignored. The dead height argument slot becomes the surface
output; source uses a genuine local output without manufacturing a fallback
pointer. Exact stack-slot reuse remains a codegen obligation.

## Exact comparison, 2026-12-24

Both renderers are exact: outlined 631 bytes with 25 fields, solid 392 bytes
with 19 fields. Four source and link facts closed them.

- **The workspace is a static object.** `0044D570` is its constructor (clears
  the handle fields, sets the format to -1 and returns the object), `0044D5A0`
  and the exit stub `00497A60` forward to the release. Because the object's
  address escapes, pixel writes may alias its fields: the solid prefill
  re-reads `imageBytes` each iteration. Without the constructor in the link
  graph VC9 turns that loop into `rep stos`. `0044D570` is not yet in the
  function inventory.
- **The link graph holds the real consumers.** Each renderer unit links the
  creator, the font resources, the sprite adapter and the formatters, with a
  probe whose formatter calls pass the constant font and colours that real
  callers pass.
- **The upload rectangle has a constructor** (a `RECT` subclass). A brace
  initialiser loses two unused stack slots which both native frames reserve.
- **The outlined parameter order is `(x, text, font, ...)`.** The target passes
  font in EAX, text in ECX and x in EDX; the declaration order decides that
  assignment (see [the adapter](SPRITE_TEXT.md)). Positions are written as
  `x * 2 +- 2` with `x += spacing`; VC9 derives the preheader values itself.

The solid colour is built in three steps into an `int` and narrowed at each
store (`offset += 2, ++pixels`).

Full entries/returns, adjacent extents, sole actual adapter call sites46072F/
460750 and existing boundary/origin classifications were reviewed. No raw
executable E8/E9 interior branch exists. The two raw unaligned pointer values
are operand/opcode crossings: file4D206 starts inside MOV EAX,ESI at44DE05 and
the following CALL44DE50; file934F6 crosses the AND immediate at4940F0 and
CALL494140 in CRT __ctrandisp1. Neither establishes an interior code entry.
Original authorship remains indeterminate.

## Actual Win32 and SDK execution

The real-CRT driver runs under Xvfb in TH12's existing runtime prefix, serialized
at nice10/CPU0. It executes actual CreateTextSurface/InitializeTextResources,
pixel helpers, both rendering owners, Win32 GDI fonts/DCs, Wine D3D9 device/COM
texture/surface operations and the target-imported D3DX9_40 API. Its SDK boundary
only observes arguments then forwards to the real DLL, returning its HRESULT.
There is no owned provider, GDI or COM replacement. Synthetic Arial/Times font
names and format rows are test input, not canonical font/table data.

Seven paths pass with actual format26 and successful device/upload HRESULTs:
ordinary outlined text, two pair-spacing/font variants, empty pair text with
negative/default font, both solid font/color paths and a wide destination that
clamps source width1024. Checks include minimum height17, source/destination
RECTs, filter/palettes/format/pitch, real texture pixel changes confined to the
destination, nonempty versus empty output, saved font and metadata preservation,
transparent background mode, resource lifetime and final real surface teardown.
The full driver passed, then the changed font-selection owner alone was
recompiled/relinked into that same real-provider graph and all paths passed.

This is bounded Wine source execution. It does not establish original glyph
pixels, native game runtime equivalence, untested SDK failures, fallback-format
rendering, portability or whole product closure.

```bash
scripts/repo-python scripts/build-match-unit.py --unit render-outlined-text-surface --unit render-solid-text-surface
scripts/repo-python scripts/compare-linked-function.py --unit render-outlined-text-surface
scripts/repo-python scripts/compare-linked-function.py --unit render-solid-text-surface
scripts/repo-python scripts/test-text-surface-rendering.py
```

Completed comparison/test/normal
compile/review families, XDG caches and receipts are removed after recording
these findings. Adapter/formatter/start hypotheses are now disposable. The actual [adapter/formatter](SPRITE_TEXT.md) now have complete source with
independent native frontiers and real-provider examples. The complete
[Start consumer](SESSION_DISTORTION.md) now has source too; preserve
unsigned half-advance, float-to-integer ordering and the full variadic owner.
