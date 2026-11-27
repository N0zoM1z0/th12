# Rendering dependency register — R03 entry checkpoint

R02 A/B/C's source gates pass. R03 starts from the existing rendering sources and
actual native consumers, preserving independent exact producers. This bounded
register does not close R03, transitive device recovery, native-product build or
runtime equivalence. Names remain source views; origin classifications are not
changed by a plausible rendering role.

## Lower state and submission

| Native owner | Bytes | Maintained source | Existing canonical result |
| --- | ---: | --- | --- |
| `00459CF0` ApplyAnimationVmDrawState | 344 | AnimationDrawState.cpp | Exact |
| `0045A380` ResetRenderBatchBuffers | 56 | RenderBatchReset.cpp | Frontier |
| `0045A3C0` FlushRenderBatch | 213 | RenderBatch.cpp | Exact |
| `0045A4A0` AppendRenderQuad | 142 | AnimationDrawState.cpp | Exact |

Fresh target-attested read-only review covers the complete reset, flush and
append owners, references and neighboring extents. No external interior entry
is present. Reset has no callees; its sole linked field is the global renderer
pointer. Its three actual callers are `00450080`, `004503F0` and `00450600`.

The reset's cold complete comparison remains 56/56 with 23 differing bytes after
binding the global field. Native keeps zero in EDX and reuses ECX for two buffer
bases; the candidate reuses ECX for zero. One natural three-pair chained-
assignment experiment produced identical complete candidate bytes and was
reverted. No source/profile change or exact credit remains. Revisit the actual
frame callers after their provider graph is sourced; do not force registers or
invent a return contract from incidental EAX contents.

## Renderer construction and registration

The existing complete renderer projection is 88ED54 bytes. Constructor
`0045DFA0..0045EA13` is independently exact, as are its 28 registered draw
callbacks. Destructor `0045EA40/229` remains an independent frontier. Existing
construction and callback drivers still contain some owned callback/drawing
fixtures; retain those narrow observations and add actual integration as needed.
The [R03 A2 driver](RENDERER_EXECUTION.md) now supplies this actual integration
with 56 owned providers and both locking modes. Its complete alternate
constructor/destructor contexts remain 2530/2676 and 227/229; the independent
accepted producers are preserved.

Read-only constructor traversal identifies these seven direct targets:

| Target | Role and ownership |
| --- | --- |
| `00402520` | Actual VM reset in SceneAnimationVm.cpp; exact context retained |
| `004027E0` | Actual VM constructor in SceneAnimationVm.cpp; exact context retained |
| `00462380` | Update-chain insertion in ChainRegistration.cpp; exact context retained |
| `00462420` | Draw-chain insertion in ChainRegistration.cpp; exact context retained |
| `0046C9EA` | VC9 operator-new library provider; fingerprint provenance is not exact credit |
| `0046CE49` | VC9 EH vector-construction iterator; same library caveat |
| `00477420` | VC9 memset provider; same library caveat |

The constructor additionally calls the D3D device indirectly and stores callback
addresses. The direct-target list does not replace the complete 126-field
constructor manifest or claim closure of its registered callback graph.

## Actual frame consumers expose missing maintained owners

These three reviewed entries call reset/flush, camera selection, chain execution,
worker stop and clock services. They currently have no maintained source owners:

| Entry | Complete bytes | Direct post-frame helper lead |
| --- | ---: | --- |
| `00450080` | 337 | `004501E0/525` |
| `004503F0` | 397 | `00450580/119` |
| `00450600` | 286 | `00450720/226` |

Their direct target union contains the three helper leads, the two chain
executors below, and already owned DisableRuntimeFog, ApplyCamera,
GetFrameClockSeconds, ResetRenderBatchBuffers, FlushRenderBatch and
StopRuntimeWorker. Sleep is a separate Win32 import; parsing an analyzer callee
list must not stop at its EXTERNAL line and silently omit later native targets.
All three frame callback extents have complete read-only review; no stub or
source mapping is added by this register.

At this entry checkpoint the header declared both executors while definitions
existed only in the borrowed `probes/chain-dispatch-context.cpp`. R03 A1 now adds
[target-reviewed maintained owners](CHAIN_EXECUTION.md): draw is cold exact at
284 bytes with all 24 fields; update remains a complete 312/352-byte frontier.
Actual callback/lock/removal examples pass and A1's source gate is closed.
The independent borrowed probe and accepted producer inputs remain unchanged.

| Chain executor | Complete native extent | Private table | Required lower service |
| --- | --- | --- | --- |
| Update | `004624C0..0046261F` / 352 | Nine entries at `004625FC` | Actual UnregisterChainElement; Win32 critical section 0 |
| Draw | `00462620..0046273B` / 284 | Six entries at `00462724` | Same |

Both use saved next-node pointers. Lock release/reacquisition surrounds the main
callback, while update auxiliary callbacks execute under the current chain lock.
Live runtime flag checks control each lock operation. Update supports restart,
pause and auxiliary outcomes in addition to the common retry/remove/stop cases;
draw does not acquire those update-only semantics. Native tables/alignment are
part of the complete owners, beyond the analyzer's executable body ranges.

## Transitive presentation and recovery obligations

The three post-frame helpers are not leaf wrappers. Their observed direct
providers include already owned ReleaseRuntimeSurfaces and GetFrameClockSeconds,
Win32 Sleep and the CRT float-conversion service. Their reviewed leads now have
the following roles; current source acceptance is recorded below:

| Entry | Bytes | Current assignment |
| --- | ---: | --- |
| `00431630` | 194 | Capture animation render-target surfaces, bind scripts 81/82 and capture the back buffer |
| `0044F370` | 135 | Release flagged animation render-target textures across 32 captured file slots |
| `0044F400` | 162 | Recreate flagged render-target textures from live presentation parameters |
| `00451200` | 801 | Install baseline device pipeline state and invalidate selected renderer caches |
| `00450810` | 156 | Shared post-frame lead |
| `0040DD50` | 381 | Conditional elapsed-time/record processing; requires two further record services |
| `0041CB70` | 257 | Clock/frame-count averaging and shared host-flag updates |

These are scope leads, not a claimed complete transitive closure or source
specification. Inspect their own callers/providers before writing bodies. The
CRT conversion entry `004931E0` is library provenance, not a missing authored
helper to replace with a fixture. Optional scene pointers still imply required
source paths; do not skip recovery merely because a synthetic test leaves them
null.

### R03 C prerequisites and the cross-package frame boundary

After B2's actual dispatcher-family integration, C1 starts with the two flagged
render-target texture owners, then surface capture and baseline pipeline state.
Their complete native bodies expose concrete existing projections: 20-byte
AnimationDocumentTextureView rows, 32 renderer file slots, runtime presentation
parameters and the R02 file BindScript owner. Release reloads the live slot/file/
texture table after the COM call before clearing; recreation instead keeps the
captured row for its bytes-per-pixel store and reloads the presentation format
after CreateTexture. Preserve these distinct mutation protocols.
The [first C1 batch](ANIMATION_RENDER_TARGETS.md) now supplies both actual texture
owners: cold exact 135/162 bytes, all 1/6 fields and passing real-CRT mutation
examples. Surface capture and baseline pipeline state remain open.
Baseline pipeline state is now [cold exact](RUNTIME_DEVICE_STATE.md) at 801
bytes with all 37 fields. Its 34 SDK calls and late renderer selection pass
real-CRT reentrant protocols. Surface capture remains open.
Surface capture now has a [complete 198/194 frontier](RUNTIME_SURFACE_CAPTURE.md)
and actual R02 binding/VM examples. The 48-provider resource/pipeline/capture/
release driver passes C1's scoped source gate. Continue with
[C2 Stage execution](STAGE_EXECUTION.md), including its newly identified genuine
six-word transition prerequisite before actual Stage drawing integration.

Full native review refines two earlier role hypotheses: 40DD50 and 41CB70 are
timing/record services, not device-recovery bodies. The former uses frame-clock
samples, elapsed-time arithmetic, conditional stored/computed records and
additional missing `0040D710/82` and `0040D770/56` providers. The latter has one
direct clock provider, interval/frame averages, shared host flags and runtime
frame-count input. Neither contains a device call. Existing storage names
PauseRecordTiming, StageDistortionGate and SecondaryDialogueSession are partial
aliases, not proof of the original nominal owner of these timing paths.

Assign the timing/record contracts and lower leads to R05/R07 before accepting
full-frame closure. R03 may reconstruct the now-independent resource/pipeline
services and Stage graph first. Reconcile complete presentation/frame owners in
R08 after those cross-package contracts exist. A null synthetic optional pointer
cannot discharge the native conditional record paths.

## Dependency order inside R03

1. **R03 A1:** promote the two target-reviewed chain executors into maintained
   source, using the actual remover and shared MainRuntime lock fields. Keep
   borrowed diagnostic producer inputs intact. Compile complete owners early,
   compare all code/table/alignment bytes and exercise callback control flow.
2. **R03 A2:** integrate renderer state/buffers, lifecycle, registered callbacks
   and actual R02 interpretation with real chain owners. Preserve existing exact
   contexts and distinguish SDK/device test inputs from owned-provider fixtures.
   The [scoped source gate now passes](RENDERER_EXECUTION.md); combined codegen
   and native product/runtime gates remain open.
3. **R03 B/C:** close drawing families, rendering resource/reset services and
   Stage acquisition/update/culling/layer ownership. Resolve the device and
   conditional scene recovery leads in the relevant resource groups.
   [B1](DRAWING_EXECUTION.md) now supplies cold exact strip codegen and actual
   strip/fan/dispatcher-primitive integration; B2 continues quad/projected/fogged/
   world execution before the scoped drawing gate can close.
4. **R03 D / R08:** prepare the three post-frame helpers and frame callbacks
   after their resource/Stage providers exist. Their conditional timing/record
   dependencies cross into R05/R07, so complete frame closure belongs to the
   R08 orchestration pass. Actual frame callers then supply genuine context for
   the reset frontier. Retain unresolved TU/type/flag questions for R09 without
   claiming whole-product or runtime closure.

This order avoids implementing top-level presentation against new service
stubs or tuning the same isolated reset expression repeatedly. Source presence,
complete native comparison, exact codegen and product/runtime gates stay separate.
