# Independent replay storage and control owners

Five complete entries in previously unlisted replay code gaps use established
replay, runtime and text RNG storage. The native entry/RET boundaries and
neighboring INT3 were independently inspected. Standalone original callers and
nominal declarations remain open.

| Entry | Recovered operation | Cold candidate/native |
| --- | --- | --- |
| 0043C8C0 | Copy the four-byte replay user name into the shared five-byte buffer and return it | 25/25 exact |
| 0043CAD0 | Read the runtime word at +564h (not the main lock flags at +590h) | 6/6 exact |
| 0043CAE0 | Clear only the text RNG call count | 11/11 exact |
| 0043CAF0 | Read the text RNG seed | 7/7 exact |
| 0043CC50 | Detach the input chunk's embedded intrusive link | 55/55 exact |

The name copy preserves arbitrary bytes, including embedded NUL, and writes a
separate terminator. The unlink operation updates both present neighbors,
clears the previous and next links, and preserves the value pointer and all
chunk input data. It does not delete the chunk. The selected pinned VC9 cold
linked producer establishes all five primary contributions and all six linked
fields with zero differences. The bounded real CRT fixture checks raw name
payload and full source preservation, five runtime and RNG patterns, and all
four combinations of neighbors including repeated detach. It does not execute
the original game or the comparison image.

    scripts/repo-python scripts/build-match-unit.py --unit get-replay-user-name --unit get-replay-runtime-flags --unit reset-replay-random-calls --unit get-replay-random-seed --unit unlink-replay-input-chunk
    scripts/repo-python scripts/compare-linked-function.py --unit unlink-replay-input-chunk
    scripts/repo-python scripts/test-replay-independent-controls.py

Whole-image DWORD-window and mapped executable E8/E9 scans found no direct
entry references. One unaligned apparent interior pointer to 0043C8C1 at file
offset 110Ch crosses the immediate of an unrelated instruction (the aligned
ADD ECX,43C8h at 00401D0B), rather than a code pointer. No original standalone
caller is established.
