# Contributing to TimeSplitters

## Build

You need x86_64 Linux, GNU Make, Python 3.12 or later, MIPS binutils (`mips-linux-gnu-as`, `-ld`, `-objdump`) and [CakeUnbake](https://github.com/MoAttic/CakeUnbake). `bin/dev-setup` installs the framework and its plugins into `.venv` at the commit it pins:

```sh
bin/dev-setup
```

Place one or more supported disc dumps in `roms/` or `roms/<version>/` (`.chd`, `.bin`, `.iso`, or the ELF itself). The setup writes the raw disc to `roms/<version>/disc.bin`, which the report reads to count the whole disc. Without it the report reads the tracked `versions/<version>/disc.tsv` and `versions/<version>/modules.tsv`:

- `SLUS_200.90` (USA v2.00, `us-2.0`)
- `SLUS_200.90` (USA v1.10, `us-1.1`)
- `SLES_500.78` (Europe EnFrDeEsIt, `eu`)

```sh
make
```

`make` (same as `make check`) extracts the program from your dump on first run (`make setup`), splits assembly units (`make split`), compiles and links every unit, and runs `cakeunbake verify` to check the built program against the SHA-256 of record. `make check-all` does this for every version. `make toolchain` downloads the two pinned C compilers and Sony's assembler into `toolchain/` and verifies their SHA-256 hashes. `ee-gcc2.9-991111-01` builds every unit but the few under `[toolchain.sdk]` of `cakeunbake.toml`, which come from `ee-gcc2.9-990721`. They are 32 bit Linux programs that need the i386 C library. A unit joins that list once the release gives its bytes in every version. Sony's assembler takes the text of the compiler as it stands. Only the `gnu_units` of `[toolchain.assembler]` go through the GNU assembler, and `tools/cc.py` prepares their text for it. A unit leaves that list once Sony's assembler gives its bytes in every version. Override tool paths in `local.mk` (`AS`, `LD`, `OBJDUMP`, `CC`, `PYTHON`, `CAKEUNBAKE`).

`bin/test`, `bin/lint` and `bin/hygiene` run the same gates as the CI, and `cakeunbake install-hooks` runs `cakeunbake check` before each push.

`make check CHECK=tree` requires no dump and verifies unit layout, non-overlapping sections, and zero tracked game bytes.

## Project file and maps

`cakeunbake.toml` is the one project file. It names every version (its dump path, its program and its SHA-256 of record), the coding scheme and the guardrail budgets, and both cakeunbake and the tools under `tools/` read it.

- `versions/<v>/units.tsv` holds every unit in the columns cakeunbake reads (`path`, `region`, `start`, `end`, `kind`) and the `object` ordinal and `binary_name` this tree builds by.
- `versions/<v>/symbols.tsv` holds every symbol in the columns cakeunbake reads (`name`, `address`, `size`, `kind`, `unit`) and its `binding`.
- `versions/<v>/sections.tsv` and `asm_fallback.txt` are this tree's own.

## Phases

Every phase runs through cakeunbake over every version:

- Phase 0, hints: `make dig` reads every debug hint of each dump into `.cakeunbake/dig/<v>` (never tracked), and `make proposal` reads the coding scheme from it.
- Phase 1, map and proof: `make check-all` builds every version and `make verify` checks them. `make report` judges the builds and runs `cakeunbake report`, which writes `progress.json`, `docs/Artifacts/report-<v>.json`, `docs/Artifacts/map-<v>.json`, `docs/Artifacts/overview-<v>.svg`, the README block and `build/<v>/functions.tsv`, the exact, fuzzy and unmatched state of each function that `cakeunbake phase` reads. A function with inline assembly is fuzzy. The one exception is a macro of `include/eesync.h` that holds one instruction the compiler cannot emit, listed in `hardware_asm` of `cakeunbake.toml`. The headline percentage weighs the exact share of code by 80, data by 12 and blobs by 8, and is the mean of the versions. The figure after `~` also counts fuzzy bytes. The functions total also counts the functions of the IOP modules of the disc, all unmatched. `versions/<v>/modules.tsv` holds that count per module: the `jr $ra` words of its code less the stubs of its import tables.
- Phase 2, recipe: `make recipe` reads each step of `recipes/main.toml` with `cakeunbake recipe status`.
- Phase 3, guard: `make lint` runs the clean code guardrails and `make phase` reads where the tree stands. The baseline is in [docs/GuardrailsBaseline.md](docs/GuardrailsBaseline.md), and the placeholder budgets of `cakeunbake.toml` only go down.

Set `CAKEUNBAKE_RUNNER` to a command prefix when a shared host admits heavy work, and cakeunbake runs every child behind it.

## Pull Requests

Run `make check-all` before opening a pull request so every target still matches identically, and `make lint` so no placeholder count rises above its budget. Enable the repository commit hook (`git config core.hooksPath .githooks`) so commits follow `type(scope): short sentence`.
