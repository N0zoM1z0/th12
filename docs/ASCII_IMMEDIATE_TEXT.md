# Immediate ASCII formatting and drawing

FormatAndDrawAsciiText4020A0..40219D has natural source as the variadic
AsciiSceneView::DrawTextFormat member in AsciiImmediateText.cpp. Its complete
254-byte cold primary PE/MAP/PDB owner passes strict comparison: all four linked
fields and every byte have zero differences. No register declaration, padding,
local-order pragma or target-code copying is used.

## Request construction and live reads

The maintained source owns a256-byte formatting buffer and one uninitialized
138h AsciiQueuedText on the stack. Format with the real vsprintf, copy the
resulting NUL-terminated string, then stamp the supplied position and current
scene options. The source reproduces native request+0, formatting buffer+138h,
cookie+23Ch and the aligned240h frame. Those physical offsets and exact bytes
do not uniquely prove the original nominal buffer capacity or local spelling.
The analyzer's260-byte buffer hypothesis is not an additional accepted field.

| Request offset | Supplied value |
| --- | --- |
| 100..108 | Raw supplied position XYZ |
| 10C | Scene18F80 color |
| 110/114 | Scene18F84/18F88 scales |
| 118 | Untouched |
| 11C | Scene18F8C flags |
| 120 | Scene18F98 font |
| 124 | Scene18F94 shadow option |
| 128/12C | Scene18F9C/18FA0 options |
| 130/134 | Scene18FA4/18FA8 horizontal/vertical alignment |

All option and position reads occur after formatting. Do not snapshot them
before vsprintf, zero the whole request, truncate the string, or substitute a
literal-format adapter. The legacy color field is still named selectedIndex
in the shared physical view. No unrelated field renaming is needed here.

Pass the actual owner and stack request to DrawAsciiTextRequest4018F0. This path
does not append to the queue, check its capacity/count, or select a camera.
The queued pass's camera/selector protocol remains a separate operation. The
callee may change the live scene, but the current stack request has already
captured its options. The source adds no lifetime beyond the direct call.

## Boundary, inputs and origin

Independent canonical decoding covers57 instructions and all254 bytes. Eleven
preceding and two following INT3 bytes separate both neighbors. The attested
read-only analyzer agrees on4020A0..40219D and reports no exterior interior
reference; independent raw direct-reference scanning finds none either.

The six real callers are402275,44A546,44A568,44A59F,44A669 and44A7E3. Their
native owner/position inputs are ESI/EDI, with format/varargs on the stack and
caller cleanup. A genuine independent-input caller graph recovers these roles
and the eight-byte-aligned frame naturally. No caller consumes the result;
the void member models that use, without proving the original nominal type.
Original names, authorship, nominal class spelling and production TU remain
indeterminate. TH10's queued formatter is an algorithmic comparison only; its
512-byte buffer and VC7.1 build/profile are not copied to TH12.

The exhaustive fixed fields are cookie DIR32 at13 to4AD138, real CRT vsprintf
REL32 at43 to46CAD8, actual request renderer REL32 at232 to4018F0 and compiler
cookie-check REL32 at246 to46C932. The request provider remains a complete
source-present frontier; its two-stack-input/RET8 contract is preserved. A
primary's exact result does not establish lower rendering or whole-game closure.

## Scoped replay and source examples

The immediate, request, glyph, pass and overlay units share the actual caller/
provider graph. The root adds independently supplied position/format inputs and
passes meaningful dynamic formatting words. Shared source/probe changes select
these five owners. A nonvirtual member declaration adds no field or vtable slot;
unchanged queue/callback/camera historical cohorts need no replay for that
header declaration alone.

```bash
scripts/repo-python scripts/build-match-unit.py --unit format-and-draw-ascii-text \
  --unit draw-ascii-text-request --unit bind-ascii-glyph-sprite \
  --unit draw-ascii-text-pass --unit draw-ascii-text-overlay
scripts/repo-python scripts/compare-linked-function.py --unit format-and-draw-ascii-text
scripts/repo-python scripts/compare-linked-function.py --unit draw-ascii-text-request
scripts/repo-python scripts/compare-linked-function.py --unit bind-ascii-glyph-sprite
scripts/repo-python scripts/compare-linked-function.py --unit draw-ascii-text-pass
scripts/repo-python scripts/compare-linked-function.py --unit draw-ascii-text-overlay
scripts/repo-python scripts/test-ascii-immediate-text.py
```

The two-source real-CRT driver executes the actual new formatter with an
explicit request-boundary fixture. It passes mixed integer/string/double
formatting, Shift-JIS bytes, signed-zero/NaN position bits, empty and255-byte
strings, every initialized option, full/negative queue counts without queue
mutation, and nested stack-request independence. Controlled real-CRT %n cases
prove late color/flags/font/position/scale reads; count-format output is enabled
only in this test process. The fixture never reads untouched request118 or
uses a dangling request pointer. These examples do not execute the lower
renderer, a constructor, a diagnostic anchor image or original-game frames.
The existing request/pass/overlay fixture-backed sources are unchanged.
