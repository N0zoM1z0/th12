# Independent menu selection controls

Six native spans operate on the existing MenuSelectionView storage. The
34-byte default initializer writes the same five fields in the same order
as the existing TitleMenuSelectionView constructor, leaving the previous
selection, saved stack words and excluded array untouched. The original
nominal constructor declaration is not established by this standalone
entry.

| Address | Operation | Native bytes |
| --- | --- | ---: |
| 0040F7C0 | Enable wrapping | 11 |
| 0040F7D0 | Move by -1 through actual MoveMenuSelection | 8 |
| 0040F7E0 | Move by +1 through actual MoveMenuSelection | 8 |
| 0040F7F0 | Set count | 4 |
| 0040F800 | Read current selection | 3 |
| 0040F840 | Restore default depth/current/excluded count/wrap/count | 34 |

All six complete native spans end in RET and are delimited by INT3.
Full-image DWORD-window and executable E8/E9 scans found no external
entry or interior references. The two movement wrappers directly call
00464970; their EAX result follows the actual selection helper. Original
standalone callers, nominal declarations and production TU remain unknown.

The shared cold graph links the real MoveMenuSelection source, with a
dynamic amount input in the caller to retain that service's full argument
contract. Five owners match on the first build. The initial ordinary free
count setter reverses the native receiver/value registers; a nonvirtual
member assignment on the existing MenuSelectionView restores the EAX
receiver and ECX value without changing storage or compiler options.
The free forwarding wrapper is only a source API, not an extra native
match. All six full primary PE/MAP/PDB cold comparisons pass with zero
differences and both actual movement call bindings. This does not assert
that the lower movement helper is itself exact in this graph.

The real VC9 CRT fixture passes 40 cases: seven signed word patterns for
wrap/count/current/default operations, twelve one-step movement cases
including wrap, clamping, excluded entries and nonpositive counts, and
complete storage and guard preservation. Default restoration is also
checked twice for each pattern.

    scripts/repo-python scripts/build-match-unit.py --unit enable-menu-selection-wrap --unit move-menu-selection-previous --unit move-menu-selection-next --unit set-menu-selection-count --unit get-menu-selection-current --unit reset-menu-selection-defaults
    scripts/repo-python scripts/test-menu-selection-controls.py
