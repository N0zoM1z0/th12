# Session host drawing and display helpers

`InitializeSessionHost` registers two distinct draw callbacks. The priority-59
adapter at `0041F8E0` calls `DrawSessionHostHud` at `0041EFB0`. The priority-44
adapter at `0041F8F0` calls the 2,191-byte `DrawSessionHostOverlay` at
`0041F040`. The latter adapter is three instructions, with `CC` padding on
both sides. The only raw entry address is the immediate at `0041D37F`; the
whole-image raw and executable branch scans find no incoming interior target.
Boundary review does not identify an original type or author.

## Two distinct draw owners

The HUD draws two eight-VM banks in sequence. Draw the final VM only when the
master has a selected actor and neither actor flag 0 nor flag 5 is set. The
renderer is reacquired for each draw rather than using the original capture.

The overlay's order is independent of the update callback:

1. Look up the bonus ID at host `+0x6CAC`. A miss clears it; a hit retrieves
   the same slot again with the captured renderer for its alpha. Queue the
   grouped raw bonus at (224, 200) and restore the ASCII controls.
2. An active distortion effect at `+0x6CB4/+0x6CB8` supplies its own alpha.
   Without a distortion owner, clear the active word, release the current ID
   and then clear the ID. With an effect VM, draw elapsed seconds (capped at
   999), live frame-derived hundredths and the decoded best time in grey.
3. Draw black and offset white progress rectangles from the current bar
   ratio, then up to four independently colored marker bars. Marker width
   uses the smaller of the displayed ratio and marker position. Draw the
   auxiliary VM bank after all rectangles.
4. Stamp queued score glyphs with the primary VM's alpha. For ordinary play
   combine the score and continue-count suffix; the archived-stage branch
   takes the larger of the stored and displayed score and a zero suffix.
   Draw power, its fractional digits and limit at their separate positions,
   then grouped graze and count. The last conditional pair draws the selected
   actor timer's embedded digit VMs and queues its separator and fraction.
   Restore color, scale and text controls after the respective branches.

`QueueAsciiGroupedNumber` at `00401610` uses the actual 256-byte-buffer queue
entry and signed thousand/million/billion formatting branches. It is not the
immediate text routine at `004021A0`: the latter has a different consumer and
no billion branch. `ReadSessionDistortionBestTime` at `0041D0B0` validates
both fields against the stored checksum. An invalid result writes 999 then
99; a valid result decodes a second sample of the same owner's encoded word.

## Selected comparisons

All sizes below are candidate/native. The primary graph keeps the real host
registration, queued-number and time helpers, ASCII request queue and
formatter, VM renderer, lookup and rectangle drawing. Keep the renderer
reads in the VM loops: with the real renderer but no live loads, VC9 binds
it to one global and loses the three HUD renderer operands. For the bonus
lookups, retain the opposite contract: take one renderer snapshot and use
it for both lookups. The focused CRT program tests the real ASCII requests and time
arithmetic; animation rendering, VM lookup and rectangle submission are
fixture boundaries, not runtime parity claims.

| Owner | Candidate | Linked roles and remaining work |
| --- | --- | --- |
| Overlay | 2,045/2,191 | Native stack receiver and aligned frame recovered, but frame `0x44` instead of `0x2C`. All 25 calls and 96/97 absolute roles; the 500.0 temporary X is overwritten before submission and not emitted. |
| HUD | 125/142 | Native EBX input, three draw calls and all four absolute operands. Renderer still in ECX instead of on the stack. |
| HUD adapter | **10/10 exact** | The real drawing graph restores the native EBX worker call. One field and zero differences in the complete cold owner. |
| Overlay adapter | **7/7 exact** | Still exact in the independent normal-COFF recipe and zero differences in the actual rendering graph. The worker is not exact in either context. |
| Grouped queue | **260/260 exact** | The native leading groups also take modulo 1,000. All twelve fields and zero differences in the cold primary owner and in the actual drawing graph. |
| Best time | 196/158 | Both samples share one global linkage field. Split quotient/remainder control gives 214 bytes, or 155 with `/Os`, but the latter still passes both destinations on the stack rather than preserving EBX for hundredths. |

The earlier anchored overlay moved from 2,015 to 2,031 bytes when retaining
the live power-row offsets, recovering all three `7.0` absolute operands.
Sharing the disjoint bonus-vector/bar rectangle home is physically justified,
but the tested source removes the aligned frame in both graphs. It is not
selected. Changing the grouped-number branch shape before restoring the two
leading remainders expanded to 310 bytes (245 with `/Os`), without matching.

```bash
scripts/repo-python scripts/build-match-unit.py --unit draw-session-host-overlay
scripts/repo-python scripts/compare-linked-function.py --unit draw-session-host-overlay
scripts/repo-python scripts/build-match-unit.py --unit session-host-overlay-callback
scripts/repo-python scripts/compare-linked-function.py --unit session-host-overlay-callback
scripts/repo-python scripts/compare-linked-function.py --unit session-host-draw-callback
scripts/repo-python scripts/build-match-unit.py --unit queue-ascii-grouped-number
scripts/repo-python scripts/compare-linked-function.py --unit queue-ascii-grouped-number
scripts/repo-python scripts/test-session-host-update.py --host-drawing
```
