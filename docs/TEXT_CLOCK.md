# Text workspace and frame clock

The TH11 text-workspace and frame-clock algorithms transfer as ordinary VC9
C++. Their target entries and complete extents are independently reviewed:

| TH12 entry | Extent | Source owner |
| --- | ---: | --- |
| `0x0044D5B0` | 105 | `ReleaseTextSurface` |
| `0x0044D640` | 396 | `CreateTextSurface` |
| `0x0044E4D0` | 346 | `InitializeTextResources` |
| `0x004508B0` | 260 | `GetFrameClockSeconds` |

Complete body ranges, references, calls and neighbors have no external interior
entry. Creation has two code ranges and three intervening alignment bytes;
all 396 bytes belong in the comparison. Ledger status determines exact credit.
Original authorship, original class names and production TU boundaries remain
indeterminate.

## Text layout and data

The workspace at `004B0D48` contains 256 noise bytes followed by format +100,
width/height +104/+108, image length +10C, pitch +110, DC +114, previous bitmap
+118, bitmap +11C and pixel pointer +120. Release restores the selected bitmap,
deletes DC/bitmap and clears the observed handles, dimensions and format.
Creation builds a top-down BITMAPV4HEADER with width 1024, physical height -65,
logical workspace height 64 and image length pitch * 64. Preserve those exact
values and the native format-selection/failure behavior.

The target table at `004AEB20` has six 24-byte format records and a -1 sentinel:

| D3DFORMAT | Bits | Alpha | Red | Green | Blue |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 22 | 32 | 0 | 00FF0000 | 0000FF00 | 000000FF |
| 21 | 32 | FF000000 | 00FF0000 | 0000FF00 | 000000FF |
| 24 | 16 | 0 | 00007C00 | 000003E0 | 0000001F |
| 23 | 16 | 0 | 0000F800 | 000007E0 | 0000001F |
| 25 | 16 | 00008000 | 00007C00 | 000003E0 | 0000001F |
| 26 | 16 | 0000F000 | 00000F00 | 000000F0 | 0000000F |

Initialization tries format 26 then 21, generates 256 noise bytes from the
independent random state at `004CE568`, and creates four GDI fonts. The random
critical section is runtime slot 10, agreeing with the existing runtime view.
The CP932 face strings at `004A245C` and `004A246C` decode to `ＭＳ ゴシック` and
`ＭＳ 明朝`. Large fonts use height 32 and weights 400/600; small fonts use height
15 and weight 700. Handles bind to `004CE554`, `004CE550`, `004CC54C` and
`004B453C`. The read-only table and string contents were inspected independently;
no data-owner reconstruction is implied by referring to them.

## Frame clock

The clock takes runtime critical section slot 5. A nonzero signed 64-bit
frequency at `004CF408` selects QueryPerformanceCounter, subtracts the counter
base at `004CF410`, divides by frequency and subtracts the double origin at
`004CF448`. It lowers the origin if the computed seconds move backwards.

The zero-frequency branch uses timeGetTime and retains the native operation
order: compare its converted value against origin, optionally store it there,
then compute `(value - origin * 1000.0) / 1000.0`. The unsigned conversion's
2^32 constant and double 1000.0 pool values were checked in TH12. This source
preserves the fallback arithmetic rather than replacing it with a new clock.

## Comparison context

The small text probe initializes and releases the workspace; the clock probe
observes two independent calls. Canonical recipes bind the complete primary
PDB contribution, PE/MAP/PDB identity, every source/header/tool/producer receipt
and all decoded linked fields. The GDI, performance-counter, multimedia-clock
and critical-section references resolve through the target's actual IAT.

Private target/data reviews, cold logs and canonical reports are under
`.analysis/text-clock/`; artifacts are `build/match-linked/TextSurface`,
`TextResources` and `FrameClock`. These graphs are diagnostic and non-runnable.
Font rendering, runtime timekeeping equivalence and the full native product
remain separate validation work.
