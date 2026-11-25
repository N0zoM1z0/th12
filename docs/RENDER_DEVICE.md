# Camera, device setup and batch submission

These owners borrow natural TH11 C++ algorithms, recover TH12's changed batch
layout/state cache, and use small explicit producer contexts. The native target
remains Japanese TH12 1.00b. Original authorship, original class names and
production TU grouping remain indeterminate.

| TH12 entry | Complete extent | Source owner |
| --- | ---: | --- |
| `0x00430300` | 54 | `DisableRuntimeFog` |
| `0x00430910` | 344 | `ApplyCamera` |
| `0x00431700` | 80 | `ReleaseRuntimeSurfaces` |
| `0x004317D0` | 31 | `CameraTangent` |
| `0x00451DC0` | 157 | `PrimeDeviceBackBuffers` |
| `0x00451E60` | 99 | `ResetMainViewport` |
| `0x0045A3C0` | 213 | `FlushRenderBatch` |

Complete native bodies, calls, references and neighbors were reviewed through
the mapped-text-attested read-only frontend. None has an external interior
entry. Canonical acceptance requires the entire primary PDB contribution and
all decoded linked fields; no sliced extent or masked match receives credit.

## TH12 batch changes

`g_RenderBatch` is the pointer cell at `004CE8CC`. The partial object view keeps
draw-call count at +AC and camera offsets at +B0/+B4. TH12's queue count is
+4B56A0, vertices +4B56A4, next vertex +8356A4 and batch start +8356A8. A vertex
is 28 bytes (position/RHW, color and UV); the declared array has 20000h entries.
These fields differ from the inspected TH11 +435620/+7B5624 family. Unknown
storage before/between reviewed fields remains explicit.

The 213-byte native flush also differs behaviorally from TH11. When the queue
is nonempty it checks byte +4B5647 **through the global batch pointer**. Unless
that byte is 1, it sets alpha and color stage operations to MODULATE and then
stores 1 through that global pointer. It next selects DIFFUSE as alpha/color
argument 2, sets FVF 144h and submits twice the queue count as triangle-list
primitives through DrawPrimitiveUP. It increments draw calls, advances the batch
start to next vertex and clears the queue count.

The source preserves the distinction between the parameter receiver and the
global pointer used for this cache. Replacing all global references with the
receiver would change alias behavior. The entire 213-byte owner and all eight
absolute global/device fields replay with zero differences. The native ESI
receiver arises from ordinary C++ and the camera/batch caller graph.

## Camera and math bindings

The camera view places its view/projection matrices at +4C/+8C, viewport at +CC
and offsets at +E8/+EC. It flushes an existing batch, computes viewport center
and aspect, and uses half-height divided by tan(0.15707963705062866f) as eye Z.
Its look-at uses the center as target and up vector (0,-1,0). Projection uses
0.3141592741012573f, aspect, near 1 and far 10000. It installs both matrices on
the runtime D3D device and publishes camera offsets to an existing batch.

The actual thunks `0046C6DA` and `0046C6E0` were joined through FF25 IAT slots
`004982DC` and `004982D8` to d3dx9_40's D3DXMatrixLookAtLH and
D3DXMatrixPerspectiveFovLH. Every floating constant was checked directly in
TH12, including the unsigned-DWORD conversion's 2^32 value.

The tangent wrapper at `004317D0` is identified by the call from the camera,
resolving the otherwise ambiguous 31-byte unary-math leads. It rounds the double
tangent through a float local and returns ST0 with RET4. The called runtime
entry at `004936B0` reaches a fallback with FPTAN at `0049371D` and `00493756`.
The pinned VC9 CRT's `_tan_.obj` also supplies a matching complete dispatcher
template outside its declared relocations; that diagnostic corroborates the
binding but grants no CRT exact credit. Only the cold primary-source 31-byte
wrapper is counted. Its ordinary float parameter needs no artificial register
formal.

Camera and stage tween code now share `CameraVector.hpp`. Both stage producer
contexts were cold-built after that header extraction; all nine affected
canonical stage owners still replay exactly. The two existing stage compiler
frontiers retain their separate nonexact status.

## Runtime device owners

The shared runtime remains at `004CE8E8`, with D3D device +8. Fog disable tests
flag +990, flushes the global batch, clears the flag and calls SetRenderState
with FOGENABLE/FALSE; an already clear flag returns zero.

The surface-release owner checks, releases and clears surfaces at +1AC/+1B0/
+1B4, then retains the final primary-surface zero store. Only those observed
fields are exposed in the partial surface view. Surface creation and animation
script setup remain independent owners.

Viewport reset flushes an existing batch, sets the runtime viewport at +DC to
(0,0,640,480) with MinZ 0 and MaxZ 1, installs it, then primes the back buffers.
Priming performs two clear/present sequences. A failed Present calls Reset with
the presentation parameters at runtime +F4. The source retains the target's
return-value handling and exact ordering.

## Evidence and remaining work

The small camera, fog, surface and viewport probes supply dynamic inputs and
ordinary cross-TU calls. They avoid importing unrelated device initialization,
animation VM or frame-loop implementations. No assembly, fake ABI parameter,
instruction byte payload or new comparison rule was introduced.

Private evidence is under `.analysis/render-device/`: native owner reviews,
floating data and D3DX import checks, tangent binding evidence, cold logs and
canonical reports. Artifacts are under `build/match-linked/Camera`, `CameraMath`,
`RenderBatch`, `RuntimeFog`, `RuntimeSurfaces`, `DeviceBackBuffers` and
`MainViewport`. Receipts bind all source/header/tool/producer inputs and complete
PE/MAP/PDB identity. These diagnostic graphs do not close rendering execution,
full device initialization, original data ownership or the runnable native game.
