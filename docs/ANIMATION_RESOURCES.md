# Animation resource and texture owners

This group reconstructs TH12's ANM version-7 resource path through natural
VC9 C++. The TH11 source supplies useful layouts and producer graphs, while
the file-texture implementation is adapted to TH12's own D3DX calls and error
branch. Canonical acceptance is recorded per owner in `config/matches.csv`;
source-present compiler frontiers remain separate.

| TH12 entry | Extent | Source owner |
| --- | ---: | --- |
| `0x0045F880` | 503 | `CreateAnimationFileTexture` |
| `0x0045FA80` | 287 | `CreateAnimationEmbeddedTexture` |
| `0x0045FBA0` | 67 | `CreateAnimationEmptyTexture` |
| `0x0045FBF0` | 69 | `CreateAnimationRenderTarget` |
| `0x0045FEE0` | 221 | `LoadAnimationChunkSource` |
| `0x0045FFC0` | 212 | `AdvanceAnimationDocument` |
| `0x004600A0` | 811 | `DecodeAnimationChunk` |
| `0x00460610` | 149 | `StoreAnimationSprite` |

The complete native bodies, callers, callees, incoming interior references and
neighbors were reviewed through the local read-only, full-text-attested Ghidra
frontend. None has an external interior entry. The decoder has two body ranges
with nine intervening alignment bytes, all included in the full 811-byte owner.
The resource family is not the animation instruction executor or a complete
renderer reconstruction.

## TH12 file-texture differences

The target first creates the external image from memory. When its actual
surface dimensions agree with the requested dimensions, ownership transfers to
the document's texture record and the temporary surface is released.

The resized-copy branch uses **D3DXCreateTexture**, with zero mip levels and
usage, the selected format and managed pool. This differs from the inspected
TH11 source's direct device CreateTexture call. Source-rectangle dimensions are
clipped against the original surface bounds, without introducing new clamps or
failure handling. The result of D3DXLoadSurfaceFromSurface is tested for exact
D3D_OK, rather than only a negative HRESULT. A nonzero result reports the
`D3DXLoadSurfaceFromSurface error\n` literal and the selected D3DFORMAT through
`TraceAnimationTexture` at `0x004622E0`, then continues through the original
conditional surface/texture releases. The create return in this resized path
remains unchecked, as in the native body.

These changes produce the complete 503-byte owner in the first cold producer
context. Its 15 decoded fields are individually bound in the canonical recipe,
including the extra literal/call, runtime members, format/stride tables, D3DX
thunks and transparent-pixel helper. The final comparison covers every byte;
matching size alone is not acceptance.

The source parameter list stays conventional. The native producer assigns the
texture to ESI, format to EAX, width to EDI and X offset to ECX, with height/Y
offset on the stack and RET8. No naked assembly, dummy argument or byte payload
is used to enforce those registers.

## Native layouts and decisions

- The 64-byte chunk header has version at +0, sprite/script counts at +4/+6,
  width/height/format at +A/+C/+E, name offset +10, X/Y offsets +14/+16,
  embedded-texture offset +1C, data flag +20 and next-chunk offset +24.
  Sprite/script offset records begin after the header at +40.
- A texture record is 20 bytes: COM texture, owned source bytes, source length,
  bytes per pixel and flags. A sprite record is 72 bytes and stores texture,
  rectangle, UV, logical dimensions and per-axis scale.
- The document fields include chunk data +108, sprite/script/texture
  arrays +118/+11C/+120, busy state +124 and accumulated texture bytes +12C.
  The later [lifecycle review](ANIMATION_LIFECYCLE.md) establishes the 138h
  allocation, extra owned pointer +134 and TH12 renderer slot table +4B50C0.
- Names beginning `@R` choose render-target creation; other `@` names choose an
  empty texture. External names use the file path, while `hasData` chooses the
  embedded texture path. The sprite loop queries D3D level-zero dimensions and
  the final script loop installs offsets from the chunk base.
- `StoreAnimationSprite` copies the full sprite record, computes UVs against
  texture dimensions and divides rectangle dimensions by the supplied scale.
  The source retains the native operation order and alias behavior.
- Document advancement scans the chain, decodes the currently busy chunk,
  accumulates sprite/script/texture indices, and either clears busy at the end
  or advances it to schedule the next chunk.

## Bindings and compiler evidence

The common runtime remains rooted at `0x004CE8E8`, with D3D device at +8.
The format-override flag is runtime +200 (`0x004CEAE8`). The six DWORD formats
at `0x004A2338` are `0,21,25,23,20,26`; the six strides at `0x004A235C` are
`4,4,2,2,3,2`. Under the override flag, A8R8G8B8/UNKNOWN select slot 5, and
R8G8B8 selects slot 3.

The literal at `0x004A325C` was compared to the source string including its LF
and NUL. The D3DX call thunks `0x0046C710`, `0x0046C6E6` and `0x0046C71C` were
joined through their FF25 IAT slots to the imported d3dx9_40 functions. The
transparent-pixel helper is `0x0045EE00`; its later independent source review
and compiler frontier are recorded in [ANIMATION_PIXELS.md](ANIMATION_PIXELS.md).

TH10's external/embedded/empty texture source was inspected as additional
context. Its API choices and return values differ, so neither its VC7.1 profile
nor its object layouts/addresses are used as TH12 evidence.

Private evidence lives in `.analysis/animation/review.txt`, the cold build logs,
`*.canonical.json`, and `.analysis/borrow-linked/animation-file-texture-assembly.txt`.
Each accepted linked unit binds the complete primary PDB contribution and
PE/MAP/PDB identity, all quoted source inputs and tool/producer hashes, and the
exhaustive linked-field inventory. Current artifact families are under
`build/match-linked/Animation*`. Producer probes are non-runnable and do not
close the native product or prove unrelated helper/data owners.
