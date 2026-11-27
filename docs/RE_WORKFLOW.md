# Reconstruction workflow

Select the active batch and package from the [roadmap](RE_ROADMAP.md) and current
handoff before selecting functions. Reconstruct its missing dependencies first;
retain unrelated exact contexts. The roadmap separates a usable dependency
contract from strict exact acceptance and defines the handoff between batches.

1. Verify the canonical TH12 target and inspect the current handoff and relevant
   ledger rows. Query the attested project for complete body ranges, callers,
   neighbors, tables and data references.
2. Review the candidate boundary and origin. Ghidra's initial min/max span may
   contain gaps or miss tails. Record uncertainty instead of promoting it.
3. Write natural low-level C/C++; numeric names are fine while meaning is open.
   Compare the first complete source early. Select normal COFF or linked `/GL`
   from the concrete code-generation question, with explicit flags.
4. Record a complete recipe in `config/match-units.toml`, including all source
   inputs, owned extent and target bindings. Keep near matches as frontiers.
5. Cold-build and compare the entire selected owner. Only zero differences with
   complete bindings justify updating exact ledgers. Replay affected consumers
   when an interface or shared input changes.
6. Record useful findings and failed hypotheses in the knowledge base. Regenerate
   progress when ledgers change and leave a concise handoff and local checkpoint.

`functions.csv` holds provisional candidates and maintained source links;
`function-boundaries.csv` holds boundary review; `function-origins.csv` holds
origin/disposition; `implemented.csv` and `reccmp-functions.csv` hold source
mappings; `matches.csv` holds accepted complete exact owners. Keep them distinct.

Inventory export is a bootstrap operation. Once review/source work exists,
export candidates separately rather than replacing maintained records.

The phase order follows TH10: exact historical-toolchain owners, faithful
Windows i386 product closure, semantic work using original and reconstructed
products as runtime Oracles, then portability. None of the later phases is a
prerequisite for a bounded exact owner, and exact owners alone do not close them.
