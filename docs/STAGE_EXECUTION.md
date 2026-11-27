# Stage execution — R03 C2 entry obligations

R03 C1 now supplies actual render-target lifetime, baseline device state and
surface capture with real file binding/VM execution. Stage source owners already
exist, but their focused drivers still replace some owned acquisition, VM,
transition, mesh or drawing providers. Preserve those narrow observations and
close the actual dependencies before accepting a Stage execution source gate.

## Correct the transition contract before integration

Native DrawStageSceneStorage calls 4529A0 at 40391D with **six** stack words:
`(3,30,0,0,0,11)`. Complete factory `4529A0..4529F4` owns 85 bytes and returns
with RET18h. It allocates 44h bytes, initializes the embedded timer's flag,
clears the complete object, sets object flag two and forwards the receiver plus
all six words to 452A60. Allocation failure returns null. This is native evidence
for a real sixth argument, not permission to add an unused ABI parameter.

The earlier maintained Stage header/caller and synthetic fixture used only five
words. C2 now corrects the source call, declaration, both drawing/object fixtures
and linked binding symbol coherently. The three intermediate words retain
neutral names pending initializer/callback type review. The earlier five-word
source examples did not validate the native transition contract.

The complete initializer `452A60..452EF3` owns 1172 bytes including its nine-cell
switch tail at 452ED0. It registers actual update/draw callbacks using the
existing chain services. Its sixth forwarded factory word feeds draw priority:
after tracking the initializer's pushes, `[esp+2C]` at 452E01 is that word and
is passed to AddToDrawChain at 452E12. Stage's observed value is eleven.
Review the other words and all callback owners before assigning their final
types/names or writing the initializer. Invalid modes do not gain a fabricated
safe fallback. Linear decoding of the private table is not executable CFG proof.

### Consumer correction checkpoint

Both Stage drawing/object real-CRT drivers pass after the six-word correction.
The transition fixture now checks the native priority eleven and all three zero
intermediate words. It remains an explicit owned-provider fixture, so these
focused examples do not close actual transition integration.

| Selected owner | Candidate/native bytes | Complete result |
| --- | --- | --- |
| Main Stage draw | 1134/1133 | Full-size rejection; all 80 candidate fields decoded |
| Overlay Stage draw | 854/854 | Cold exact retained; all 69 fields, zero differences |
| Draw callback | 7/7 | Normal COFF exact retained; its sole relocation |
| Overlay callback | 7/7 | Normal COFF exact retained; its sole relocation |

All four directly selected owners are cold-built with current input/tool/
producer provenance. The incomplete five-word main candidate had 1132 bytes;
adding the required argument does not by itself close exact codegen. No prefix,
shifted-field or size-only credit is granted and no comparison rule changes.
Actual transition providers and Stage callers are the next useful context.

```bash
scripts/repo-python scripts/build-match-unit.py --unit draw-stage-scene-storage --unit draw-stage-scene-overlay --unit stage-scene-draw-callback --unit stage-scene-overlay-callback
scripts/repo-python scripts/compare-linked-function.py --unit draw-stage-scene-storage
scripts/repo-python scripts/compare-linked-function.py --unit draw-stage-scene-overlay
scripts/repo-python scripts/compare-coff-function.py --unit stage-scene-draw-callback
scripts/repo-python scripts/compare-coff-function.py --unit stage-scene-overlay-callback
scripts/repo-python scripts/test-stage-drawing.py
scripts/repo-python scripts/test-stage-objects.py
```

## Transition provider source closure

The initializer's actual callback-address stores identify these reviewed owners.
All now have maintained source; exact and frontier results remain separate:

| Owner entry | Current complete ledger extent |
| --- | --- |
| 451ED0 | 93 bytes, actual update source, cold exact |
| 452350 | 132 bytes; source and cold exact viewport draw |
| 4523E0 | 130 bytes, actual update source, one-byte frontier |
| 452470 | 74 bytes; source and cold exact inset draw |
| 4524C0 | 123 bytes, actual update source, cold exact |
| 452540 | 64 bytes; source and cold exact fullscreen draw |
| 452580 | 74 bytes; source and cold exact second inset draw |
| 4525D0 | 172 bytes, actual update source, 174-byte frontier |
| 452680 | 81 bytes; source and cold exact alternate draw |
| 4526E0 | 265 bytes, actual update source, cold exact |
| 4527F0 | 361 bytes, actual update source, 345-byte frontier |
| 452960 | 27 bytes; source and cold exact release callback |
| 4529A0 | 85 bytes; actual six-word factory, cold exact |
| 452A60 | 1172 bytes including alignment/table; 1216-byte initializer frontier |

Direct calls from the reviewed callback bodies additionally expose the existing
reviewed 451F30/499 (called by 452350/452470/452540/452680) and cleanup 452F00/166
(called by 452960). Already owned providers include actual SetStageTimer,
AdvanceStageTimer, RandomNext32, FlushRenderBatch and UnregisterChainElement.
The CRT delete/new providers stay library bindings. The reviewed sixteen-owner
transition graph now has actual timer, RNG, chain, drawing and lifetime providers,
with all nine factory modes executed through real draw/update and cleanup in
both locking modes. Initializer and three update callbacks retain complete
native frontiers; the scoped source gate grants no extra exact credit.

The [bounded owner review and actual creation graph](SCENE_TRANSITIONS.md) retain
five previously missing callback boundaries and indeterminate origins. The
earlier register mistakenly called 451F30 untracked; its existing reviewed row is
preserved. Neighbor 452140/517 is not called by this sixteen-owner graph and its
separate role remains unclaimed. Actual Stage integration is next: existing
focused Stage fixtures do not establish it. Whole-product/runtime remain open.

## Dependency order

1. The scoped transition source gate now passes: six-word factory/initializer,
   actual callbacks, chains and rendering helpers have bounded execution
   examples. Integrate this actual creation path into Stage's transition branch;
   preserve its four full codegen frontiers without broad historical replay.
2. Integrate Stage script/object/mesh update with actual R02 interpretation,
   factory/binding and generated vertices, retaining the runtime camera alias.
3. Integrate actual culling, layer traversal, perspective/camera, fog/state and
   R03 drawing. Exercise the native transition branch as well as ordinary draw,
   overlay and retained-mesh paths; null fixtures cannot close those obligations.
4. Close acquisition/init/teardown against their actual resource and animation
   providers, preserving the reviewed source-cache, slot and destruction rules.

Keep complete native comparisons, exact codegen, the scoped source gate, native
product and original/reconstructed runtime separate. Conditional timing/record
providers still belong to R05/R07 before full frame closure in R08.
