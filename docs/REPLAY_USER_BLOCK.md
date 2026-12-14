# Replay USER trailer header

The complete native owner at 0043C910 is a DWORD signature store followed
by RET (7 bytes). Adjacent INT3 and mapped entry/interior reference scans
bound the extent. The original nominal declaration and callers are not
established.

The header view describes the 12-byte prefix observed in replay slot
serialization: USER signature at +0, total block length at +4, type at
+8 and three reserved bytes. The standalone initializer only writes the
signature; it must preserve the length, type, reserved bytes and adjacent
storage. Cold VC9 /GL comparison proves all 7 bytes and zero linked
fields, and the real CRT fixture checks all 256 byte patterns and guards.

    scripts/repo-python scripts/build-match-unit.py --unit initialize-replay-user-block-signature
    scripts/repo-python scripts/compare-linked-function.py --unit initialize-replay-user-block-signature
    scripts/repo-python scripts/test-replay-user-block.py
