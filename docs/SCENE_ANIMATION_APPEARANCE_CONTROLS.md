# Independent scene animation appearance controls

Four complete native spans at 00402330--00402377 operate on the
established drawing projection of the scene animation VM. The alpha
member writes only the high byte of the primary color at +3BFh.
The full color member writes its complete word at +3BCh. The sprite
getter returns the current pointer at +3F4h, including null. The
dimension setter sets flag bit 3 and writes width +58h and height +5Ch
from two stack floats. No other fields are accessed or changed.

| Address | Operation | Native bytes |
| --- | --- | ---: |
| 00402330 | Set primary alpha | 7 |
| 00402340 | Set primary color | 7 |
| 00402350 | Get sprite pointer | 7 |
| 00402360 | Set width and height, mark scale/size flag | 24 |

Each span terminates in RET (RET8 for dimensions) and is surrounded by
INT3. Full-image DWORD-window and executable E8/E9 scans found no
external entry or interior reference. Original standalone callers and
nominal declarations remain indeterminate. The derived appearance view
adds no data to the existing drawing projection, and the member
assignments retain the private EAX receiver and CL/ECX value. The two
remaining operations use ordinary typed C++ accessors.

All four fresh selected pinned VC9 /GL complete primary PE/MAP/PDB
comparisons pass with zero differences and no linked fields. The real
CRT fixture checks 60 alpha/color writes, three sprite pointer patterns
and 324 dimension combinations including signed zero, quiet NaNs,
infinities and subnormal values. Every case checks the entire physical
VM storage and both guards (387 cases total).

    scripts/repo-python scripts/build-match-unit.py --unit set-scene-animation-alpha --unit set-scene-animation-color --unit get-scene-animation-sprite --unit set-scene-animation-dimensions
    scripts/repo-python scripts/test-scene-animation-appearance-controls.py
