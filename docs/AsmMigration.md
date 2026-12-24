# AsmMigration

This page is normative. The key words MUST, MUST NOT, SHOULD and MAY are used as in RFC 2119.
Every figure is a count taken from `cakeunbake lint`. No byte, name or string of the game is written here.

## What the 5,997 hits are

The lint reads 5,997 inline assembly statements over 190 files. A statement is counted by the cause it stands in for.

- 2,329 register pins, a `register` local bound to a machine register.
- 1,308 compiler barriers, an empty statement with a memory clobber or a `+r` operand that holds an order.
- 573 section and alignment statements, `.text`, `.align`, `.pushsection` and `.popsection`.
- 495 raw instructions written by hand in the body of a function.
- 350 data includes and 33 other includes, a `.include` of a data section dump.
- 310 name bindings, `__asm__("name")` on a declaration to give it a second symbol.
- 298 assembler macro statements, `.macro`, `.purgem` and `.endm`, that rewrite what the assembler emits.
- 176 other statements, 61 coprocessor and system calls, 41 sync and cache statements, 16 vu0 statements and 7 function includes.

By directory, `lib` holds 2,743, `prop` 622, `fx` 503, `front` 431, `hittest` 251 and `mapmaker` 243.

## Why they exist

- A pin, a barrier and a macro are register steering. They were added to make GCC 2.9 emit the bytes of the disc after the C was a close but not an exact match. They hide a C shape that is not yet right.
- A section or alignment statement stands in for what the unit map and the linker script already know. It is a layout fact written in the source.
- A data include is the data of a unit that has no C yet. The blob decoders now read every blob byte, so the data can be written as C.
- A name binding keeps two names for one symbol because a caller and a callee were split from different views of the disc.
- A raw instruction is a hardware operation with no C form, such as a cache flush, a sync or an interrupt switch.

## Plan

Each step is a wave. A wave MUST end with the build of all three versions matching the hash of record. The lint count of its cause MUST be lower than before.

1. Data includes. Emit each data section as C through a generator in `tools/` that reads the decoded blobs and the symbol map. Writes typed `const` arrays and structs, plain globals for `.sdata`, `.sbss` and `.bss`, and strings as literals. The literal pools of `.lit4` are made by the compiler and need no source at all. The round trip of every section MUST be proven byte for byte before the include is deleted.
2. Section and alignment. Move each statement into `tools/split.py` and the generated `link.ld`, keyed by the unit map. The source then names no section.
3. Name bindings. Define each symbol under its real name once and delete the binding. Where two names are real, the second is a linker symbol written by `split.py`. A data include gives a static its plain source name inside its own object. A text or table inside an include is a row of `symbols.tsv`, not an offset from a neighbour.
4. Register pins and barriers. Per function, delete the pin, build, and compare the function bytes. When they differ, change the C shape. Try the type of a local, the order of declarations, the scope of a block or the form of a loop. A pin MUST NOT return in another spelling.
5. Assembler macros. Each one marks an instruction the compiler did not choose. Reproduce it from C and delete the macro.
6. Raw instructions. Wrap each hardware operation once in a typed helper of a single header under `include/`. Callers use the helper. The COP2 and VU0 statements stay behind that header.

## Order

Start with the units that are only a data include, the 25 stub units of `lv`, `text`, `boss` and `sound`. They remove a stub file and an inline asm statement together. Then `lib`, which holds the most statements and the most barriers. Then the register pins by directory from the largest down.

## Gate

- `make check-all` MUST read all three hashes as matching.
- `cakeunbake lint` MUST show the inline asm count below the count before the wave.
- A function counts exact only when no cheat taints it.
