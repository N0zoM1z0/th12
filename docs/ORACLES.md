# Oracle policy

An Oracle falsifies a bounded claim. Different claims require different evidence.

| Claim | Oracle | Acceptance |
| --- | --- | --- |
| Target identity | Full EXE hashes, size, PE layout and Rich stream | Exact `target.toml` agreement |
| Analyzer binding | Original metadata, distributed byte probes and full mapped `.text` hash | Exact TH12 agreement before observations |
| Boundary and origin | Control flow, references, neighbors, tables and library evidence | Complete reviewed extent; leave ambiguity open |
| Compiler availability | Pinned files/banners, C/C++ COFF, `/GL`, RC, PE32/MAP/PDB smoke | Executable candidate toolchain |
| Source presence | Maintained source and mapping | Source claim only |
| COFF exactness | Cold compiler output with full extent and every relocation | Zero differences after declared target bindings |
| Linked exactness | Cold compiler/linker output, PE/MAP/PDB contribution, all linked fields | Complete owner, reviewed bindings, zero differences |
| Native product closure | Complete compile/link graph, data, resources, imports, initialization | No missing required production owners |
| Runtime semantics | Declared scenarios against original and reconstructed i386 products | Both agree on observed behavior |
| Port behavior | Established native baseline and port scenarios | Separate portability claim |

The mapped `.text` range is inclusive `0x00401000..0x00497AD4`: 617,173 bytes,
SHA-256 `6b93b72f7035ba2fe87c4a17edce51e0e3a8b3dca56f3fb7a4cf8fe1a9b58a3c`.
Do not confuse virtual text size with padded raw size.

Normal COFF comparison derives the candidate's own extent; a requested target
size cannot borrow neighboring bytes. Every relocation must be declared. The
linked Oracle verifies PE/MAP/PDB identity, complete contribution ownership,
fixed local control flow and exhaustive DIR32/REL32 fields with pinned Capstone.
Its unresolved-symbol data anchors produce a diagnostic harness; that harness
must never be executed or counted as a reconstructed game.

`test-exact-oracle.py` and `test-linked-oracle.py` use synthetic artifacts to
exercise successful replay and rejection of cropped extents, changed tails,
missing/wrong bindings and stale provenance. They require no copyrighted input.
A successful title-screen launch exercises only the original runtime. Dual
runtime validation awaits the reconstructed native product.

VC9's bounded byte-index switch tails receive structural data classification
only after the guard, register flow, complete tail extent, relocated address
references/destinations and every index are validated. The entire byte map stays
in the final comparison; fixed local code destinations remain mandatory. See
[animation pixels](ANIMATION_PIXELS.md) for the real motivating owner and controls.
