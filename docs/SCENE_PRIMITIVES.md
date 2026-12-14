# TH12 immediate scene primitives

Target: original Japanese TH12 1.00b, the pinned private `resources/th12.exe`.
The TH10 `AnmRectangle.cpp` and TH11 `AnimationImmediateDraw.cpp`, renderer
views and HUD rectangle source provide reference protocols. Each TH12 owner
was independently reviewed before reconstruction; the older games' stack
vertices, field offsets and state restoration are not transplanted.

| Address | Complete bytes | Source owner | Role |
| --- | --- | --- | --- |
| `45CE60` | 562 | `DrawScenePrimitive14` | Solid rotated rectangle |
| `45D0A0` | 566 | `DrawScenePrimitive18` | Two-color rotated rectangle |
| `45D2E0` | 148 | `DrawScenePrimitive19` | Expanded half-alpha rectangle, then original |
| `45D380` | 169 | `DrawScenePrimitive20` | Expanded half-alpha gradient, then original |
| `45D430` | 413 | `DrawScenePrimitive15` | Center/edge-color circle fan |
| `45D5D0` | 313 | `DrawScenePolyline` | Global-renderer colored line strip |
| `45D710` | 375 | `DrawScenePrimitive16` | Explicit-renderer closed circle outline |
| `45D890` | 30 | `ScenePrimitivePoint::SetPolar` | Polar XY pair |

The complete code, CFG, entry references, following padding, all decoded
linked operands and origin were reviewed with read-only local Ghidra and
independent Capstone decoding. No external interior entries or inline tables
occur. Fan includes a reachable six-byte LEA for loop alignment. Outline
includes its three skipped alignment bytes: Ghidra's disjoint 372-byte body
does not reduce the 375-byte owned extent. Following CC padding is excluded.
Original nominal types, names, authorship and production TUs remain unknown.

## Vertices, device state and buffer lifetime

Vertices are 20-byte XY/Z/RHW/color records, without UVs, written through
renderer `+8856B0`. The native capacity sentinel is the address of that pointer
member. A partial view preserves that physical field without asserting a
complete renderer allocation or inventing a buffer allocator. The draw-call
counter is `+AC`, separate from the VM-state application counter at `+A8`.

Every submitted primitive selects FVF `44` (XYZRHW/diffuse). If the current
global renderer's texture-stage mode at `+4B5647` is nonzero, ALPHAOP and COLOROP
become SELECTARG2, then the *current* global cache is cleared. The supplied
renderer's geometry byte at `+4B5642` independently selects diffuse for
ALPHAARG2/COLORARG2 and becomes one. Global and supplied renderers may differ.
Device and global accesses remain live across COM callbacks.

Rectangles and filled fans flush the global batch after writing their vertices
and disable Z writes. Their submission pointer is reloaded after the flush;
the source does not substitute the earlier vertex pointer. They do not restore
Z writes. Outlines and polylines neither flush nor change Z writes. Device
HRESULT failures do not become function errors; these owners return zero.
The six dispatcher service prototypes now express that actual zero-status
return, with matching public binding symbols and source-test fixtures.

## Geometry and bounds

At zero angle, solid rectangle corners are `(x+w/2,y+h/2)`,
`(x-w/2,y+h/2)`, `(x+w/2,y-h/2)`, `(x-w/2,y-h/2)`. Nonzero angle uses the
native corner formulas, with sine and cosine rounded to float before the
coordinate expressions. Both signs of zero take the identity path; NaN takes
the trigonometric path. Gradient colors alternate first/second/first/second
across those corners. The two-pass wrappers add one to the *full* width and
height, preserving RGB and replacing alpha with `alpha >> 1` on the first pass.
Each pass consumes four vertices and increments the draw-call counter.

A filled circle emits the center and `count+1` perimeter vertices, submits
`count` triangle-fan primitives and consumes `count+2` vertices. An outline
emits `count+1` perimeter vertices, submits `count` line-strip primitives and
consumes `count+1`. Step is a float-rounded division of TH12's stored double
representation of float-rounded two-pi; every emitted perimeter vertex is
followed by the existing exact `AddAngles` operation. Polar products round
after multiplication by radius, rather than rounding sine/cosine first.

Outline and polyline admission is the native strict comparison
`next + count + 1 < address_of_next`. Equality skips the entire draw, state
updates and counter. Polyline copies XY and per-point colors, fills Z=0/RHW=1,
submits `count-1` line-strip primitives and consumes `count` vertices. A zero
polyline count performs no point reads but still submits unsigned `FFFFFFFF`
when admitted. No new clamping, degenerate-count rejection or capacity test is
added to the other owners. Malformed counts/overflow remain outside the source
examples; no safety or valid-input domain is inferred from these routines.

Decompiler variable reuse initially obscured both line submission counts.
The actual stack loads at `45D6E6` and `45D862` read the original signed count;
they are not the exhausted loop counter or radius. Native argument/return
protocols are recorded in the function ledger.

## Verification

`scripts/repo-python scripts/test-scene-primitives.py` builds and runs an owned
VC9 i386 executable with the actual eight functions, actual angle normalization
and real CRT. Controlled D3D/flush services inspect geometry, color/alpha,
state order and caching, differing renderers, global replacement, submission
pointer reload, ignored HRESULTs, strict capacity boundaries and counters.
The actual dispatcher and world source examples retain their service fixtures
with corrected status signatures. These establish source behavior under the
explicit fixtures, not original-game runtime equivalence or original D3D
numerics/FP-environment behavior.

The complete actual primitive graph is present in the selected linked compiler
contexts. Shared `AngleMath.cpp` remains a normal support TU with its native
stack-float/RET8 binding. Superseded compiled snapshots were pruned for handoff;
source/recipe history is in Git. See [artifact retention](RE_ARTIFACTS.md). Analysis,
comparisons and field inventories stay private under
`.analysis/immediate-primitives/`. The address-anchor probe images are never run.

## Initial complete primitive comparisons

All eight current producers have cold PE/MAP/PDB identities and source/tool
receipts. Every candidate has one complete public primary-TU contribution and
an exhaustive decoded field inventory. No new primitive currently earns exact
credit.

| Owner | Candidate / native bytes | Candidate fields | Strict result |
| --- | --- | --- | --- |
| Solid rectangle | 520 / 562 | 14 | Complete-size rejection |
| Gradient rectangle | 526 / 566 | 14 | Complete-size rejection |
| Expanded solid | 148 / 148 | 2 | Ten byte differences after full replay |
| Expanded gradient | 170 / 169 | 2 | Complete-size rejection |
| Filled circle | 392 / 413 | 14 | Complete-size rejection |
| Polyline | 303 / 313 | 9 | Complete-size rejection |
| Circle outline | 368 / 375 | 11 | Complete-size rejection |
| Polar pair | 39 / 30 | 2 | Complete-size rejection |

The 148-byte wrapper differs at offsets 20/24/28/31/32/35/36/37/43/104:
its actual solid callee takes color through EAX, while native uses EDX.
This changes both alpha preparation and the second call's color move; the
zero-difference call-target replay does not erase register placement.
Rectangle and polar candidates still call CRT trigonometric services instead
of the native single FSINCOS pairs. Preserve those profile/TU/math-codegen
frontiers without inserting native instructions or inert operations.

The polar point 0045D890 is now exact as the shared inline-asm FSINCOS
primitive; the earlier `/fp:fast` C probe is superseded. See [the knowledge base](KNOWLEDGE_BASE.md#duplicate-body-owners-trace-hooks-and-standard-abi-leaves).

All fourteen existing affected owners were also rebuilt cold, including the
indirect header dependency of fog enable. Full replay retains exact world
drawing 1123/1123 with 21 fields, projected transform 338/338 with six fields,
fan 246/246 with ten fields and fog enable 54/54 with two fields. All four
have zero byte differences. Every candidate field inventory is complete.

Dispatcher changes from 1304 to 1396 bytes against native 1264 after the actual
primitive callees replace service anchors. Its eight-byte-aligned local frame
changes from `0x68` to `0x64`, versus native `0x24`; it retains 57 decoded fields.
The original primitive TU and register protocols remain concrete frontiers.
Other current extents remain billboard 926/976, Stage layer 724/728, strip
309/294, position 91/115, world state 624/648, adaptive wrappers 47/45 each and
billboard wrapper 39/33. Projected wrapper remains 48/48 with seven byte
differences at offsets 1/2/3/9/10/12/14. No nonexact owner receives partial
credit. Full reports for all 22 owners and the frozen candidate ownership/field
summary remain in the private analysis directory.

### Restore the outline angle local and fixed countdown

The native outline retains its incoming primitive count for capacity,
submission and final vertex cursor advancement. The drawing loop uses
a separately captured live angle, a rounded angular step and count+1
iterations, advancing the vertex cursor before updating the live angle
and decrementing the loop count. Preserve these natural locals and
the shared countdown tail instead of updating the incoming angle and
testing a signed for-loop counter after every vertex. The strict capacity
guard and live device and buffer accesses remain unchanged.

In the actual retained-provider scene drawing graph, the outline is
**378/375** bytes (prior 364), all eleven external field roles, and
field-offset deviation falls from 186 to 12. It restores the native
stacked renderer input and RET28. A separate wide-coordinate variant
produces 373 bytes but deviation 62; advancing after the angle call
gives 377 bytes and deviation 24. The selected version preserves the
actual native iteration order rather than selecting on size alone.
The native dispatcher benefits from the real ABI and now has
1264/1264 bytes, all 57 roles and external offset deviation 8.
No exact credit for either owner is assigned. Fresh cold verification
is required.

Five additional real CRT outline examples (counts 1, 2, 3, 7, 9)
check every emitted vertex against actual polar and angle helpers,
the original submission count, buffer cursor, draw counter, and
untouched following guard vertex. All existing immediate primitive
fixture cases pass.

The selected draw-scene-animation-vm cold graph reproduces the
378-byte outline provider, all eleven linked roles, field-offset
deviation 12 and the native stacked renderer/RET28 boundary. The
separate outline primary recipe was not rebuilt. The dispatcher
reproduces 1264/1264 but fails the exhaustive linked-field check;
strip and fan remain exact in that graph.
