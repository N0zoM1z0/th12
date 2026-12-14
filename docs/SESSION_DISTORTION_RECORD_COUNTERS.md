# Standalone distortion record counters

The independent 21-byte entries at 0040D7F0 and 0040D810 use a standard
ECX receiver and increment signed words at +80h and +84h only when the
old word is below 99999. Values already at or above the limit are not
clamped or rewritten. The physical fields agree with the existing
90h SessionDistortionRecord and with the inline clears/attempts updates
in the reviewed distortion end/start owners. The original standalone
callers and nominal source names are not established; those existing
inline updates remain unchanged.

Both full six-instruction extents end in RET, with adjacent INT3 bytes.
The conditional branches target their respective returns. Full mapped
executable-section E8/E9 scans and whole-image raw absolute scans find
no external entry or interior candidate. Original authorship remains
indeterminate.

Capturing the existing signed counter in a local and publishing the
increment only below the limit gives two complete 21-byte VC9 normal
COFF contributions, zero relocations and zero differences. No artificial
alignment or register directives are used. The real VC9 CRT source
fixture checks both fields, negative and extreme signed values, values
at and above the limit, repeat saturation, and all other record bytes.

```bash
scripts/repo-python scripts/build-match-unit.py --unit increment-session-distortion-clears
scripts/repo-python scripts/compare-coff-function.py --unit increment-session-distortion-clears
scripts/repo-python scripts/compare-coff-function.py --unit increment-session-distortion-attempts
scripts/repo-python scripts/test-session-distortion-record-counters.py
```
