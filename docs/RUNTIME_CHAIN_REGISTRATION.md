# Independent allocated chain registration wrappers

The four previously unlisted native 31-byte owners at 00462930, 00462950,
00462970 and 00462990 call the actual 004627E0 heap element allocator, set
or clear the enabled bit, write the callback context and register the element
with the actual update or draw chain. All return the allocated element, not
the registration status. Native callback EAX, priority EBX and stacked
context are selected by the natural three-input C++ signatures and the
actual allocator/registration providers.

| Native entry | Operation | Complete cold candidate/native |
| --- | --- | --- |
| 00462930 | Allocate/register enabled update | 31/31 exact |
| 00462950 | Allocate/register enabled draw | 31/31 exact |
| 00462970 | Allocate/register disabled update | 31/31 exact |
| 00462990 | Allocate/register disabled draw | 31/31 exact |

All four complete extents end in RET4 and have adjacent INT3. The mapped
executable E8/E9 and whole-image absolute scans found no entry or interior
reference candidates for these four wrappers. The native callers of the
allocator are confirmed by the direct call instructions in these bodies;
the wrappers' own standalone callers, nominal declarations and provenance
remain unverified.

The pinned VC9 cold graph contains the genuine 82-byte allocator and both
147-byte chain-registration providers. All four complete primary PDB
contributions pass strict comparison with both actual direct-call fields at
native offsets and zero differing bytes. The initial recipe misspelled
the repeated void pointer's VC9 decorated symbol; the spelling was
corrected using the actual map/PDB symbol, not by changing the candidate.
No fake calling convention, assembly or padding is used.

The real CRT/Win32 fixture uses the actual allocator, registrations, update
and draw dispatchers, and locked remover. It verifies both locking modes,
enabled and disabled callbacks, negative and equal priorities (insertion
before an existing equal-priority element), the exact context/ownership
fields, both list orders and callback results, enabling after registration,
null callback, middle/head removals, real heap release and balanced depth.
No existing inline registration is replaced by a speculative call. This
is bounded source behavior evidence, not a whole-game runtime test.

```sh
scripts/repo-python scripts/build-match-unit.py --unit register-enabled-runtime-update --unit register-enabled-runtime-draw --unit register-disabled-runtime-update --unit register-disabled-runtime-draw
scripts/repo-python scripts/compare-linked-function.py --unit register-enabled-runtime-update
scripts/repo-python scripts/test-runtime-chain-registration.py
```
