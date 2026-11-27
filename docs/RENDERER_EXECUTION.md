# Renderer execution integration — R03 A2 source gate

The real-CRT integration driver connects the maintained renderer constructor,
destructor, buffer reset/submission, chain registration/dispatch/removal, all 28
registered draw callbacks and the R02 VM execution graph. The A2 checkpoint
used 56 owned providers; [B2](DRAWING_EXECUTION.md) adds world-buffer and polyline
ownership for 58. These sources contain no test replacements for owned functions. The older narrow
construction/callback drivers remain useful for their independent observations.

This closes the scoped A2 source dependency gate. It does not close drawing
families, Stage/resource recovery, presentation callbacks, exact codegen for the
combined graph, the native product or original/reconstructed runtime comparison.

## Actual execution protocol

Both locking-disabled and locking-enabled examples initialize real Win32
critical sections 0 and 9. Placement construction registers two update and 28
draw elements through the actual insertion owners. The test checks sorted
priorities, links, contexts, flags and actual callback identities. Constructor
publication remains the caller's responsibility; its final shader call observes
all registrations and mode one while the global renderer is still null.

The actual buffer reset establishes both buffer base/end pairs and clears both
counts. Actual quad append and flush submit vertices in order 0,1,2,1,2,3,
advance the batch pointers and clear the submitted count. A separate declaration
header exposes this existing owner without changing the shared RenderBatch view.

Real file/sprite/script inputs create two live VMs and one terminal VM through
the outer factory and actual binding/interpretation/publication providers.
The actual update chain invokes secondary before primary, removes the opcode-2
VM and frees its pool slot, executes an integer assignment, advances time and
publishes the survivors in layers 0 and 31. The chain returns two processed
callbacks; the VM processing counter records three VMs.

The actual draw chain returns 28 callbacks. Real camera selection, fog clearing,
layer walking, mode-2 quad construction, draw-state selection and submission
produce two six-vertex triangle-list batches. Assertions check the five camera
applications, ten transform calls, final camera one, buffer cursor, vertex
corners and packed RGB/alpha. Both critical-section depths return to zero.

Destruction removes both live VMs through the real remover, invokes synthetic
release observers in primary/secondary order and releases generated buffers in
the pool, standalone VM and layer array. Raw storage inspection checks selected
post-destruction buffer cells. As in the native owner, destruction leaves the
global renderer and thirty registered chains intact. The test caller explicitly
unregisters those chains and frees the renderer allocation afterward.

## External input boundaries

Device methods are synthetic SDK inputs and deliberately return E_FAIL. The
owned sources retain the native ignored-HRESULT behavior while updating their
caches/cursors. Look-at and perspective SDK inputs validate the actual camera
parameters and return identity matrices. B2 now exercises the other SDK math
methods with controlled matrix/vector inputs; their initial A2 fail-fast
boundaries have been replaced by explicit protocol checks. Release observers
are input callbacks, not substitutes for owned
removal or destruction. The executable links the real VC9 i386 CRT and Win32
services; no address-anchor executable is run and no game files are loaded.

## Complete cold comparison

Two alternate diagnostic contexts retain the actual owned execution graph,
using the existing dynamic construction/camera probe. Their original independent
producers and acceptance rows are unchanged.

| Primary owner/context | Candidate/native bytes | Decoded candidate fields | Complete result |
| --- | --- | ---: | --- |
| Constructor, actual execution graph | 2530/2676 | 126 | Full-size rejection |
| Destructor, actual execution graph | 227/229 | 9 | Full-size rejection |
| Buffer reset, existing independent context | 56/56 | 1 | Strict replay; 23 differing bytes |

Each alternate owner is the complete primary-source PE/MAP/PDB contribution;
decoding covers all its bytes. Unequal sizes fail strict acceptance before field
replay. No matching prefix, support-owner substitution or size-only exact credit
is used. The existing independently exact 2676-byte constructor remains an
accepted context, not evidence that this combined producer is exact.

One concrete constructor difference is registration's private ABI: the native
calls pass element in ESI and priority in EBX with RET, whereas the actual-graph
candidate passes element in ESI and priority on the stack with RET4. Constructor
itself retains the stack receiver/EAX result/RET4 contract. The new graph thus
provides TU/private-ABI convergence evidence, not a reason to force registers
through artificial declarations. Destructor remains the same complete 227-byte
frontier size as its independent producer. Buffer reset's new declaration
include leaves its complete 23-byte mismatch unchanged.

```bash
scripts/repo-python scripts/test-renderer-execution-integration.py
scripts/repo-python scripts/build-match-unit.py --unit construct-scene-renderer-execution-context --unit destroy-scene-renderer-execution-context --unit reset-render-batch-buffers
scripts/repo-python scripts/compare-linked-function.py --unit construct-scene-renderer-execution-context
scripts/repo-python scripts/compare-linked-function.py --unit destroy-scene-renderer-execution-context
scripts/repo-python scripts/compare-linked-function.py --unit reset-render-batch-buffers
```

All three strict comparisons return nonzero. Generated families are disposable;
cold-build only selected units before replay after cleanup. Continue with R03 B's
drawing-family contracts and actual consumers, then Stage/resources/recovery in
R03 C. Keep full presentation/frame owners behind those provider obligations.
