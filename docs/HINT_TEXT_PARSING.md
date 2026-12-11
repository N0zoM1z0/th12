# Hint/Tips text parsing

The verified 1.00b owner424240 parses the physical HintDataInf allocation
(88h) and its two arrays of stage list heads. The four independent helpers
are recovered in HintTextParsing.cpp. Nominal original types, production
translation units and origin attribution remain unknown.

| Helper | Native bytes | Cold bytes | Outcome |
| --- | ---: | ---: | --- |
| LookupHintKeyword4241B0 | 83 | 83 | Exact, zero linked fields and zero differences |
| TrimHintText424B50 | 116 | 103 | Strict extent rejection |
| SplitHintLine424B00 | 75 | 75 | Strict field-offset rejection |
| ReadHintLine424A20 | 210 | 222 | Strict extent rejection |

The table search returns the first case-sensitive matching value, otherwise
zero (also for nonpositive count). Native EBX name, EDI table and stack
count are all recovered through ordinary C++ and a genuine independent
caller context. Actual parser424240 uses counts3 and61. The boundary ledger
already accounts for the complete owner and its internal alignment.

Trim removes only spaces, tabs, LF and CR. Leading whitespace is removed
by repeated forward shifts including the terminator; trailing whitespace
is replaced with zero. The source uses defined overlapping memmove rather
than pretending the native inline copy is a separate CRT call in the ledger.
Split copies the line, separates at the first colon, trims both halves,
and returns the value pointer (or key pointer if no colon). It leaves the
previous value untouched for colonless lines.

Read clears 1000h bytes and searches LF before CR, caps delimiter-bounded
copy at FFFh, advances the cursor by the full consumed span, skips consecutive
CR/LF, removes hash comments and trims, repeating for blank lines. In the
no-delimiter path it copies the entire remaining count, sets it to zero,
and does not advance the cursor, trim, or remove comments. These are native
contracts, not a claim of safe behavior for unterminated/oversized inputs.

The complete cold selected helper graph includes actual text/CRT owners;
only the table lookup is accepted exact. No original runtime equivalence
or synthetic table/assembly/padding credit is claimed.
