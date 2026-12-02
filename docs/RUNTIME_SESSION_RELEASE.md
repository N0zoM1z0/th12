# Secondary session release owner

Native `00422770` is a complete 38-byte, 12-instruction no-input cdecl owner with
a plain RET. Its maintained boundary is reviewed with no unexplained extent bytes
and no external interior entry; origin remains indeterminate. Seven replay end
menu sites (`004312A7` .. `00431438`) call it. Its observed effects are clearing
`g_RuntimeSceneLoading` and, when the captured secondary dialogue session exists,
the stdcall destruction `00422290` followed by `operator delete`.

## Native shape

| Offset | Instruction | Binding |
| --- | --- | --- |
| `0x01`/`0x03` | `mov esi,[004B44E8]` | `g_SecondaryDialogueSession` (DIR32 at `0x03`) |
| `0x07`/`0x09` | `mov dword [004CF468],0` | `g_RuntimeSceneLoading` (DIR32 at `0x09`) |
| `0x11`/`0x13` | `test esi,esi` / `je end` | null session skips cleanup |
| `0x16`/`0x17` | `push esi` / `call 00422290` | stdcall destruction, RET4 |
| `0x1B`/`0x1C` | `push esi` / `call 0046CA4F` | `??3@YAXPAX@Z` cdecl operator delete |
| `0x21` | `add esp,4` | delete argument cleanup only |

The global flag store sits between the session load and the null test; the single
captured register serves both cleanup calls, so neither call reloads the cell.
The function is not the five-owner dispatcher `0042F830`: only the secondary
session and the scene-loading flag are touched here.

## Accepted exact unit

`release-secondary-session` in [match-units.toml](../config/match-units.toml)
compiles [RuntimeSessionRelease.cpp](../src/RuntimeSessionRelease.cpp) as a
normal-COFF unit with the maintained `/O2 /Ob1 /Gy /MT /EHsc /Oi` profile. The
cold pinned VC9 comparison is a complete 38-byte owner with all four
relocations (`0x03`, `0x09`, `0x17`, `0x1D`) bound to
`004B44E8`/`004B44E8`, `004CF468`, `00422290` and `0046CA4F`; every byte
replays with zero differences.

The observed behavior does not establish the nominal original function name,
class membership, production TU or authorship. The `DestroyRuntimeSession` body
at `00422290` remains a complete nonexact source checkpoint, so this exact unit
binds its address without granting the callee credit.
