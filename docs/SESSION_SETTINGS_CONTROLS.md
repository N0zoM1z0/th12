# Independent session settings controls

Ten independent native entries at 00423150--0042321B operate on the
established RuntimeSessionStartSettingsView. They preserve the rest of
the settings allocation. The reviewed physical contract is:

| Address | Operation | Native bytes | Cold result |
| --- | --- | ---: | --- |
| 00423150 | Store adjustment +8Ch | 7 | One register byte differs |
| 00423170 | Signed power minimum using step +94h | 15 | Exact |
| 00423180 | Store lives +58h | 4 | One register byte differs |
| 00423190 | Store life fragments +5Ch | 4 | One register byte differs |
| 004231A0 | Truncate double-scaled float (100.0) to +38h | 25 | Exact |
| 004231C0 | Store bomb fragments +64h | 4 | One register byte differs |
| 004231D0 | Store score +4h | 4 | One register byte differs |
| 004231E0 | Store value +9Ch | 7 | One register byte differs |
| 004231F0 | Store continue count +84h | 7 | One register byte differs |
| 00423210 | Clear both transition words +7Ch/+80h | 12 | Exact |

Each complete span is delimited by adjacent INT3 bytes and a terminal RET
(RET8 for the scaled setter). Full-image raw DWORD and executable E8/E9
scans find no standalone entry or interior references.

The native integer setters use EAX settings and ECX value, whereas the selected
ordinary caller context gives ECX settings and EAX value. Reordering
the independent probe's arguments does not change those private ABI
choices. The other three complete owners pass strict cold comparison,
including the two linked fields (double 100 and actual CRT conversion)
of the scaled setter. The seven remaining setters retain natural C++
assignments and frontier status, not exact credit. No fake ABI, assembly
or padding is introduced. Original standalone callers and nominal
declarations remain unknown.

The real VC9 CRT fixture passes 49 signed setter values, 49 signed power
and step combinations including extrema, 11 scaled float examples
(including negative zero, truncation and the 0.01f rounding boundary),
and four repeated transition-clear patterns (113 cases, with two reset
calls per transition pattern). Full settings and guard
storage are checked for each case.

    scripts/repo-python scripts/test-session-settings-controls.py

The selected cold comparison recipes are the ten SessionSettingsControls
units in config/match-units.toml. Only three are in the exact ledger.
