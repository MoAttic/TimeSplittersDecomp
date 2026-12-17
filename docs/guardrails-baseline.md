# Clean code guardrail baseline

Measured with [CakeUnbakeFramework](https://github.com/MoAttic/CakeUnbakeFramework) at `148cbdb98222` and its PlayStation 2 plugin, over the tree at `094c2e2`, with `make check-all`, `make report`, `make lint` and `make phase`. Every figure is a count. No byte, name or string of the game is written here.

## Proof

Every version rebuilds to its SHA-256 of record, and `cakeunbake verify` reads it so.

- us-2.0: `19f3adca55a338d75ec7acbf56a808ec1a3e62eb567971867a7d38e1e39938c2`
- us-1.1: `68f6497d79d9aa6e03843d6d2cd79925fa59d038a8a831f92772b50c2f966aa8`
- eu: `4f7733232ce5ce2d69a4892180b2879cb48fd0e10b48c2d78063168b354493eb`

## Functions

As `make report` writes them to `build/<v>/functions.tsv`. Exact functions have C that gives their bytes back. Fuzzy functions have C, and the build still takes their assembly. Unmatched functions have no C yet.

- us-2.0: 2,165 exact, 486 fuzzy, 18 unmatched, of 2,669
- us-1.1: 2,122 exact, 479 fuzzy, 17 unmatched, of 2,618
- eu: 2,165 exact, 486 fuzzy, 18 unmatched, of 2,669

## Placeholders

`cakeunbake lint` counts these over the 252 source files under `src/`. The `[guard.budget]` of `cakeunbake.toml` holds each one at this count, so a count only goes down.

- `unk`: 2,787
- `func_`, `D_`, `sub_`, `LAB_`, `code_` and `INCLUDE_ASM`: 0 each

`cakeunbake phase` reads 0 `func_` or `D_` names among the functions and data of the maps.

## Lint findings

10,491 errors in 252 files. The SDK code under `src/lib/` holds 3,605 of them and the game code holds 6,886.

- Header ownership, `header.unit-extern` (an `extern` in a source file instead of the owning header): 3,156 (lib 629, game 2,527)
- Header ownership, `header.owner` (a function another unit calls that no header declares): 974 (lib 230, game 744)
- Header ownership, `header.duplicate` (a prototype in two headers): 0
- Cheats, `cheat.inline-asm` (inline assembly, 420 of them the `.include` of the assembly a unit still takes): 6,087 (lib 2,745, game 3,342)
- Cheats, `cheat.pointer-offset` (a raw pointer offset cast that stands in for a struct member): 64 (lib 1, game 63)
- Naming, `naming.function` (a function name that is not camelCase): 210, all in game code
- Naming, `naming.type` and `naming.file`: 0

The tree holds two headers, so header ownership is the largest piece of work the guardrails name.

## Phases

- Phase 0 hints: done, 3 of 3 versions dug
- Phase 1 map: open, 3 of 3 versions mapped, 0 unmapped units, 99.33% of 7,956 functions have source
- Phase 2 recipe: open, 0 steps pending, 0 placeholder names
- Phase 3 guard: open, 10,491 lint errors in 252 files
- Phase 4 proof: open, 3 of 3 versions match their hash, 6,452 of 7,956 functions exact

A phase counts as done only when every phase before it is done, so Phase 2 stays open behind Phase 1.
