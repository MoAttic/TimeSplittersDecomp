# Contributing to TimeSplitters

## Build

You need GNU Make, Python 3.12 or later, Wine (`wine32` on Debian), MIPS binutils (`mips-linux-gnu-as`, `-ld`, `-objdump`) and [CakeUnbake](https://github.com/MoAttic/CakeUnbake) at the commit the CI pins:

```sh
pip install "cakeunbake @ git+https://github.com/MoAttic/CakeUnbake@4f8f1852c109372e7b6803eb176f58032c4a0eb9"
```

The pin must match `CAKEUNBAKE_PIN` in `.github/workflows/ci.yml`. If that commit lands in CakeUnbake under another SHA, update both.

Extracting from a `.chd` also requires `chdman`.

Place one or more supported disc dumps in `roms/` (`.chd`, `.bin`/`.cue`, `.iso`, or the ELF itself):

- `SLUS_200.90` (USA v2.00, `us-2.0`)
- `SLUS_200.90` (USA v1.10, `us-1.1`)
- `SLES_500.78` (Europe EnFrDeEsIt, `eu`)

```sh
make
```

`make` (same as `make check`) extracts the program from your dump on first run (`make setup`), splits assembly units (`make split`), compiles and links every unit, and runs `cakeunbake verify` to check the built program against the SHA-256 of record. `make check-all` does this for every version. `make toolchain` downloads the pinned C compiler into `toolchain/` and verifies its SHA-256 hash. Override tool paths in `local.mk` (`AS`, `LD`, `OBJDUMP`, `CC`, `PYTHON`, `CAKEUNBAKE`).

`bin/dev-setup` installs the pinned framework into `.venv`. `bin/test`, `bin/lint` and `bin/hygiene` run the same gates as the CI, and `cakeunbake install-hooks` runs `cakeunbake check` before each push.

`make check CHECK=tree` requires no dump and verifies unit layout, non-overlapping sections, and zero tracked game bytes.

## Project file and maps

`cakeunbake.toml` is the one project file. It names every version (its dump path, its program and its SHA-256 of record), the coding scheme and the guardrail budgets, and both cakeunbake and the tools under `tools/` read it.

- `versions/<v>/units.tsv` holds every unit in the columns cakeunbake reads (`path`, `region`, `start`, `end`, `kind`) and the `object` ordinal and `binary_name` this tree builds by.
- `versions/<v>/symbols.tsv` holds every symbol in the columns cakeunbake reads (`name`, `address`, `size`, `kind`, `unit`) and its `binding`.
- `versions/<v>/sections.tsv` and `asm_fallback.txt` are this tree's own.

## Phases

Every phase runs through cakeunbake over every version:

- Phase 0, hints: `make dig` reads every debug hint of each dump into `.cakeunbake/dig/<v>` (never tracked), and `make proposal` reads the coding scheme from it.
- Phase 1, map and proof: `make check-all` builds every version and `make verify` checks them. `make report` writes `progress.json`, `report.<v>.json`, `docs/Artifacts/map-<v>.json`, `docs/Artifacts/overview-<v>.svg`, the README block and `build/<v>/functions.tsv`, the exact, fuzzy and unmatched state of each function that `cakeunbake phase` reads. A function with inline assembly is fuzzy. The one exception is a macro of `include/eesync.h` for an instruction the compiler cannot emit, listed in `HARDWARE_MACROS` of `tools/report.py`.
- Phase 2, recipe: `make recipe` reads each step of `recipes/main.toml` with `cakeunbake recipe status`.
- Phase 3, guard: `make lint` runs the clean code guardrails and `make phase` reads where the tree stands. The baseline is in [docs/GuardrailsBaseline.md](docs/GuardrailsBaseline.md), and the placeholder budgets of `cakeunbake.toml` only go down.

Set `CAKEUNBAKE_RUNNER` to a command prefix when a shared host admits heavy work, and cakeunbake runs every child behind it.

## Pull Requests

Run `make check-all` before opening a pull request so every target still matches identically, and `make lint` so no placeholder count rises above its budget. Enable the repository commit hook (`git config core.hooksPath .githooks`) so commits follow `type(scope): short sentence`.
