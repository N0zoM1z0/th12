# Actor instruction popup creation

CreateActorInstructionPopups43DD50..43DDC4 now has complete exact source in
ActorPopupCreation.cpp. The existing4524 lifetime type now owns the actual VM
and13 ActorInstructionPopup members in one complete allocation. Its
size80Ch, VM18 and slot4CCh offsets are compiler-checked. This is a recovered
physical composition, not proof of the original nominal class/name. The
historical `SessionVmOwner4524PrefixView` spelling is retained for the established
lifetime mappings, although this allocation is now complete. The temporary
derived-storage projection has been removed.

## Construction and publication

Ordinary C++ member construction calls the real107-byte VM constructor, then
constructs all13 timer-bearing records. The initialized-bit stores at4F8 with
40h stride arise from the existing SceneVmTimer constructor, rather than manual
stores inserted for codegen. The enclosing constructor next clears80Ch storage,
sets DWORD flag2 and publishes its receiver at4B4524. This intentionally clears
the already constructed VM, including its -1 sprite ID, and every record.

Call the real initializer with the new owner after publication. Do not add a
null-allocation return before that call: native skips construction when operator
new returns null but still invokes Initialize. The native117-byte body retains
its nonzero-initialization-result branch even though the present exact
initializer always returns0. Keep ordinary `if (Initialize(...)) { delete owner;
return 0; }` semantics, using actual parent cleanup and operator delete, and
return the same allocated owner on success. No initializer return was altered
to manufacture this branch.

The popup records have no extra destruction work.
The owning destructor removes both chains, clears the singleton and
then automatically destroys the VM exactly once. Do not duplicate VM cleanup
by explicitly calling that destructor from a second owning member body.
Allocation, constructed storage and published singleton are distinct phases.

## Boundary and origin

Independent recursive CFG covers all41 instructions/117 bytes without unknown
or alignment bytes. Fifteen preceding and eleven following INT3 bytes separate
neighbors. The direct calls are40ED9D and422107; raw direct and absolute scans
find no exterior interior entry. Existing boundary/origin reviews remain in
force. Original class declaration, authorship and production TU stay unknown.

The seven fixed fields bind real operator new, VM construction, memset,
4B4524 publication, initializer, parent destructor and operator delete. Fixed
callee roles remain an acceptance obligation: native VM construction takes ECX,
and parent destruction takes a stack owner and RET4. A symbol binding alone
does not prove those input roles.

## Complete exact result and bounded controls

The maintained cold primary is117/native117, all7 exhaustive linked fields and
every byte zero-difference. Full primary PE/MAP/PDB ownership and the reviewed
41-instruction native boundary are retained. In this same graph the actual
initializer230/all9, VM constructor107/all1 and parent destructor273/all23 also
agree. The parent's complete EH handler27/all3, FuncInfo36, unwind map8,
ECX member18 cleanup11/all1 and actual VM destructor34/all1 agree as well.
These supporting checks verify the real input/cleanup roles in this producer;
their independent canonical units retain their own acceptance contracts.

The earlier120/native117/all7/full28 control matched construction/publication/
initialization but saved/moved/restored EBX for parent destruction instead of
pushing the native stack owner. Its parent was actually209 bytes with no EH
frame, rather than native273. The call-site difference was a symptom of that
missing exception context, not evidence for a special receiver declaration.

The first smaller graph produced129/native117/all7/full109 with12 extra bytes:
VM construction took ESI and parent destruction EBX. A bounded ordinary-COFF
VM-provider control restored ECX but retained a new-expression exception cleanup
frame, yielding204/native117. Its extra EH/cookie fields have no corresponding
native fields, so full normalization was not claimed and the control was rejected.

The maintained graph keeps VM source under/GL and includes the actual Stage
constructor's8+3 VM arrays, which take the VM constructor address in native
4029BF/4029DC. This restores its public ECX interface while retaining the real
constructor's link-time no-throw information. The real runtime-session teardown
source supplies another actual parent-destructor caller. These are genuine
source edges and independent logical inputs, not fake register declarations,
unused parameters, padding or forced returns. They reduced the earlier graph
to120 bytes before the remaining exception context was restored.

A further bounded control added the existing dynamic lower-cleanup root and
settings source with independent cleanup operation/receiver/amount inputs.
The complete result stayed120/native117/all7/full28; those diagnostic-only
edges were removed. Separately, VC9 still emits a QAE thiscall destructor when
the source destructor is written `__stdcall`, both in a tiny member control
and the actual release source. This syntax does not supply the native stack
boundary. No calling-convention attribute was added to the maintained type.
Completing the same owning class instead of deriving from its lifetime prefix
also leaves the complete creator120/native117/all7/full28 unchanged before the
separate CRT exception-contract refinement. Member ownership is retained for
source fidelity, without claiming it alone closes the codegen frontier.

The final bounded refinement keeps the creator under/EHsc and lower cleanup
under/EHs, with the real CRT free nonthrowing contract visible locally. The
actual ChainRegistration.cpp and RuntimeSessionLifetime.cpp both call Win32
critical-section imports; they previously inherited/EHsc in this graph.
Compiling those two actual caller TUs under/EHs restores the native parent EH
frame and stack/RET4 input, closing the creator to117/all7/full0. The Stage
arrays preserve the public ECX VM interface in its unwind path. This is a
demonstrated mixed-TU context; original production TU partition/flags remain
unknown. No extra root parameters, destructor ABI attribute or fake failure
provider was retained.

## Scoped replay and source examples

Creation-only source/root changes select the creation unit. Completing the
shared owner or changing lower cleanup also selects its five lower owners,
both singleton releases and actual runtime-session teardown. Unchanged
initializer, update/draw and historical header cohorts are not replayed merely
to refill removed caches.

```bash
scripts/repo-python scripts/build-match-unit.py --unit create-actor-instruction-popups
scripts/repo-python scripts/compare-linked-function.py --unit create-actor-instruction-popups
scripts/repo-python scripts/test-actor-popup-creation.py
```

The bounded real-CRT source driver passes through actual creation and VM
construction. A seeded allocation fixture observes precisely80Ch allocation,
whole-owner clear/flag2 before initialization, overwriting prior singleton
publication, success identity, failure deletion, redzones and exactly one owner
cleanup. Initializer and parent-body boundaries are explicit runtime fixtures;
the real VM member destructor still frees/clears generated storage automatically.
The fixture's nonzero initializer status is never used by the native producer,
which links the unchanged exact initializer. Null allocation, constructor throws,
real chains/resources and original-game frames are outside these examples.
