# Gameplay task and ASCII lifetime

The verified Japanese 1.00b target was reviewed with read-only local Ghidra,
locked Capstone and native RTTI. All six complete owners below now have cold
zero-difference primary PE/MAP/PDB comparisons and exhaustive linked fields.
Source presence, boundary review, original authorship, codegen, product linkage
and original/reconstructed game behavior remain separate claims.

| Complete native owner | Bytes | Linked fields | Current result |
| --- | ---: | ---: | --- |
| ASCII constructor `00401000..00401072` | 115 | 5 | Exact |
| ASCII destructor `00401220..004013FA` | 475 | 40 | Exact |
| ASCII allocation size `00402320..00402325` | 6 | 0 | Exact |
| Gameplay document release `0042E950..0042E9AA` | 91 | 6 | Exact |
| Gameplay destructor `0042EC00..0042EDD0` | 465 | 42 | Exact |
| Gameplay factory `0042EDE0..0042EE54` | 117 | 8 | Exact |

All native instructions in these owners are reachable. Returns, neighboring
bytes and the text-section start for 401000 were independently checked; no
external interior entry was found. Original nominal member declarations,
authorship and production TU partition remain indeterminate.

The later [session integration](RUNTIME_SESSION_LIFETIME.md) changes the complete
caller contexts to dispatcher138/141 and outer439/431, both nonexact. Earlier
caller results below retain their historical context. The six exact gameplay
and ASCII unit recipes keep their independently controlled lower boundaries.

## Physical owners and construction

The sole method in table 49F4B8 is allocation-size query 402320; string data
follows that slot. Its locator
4AA2FC points to descriptor 4AE518, named `.?AVAsciiInf@@`; its hierarchy also
contains `TaskInf`. Source reuses the existing task-view interface and a
nonvirtual destructor. This identifies native type names without accepting
source RTTI data as exact product data.

ASCII's 0x18FC4 extent agrees with its whole-object constructor memset and
virtual size query. Update/draw chains lie at 0C/10, two separate embedded VMs
at 14/4C8, and an overlay chain at 18FC0. The destructor's final frees at
940/48C are their respective `generatedVertices` members, in reverse member
order. They are not additional independent raw-buffer owners.

After member construction, the constructor clears the entire object, including
vptr and VM defaults. It sets flags to 2, scales to one, mode/alignment words
to one, publishes global 4B43B8, then writes selected index -1, unknown word
18F90 zero and digits 9. Field names are reconstruction labels. The unknown
word remains an integer storage view; its wider meaning is not established.
The query returns `sizeof(*this)`; it does not repair the wiped vptr.

The 0x4F8 owner at 4B44F8 retains its provisional gameplay label. Its factory
independently establishes worker 10, embedded VM 30 and the full allocation
size. The native frees at 4A8 are that VM's generated storage, followed by
automatic worker destruction. A word at 2C and tail 4E4..4F7 remain opaque.
There is no invented extra raw-buffer member or manual second cleanup pass.

The inline constructor preserves native worker/VM construction followed by a
whole-object memset, flags OR2 and global publication. The factory allocates
that owner, calls startup 42EB10, deletes the captured allocation on any nonzero
status and returns null, otherwise returning that same allocation. Native
allocation-null flow still reaches startup; no new guard is added. Startup 0042EB10 and its
two chain thunks are now exact in `src/GameplaySceneStartup.cpp`; see
[the knowledge base](KNOWLEDGE_BASE.md#gameplay-scene-startup-and-record-wall-bounce).

## ASCII teardown

The body captures update, draw and overlay elements and their managers in that
order, independently reloading each pair. Critical section zero uses the native
flag 8000 protocol and byte depth; each leave separately retests the flag.
Manager capture precedes critical entry. Actual chain removal handles ownership
and allocation release; it can change subsequent fields or globals.

Then it releases document slots 2 and 0. Each operation captures a fresh current
renderer slot, passes the initial file to actual document destruction, reloads
the pointer from the captured slot for scalar deallocation, then clears it.
Renderer replacement affects the next slot. Global 4B43B8 is cleared before
C++ automatically destroys the secondary VM, then the primary VM. A callback
from those later frees can publish another ASCII owner; no extra tail clear
is added. The calling delete expression frees its original captured allocation.

## Gameplay teardown and recording boundary

1. Stop the worker, then remove captured update/draw chains using independently
   captured managers and flag retests.
2. Call the complete document-release helper, which releases slots 5 then 6
   with fresh renderers and returns zero. Release fresh slot 1 the same way.
3. Capture ASCII global 4B43B8, clear gameplay global 4B44F8, then delete that
   captured ASCII allocation. Release fresh slot 0 after the nested deletion.
4. Invoke recording finalization at 43D2E0 and ignore its status. Native review
   shows compression/packing and WriteFile calls; this is a real recording I/O
   boundary, not a no-op cleanup helper. Its 639-byte body remains unsourced.
5. Reload recording workspace global 4B451C after finalization. For a nonnull
   workspace, conditionally free and clear its first two pointers and scalar
   deallocate the captured workspace. Unconditionally clear the global.
6. Automatically destroy the embedded VM, then the worker. A callback can rearm
   the worker before this second Stop. Gameplay global is not cleared again;
   its earlier clearing point is observable and preserved.

`ReplayRecordingWorkspacePrefixView` projects only the two cleanup pointers.
It does not claim an eight-byte allocation or a complete recording format.
The writer accesses far beyond that prefix; its full owner remains open.
Callbacks changing the recording global after the first free do not redirect
cleanup from the captured workspace.

## Constructor ABI and candidate context

Profiles use VC9 RTM `/O2 /Ob1 /Gy /MT /EHsc /GL`. The bounded worker-lifetime
support `/Ob2` candidate recovers native worker construction inside the gameplay
factory, as in the earlier title-construction recipe. Original flags remain
unknown.

A context containing only direct single-VM construction let LTCG change the
VM constructor to an ESI receiver. That made the gameplay factory 119/117 and
changed ASCII's constructor fields despite coincidental size equality. Adding
actual maintained Stage storage construction supplies its genuine array
constructor callback use, preserving the native ECX VM-constructor ABI while
retaining whole-program no-throw knowledge. Both complete constructors then
match; no fake callback prototype, extra argument or register declaration is
introduced. Stage's source provider is not a new exact product-linkage claim.

VM support remains `/EHsc`. Gameplay/ASCII support also stays `/EHsc` in
most earlier contexts, but the dispatcher producer needs both on `/EHs`:
using `/EHsc` there changes replay destruction to an EAX receiver and grows
the dispatcher to 140 bytes. Its `/EHs` support candidate restores native stack
passing and the earlier 139/141 frontier; no exact dispatcher credit is added.
Per-unit recipes remain authoritative; original production TU/link order is
unresolved. All eleven affected earlier exact owners remain zero-difference;
title/replay destructors retain two/four operand differences and the outer
431-byte source-bound diagnostic still differs only in its first twelve bytes.

## Source-semantic verification

`test-gameplay-scene-lifetime.py` builds actual constructor/destructor, worker,
chain, document and VM sources with the real VC9 i386 CRT. Startup, recording
I/O, Win32 and free boundaries are explicit fixtures. It covers full guarded
construction and wiped defaults, size query, success/nonzero factory outcomes,
five chain removals with manager and later-field replacement, independent lock
retests, captured-slot/file replacement, nested ASCII selection, both automatic
VM frees, recording-global replacement before/after capture, ignored save error
and rearmed second-worker-stop timing. No recording file is written.

The dispatcher source driver now uses actual gameplay and ASCII lifetime too;
the secondary-session destructor now also has complete source; see
[session lifetime](RUNTIME_SESSION_LIFETIME.md). Its lower service boundaries
remain open.
Address-anchor diagnostic images are never executed. These examples do not
prove concurrent-worker behavior, original/reconstructed game equivalence,
whole-product ownership or portability.
