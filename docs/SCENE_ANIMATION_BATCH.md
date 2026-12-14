# Independent contiguous scene animation batch owners

The native functions 004588F0 (110 bytes), 00458960 (46 bytes), and
00458990 (79 bytes) follow the interpreter and precede the integer vector
tween. Complete loops, entry points, branch targets, and RET extents are
reviewed. They operate on the established 4B4h scene VM stride. Original
caller provenance and nominal function names remain unknown.

- Notify: for each VM, require a sprite, nonnegative sprite file index,
  a document in the live renderer slot, and non-null document texture
  storage (+120h). Notify its callback with the sign-extended short
  event before publishing the event word. Reload the global renderer
  after a callback; subsequent VMs must use the new slot table.
- Execute: run the actual animation interpreter only when the signed
  script ID at +3EAh is nonnegative. Ignore the returned status and
  continue through the count. This does not require a sprite.
- Bind: reset each VM, assign bytes +49Dh and +49Ch to 16, call the actual
  file script binder with sequential script numbers, and copy the
  resulting sprite word at +3E4h to +3E8h. The binder's own reset or
  failure behavior is preserved rather than bypassed.

Zero count skips all work. The native code does not validate a positive
file index against the slot count or script index against a script table
extent. No new malformed-input behavior is asserted.

## Selected comparison

All three units use the same cold VC9 graph with the actual reset,
script binding, and interpreter sources. The initial all-LTCG graph
produced 102/110, 49/46, and 84/79 bytes respectively. Compiling the
actual interpreter in a normal COFF TU instead restores the native
public stack-call boundary and avoids propagation of its aligned-frame
requirement to the execute loop. The new cold result is:

| Entry | Candidate/native | Linked roles | Result |
| --- | ---: | ---: | --- |
| 004588F0 | 102/110 | 2/2 | Nonexact; texture predicate folds to one comparison, second global field offset 77 rather than 85 |
| 00458960 | 46/46 | 1/1 | Exact; every byte and the real interpreter call field replay with zero differences |
| 00458990 | 77/79 | 2/2 | Nonexact; reset field matches offset 19, binder field at 40 rather than 42; private register and RET4/RET8 differences |

The actual interpreter and binder have their own open reconstruction
frontiers. Their presence in this comparison image is not a claim of
exactness for either provider. No handwritten alignment or padding is
added; the execute-loop alignment is produced by the pinned compiler.

## Focused source-semantic fixture

The VC9 real-CRT test links actual VM reset and script-binding sources
and uses an execution observer in place of running arbitrary scripts.
It verifies zero count, signed events and callback-before-store ordering,
renderer replacement, missing sprite and document, unloaded texture,
negative file index, signed script ID boundaries, ignoring interpreter
status, consecutive binding, post-bind sprite publication, reset state
preservation, failure binding, and array neighbor preservation.

This tests the batch source contract, not original-game runtime
equivalence or full interpreter semantics.

```sh
scripts/repo-python scripts/test-scene-animation-batch.py
scripts/repo-python scripts/build-match-unit.py --unit notify-scene-animation-batch --unit execute-scene-animation-batch --unit bind-scene-animation-batch
scripts/repo-python scripts/compare-linked-function.py --unit execute-scene-animation-batch
```
