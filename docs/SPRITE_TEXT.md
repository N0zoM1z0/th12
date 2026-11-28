# Sprite text adapter and width-aligned formatter before start

The next actual start dependency is4606B0/172, then460800/225. Reuse the
[actual GDI owners](TEXT_SURFACE_RENDERING.md) and their pixel/resource providers.
The full formatter remains the next selected owner at this checkpoint.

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

## Corrected alignment label for the next owner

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
review the natural source/compiler frame and full225-byte owner next.

Completed adapter comparison/test families and private raw reviews are
rebuildable and removed after source/recipes/findings are retained. Pending
formatter/start hypotheses support the same dependency package. Next complete
460800, then40E060, then the reference-angle factory/consumer and full4154D0.
