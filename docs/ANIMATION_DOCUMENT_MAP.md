# Animation document companion map loader

The previously unlisted 226-byte owner at 004550C0 copies the supplied
path using the existing animation path format, replaces its final three
characters with "map", and tests the resulting disk path. On success it
loads the companion file through the existing resource reader, publishes
the allocation at AnimationDocumentView+134h, and rebases each 32-bit
offset by the allocation address for the combined script/sprite count.
Missing files clear the pointer. Nonpositive combined counts skip the
rebasing loop. The native function does not validate the path length,
file size or the offset table; the reconstruction retains the observed
valid-input contract rather than inventing a different error policy.

The native owner has the private ESI document and stacked path
contract, two RET4 exits, a 10Ch stack allocation and seven linked
fields. The initial normal-COFF resource provider yielded 226 bytes
but passed the filename on the stack. An LTCG provider called only in
the constant disk mode specialized away that input. Keeping a genuine
independent resource-read operation with dynamic filename, size and
mode retains the native EAX filename and two stacked inputs. The final
cold pinned VC9 complete primary PE/MAP/PDB contribution is **226/226
exact**, all seven linked fields and zero differing bytes.

The mapped executable E8/E9 and raw whole-image absolute scans found
no entry/interior reference candidates. Original standalone caller,
nominal name, and authorship remain unverified. The existing document
destructor already frees the +134h allocation. No speculative caller
is introduced.

The real VC9/CRT fixture exercises actual FileExists and LoadResourceFile
disk I/O, both lock modes, missing/present companions, combined
script/sprite counts of five, zero, negative and six, modular
rebasing, untouched trailing words, whole-document and guard
preservation, and balanced locks. Archive and trace callbacks are
not executed as part of original-game behavior.

```sh
scripts/repo-python scripts/build-match-unit.py --unit load-animation-document-map
scripts/repo-python scripts/compare-linked-function.py --unit load-animation-document-map
scripts/repo-python scripts/test-animation-document-map.py
```
