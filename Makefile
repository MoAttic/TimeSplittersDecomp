# TimeSplitters decompilation.
#
# make setup          makes roms/<version>/<disc_id> from your own dump (a CHD, a disc image or the program itself).
# make split          writes asm/<version>/ for every object of versions/<version>/units.tsv, build/<version>/link.ld and units.mk.
# make                (the same as make check) builds the program from the objects and checks its SHA256.
# make check-all      builds and verifies all versions configured in config.toml (us-2.0, us-1.1, eu).
# make check CHECK=tree
#                     checks only the committed tree: every unit stands, no game byte is tracked.
# make report         writes progress.json, docs/overview-<v>.svg, docs/map-<v>.json and the README block.
# make toolchain      downloads the EE compiler into toolchain/ (needed once a unit holds C).
# local.mk (machine-local) names the tools: AS, LD, OBJDUMP, CC, PYTHON.
SHELL := /bin/sh
.SUFFIXES:
.DELETE_ON_ERROR:
.DEFAULT_GOAL := check
Q = $(if $(filter 1,$(V)),,@)
CHECK ?= build
-include local.mk
VERSION ?= us-2.0
PYTHON ?= python3 -I
# make's own defaults (as, ld, cc) name the host tools, so a default is replaced.
AS := $(if $(filter default,$(origin AS)),mips-linux-gnu-as,$(AS))
LD := $(if $(filter default,$(origin LD)),mips-linux-gnu-ld,$(LD))
CC := $(if $(filter default,$(origin CC)),wine toolchain/ee-gcc/bin/ee-gcc.exe,$(CC))
OBJDUMP ?= mips-linux-gnu-objdump
export OBJDUMP AS
export WINEDEBUG ?= -all
ASFLAGS := -EL -march=r5900 -mabi=eabi -mno-pdr -G0 --no-pad-sections
CFLAGS := -O2 -G8
CASFLAGS := -EL -march=mips4 -mabi=eabi -mgp64 -mno-pdr -G8 --no-pad-sections -Iasm/$(VERSION)
LDFLAGS := -EL -m elf32ltsmip -e 0x200008
VERSIONS := $(shell $(PYTHON) -c 'import tomllib;print(" ".join(tomllib.load(open("config.toml","rb"))["version"]))')
DISC_ID := $(shell $(PYTHON) -c 'import tomllib;print(tomllib.load(open("config.toml","rb"))["version"]["$(VERSION)"]["disc_id"])')
SHA := $(shell $(PYTHON) -c 'import tomllib;print(tomllib.load(open("config.toml","rb"))["version"]["$(VERSION)"]["sha256"])')
ROM := $(if $(and $(filter us-2.0,$(VERSION)),$(wildcard roms/$(DISC_ID)),$(if $(wildcard roms/$(VERSION)/$(DISC_ID)),,1)),roms/$(DISC_ID),roms/$(VERSION)/$(DISC_ID))
VERSION_DEF := -DVERSION_$(shell $(PYTHON) -c 'import re,sys;print(re.sub(r"[^A-Z0-9]","_",sys.argv[1].upper()))' $(VERSION))
B := build/$(VERSION)

ifeq ($(CHECK),tree)
check:
	$(Q)$(PYTHON) tools/check_tree.py .
	$(Q)$(PYTHON) tools/test_tree.py .
	$(Q)$(PYTHON) tools/test_check_tree.py
	$(Q)$(PYTHON) tools/test_split.py
	$(Q)$(PYTHON) tools/test_report.py
	$(Q)$(PYTHON) tools/test_cc.py
	$(Q)$(PYTHON) tools/test_commit_msg.py
else
check: $(B)/$(DISC_ID)
	$(Q)echo "$(VERSION): the built program has sha256 $(SHA)"
endif

.PHONY: check check-all setup split report toolchain clean

check-all:
	$(Q)for v in $(VERSIONS); do $(MAKE) VERSION=$$v check || exit 1; done

setup:
	$(Q)$(PYTHON) tools/setup.py . $(VERSION)

$(ROM):
	$(Q)$(PYTHON) tools/setup.py . $(VERSION)

$(B)/units.mk: $(shell find src -type f) $(ROM) tools/split.py tools/elf.py versions/$(VERSION)/units.tsv versions/$(VERSION)/symbol_addrs.txt $(wildcard versions/$(VERSION)/asm_fallback.txt)
	$(Q)$(PYTHON) tools/split.py . $(VERSION)

split:
	$(Q)$(PYTHON) tools/split.py . $(VERSION)

-include $(B)/units.mk

FN_ASM := $(wildcard asm/$(VERSION)/fn/*.s)
DATA_ASM := $(wildcard asm/$(VERSION)/data/*/*/*.s asm/$(VERSION)/data/*/*/*/*.s)

$(B)/obj/%.o: asm/$(VERSION)/%.s
	$(Q)mkdir -p $(dir $@)
	$(Q)$(AS) $(ASFLAGS) $< -o $@

define C_RULE
$(1): src/$(basename $(patsubst $(B)/obj/%,%,$(basename $(1)))) tools/cc.py $(FN_ASM) $(DATA_ASM)
	$$(Q)mkdir -p $$(dir $$@)
	$$(Q)$$(PYTHON) tools/cc.py $$@ $$< -- $$(CC) $$(CFLAGS) $$(VERSION_DEF) -- $$(AS) $$(CASFLAGS)
endef
$(foreach o,$(C_OBJS),$(eval $(call C_RULE,$(o))))

$(B)/link.elf: $(UNITS) $(B)/link.ld
	$(Q)$(LD) $(LDFLAGS) -T $(B)/link.ld -o $@ 2>/dev/null

$(B)/$(DISC_ID): $(B)/link.elf tools/pack.py $(ROM)
	$(Q)$(PYTHON) tools/pack.py $(ROM) $(B)/link.elf $@ $(SHA)

report: check-all
	$(Q)$(PYTHON) tools/report.py .

toolchain:
	$(Q)$(PYTHON) tools/toolchain.py .

clean:
	$(Q)$(RM) -r build asm
