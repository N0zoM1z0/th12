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

## First selected comparisons

All sizes below are candidate/native. The primary graph keeps the real host
registration, queued-number and time helpers, ASCII request queue and
formatter. The focused CRT program tests the real ASCII requests and time
arithmetic; animation rendering, VM lookup and rectangle submission are
fixture boundaries, not runtime parity claims.

| Owner | Candidate | Linked roles and remaining work |
| --- | --- | --- |
| Overlay | 2,031/2,191 | 25/25 calls, 96/97 absolute fields. Live Y offsets recover all three `7.0` references. The native temporary 500.0 X is overwritten before submission; the candidate does not emit it. Native stack input and aligned `0x2C` frame differ from EDI and `0x40`. |
| HUD | 127/142 | 3/3 draws, 4/4 absolute fields. Native EBX receiver and loop shape remain open. |
| HUD adapter | 7/10 | The candidate pushes the host instead of using the private EBX receiver. |
| Overlay adapter | **7/7 exact** with normal COFF (10/7 with LTCG) | Complete cold PE/MAP/PDB contribution with one linked field and zero differences. The 2,061-byte worker in this graph is not exact. |
| Grouped queue | 251/260 | All twelve roles. Nested quotient control expands to 310 bytes; `/Os` in that layout shrinks to 245 with different register allocation. |
| Best time | 196/158 | Both samples share one global linkage field. Split quotient/remainder control gives 214 bytes, or 155 with `/Os`, but the latter still passes both destinations on the stack rather than preserving EBX for hundredths. |

```bash
scripts/repo-python scripts/build-match-unit.py --unit draw-session-host-overlay
scripts/repo-python scripts/compare-linked-function.py --unit draw-session-host-overlay
scripts/repo-python scripts/build-match-unit.py --unit session-host-overlay-callback
scripts/repo-python scripts/compare-linked-function.py --unit session-host-overlay-callback
scripts/repo-python scripts/test-session-host-update.py --host-drawing
```
