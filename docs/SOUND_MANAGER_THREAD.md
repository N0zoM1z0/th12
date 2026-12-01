# Sound-manager setup worker

The address-taken entry004530E0..00453118 is an independent57-byte setup worker
that was omitted from the provisional inventory. Its new candidate has a
separate reviewed boundary and an indeterminate origin decision. Source names,
zero-argument WINAPI spelling and TU organization are reconstruction choices;
there is no verified original symbol or archive provenance.

## Boundary and callback protocol

The original Japanese1.00b target passed `verify-target.py` before this review.
The repository-local read-only Ghidra `review_span` export attested the complete
mapped target and reported57 decoded bytes, no external interior references,
three preceding INT3 bytes and seven following INT3 bytes. Independent pinned
Capstone recursive traversal reaches all14 instructions, both loop branches
and the final RET, with no skipped or unknown bytes. Fixed control destinations
decoded from existing candidate extents and raw interior-pointer values add
no incoming interior entry. The analyzer project and target were not changed.

StartSoundManager takes this entry's address in its CreateThread argument at
00452FF4 (immediate field00452FF5). It still supplies the global manager as the
Win32 thread parameter. The worker never reads that stack argument or an input
register, and its final instruction is plain RET, with no RET4 and no explicit
EAX result. Its only normal call result, from SetupSoundManager, is ignored.
The prior `DWORD WINAPI(void *)` declaration overstated its observed contract.

The maintained declaration is `void WINAPI SoundManagerThread()`, with an
explicit conversion to LPTHREAD_START_ROUTINE at the actual CreateThread
boundary. This represents the zero-argument/native-return protocol without an
unused source formal or invented result. Plain RET alone cannot distinguish
zero-argument cdecl from zero-argument stdcall or establish the original nominal
type. Windows callback execution and thread-exit status remain runtime
obligations; static comparison of the cast does not settle them.

## Global state and lifetimes

The worker reads the startup HWND from global manager+528C and invokes the
actual SetupSoundManager with the global manager and that HWND in ECX/EDX.
It ignores setup success/failure. It then tests the global stop state at+5288:
while that value is exactly0, call Sleep(1) and re-read it. Any nonzero value
ends the wait, including both normal stop1 and cancellation2. Finally publish
finished1 at+5290 and return. Do not publish completion immediately after setup,
change the wait into a cancellation-only test, or synthesize a status return.

The native ESI save and Sleep-IAT load occur only on the wait path; the initial
nonzero-state path skips both. Preserve complete control-flow destinations and
that delayed save in comparisons. No atomics, volatile fields, barriers or
additional synchronization are inferred from this plain native storage.

## Selected producer graph

The new diagnostic root supplies independent setup and loader/parser/log inputs,
the actual worker, and the address-taking startup. Startup stays a normal support
object, preserving the external callback boundary; the primary format provider
and RET-only traces likewise retain their existing normal boundaries. The new
worker has seven actual linked fields: HWND, manager address, Setup call, two
stop-state reads, Sleep IAT and finished publication. These bindings retain the
actual native destinations and calling conventions. Never run the anchor image.

The selected cold primary PE/MAP/PDB worker now compares all57 bytes and all7
fields with zero differences and is accepted exact. The corrected startup also
passes its complete canonical66-byte normal-COFF comparison with all8 actual
relocations, and its full linked support contribution remains zero-difference.
Both selected producer graphs keep the actual worker57/all7, loader796/all39,
finder71/all1, log211/all12 and normal primary-format272/all3 owners completely
zero-difference. Setup remains787/791/all28/full284 including4 missing bytes;
its strict comparator still rejects it. Neither support comparison nor matching
callback code closes runtime execution of the whole game.

```bash
scripts/repo-python scripts/build-match-unit.py --unit start-sound-manager \
  --unit sound-manager-thread --unit setup-sound-manager
scripts/repo-python scripts/compare-coff-function.py --unit start-sound-manager
scripts/repo-python scripts/compare-linked-function.py --unit sound-manager-thread
scripts/repo-python scripts/compare-linked-function.py --unit setup-sound-manager
```

The first selected unit covers the corrected callback declaration/cast, the
second covers the new worker, and the third covers the real caller context
added to setup. Provider source edits additionally select their own canonical
units; unrelated historical shared-header cohorts need no replay.
