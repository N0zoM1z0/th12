# Independent frame clock and power settings owners

Two complete standalone functions use the established clock and
saved power-setting cells, without changing the existing main loop or
the independently exact locked GetFrameClockSeconds at 004508B0.

| Address | Operation | Native bytes |
| --- | --- | ---: |
| 00450020 | Restore saved power settings, enable IME | 62 |
| 004509C0 | Read frame clock without lock | 124 |

The restoration issues three real SystemParametersInfoA calls in
screensaver/low-power/power-off order, each loading its own live saved
word and passing null data with SPIF_SENDCHANGE. It ignores all three
return values, then calls WINNLSEnableIME with null window and TRUE.
The clock independently selects a nonzero signed 64-bit performance
frequency or the unsigned multimedia tick fallback. For the fallback
it converts ticks to seconds *before* comparing with the origin,
unlike the distinct locked clock's fallback expression. Both branches
lower the origin only for an ordered earlier sample, then subtract it.
No additional lock, API failure policy or clock state is introduced.

Both full native owners end in RET, with immediately adjacent INT3.
Executable E8/E9 scans find no exterior entry/interior references.
The raw DWORD scan finds three false positives in the power span:
the unaligned window at 0046B0C2 crosses table fields, and the raw
file offsets 9C51Ch/9C522h lie in UTF-16 KERNEL32 text. No such
windows occur for the clock. Original standalone callers, nominal
declarations and production TU remain indeterminate.

The fresh selected pinned VC9 /GL linked-PE power graph replays all
62 bytes and five linked fields with zero differences. The clock's
first /GL producer emits 130 bytes, introducing a dynamic alignment
prologue/epilogue around the otherwise matching body. Packed aggregate
and DWORD-array counter controls do not eliminate that difference and
are not retained. The ordinary non-LTCG VC9 normal-COFF recipe
replays all 124 bytes with all eleven relocation fields and no
differences. No fabricated ABI declarations, padding or assembly.

The real VC9 CRT fixture calls both actual source owners. Explicit
test-only API observation boundaries avoid any host settings changes
and supply deterministic clocks. Two restoration cases check order,
live saved-word reloads, ignored failure returns and IME publication.
Nine clock cases exercise both branches, backwards origins, a
frequency requiring its high word, unsigned ticks above INT_MAX and
tick wrap. All eleven cases pass. No original-game execution or
unrestricted real-time behavior is claimed.

    scripts/repo-python scripts/build-match-unit.py --unit restore-frame-clock-power-settings --unit get-unlocked-frame-clock-seconds
    scripts/repo-python scripts/compare-linked-function.py --unit restore-frame-clock-power-settings
    scripts/repo-python scripts/compare-coff-function.py --unit get-unlocked-frame-clock-seconds
    scripts/repo-python scripts/test-frame-clock-independent.py
