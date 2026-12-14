# Standalone session reference controls

Two previously unlisted adjacent native entries have complete natural C++
source and independent exact comparison units:

- 00406F20, 15 bytes: load the live owner at 4B43C4, compare the signed
  selection gate at +3Ch with zero and return a normalized integer boolean.
  This is the existing SessionVmOwner43c4View::selectionGate field.
- 00406F30, 18 bytes: read the ordinary stack float, load the live reference
  owner at 4B4514, store the float at +825Ch, and return with RET4. This is
  the movement scale already reviewed in the bomb and reference movement
  owners. The independent physical projection checks that field offset.

Both entries have complete straight-line instruction extents and terminal
returns, with INT3 immediately adjacent. Full mapped executable-section
E8/E9 scans and whole-image raw absolute scans found no external entry or
interior reference candidate. The original standalone callers and nominal
source names remain unestablished. Existing inlined accesses are unchanged;
no unsupported call-site association is introduced.

The pinned VC9 normal COFF producer gives 15/15 and 18/18 exact bytes, with
all relocations replayed (one each). The real CRT fixture checks zero and
nonzero signed gate values, live float storage including signed zero,
infinity and a quiet NaN, and preservation of every other byte in the
movement projection and its following guard bytes.

```bash
scripts/repo-python scripts/build-match-unit.py --unit has-session-bomb-selection-gate
scripts/repo-python scripts/compare-coff-function.py --unit has-session-bomb-selection-gate
scripts/repo-python scripts/compare-coff-function.py --unit set-secondary-reference-movement-scale
scripts/repo-python scripts/test-session-reference-control.py
```

## Live reference animation file getter

The adjacent 00406F50 entry is a complete nine-byte, three-instruction
owner between INT3 padding. It loads the current reference owner at
4B4514 and returns its animation file at +10h, using the already checked
SessionReferencesLifetimePrefixView layout. The retained animation
interpreter independently reads that same field; its existing inline
read is not replaced with an unverified call. The original standalone
caller and attribution remain unknown. Raw whole-image address and
executable E8/E9 scans found no entry/interior reference candidates.

The complete cold COFF comparison passes all nine bytes and the sole
relocation. Both previous control entries replay unchanged in the same
object. The real CRT fixture additionally verifies switching the global
owner and returning a null file from a valid owner.

## Live session host attached animation file

The separate 00406FC0 entry loads the current session host at 4B43E4
and returns its +6D44h attached animation document. The checked
SessionHostStorageView already establishes this field independently from
the retained file at +6CE4h. All twelve bytes and the single relocation
replay exactly in the cold normal COFF producer. Adjacent INT3 bytes and
raw mapped E8/E9 and whole-image address scans establish the independent
entry extent without a verified standalone caller. No existing inline
read is changed. The real CRT fixture distinguishes the two files,
changes the live host, and tests a null attached file. All three existing
control owners also replay exactly from the same object.

## Live secondary host animation file

The separate 00409430 entry loads the current secondary actor-files
owner at 4B43C8 and returns its +4DEBDCh animation-file pointer. The
checked SecondaryHostFilesView establishes this field independently
from the reference and session host owners above. All twelve bytes
and the single relocation replay exactly in the cold normal COFF
producer. Adjacent INT3 bytes and mapped E8/E9 and whole-image
absolute scans establish the independent extent without a verified
standalone caller. Existing inline reads remain unchanged. The real
CRT fixture replaces the owner and checks a null file; all four
previous control owners replay exactly from the same object.
