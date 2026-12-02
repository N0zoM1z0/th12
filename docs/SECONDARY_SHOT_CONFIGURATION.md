# Secondary shot configuration loading

LoadSecondaryShotConfiguration437680/162 is complete exact in the scoped VC9
linked recipe `load-secondary-shot-configuration`. The first cold primary
PE/MAP/PDB contribution agrees over all162 bytes, including14 bytes of internal
alignment, with all5 decoded linked fields bound and zero differences.

The actual initializer435AE0 calls this loader at435B50. It supplies owner in
ESI and filename in EAX; ordinary source and the actual shared resource loader
produce these private conventions naturally under LTCG. No register declaration
or dummy argument is used. The call463C10 receives null size and archive mode0.
The returned buffer is published at owner+A2C even on failure; null returns-1.

The unsigned16-bit count at buffer+2 controls groups at268h with stride8. Each
group's first word starts as a32-bit relative descriptor offset, is adjusted in
place by the buffer base, then is reloaded. Descriptors have stride34h and a
signed first byte; any negative first byte ends the group without accessing its
callback words. Nonnegative records replace indexes at24/28/2C/30 through the
create/update/other/hit tables4AEDF0/4AEBD4/4CE8AC/4AEE10. Table lengths and valid
shipped index domains remain open. No bounds clamp or null substitution is
invented. Header and unknown group/descriptor fields remain untouched.

The maintained descriptor callback signatures come from actual indirect call
sites. The loader resolves pointers but never calls them. Group storage is a
variable-length view; its one-element declaration does not bound the format.

TH10's maintained PlayerLoadOptionData supplied a useful typed fixup pattern,
but its110h table location, diagonal-speed work and VC7.1 profiles were not
transplanted. TH12 source follows its own target instructions and compiler.

The existing target-bound boundary review accounts for46 instructions/148 code
bytes plus14 internal alignment bytes, ending at437721; following INT3 bytes
are outside this extent. The bounded raw reference scan finds the actual435B50
caller. Maintained boundary review reports no exterior interior entry. Origin
remains indeterminate; exact codegen establishes neither original authorship
nor original nominal types.

```bash
scripts/repo-python scripts/build-match-unit.py --unit load-secondary-shot-configuration
scripts/repo-python scripts/compare-linked-function.py --unit load-secondary-shot-configuration
scripts/repo-python scripts/test-secondary-shot-configuration.py
```

The real-CRT driver compiles the actual loader and supplies an explicit resource
file fixture and callback tables. It verifies failure publication, zero groups,
two groups, interval0/127, sentinels-1/-128, all four independent callback indexes,
preservation of unknown bytes and owner storage, and publication order around
the resource call. No private game files or diagnostic anchor image execute.
Whole-product closure and original-game runtime equivalence remain separate.
Generated comparison and test families are disposable after terminal checks.
