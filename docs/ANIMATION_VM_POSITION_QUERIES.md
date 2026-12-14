# Independent animation VM offset and related-script queries

Three previously unlisted complete native entries use the established VM
offset at +430h and the real registry and related-script lookup providers.
The first is a distinct emitted copy of the ID-slot offset operation at
00461DD0 (the relative call displacement differs at the two addresses).
The second is byte-identical to the direct VM coordinate operation at
00461B90. Their original nominal declarations remain unknown; no existing
inline operation is replaced by a speculative external call.

| Native entry | Operation | Complete cold candidate/native |
| --- | --- | --- |
| 00461E00 | Copy vector to VM offset through existing ID slot | 45/45 exact |
| 00461E70 | Direct VM offset with +32/+192 X and +16 Y | 45/45 exact |
| 004620B0 | Find related VM through ID and script | 38/38 exact |

The ID-slot copy ignores a missing lookup result, without modifying the ID
or accessing the vector. The direct coordinate operation retains the
double constants and separately rounded X/Y stores; Z is copied. The
related query clears the mutable ID on a missing VM and still invokes the
actual related-list owner, as the native body does. A valid root is a
precondition of that owner. Do not invent a safe missing-root return.
All three native extents end in RET or RET4, with adjacent INT3. Mapped
executable E8/E9 and whole-image absolute scans found no entry or interior
reference candidates for these wrappers. Their standalone callers and
provenance remain unverified.

The pinned VC9 cold graph reproduces all three complete primary PDB
contributions, including all eight native linked fields through the real
registry lookup, related-list owner and constants, with zero differences.
The actual private argument and return registers follow from the ordinary
source declarations and independent caller probe.

The real CRT fixture tests first/second registry lists, duplicate-ID
precedence, raw offset payloads, missing/zero ID copy gates, external and
aliased vector inputs, coordinate rounding and signed zero, root/child
script selection and wildcard behavior, and unchanged VM storage.
The missing-root related-query path is not executed because the native
lower owner requires a valid root. No original-game runtime equivalence
or malformed-input safety is claimed.

```sh
scripts/repo-python scripts/build-match-unit.py --unit copy-animation-vm-offset-from-id-b --unit position-secondary-animation-vm-b --unit find-related-animation-vm-from-id
scripts/repo-python scripts/compare-linked-function.py --unit copy-animation-vm-offset-from-id-b
scripts/repo-python scripts/compare-linked-function.py --unit position-secondary-animation-vm-b
scripts/repo-python scripts/compare-linked-function.py --unit find-related-animation-vm-from-id
scripts/repo-python scripts/test-animation-vm-position-queries.py
```
