# Independent actor popup lifetime owners

Three complete native spans use the existing 80Ch popup owner and its
40h slot type. The parent constructor calls the actual VM constructor,
clears bit zero of each of the thirteen timer flag words, clears the
entire object, sets state bit 1 and publishes the existing singleton.
The independent slot constructor clears only the timer flag bit zero.
The deleting owner invokes the real parent destructor and scalar
operator delete, returning the original address without a null guard.

| Address | Actual owner | Bytes |
| --- | --- | ---: |
| 0043DAF0 | SessionVmOwner4524PrefixView constructor | 58 |
| 0043DB30 | ActorInstructionPopup constructor | 7 |
| 0043DDD0 | DeleteActorPopupStorage | 18 |

All three extents have terminal RETs and adjacent INT3. Full-image
DWORD-window and executable E8/E9 scans found no external entry or
interior references. The original standalone callers, nominal
declarations and production TU identities remain indeterminate.

The ordinary placement-construction caller emits the actual parent
and slot constructors from their existing declarations. It is not a
separate native match. The first LTCG parent context emits 60 bytes,
using EDI for storage and an ESI VM constructor input. A separate
selected context links the actual VM constructor as normal COFF,
preserving its independently observed ECX member-call convention.
The parent then matches all 58 bytes and all three linked fields.
The original small lifetime graph independently matches the slot
and deleting owners, 7/7 and 18/18 with both genuine delete call
bindings. All results are complete cold strict PE/MAP/PDB comparisons;
no compiler-forced registers, assembly, padding or new type layout.

The actual session lower-cleanup CRT fixture passes six guarded slot
construction patterns, guarded full parent construction and both
locking modes of the independent deleting entry. Actual chain removal,
global publication, generated-buffer cleanup before scalar delete,
returned address identity and both guard regions are checked. All
previous cleanup tests still pass. The fixture uses explicit existing
Win32 and deallocation observation boundaries, not the original game.

    scripts/repo-python scripts/build-match-unit.py --unit construct-actor-popup-storage --unit construct-actor-popup-slot --unit delete-actor-popup-storage
    scripts/repo-python scripts/test-session-lower-cleanup.py
