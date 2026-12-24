# Sprite text adapter and width-aligned formatter before start

The actual start dependency path is4606B0/172, then460800/225. Reuse the
[actual GDI owners](TEXT_SURFACE_RENDERING.md) and their pixel/resource providers.
Both have complete source with separate native frontiers. Start40E060 is now
also supplied with its own complete native frontier.

## Exact comparison, 2026-12-24

The adapter `4606B0` (172 bytes) and the formatters `460760` (157) and `460800`
(225) are exact, as are both renderers below them. What closed the chain:

- **Parameter order.** `RenderSpriteText` is `(height, texture, sprite, x,
  foreground, shadow, solid, spacing, text, font)`: `text` and `font` are
  declared last, so LTCG puts them in EBX and EDI and leaves the seven stack
  values in native order. The outlined renderer is `(x, text, font, ...)`.
- The adapter tests `!solid` first.
- The formatter buffer is 132 bytes, not 128.
- All these units share one link graph with the real workspace creator, font
  resources, adapter and formatters.

The centered formatter `4608F0` is 213/213 bytes with 13 differing stack
offsets: the target keeps one more unused 4-byte slot below the buffer.

The older candidate measurements in the sections below are superseded.

## Adapter4606B0/172

[RenderSpriteText](../src/SpriteText.cpp) has ten real logical inputs. Native
height EAX, text EBX and font EDI accompany seven stack values: texture, sprite,
x, foreground, shadow, solid and spacing; void, RET28. No extra decompiler ECX/
EDX parameters are real. Source declarations do not invent parameters to force
this register placement.

If signed height<=0, use17. Otherwise heights1..8 return before reading sprite,
texture or text. Height9 and above continue; the lower GDI owner independently
clamps its height to17. Do not merge those distinct gates or turn height0 into
a skip.

Convert sprite left/top/right/bottom floats at+0C/+10/+14/+18 to signed LONG
separately, truncating toward zero through the actual VC9 __ftol2_sse boundary.
Pass that local RECT to real outlined44E660 when solid==0; **any** nonzero solid
(including negative) calls real44E8E0 instead. The solid owner does not consume
shadow or spacing. Texture is the actual IDirect3DTexture9 input; no synthetic
owned font/GDI function is supplied.

Cold O2/Ob1/GL gives a complete170-byte primary PE/MAP/PDB contribution against
native172. Every one of six fields (four actual CRT conversion calls and both
GDI entries) is bound canonically. Complete unmasked comparison retains152
differing/missing positions including two absent native bytes. Native aligned
EBP frame versus candidate ESP frame and incoming text/font/x/color registers,
branch/argument scheduling and the lower outlined ABI remain frontiers. Strict
comparison rejects the full owner size; source presence is not exactness.

The same cold context independently retains complete outlined637/native631
(all24 fields versus25,611 differences) and solid403/native392 (18/19,388),
including their extra6/11 bytes. Neither support owner becomes exact through
this adapter. Actual pixel support stays normal COFF for its real stack-row ABI.

The full entry/returns/adjacent boundary, origin and three actual native sites
4607DA/4608BD/4609A1 were reviewed. No mapped exterior interior reference, raw
executable E8/E9 interior branch or raw unaligned interior pointer exists.
Original authorship remains indeterminate.

The expanded actual-provider real-CRT/GDI/D3D driver passes heights1/8 before
resource setup with untouched null inputs, then real positive/default draw
paths: height0 and negative become17; height9 reaches lower clamping; all four
fractional sprite edges truncate, including negative fractions toward zero;
and negative solid selects the real solid owner. Ten real upload paths now
pass with unchanged metadata/font and confined texture writes. These are source
examples, not original glyph/runtime equivalence or native class construction.

```bash
scripts/repo-python scripts/build-match-unit.py --unit render-sprite-text
scripts/repo-python scripts/compare-linked-function.py --unit render-sprite-text
scripts/repo-python scripts/test-text-surface-rendering.py
```

## Corrected alignment label

Earlier notes called460800 a centered formatter. Native instructions and the
adjacent4608F0 consumer distinguish them:

- 460800 computes unsigned `halfAdvance=((size-1)*byteLength)>>1`, then
  `int(sprite.width-halfAdvance)` before the sprite adapter. This is the
  **right-aligned** width-offset service used by40E060.
- 4608F0 separately computes truncating `int(sprite.width)/2` minus an unsigned
  quarter advance. That adjacent owner is a review control, not a new selected
  source package.

Keep unsigned multiplication/shift, direct float-to-integer ordering and raw
byte strlen. The font byte at VM+49C is unsigned; zero selects17. The formatter
captures size before vsprintf, loads sprite/solid state afterward, passes the
actual sprite texture and finally sets VM flags+47C mask1 even when adapter
height1..8 skips drawing. It does not sanitize the format into a literal string
or add a null-sprite fallback. Its five named stack inputs are foreground,
shadow, font choice, spacing and format, plus variadic values; receiver is ESI.
A decompiler132-byte buffer hypothesis alone does not prove original capacity;
the natural source/compiler frame below retains that distinction.

Completed adapter comparison/test families and private raw reviews are
rebuildable and removed after source/recipes/findings are retained. Their raw
formatter/start hypotheses are disposable after the findings below are saved. Start40E060 now also has source; next the reference-angle factory/consumer and full4154D0.


## Complete right-aligned owner460800/225

[SceneAnimationVmView::FormatRightAlignedText](../src/SceneAnimationVmText.cpp)
now supplies the full owner. Its real class receiver naturally retains native
ESI under GL; the five fixed stack inputs and variadic values use cdecl/RET.
The header adds only this member declaration, without changing VM storage,
constructors or historical owner bodies. Only the affected new context is cold
replayed, not unrelated cohorts sharing that header.

Capture unsigned VM byte+49C first, using default17 when zero. Call real
vsprintf with the supplied format/variadic values and a natural128-byte local
buffer. Keep the format as a format, including conversions. Only after formatting
and byte strlen, read the live sprite+3F4 and flags2+480 solid bit3. Unsigned
32-bit multiplication/SHR1 produces the half advance; compute width minus that
advance directly before the actual truncating __ftol2_sse boundary. Do not cast
width first, divide width by2 or introduce an intermediate float-rounded store.
The compiler retains the native DWORD2^32 correction field for unsigned x87
conversion, even though the preceding logical shift bounds its input.

Forward actual sprite->texture->texture, sprite rectangle, font, colors, spacing
and solid to the real adapter. After the entire adapter/GDI/upload call returns,
OR VM flags+47C with1, preserving other bits. That write still occurs when positive
height1..8 makes the adapter skip drawing. A valid sprite/texture is read before
that height gate; there is no new null fallback.

Selected cold O2/Ob1/GL yields a complete227-byte primary PE/MAP/PDB contribution
versus native225, all six exhaustive fields uniquely assigned and112 differing/
extra positions including two extra bytes. Every fixed local destination is
kept; no masks or size-only acceptance are used. Both source and native have the
8Ch frame, same buffer base/security-cookie layout and ESI receiver. Natural
char[128] reproduces that frame; this does not prove original source capacity
or turn Ghidra's132-byte inferred gap into a required array size.

The initial read-byte-then-default form also had227 bytes but167 differences.
A direct default17 followed by a positive-byte test restores the native prologue
and loop alignment, reducing that count to112. Adapter argument/register setup
and scheduling remain different; strict comparison rejects the full size and no
exact entry is added. Do not add padding, fake ABI parameters or rewrite the
source around copied target instructions to remove those two bytes.

Complete support replay in this receipt-bound caller context retains adapter
170/native172 (six fields,152 differences), outlined637/631 (24/25 fields,611)
and solid403/392 (18/19,329). All missing/extra bytes are counted. The solid
context improves some register bytes relative to its independent388-difference
producer, but neither context is exact. Full formatter entry/RET, adjacent
boundaries, indeterminate origin, actual40E228/423D37 sites and raw interior
scans were reviewed; no external interior candidate exists.

Seven formatter examples now run through actual VM construction, real CRT
vsprintf, actual adapter/GDI/pixels, Wine D3D9 COM and real D3DX9_40 under Xvfb.
Their complete scratch pixels and actual texture outputs equal independent
literal-x adapter calls: default17, size9, mixed string/integer/double conversions,
solid bit3, empty formatting and positive size4 skip. Checks prove right-aligned
rather than centered placement, post-upload flags1 and full preservation of the
other VM bytes. A valid %n writes the VM size field during real vsprintf; drawing
still uses the captured17, while the field becomes4. The CRT count setting is
restored afterward. Draw paths also require successful actual upload HRESULTs.

The existing ten direct GDI/adapter paths continue to pass. These synthetic
resource/input examples do not supply canonical font/ANM data, original glyph
pixels or whole-game equivalence. The full baseline driver passed, then only
new/changed owners and the changed test were recompiled/relinked for integration.
Completed comparison/test/review families are removed after findings are saved.

```bash
scripts/repo-python scripts/build-match-unit.py --unit format-right-aligned-sprite-text
scripts/repo-python scripts/compare-linked-function.py --unit format-right-aligned-sprite-text
scripts/repo-python scripts/test-text-surface-rendering.py
```

The strict comparison intentionally fails. Start40E060/1400 now consumes this
real owner; its name is passed as the actual format, not rewritten to %s. See
[Start contracts and full comparison](SESSION_DISTORTION.md).


## Positioned and centered formatters for Hint publication

The separate physical owners460760/157 and4608F0/213 are now supplied in
SceneAnimationVmHintText.cpp. The positioned variant reads the unsigned
height byte49C without imposing a default (the real adapter handles zero),
formats via the actual CRT vsprintf and passes the caller's x and font.
The native caller423DCC sets EDI font0 independently of five named stack
arguments (foreground, shadow, x, spacing, format). The source declaration
keeps both logical inputs, not a fabricated register ABI.

The centered formatter instead selects height17 when the byte is zero,
computes signed truncation of the sprite width before dividing by2, and
subtracts the unsigned quarter advance ((height-1)*byteLength)>>2.
Both use live sprite/solid fields after formatting, actual texture and
RenderSpriteText, and OR the live VM flag1 after the call. The actual
423E40 caller is the centered Hint branch. Both keep the input as a format
string, not a substituted literal.

Selected cold VC9 comparisons: positioned148/native157, all4 external
fields role-bound,121 shifted positional differences; centered223/native213,
all5 fields role-bound,107 shifted positional differences. Strict full
extent rejects both. The adapter private ABI and stack/argument scheduling
remain open. An independent adapter input probe did not change either
owner and was discarded. No exact acceptance or original runtime proof.
