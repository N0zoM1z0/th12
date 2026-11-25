# Shared tools and isolated state

TH12 uses the existing local shared-runtime runner through the ignored
`.tools/factory-runtime.py` link. This is a local process wrapper, not a
requirement to connect an MCP service or run a Factory workflow.

`bootstrap-local-tools.py --from-repository PATH` attaches existing Ghidra, JDK,
Capstone, VC9 and NTLM-helper payloads, verifies their locks, generates forwarding
wrappers and creates a fresh TH12 owner token. It refuses conflicting existing
selections. The shared runner's Wine installation must already be provisioned.
No global package, service or MCP configuration is changed.

| Immutable payload | Selected version |
| --- | --- |
| MSVC compiler / linker | VC9 RTM 15.00 / 9.00.21022.08 |
| Windows SDK RC | 6.0.5724.0 |
| Ghidra | 12.1.3 |
| Temurin JDK | 21.0.12.1+1 |
| Capstone | 5.0.6, wrappers and native decoder hash-pinned |
| NTLM helper | Private pinned Ubuntu winbind extraction, no daemon |

The existing VC9 payload is selected from the operator's provisioned TH11
checkout. This is file reuse only: TH12 independently selects the compiler from
its own PE/Rich evidence and checks the actual files against its own lock.
Keep that payload path available or explicitly attach an identical installation.
The historical compiler repository declares no license; its files remain private.

| Mutable state | TH12-owned location |
| --- | --- |
| Compiler Wine prefix | `.tools/wineprefix-msvc900/` |
| Original-game Wine prefix | `.tools/wineprefix-runtime/` |
| Analyzer project | `ghidra-project/TH12` |
| Analyzer home/cache/temp | `.analysis/factory-runtime/ghidra/` |
| Game settings and scores | `game/` |
| Probe artifacts | `build/` |

The compiler wrapper clears displays and runs without a GUI. Title capture uses
Xvfb explicitly. The repository lock serializes compiler and analyzer work;
Java uses a 768 MiB heap and one active CPU. Shared runtimes validate prefix
ownership. Never copy another game's prefix or project to save initialization.
