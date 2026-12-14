# Independent session resource flag controls

Five native spans operate on the 32-bit word at settings +A0h. In the
global session settings instance this physical word is the existing
g_StageResourceFlags at 004B0CE0. The independent view does not create
another global or change the existing settings allocation.

| Address | Operation | Bytes | Cold comparison |
| --- | --- | ---: | --- |
| 004230E0 | Write bit 3 from input bit 0 | 23 | Exact |
| 00423100 | Write bit 1 from input bit 0 | 19 | Exact |
| 00423120 | Write bit 0 from input bit 0 | 22 | Exact |
| 00423140 | Return bit 1 as 0/1 | 12 | Exact |
| 00423160 | Clear bit 2 | 8 | Exact |

Each span has an adjacent INT3 before and after its terminal return.
Full-image DWORD-window and executable E8/E9 scans found no external
entry or interior reference. Original independent callers and nominal
declarations remain unknown.

The explicit XOR-mask member implementations of bits 3 and 1 first
produced 26 and 22 bytes, with ECX receiver/EDX input rather than the
native EAX receiver/ECX input and a different load/store sequence.
Ordinary unsigned one-bit member assignments in a checked union view
recover both the native private calling conventions and the complete
XOR-memory instruction sequences. The existing bit-0 word update,
bit-1 query and bit-2 clear remain exact in the same fresh pinned
VC9 /GL producer. All five complete primary PE/MAP/PDB comparisons
report zero differences, with no linked fields.

The real VC9 CRT fixture checks 11 initial flag words, seven unsigned
input patterns including values other than 0/1, all three assignment
bits, the read-only query and repeated bit-2 clear: 242 cases with
full storage and guard preservation. No original game or diagnostic
image is executed.

    scripts/repo-python scripts/test-session-resource-flag-controls.py
