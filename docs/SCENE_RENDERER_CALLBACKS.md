# Registered renderer draw callbacks

The complete 28 draw callbacks registered by `ConstructSceneRenderer` now have
maintained source in `SceneRendererDrawCallbacks.cpp`. All 859 owned bytes and
72 linked fields pass cold VC9 primary-TU PE/MAP/PDB comparison with zero
differences. Each callback has one logical context input in ECX and returns the
layer owner's result in EAX. Ordinary one-argument fastcall declarations retain
that interface; no unused register parameter is supplied.

These owners cover layers 0 through 25, then 30 and 31. Layers 26 through 29
are not registered by the renderer constructor. Their distinct constructor
address uses establish real independent entries, including 27 missing from the
initial analyzer inventory. Original names, nominal classes, authorship and
production TU partition remain indeterminate.

| Layer | Native entry | Complete bytes | Linked fields |
| --- | --- | ---: | ---: |
| 0 | `460C50` | 12 | 1 |
| 1–3 | `460C60..460C80`, stride 10 hex | 15 each | 1 each |
| 4 | `460C90` | 126 | 12 |
| 5–19 | `460D10..460DF0`, stride 10 hex | 15 each | 1 each |
| 20 | `460E40` | 46 | 4 |
| 21 | `460E70` | 138 | 13 |
| 22–25 | `460E30`, `460E20`, `460E10`, `460E00` | 15 each | 1 each |
| 30 | `460F00` | 74 | 7 |
| 31 | `460F50` | 133 | 13 |

Every instruction in each complete owner is reachable. Read-only mapped-target
review of `460C50..460FD4` found only the constructor's callback-entry references
inside the combined span. Independent per-owner CFG and neighboring-padding
review establishes no external interior entries or embedded tables. Following
CC bytes are excluded. The last owner ends at `460FD4`, extending beyond the
old handoff lead at `460FC9`: its final active-camera-index store, pop and return
are required parts of the comparison.

## Layer and state behavior

The 23 simple callbacks forward the original context as the renderer and their
constant layer index to the maintained `DrawSceneAnimationLayer` owner. The
remaining five preserve these distinct operations:

- Layer 4 selects ordinary runtime camera 2. After camera preparation and
  viewport submission it stores active index 2, then checks the live fog flag.
  Any nonzero flag causes a flush of the live global renderer, clearing the flag
  and a device FOGENABLE false call before drawing layer 4. A zero flag skips
  that extra flush and state call.
- Layer 20 zeros camera 2's offset pair at runtime `+51C/+520` and the current
  global renderer's `+B0/+B4` pair. It then draws layer 20 using the original
  context, which need not equal the global renderer. It performs no camera,
  viewport or device-state call and does not clear the context's offsets merely
  because it is the receiver.
- Layer 21 selects camera 1, flushes the live global renderer before disabling
  Z writes, then independently reloads/flushes the global renderer before setting
  ZFUNC to ALWAYS. It does not clear the fog flag. Layer 21 is drawn only after
  both state submissions.
- Layer 30 selects camera 1 and draws layer 30, without the layer-21 depth changes.
- Layer 31 selects camera 0, saves the layer-31 draw result, selects camera 1 and
  returns the saved result. The final viewport HRESULT does not replace that
  result.

Camera selection first publishes the selected active-camera pointer, calls the
actual `ApplyCamera`, reloads the active pointer for SetViewport, then stores the
index after the device call. ApplyCamera may flush the global batch and call
D3DX/device services; those services can replace the active camera, renderer or
device. Preserve all observed late reads. Selection is not an arbitrary-camera
save/restore operation: layer 31 finishes by selecting camera 1 even if the
incoming camera or a draw callback selected another camera.

Device HRESULTs are ignored by these callbacks. Locking and VM traversal are
supplied by the actual layer owner; these wrappers add no separate lock guard.

## Compiler context and acceptance

The first cold context already matched the 23 simple wrappers and layer 20.
Its reduced graph specialized FlushRenderBatch's receiver away and changed
ApplyCamera's private interface, producing 116/126, 122/138, 72/74 and 131/133
for layers 4, 21, 30 and 31. Those full-size rejections received no exact credit.

The final producer retains the actual renderer constructor/destructor, both
update callbacks, VM ownership/removal, chain insertion, layer traversal,
ApplyCamera and FlushRenderBatch sources. The existing independent
`RenderCameraProbe` supplies genuine dynamic camera and batch inputs, preserving
their ordinary service contracts under LTCG. CameraTangent retains the established
declaration binding used by the separately accepted camera recipe. No callback
ABI change, fixed-field waiver, byte patch or artificial padding is involved.
The final cold producer matches all 28 full owners, including every fixed
linked addend and lower-callee binding.

Current callback artifacts/receipt are in
`build/match-linked/SceneRendererDrawCallbacks/`. Native CFG/field/entry reviews,
initial and final producer summaries and source-driver logs are retained under
`.analysis/renderer-callbacks/`. The constructor, primary callback and destructor
recipes now include these actual drawing callback bodies and the same independent
camera/batch context; their complete affected comparisons are retained there too.
Exact individual owners do not close their entire callee graphs or the game.

## Source-semantic verification

`scripts/repo-python scripts/test-scene-renderer-callbacks.py` runs every callback
with the actual layer walker, camera preparation, CRT tangent and render-batch
submission. It uses real VC9 i386 CRT and Win32 critical section 9. Explicit
fixtures supply D3DX numerics, device methods and VM drawing. The callback context,
global renderer and replacement renderer occupy separate real allocations.

The bounded cases check all layer forwards, critical-depth balance, both fog
branches including a non-Boolean nonzero flag, and layer 20's distinct context
and global offsets. During layer 21, a device callback replaces the renderer
between ZWRITEENABLE and ZFUNC; each pending batch is submitted to the proper
receiver. During layer 31, a D3DX fixture replaces the active pointer before
viewport submission, then VM drawing replaces renderer and device before camera-1
restoration. The final active pointer/index, submission order and return value
are checked even though device methods return E_FAIL. These are owned-source
semantics, not original D3DX numerics, original-game runtime equivalence or
portability acceptance. Diagnostic address-anchor PEs are never executed.
