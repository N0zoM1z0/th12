# Independent animation VM offset controls

The complete native entries at 0043E340 and 0043E350 write a stack float
to +434h and +430h respectively through a private EAX receiver, returning
with RET4. These offsets are the Y and X lanes of the established
SceneAnimationVmView offset vector. Neither entry reads the other lanes
or changes any flag bits. The original standalone callers and nominal
declarations remain unverified; the names describe the physical contract.

Both three-instruction, 13-byte spans have INT3 bytes immediately before
and after them. Full-image raw DWORD window and executable E8/E9 scans
found no entry or interior references. The independent dynamic caller
compiles ordinary C++ float assignments to the native receiver and
stack argument convention. Both complete primary PE/MAP/PDB contributions
match strictly in the fresh cold VC9 build with zero linked fields.

The real CRT fixture checks both axes, nine float payloads (including
signed zero, quiet NaNs, infinity and a subnormal) and five unrelated
flag patterns. All 90 combinations preserve every other VM byte and
both guards. No original executable or diagnostic image is executed.

    scripts/repo-python scripts/build-match-unit.py --unit set-scene-animation-offset-x --unit set-scene-animation-offset-y
    scripts/repo-python scripts/compare-linked-function.py --unit set-scene-animation-offset-x
    scripts/repo-python scripts/compare-linked-function.py --unit set-scene-animation-offset-y
    scripts/repo-python scripts/test-scene-animation-offset-controls.py
