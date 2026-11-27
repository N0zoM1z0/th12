# Actual Stage resource acquisition and lifetime

R03 C2 extends the existing Stage execution driver through actual archive,
resource, animation-document and Stage lifetime providers. The maintained graph
contains 96 owned translation units and passes real-CRT execution in both lock
modes; no owned provider is replaced by a test function. The earlier focused
Stage lifecycle fixture remains an independent
protocol observation, not evidence for this larger integration.

## Inputs and actual services

The test creates its own STD and ANM data and an archive stream backed by a real
Win32 file. A synthetic virtual stream forwards Read/Seek to the actual
PbgLowLevelFileView owners. It supplies a prepared archive directory, not a
claim to execute the original archive-bootstrap path. Synthetic cipher rules
select actual GatherXorBlocks/ScatterXorBlocks; STD literal tokens select actual
DecompressArchiveData, while equal-size ANM input exercises the direct-copy
archive branch. Neither resource is a game file or copied target code.

Actual LoadResourceFile reads archive mode zero under critical section two,
uses actual directory lookup, stream I/O, cipher and decompression, and leaves
through the reconstructed runtime unlock. A missing directory entry returns
null without disk fallback. Both locking modes use the real Win32 sections and
the existing MainRuntime depth cells.

The ANM has version seven, one sprite, one script and a generated `@R` texture.
Actual AcquireAnimationDocument creates reserved slot three/four, starts busy
state one, and returns under the observed runtime 100h flag. Actual
UpdateAnimationDocumentSlots/AdvanceAnimationDocument then decode the chunk,
call the actual render-target texture owner, query dimensions and publish real
sprite/script tables. Device CreateTexture/GetLevelDesc/Release are explicit SDK
inputs. Other linked D3DX texture exports forward to Wine's d3dx9_40 alongside
the existing real math exports; they do not replace owned texture functions.

## Stage ownership checks

Actual creator/constructor/initializer/loader copy the source and fix the object
table relative to that mutable copy. The cached source retains its offset word
and all bytes. Variant selects the expected ANM slot; the full camera is copied
before the observed overrides. Initialization's camera source aliases runtime
camera two, so a second Stage copies its then-current complete state after the
first Stage's update/draw. The test compares each load against a fresh full
snapshot rather than expecting the first input's old matrix bytes. Actual
registration creates update/draw/overlay
nodes with priorities twelve/two/five and disabled callback bits. Executing both
chains at this point counts their callbacks without running Stage update/draw.

The cache branch calls the actual loader again with an absent filename. It
performs no archive read or shared filename rewrite, returns the existing ANM
slot and produces fresh working allocations/fixups. The test caller releases
the previous working allocations; the native loader does not own their reuse
cleanup. No resource or animation acquisition fixture supplies these results.

Actual activation enables all three nodes, binds the raw dynamic VM, assigns
its sequential primitive index and publishes the script cursor. The real ANM
program binds its decoded sprite, writes a marker and selects billboard mode.
Actual chain update advances that VM and Stage state. Actual chain draw traverses
the loaded object, writes its primitive offset, projects through Wine's SDK math
and submits the resulting quad through the existing renderer. The test never
zeros or constructs the raw object-VM allocation or assumes its preserved
offset/layer before the real Stage draw owner supplies an offset.

Actual Stage deletion unregisters all three nodes, frees cached/copied/raw-VM
storage, destroys embedded VMs and clears matching primary/secondary globals.
With resource flag zero it destroys/deletes/clears the reserved ANM slot and
releases its texture. With flag one it retains the document until the actual
slot-release owner is called. Missing STD input and an invalid ANM version run
the actual fatal/nonfatal log and partial-document cleanup paths, leaving no
Stage nodes, published primary or reserved document behind.

```bash
scripts/repo-python scripts/test-stage-execution.py
```

These source examples and the previous actual mesh/transition/drawing examples
address the bounded C2 dependency gate. They do not establish original-game
runtime parity, production globals/strings/cipher data, original TU/profile/link
order, malformed-input safety or a runnable native product. The parent
4227C0/989 Stage/session orchestration remains assigned to R08. Conditional
timing/record providers remain assigned to R05/R07 before full frame closure.

## Complete native comparison contexts

Four additional selected recipes preserve the historical accepted producers and
give Stage loader, initializer, destructor and creator the actual 96-source
resource/execution graph. Independent filename, resource disk-mode, animation
index and Stage inputs preserve their real logical interfaces. The diagnostic
entry can run actual chain dispatch and slot completion; its address-anchor PE
is never executed. Acceptance still requires each complete primary-TU extent
and exhaustive native-linked fields. No source, ABI or comparison rule is
changed to obtain a desired size.

```bash
scripts/repo-python scripts/build-match-unit.py --unit initialize-stage-scene-storage-resource-context --unit destroy-stage-scene-storage-resource-context --unit load-stage-scene-storage-resource-context --unit create-stage-scene-storage-resource-context
scripts/repo-python scripts/compare-linked-function.py --unit initialize-stage-scene-storage-resource-context
scripts/repo-python scripts/compare-linked-function.py --unit destroy-stage-scene-storage-resource-context
scripts/repo-python scripts/compare-linked-function.py --unit load-stage-scene-storage-resource-context
scripts/repo-python scripts/compare-linked-function.py --unit create-stage-scene-storage-resource-context
```

The new contexts are pending cold producer/Oracle results. Existing exact rows
and reviewed boundaries/origins remain unchanged.
