# Independent sound-test menu deleting entries

The complete native owners at 0043D830 and 0043D850 call the actual
SoundTestMenuView destructor at 0043D6D0 and scalar operator delete.
The first returns the original pointer value and has no null guard.
The second is an ordinary null-guarded delete expression and has no
return value. Both use a private ESI receiver. They do not change the
existing constructor, registered update/draw callbacks or destructor.

Each 18-byte span has a terminal RET and immediately adjacent INT3
bytes. Full-image DWORD-window and executable E8/E9 scans found no
external entry or interior references. Original standalone callers,
nominal declarations and production TU remain indeterminate.

The small cold graph includes the actual menu destructor, worker
lifetime/stop, chain removal and sound-effect stop providers.
The two independent C++ deleting operations and ordinary caller
strictly replay both complete primary PE/MAP/PDB contributions:
18/18 each, four linked call fields in total, zero differences.
This does not independently assert exact codegen of the destructor in
this smaller graph.

The real CRT sound-test fixture runs the normal delete expression and
both independent deleting owners under both locking modes (six complete
lifetime cases). A guarded null release while a menu is live must
preserve its global publication, both registered chains and sound state.
The unguarded entry returns the original address, and actual deletion
clears the publication, unlinks both chains and stops the sounds.
All prior drawing and input cases pass. No diagnostic anchor image or
original game is executed.

    scripts/repo-python scripts/build-match-unit.py --unit delete-sound-test-menu --unit release-sound-test-menu
    scripts/repo-python scripts/compare-linked-function.py --unit delete-sound-test-menu
    scripts/repo-python scripts/compare-linked-function.py --unit release-sound-test-menu
    scripts/repo-python scripts/test-sound-test-menu.py
