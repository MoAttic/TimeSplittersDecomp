# TimeSplitters decompilation.
#
# The project file is cakeunbake.toml, read by cakeunbake (https://github.com/MoAttic/CakeUnbake) and by
# the tools under tools/.
#
# make setup          makes the dump cakeunbake.toml names (roms/<version>/<program>) from your own dump (a CHD,
#                     a disc image or the program itself).
# make split          writes asm/<version>/ for every object of versions/<version>/units.tsv, build/<version>/link.ld and units.mk.
#                     A path whose pieces are all data has no source file: its assembly is linked as it is.
# make                (the same as make check) builds the program from the objects and runs cakeunbake verify.
# make check-all      builds and verifies every version of cakeunbake.toml (us-2.0, us-1.1, eu).
# make check CHECK=tree
#                     checks only the committed tree: every unit stands, no game byte is tracked, the docs mirror.
# make report         writes progress.json, report.<v>.json, docs/Artifacts/overview-<v>.svg, docs/Artifacts/map-<v>.json, the README block and
#                     build/<v>/functions.tsv.
# make toolchain      downloads the EE compiler into toolchain/ (needed once a unit holds C).
#
# cakeunbake phases, over every version:
# make dig            Phase 0: cakeunbake dig, every debug hint of each dump into .cakeunbake/dig/<version>.
# make proposal       Phase 0: cakeunbake proposal, the coding scheme the dig reads.
# make verify         Phase 1: cakeunbake verify, each built program against its SHA-256 of record.
# make recipe         Phase 2: cakeunbake recipe status, each step of recipes/main.toml.
# make lint           Phase 3: cakeunbake lint, the clean code guardrails over src/.
# make phase          Phase 3: cakeunbake phase, where the tree stands in every phase.
# local.mk (machine-local) names the tools: AS, LD, OBJDUMP, CC, PYTHON, CAKEUNBAKE.
SHELL := /bin/sh
.SUFFIXES:
.DELETE_ON_ERROR:
.DEFAULT_GOAL := check
Q = $(if $(filter 1,$(V)),,@)
CHECK ?= build
-include local.mk
VERSION ?= us-2.0
PYTHON ?= python3 -I
CAKEUNBAKE ?= cakeunbake
# make's own defaults (as, ld, cc) name the host tools, so a default is replaced.
AS := $(if $(filter default,$(origin AS)),mips-linux-gnu-as,$(AS))
LD := $(if $(filter default,$(origin LD)),mips-linux-gnu-ld,$(LD))
CC := $(if $(filter default,$(origin CC)),toolchain/ee-gcc/bin/ee-gcc,$(CC))
OBJDUMP ?= mips-linux-gnu-objdump
export OBJDUMP AS
ASFLAGS := -EL -march=r5900 -mabi=eabi -mno-pdr -G0 --no-pad-sections
CFLAGS := -O2 -G8
CASFLAGS := -EL -march=mips4 -mabi=eabi -mgp64 -mno-pdr -G8 --no-pad-sections -Iasm/$(VERSION)
LDFLAGS := -EL -m elf32ltsmip -e 0x200008
PROJECT_FIELD = $(shell $(PYTHON) -c 'import sys,tomllib;v={x["name"]:x for x in tomllib.load(open("cakeunbake.toml","rb"))["version"]};print(" ".join(v) if sys.argv[1]=="*" else v[sys.argv[1]][sys.argv[2]])' '$(1)' '$(2)')
VERSIONS := $(call PROJECT_FIELD,*)
PROGRAM := $(call PROJECT_FIELD,$(VERSION),program)
ROM := $(call PROJECT_FIELD,$(VERSION),dump)
VERSION_DEF := -DVERSION_$(shell $(PYTHON) -c 'import re,sys;print(re.sub(r"[^A-Z0-9]","_",sys.argv[1].upper()))' $(VERSION))
B := build/$(VERSION)

ifeq ($(CHECK),tree)
check:
	$(Q)$(CAKEUNBAKE) hygiene
	$(Q)$(RM) -r build/wiki && $(CAKEUNBAKE) wiki-mirror docs build/wiki
	$(Q)$(PYTHON) tools/test_tree.py .
	$(Q)$(PYTHON) tools/test_project.py
	$(Q)$(PYTHON) tools/test_split.py
	$(Q)$(PYTHON) tools/test_report.py
	$(Q)$(PYTHON) tools/test_cc.py
else
check: $(B)/$(PROGRAM)
	$(Q)$(CAKEUNBAKE) verify --version $(VERSION)
endif

.PHONY: check check-all setup split report toolchain clean dig proposal verify recipe lint phase

check-all:
	$(Q)for v in $(VERSIONS); do $(MAKE) VERSION=$$v check || exit 1; done

setup:
	$(Q)$(PYTHON) tools/setup.py . $(VERSION)

$(ROM):
	$(Q)$(PYTHON) tools/setup.py . $(VERSION)

$(B)/units.mk: $(shell find src -type f) $(ROM) cakeunbake.toml tools/split.py tools/project.py tools/report.py tools/symbols.py versions/$(VERSION)/units.tsv versions/$(VERSION)/symbols.tsv $(wildcard versions/$(VERSION)/asm_fallback.txt)
	$(Q)$(PYTHON) tools/split.py . $(VERSION)

split:
	$(Q)$(PYTHON) tools/split.py . $(VERSION)

-include $(B)/units.mk

FN_ASM := $(wildcard asm/$(VERSION)/fn/*.s)
DATA_ASM := $(wildcard asm/$(VERSION)/data/*/*/*.s asm/$(VERSION)/data/*/*/*/*.s)

$(B)/obj/%.o: asm/$(VERSION)/%.s
	$(Q)mkdir -p $(dir $@)
	$(Q)$(AS) $(ASFLAGS) $< -o $@

# Literal pool ownership is specific to the edition and object ordinal.
LIT4_OBJS := $(shell awk -F '\t' '$$4 == ".lit4" {print "$(B)/obj/" $$1 "." $$2 ".o"}' versions/$(VERSION)/units.tsv)
ifneq ($(.SHELLSTATUS),0)
$(error Cannot read the literal pool map)
endif

# The power functions call libm directly and keep compiler literals in .rodata.
POWER_OBJS := $(addprefix $(B)/obj/lib/newlib/libm/math/,e_pow.c.0.o ef_pow.c.0.o)
$(POWER_OBJS): private CFLAGS := $(filter-out -G8,$(CFLAGS)) -G0 -fno-builtin

# The libm functions that take an absolute value call fabs or fabsf, which the compiler would expand in place.
ABSOLUTE_OBJS := $(addprefix $(B)/obj/lib/newlib/libm/math/,$(addsuffix .c.0.o,e_atan2 ef_asin ef_atan2 ef_rem_pio2 kf_tan s_atan sf_atan wf_acos wf_asin))
$(ABSOLUTE_OBJS): private CFLAGS := $(CFLAGS) -fno-builtin

# The SDK units that cakeunbake.toml pins to the earlier compiler release.
SDK_CC := $(shell $(PYTHON) -c 'import tomllib;print(" ".join(tomllib.load(open("cakeunbake.toml","rb"))["toolchain"]["sdk"]["cc"]))')
SDK_UNITS := $(shell $(PYTHON) -c 'import sys,tomllib;sys.path.insert(0,"tools");import project;print(" ".join(project.sdk_units(project.load("."))))')
ifneq ($(.SHELLSTATUS),0)
$(error Cannot read the units of the SDK compiler)
endif
SDK_OBJS := $(filter $(foreach u,$(SDK_UNITS),$(B)/obj/$(u).%.o),$(C_OBJS))
$(SDK_OBJS): private CC := $(SDK_CC)

# The units that cakeunbake.toml gives to the assembler of the compiler release.
EE_AS := $(shell $(PYTHON) -c 'import tomllib;print(" ".join(tomllib.load(open("cakeunbake.toml","rb"))["toolchain"]["assembler"]["as"]))')
EE_AS_UNITS := $(shell $(PYTHON) -c 'import sys,tomllib;sys.path.insert(0,"tools");import project;print(" ".join(project.assembler_units(project.load("."))))')
ifneq ($(.SHELLSTATUS),0)
$(error Cannot read the units of the assembler of the compiler release)
endif
EE_AS_OBJS := $(filter $(foreach u,$(EE_AS_UNITS),$(B)/obj/$(u).%.o),$(C_OBJS))
$(EE_AS_OBJS): private AS := $(EE_AS)
$(EE_AS_OBJS): private CASFLAGS := -G8

# Guard each sibling body and assembly include with #ifdef OBJECT_N for ordinal N.
define C_RULE
$(1): src/$(basename $(patsubst $(B)/obj/%,%,$(basename $(1)))) tools/cc.py versions/$(VERSION)/units.tsv $(FN_ASM) $(DATA_ASM)
	$$(Q)mkdir -p $$(dir $$@)
	$$(Q)$$(PYTHON) tools/cc.py $$@ $$< $(if $(filter $(1),$(EE_AS_OBJS)),ee-as,$(if $(filter $(1),$(LIT4_OBJS)),lit4,immediate)) $$(CC) $$(CFLAGS) $$(VERSION_DEF) -DOBJECT_$(patsubst .%,%,$(suffix $(basename $(1)))) -- $$(AS) $$(CASFLAGS)
endef
$(foreach o,$(C_OBJS),$(eval $(call C_RULE,$(o))))
$(B)/obj/anim/anim.c.0.o $(B)/obj/enemy/enemy.c.0.o: include/anim.h
$(B)/obj/chr/chr.c.0.o: include/chr.h
$(B)/obj/mapmaker/mm_menus.c.0.o: include/mm_files.h
$(B)/obj/chr/chr.c.0.o $(B)/obj/hittest/hittest.c.0.o: include/hittest.h

$(B)/link.elf: $(UNITS) $(B)/link.ld
	$(Q)$(LD) $(LDFLAGS) -T $(B)/link.ld -o $@ 2>/dev/null

$(B)/$(PROGRAM): $(B)/link.elf tools/pack.py $(ROM)
	$(Q)$(PYTHON) tools/pack.py $(ROM) $(B)/link.elf $@

report: check-all
	$(Q)$(PYTHON) tools/report.py .

dig:
	$(Q)$(CAKEUNBAKE) dig

proposal:
	$(Q)$(CAKEUNBAKE) proposal

verify:
	$(Q)$(CAKEUNBAKE) verify

recipe:
	$(Q)$(CAKEUNBAKE) recipe status

lint:
	$(Q)$(CAKEUNBAKE) lint

phase:
	$(Q)$(CAKEUNBAKE) phase

toolchain:
	$(Q)$(PYTHON) tools/toolchain.py .

clean:
	$(Q)$(RM) -r build asm
