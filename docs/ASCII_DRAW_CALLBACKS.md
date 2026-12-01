# ASCII drawing callbacks

The now-sourced [ASCII initializer](ASCII_INITIALIZATION.md)401090/391 stores
two previously untracked callback addresses in separate draw-chain nodes. They are distinct native owners:

| Entry / end | Complete bytes | Reachable instructions | Source operation |
| --- | ---: | ---: | --- |
| 4014D0..4014D8 | 9 | 4 | Text pass with context and selector0 |
| 4014E0..4014E6 | 7 | 3 | Overlay with context |

Target-attested read-only explicit-span review and independent canonical decode
cover every byte and plain RET. Ten/seven preceding and seven/nine following
INT3 bytes separate their neighbors. Native startup instruction401159 stores
the first address in its field40115C; instruction4011AE stores the second in
field4011B1. Full-PE raw pointer/interior, fixed REL32 and bounded canonical
neighbor-control scans find no external interior entry. The analyzer project
is preserved without adding functions or changing mapped bytes.

The overlay entry value also occurs unaligned at rdata4A977D. That raw pattern
is not established as a pointer by this review, and is not an interior entry.
Do not classify surrounding numeric data as a callback table from coincidence.
Original nominal callback names, author and production TU remain indeterminate.

## Inputs, results and fixed targets

The framework's ordinary one-input fastcall callback convention supplies context
in ECX. Both native bodies push that value as their drawing owner's stack input.
The first additionally pushes pass selector0; the overlay invokes the text pass
with1 internally, so this selector has a real consumer. There is no unused EDX
formal or invented register ABI.

Text-pass target401790/340 reads owner and selector from the stack and has RET8
on both return paths. Overlay target402030/101 reads its stack owner and has
RET4. Its renderer-flush and camera calls take their independently reviewed
ESI renderer and EDI camera inputs from globals. These are the actual standard
stack arguments described by the declarations in AsciiSceneCallbacks.hpp.

The callbacks forward each real target's EAX result with plain RET. Source does
not manufacture a constant result, call a stub or supply a byte payload. The
complete drawing bodies and initialization's remaining ten-byte scheduling
frontier remain separate semantic/codegen/product obligations. Declarations
for the unsourced drawing callees do not count as source owners.

## Cold exact comparison

Both complete functions pass pinned VC9 normal-COFF comparison with current
source/header/tool/target receipts and every relocation. The nine-byte owner
has its sole REL32 at+4 bound to401790; the seven-byte owner has its sole REL32
at+2 bound to402030. Both have zero differences and are accepted in matches.csv.
One cold object supplies both selected owners; no historical ASCII/rendering
cohort or Oracle infrastructure changes are involved.

```bash
scripts/repo-python scripts/replay-exact-units.py --unit ascii-text-draw-callback \
  --unit ascii-text-overlay-draw-callback
```

Select only these two after their shared source/header changes. The previously
accepted22-byte update callback uses its unchanged source and headers and was
not rebuilt merely because the new header also declares it. Native game runtime
and drawing semantics remain open beyond these complete static comparisons.
