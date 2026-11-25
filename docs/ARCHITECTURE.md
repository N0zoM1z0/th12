# Observed architecture

The pinned executable is a fixed-base Windows PE32 i386 GUI image with four
sections. `config/target.toml` records its observed section table, Rich stream
and full mapped-text identity. These are binary facts; subsystem ownership has
not yet been reviewed.

| Area | Current evidence |
| --- | --- |
| Startup | PE entry `0x0046E81D`; CRT/game entry split requires review |
| Input | Imports from DINPUT8 and USER32 |
| Graphics | Imports from d3d9, d3dx9_40 and GDI32 |
| Audio/time | Imports from DSOUND and WINMM |
| Assets | Original `th12.dat` and `thbgm.dat` copied privately |
| Compiler/runtime | VC9 Rich records plus mixed historical library records |
| Recovered core | Keyboard/repeat, angles, score insertion, replay primitives and Pbg streams; see [recovery notes](BORROWED_CORE.md) |
| Remaining function owners | Most initial Ghidra candidates still need boundary/origin review |

Export provisional metrics with `scripts/repo-python scripts/ghidra.py
architecture`; outputs under `.analysis/architecture/` include function metrics,
call edges, global/string references and sparse body ranges. Use them to choose
a bounded owner, then inspect its full extent and references before naming a
subsystem. Neighboring TH10/TH11/TH128 layouts supply hypotheses only.

The complete native build graph remains empty in `config/build.toml`. Data
owners, startup, resources, imports, libraries, object order and production TU
partitions must be recovered before a reconstructed game can be linked.
