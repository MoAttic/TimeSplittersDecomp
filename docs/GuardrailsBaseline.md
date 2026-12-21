# GuardrailsBaseline

This page is normative. The key words MUST, MUST NOT, SHOULD and MAY are used as in RFC 2119.
Every figure is a count. No byte, name or string of the game is written here.

## Proof

- Every version MUST rebuild to its SHA-256 of record, and `cakeunbake verify` MUST read it so.
- The hashes of record live in `cakeunbake.toml`.

## Budgets

- `cakeunbake lint` counts placeholder names over the files under `src/`.
- The `[guard.budget]` table of `cakeunbake.toml` MUST hold each placeholder at its measured count.
- A budget MUST only go down. A count above its budget MUST fail the lint.
- A cheat rule MUST NOT take a budget. It stays at zero.

## Open work

- Inline assembly, byte index, hex address and pointer offset casts are cheats. They MUST be removed from the source.
- Every unit extern MUST move into the header of its owner.
- Every public function and struct MUST gain a `@behavior` docblock.
- A phase counts as done only when every phase before it is done.
