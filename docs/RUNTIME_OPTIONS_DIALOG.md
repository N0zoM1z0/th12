# Runtime startup options dialog

The complete callback at 004518C0--00451A5F is referenced by the actual
RunMainRuntime DialogBoxParamA call, using resource 203. Its extent includes
the four-way absolute dispatch table at 00451A50. The four stacked arguments
and RET16 agree with the Win32 dialog callback contract. Authorship and the
original nominal settings structure remain indeterminate.

The implementation projects the established MainRuntime fields at +1E5h
(window mode), +200h (settings flags) and +B40h (resize/startup flags).
WM_INITDIALOG checks the startup checkbox and one of four radio controls,
then sets the startup-pending bit. WM_COMMAND with low word 208 reads
checkbox 202 and radio controls 204--207 in priority order, preserving
unrelated settings bits. With no checked radio it selects mode zero.
It clears the 60h flag mask, calls EndDialog(IDYES), and intentionally
falls through to WM_CLOSE, including the second EndDialog call. A plain
close changes 40h to 20h only when that mask is exactly 40h. The caller
uses those flags to decide whether to proceed. Other messages and command
IDs are ignored.

The cold pinned VC9 /GL PE/MAP/PDB comparison reports **416/416 bytes,
zero differences**, with all 22 linked fields (17 external fields and
five local table fields). The independent real CRT fixture redirects only
the four Win32 dialog import slots to typed test callbacks and backs the
larger runtime projection with explicit storage. It verifies all four
modes, invalid/no-selection fallbacks, checked/unchecked/indeterminate
checkbox states, radio priority, close masks, callback ordering, two
EndDialog calls on acceptance, unrelated messages, and guard bytes.
The linked match diagnostic is not a runnable dialog; the fixture is
source behavior evidence, not original-game execution.

```sh
scripts/repo-python scripts/build-match-unit.py --unit runtime-options-dialog
scripts/repo-python scripts/compare-linked-function.py --unit runtime-options-dialog
scripts/repo-python scripts/test-runtime-options-dialog.py
```
