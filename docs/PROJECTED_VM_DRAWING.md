# Billboard geometry and projected transform preparation

Two complete TH12 owners now have source using reviewed TH11 renderer structure
and independent 1.00b code/field/CFG evidence. Their original C++ names,
authorship, nominal classes and production TU remain indeterminate.

| Owner | Complete native span | Native inputs |
| --- | --- | --- |
| Billboard quad | `45B210..45B5DF`, 976 bytes | EAX VM; EAX status; RET |
| Projected transform preparation | `45B930..45BA81`, 338 bytes | EBX VM; stack renderer; EAX zero; RET4 |

Both spans contain code only, with complete reachable CFGs and no external
interior entries. The native field manifests retain twenty and six fields.
Addresses, field offsets and masks below are hexadecimal unless stated as
decimal byte sizes or geometric values.

## Billboard dataflow

The billboard captures Z rotation before calling projection services. Its
world matrix has identity axes and offset + position + extra-offset translation.
It projects the origin with the active camera, checks depth, then reloads the
active camera and projects that camera's right vector at `30`. A projection
service can therefore change the second camera while the world translation
and rotation angle remain captured. VM dimensions, scales and anchoring flags
are read after the second projection.

Depth rejection is ordered `z < 0 || z > 1`. Equality at either edge continues,
and unordered depth continues as well. The native `TEST AH,05` / JNP truth table
accepts greater/equal/unordered at each complementary comparison and rejects
less. NaN therefore reaches both projections and propagates into corner data.
The reference source's positive ordered depth test would reject NaN and cannot
be transplanted. A private finite status-mask review backs this distinction.

The full three-component projected right-minus-center distance is squared,
rounded to float and passed to the existing exact `SecondaryScriptSquareRoot`
owner at `408860`. Half that float result is rounded before width/height
calculation. Width uses VM width, half scale and X scale; height uses half scale,
VM height and Y scale. Horizontal/vertical anchor selectors are bits 19..20 and
21..22 respectively, with centered, positive and negative extents. Selector
three has no initialization of the corresponding native corner locals; no
new fallback or invalid-selector contract is manufactured.

The captured angle rotates local corners around projected center X/Y. Only
global quad X/Y/Z are written; RHW, color and UV remain unchanged. Native has
two FSINCOS pairs using the captured angle, including an early pair whose
results are overwritten. Source uses ordinary CRT sine/cosine after projection;
paired codegen, the extra early pair and floating-environment effects remain
open. No inert trigonometric work is inserted to fill the native extent.

## Projected transform role and naming

The 338-byte TH12 function does not construct or project quad vertices. It
rebuilds saved matrix `33C` from base `2FC` when dirty flags `0C` are set and
override `8000` is clear: scale, clear flag `08`, rotate X/Y/Z, clear `04`.
It copies the saved matrix, adds composed X/Y translation to its existing
`_41/_42`, replaces Z translation with offset + position + extra offset, and
writes the renderer matrix at `4B5140`. No projection API or quad write occurs.

The bootstrap interface `BuildProjectedAnimationVmQuad` has been renamed to
`PrepareProjectedAnimationVmTransform` in the actual wrapper, header, test
service and native binding manifests. This distinguishes TH12's role from the
larger TH11 helper, which also emitted projected corners. No alias to an empty
quad-building owner is retained. The `ADD EDI,4B5140` at `45BA48` is a fixed
receiver field offset, not an image pointer; it stays byte-compared and is not
normalized as a relocation.

The selected drawing graph now contains the actual billboard and transform
owners. The shared exact square-root source is built as a normal support TU,
preserving its stack-float/RET4 interface. All existing contexts depending on
the renamed header/wrapper are explicitly replayed, including the exact world
and fan owners. Superseded compiled snapshots were pruned for handoff;
source/recipe history is in Git. See [artifact retention](RE_ARTIFACTS.md).

## Verification and remaining drawing work

`scripts/repo-python scripts/test-projected-vm-drawing.py` builds an owned
VC9 i386 executable with real CRT, actual geometry, transform preparation,
wrappers and shared square root. D3DX markers and submission are explicit test
services. Examples cover nine anchor pairs, rotation, three-dimensional right
distance, both depth edges, outside depth, NaN continuation, camera replacement,
captured angle/translation versus late dimension/flag reads, untouched vertex
attributes, matrix rebuilding/override, retained X/Y matrix translation,
replaced Z, absent quad writes and wrapper failure/status/RHW behavior.
The renamed world driver also passes. These checks do not establish original
D3DX numerics, invalid-anchor behavior or original-game runtime equivalence.

Fogged billboard/projected owners at `45B610` and `45BAC0` now have maintained
sources; see [fogged VM drawing](FOGGED_VM_DRAWING.md). The billboard path
truncates fog-channel inputs through `__ftol2_sse`. Both paths bracket every
FISTP color conversion with FNSTCW, temporary RC=chop (OR `0C00`), FLDCW and
restoration. The earlier current-mode interpretation was incorrect because it
omitted the surrounding control-word operations. Direct byte casts reproduce
that truncating conversion protocol. Renderer local world vertices at `4B5650`
and world matrix `4B5140` supply the projected path's actual transform inputs.

## Cold comparison results

This table records the first projected-geometry integration. The subsequent
[actual primitive graph](SCENE_PRIMITIVES.md) retains the exact transform,
world and fan owners; dispatcher is now 1396/1264 with a `0x64` aligned local
frame. All other extents below remain current.

Every affected producer was rebuilt cold after the rename and actual geometry
integration. Full public primary-TU PE/MAP/PDB ownership, current source/tool
receipts and exhaustive candidate field inventories were checked for all
thirteen owners.

| Owner | Candidate / native bytes | Strict result |
| --- | --- | --- |
| Billboard quad | 926 / 976 | Size rejection; 23 candidate fields versus 20 native |
| Projected transform | 338 / 338 | Exact, zero differences, all six D3DX call fields |
| Existing world drawing | 1123 / 1123 | Exact retained, zero differences, all 21 fields |
| Existing fan | 246 / 246 | Exact retained, zero differences, all ten fields |
| Stage layer | 724 / 728 | Size rejection, 29 candidate fields |
| Strip | 309 / 294 | Size rejection, 11 candidate fields |
| Dispatcher | 1304 / 1264 | Size rejection, 57 candidate fields |
| Position composition | 91 / 115 | Size rejection, no linked fields |
| World state | 624 / 648 | Size rejection, 22 candidate fields |
| Adaptive wrappers | 47 / 45 each | Size rejection, six fields each |
| Billboard wrapper | 39 / 33 | Size rejection, two fields |
| Projected wrapper | 48 / 48 | Full replay has seven byte differences, six fields |

The exact transform comparison includes the unchanged fixed `4B5140` receiver
offset; no address binding masks it. The projected wrapper now has native size
but uses ESI/EDI for VM/renderer and BL for submission flags, rather than native
EAX/ESI and a stack byte. The differences are offsets 1, 2, 3, 9, 10, 12 and 14.
Its status remains nonexact. Billboard's ordinary sine/cosine calls and layout
remain frontiers; no padding or unused trigonometric work grants byte credit.
