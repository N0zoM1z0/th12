# Actor instruction popup initialization

InitializeActorInstructionPopups43DB40..43DC25 has complete natural source in
ActorPopupInitialization.cpp. Its cold primary PE/MAP/PDB contribution matches
all230 bytes and all9 exhaustive fixed fields, with zero differences. Source
uses the existing scene/file/VM/chain owners, two actual callback facades and
ordinary C++ allocation and declarations; no register declaration, padding or
forced return is introduced. Native EAX owner, ESI chain/VM, EBX priority and
EDX-file/ECX-index/EAX-VM binding emerge from the real provider graph.

## File, chain and VM sequence

First read the current ASCII scene's transitionFile at18FB4 and publish it to
popup owner+10. Allocate two24h chain elements. Their constructor clears flag1,
initializes callbacks/priority/links and stores the self link. Setting the actual
callback clears unknown0C and auxiliary callbacks, publishes the popup owner as
context, clears flag2 and sets flag1 while preserving unrelated flag bits.

Register the update callback43E230 at priority15, then publish its chain to
owner+8. Allocate/register drawing callback43E240 at priority43, then publish
owner+C. Keep this order; there is no queue insertion or first-frame callback
execution. Native allocation failure has no locally supplied recovery before
subsequent element use; do not invent a fallback element or cleanup path.

Capture the owner's current file after both registrations and before resetting
its embedded VM at18. Call the real Reset, explicitly stamp VM.file, then call
the actual file-owned BindSprite with index196. Binding itself does not set
VM.file. Ignore binding's result and return0, including a busy-file failure.
The Reset preserves VM offset/layer according to its own contract. Do not clear
the ring index or any of the13 popup records here. This is initialization of an
already supplied owner, separate from allocation/construction at43DD50.

The physical file and chain fields are recovered projections, not proof of the
original nominal C++ declaration. Source uses a private chain-prefix view and
does not alter the shared80Ch drawing/update layout or old10-slot publisher.
Canonical resources/sprite data and complete product construction remain open.

## Boundary, origin and exact scope

Canonical recursive decoding covers all77 instructions/230 bytes, with no
internal alignment/unknown byte. Nine preceding and ten following INT3 bytes
separate its neighbors. The one direct caller is43DDA1 in43DD50. Independent
raw direct scanning finds no exterior interior branch/call. A raw absolute
coincidence at unaligned4A4369 crosses aligned float440.0 at4A4368 and the next
zero; it is not a decoded code reference to the43DC00 basic block. The existing
boundary review and target-attested analyzer identify the same function.
Original class/member identity, authorship and production TU stay indeterminate.

The exhaustive fields are ASCII scene DIR32 at7, operator new REL32 at23/110,
update/draw callback DIR32 at83/168, actual registration REL32 at100/185, VM
Reset REL32 at199 and file-owned BindSprite REL32 at219. These bind real source
symbols and their native destinations. Both complete7-byte callback facades
also retain their sole native bindings as support diagnostics in this image.
The update support body remains162/all5 with the same two differences104/106;
initializer exactness does not grant it, drawing or lower rendering credit.

## Scoped replay and source examples

This new TU/root does not change any existing provider's source or header.
Initializer-only changes select its own unit; do not replay earlier ASCII,
chain, VM or binding cohorts merely because they provide these implementations.
Shared provider changes must select their actual canonical/direct consumers.

```bash
scripts/repo-python scripts/build-match-unit.py --unit initialize-actor-instruction-popups
scripts/repo-python scripts/compare-linked-function.py --unit initialize-actor-instruction-popups
scripts/repo-python scripts/test-actor-popup-initialization.py
```

The bounded VC9/i386 real-CRT driver passes through actual initialization,
chain registration, VM Reset and file BindSprite sources. A seeded allocation
fixture verifies both24h allocations and preservation of unknown flag bits;
callback boundary fixtures assert that no callback executes during setup.
Cases verify priorities/contexts/link ownership, file stamping, sprite196,
UV/width/height/matrices, preserved VM offset/layer, ring index/all13 records,
opaque owner bytes and redzones. A real busy-file BindSprite failure still
leaves both chains installed and initialization returns0. Locking is disabled
in this fixture; allocation-failure, original resources and original-game
frames are not tested. The diagnostic anchor image is never executed.

## Next creator boundary

43DD50/117 calls the embedded VM constructor, clears the initialized bit in
all13 timer flags at4F8 with40h stride, then clears80Ch storage, sets owner
flag2 and publishes4B4524 before invoking this initializer with EAX owner. Its
native error/delete branch remains present even though the initializer always
returns0. Recover this as genuine parent/member construction and the existing
complete4524 owner; do not insert inert field writes or manufacture a failing
initializer return to retain those bytes. The creator is now complete exact117/all7,
including its actual parent EH/input bindings in the same graph; see
[creation contracts](ACTOR_POPUP_CREATION.md).
