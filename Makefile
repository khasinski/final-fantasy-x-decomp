# Host-side helpers. The period compilers are 32-bit x86 Linux binaries, so
# anything that compiles runs inside the ffx-decomp Docker image.
DOCKER = docker run --rm -it -v "$(CURDIR)":/work ffx-decomp
TARGET ?= pal
TARGET_DOCKER = docker run --rm --network none -v "$(CURDIR)":/work
TARGET_TOOL = ffx-decomp python3 -B -m tools.targets
SPLAT_PYTHON = $(if $(wildcard .venv/bin/python),.venv/bin/python,$(TARGET_DOCKER) ffx-decomp python3)

.PHONY: image split shell
image:
	docker build -t ffx-decomp .
split:
	@test "$(TARGET)" = pal || { echo "Only PAL has a full split. Use make verify-target TARGET=$(TARGET)"; exit 1; }
	$(SPLAT_PYTHON) -m splat split config/SCES_504.90.yaml --disassemble-all
	python3 -P tools/split_rodata.py
	python3 -P tools/eeasm.py asm/nonmatchings build/ee_asm
	python3 -P tools/eeasm.py asm/matchings build/ee_asm --handwritten-only
shell:
	$(DOCKER) bash

# Full pipeline in the container: split -> ninja -> compare with the original.
.PHONY: build targets extract-target verify-target verify-targets verify-target-iop port-target port-functions diff-functions diff-targets
ifeq ($(TARGET),pal)
build: split
	docker run --rm -v "$(CURDIR)":/work ffx-decomp sh -c "python3 configure.py && ninja"
	python3 -B -m tools.target_image pal
else
# A complete .text check needs the PAL assembly split even before the data recipe is ready.
build: verify-target
ifneq ($(strip $(wildcard config/ee_data/$(TARGET).json) $(filter eubeta,$(TARGET))),)
	@if [ ! -d build/ee_hasm ]; then $(MAKE) split TARGET=pal; fi
	$(MAKE) verify-target-hasm TARGET="$(TARGET)"
endif
endif

# Rebuild the inputs before measuring them. The generator verifies each
# overlay object during classification, using the same fixed placements.
.PHONY: progress
progress:
	$(MAKE) build TARGET=pal
	$(MAKE) verify-targets
	$(MAKE) verify-targets-hasm
	$(MAKE) verify-targets-iop
	python3 -B tools/status.py --publish

targets:
	python3 -B -m tools.targets list

extract-target:
	@test -f "$(ISO)" || { echo 'Set ISO to an existing PS2 disc image'; exit 1; }
	python3 -B -m tools.targets extract "$(TARGET)" "$(ISO)"

verify-target:
	$(TARGET_DOCKER) $(TARGET_TOOL) verify "$(TARGET)"

port-target:
	$(TARGET_DOCKER) $(TARGET_TOOL) port "$(TARGET)" $(if $(filter 1,$(APPLY)),--apply)

port-functions:
	$(TARGET_DOCKER) $(TARGET_TOOL) port "$(TARGET)" --functions $(if $(filter 1,$(APPLY)),--apply)

diff-functions:
	$(TARGET_DOCKER) $(TARGET_TOOL) diff "$(TARGET)"

diff-targets:
	$(TARGET_DOCKER) $(TARGET_TOOL) diff-all

verify-targets:
	$(TARGET_DOCKER) $(TARGET_TOOL) verify-all

verify-target-iop:
	$(TARGET_DOCKER) $(TARGET_TOOL) sound "$(TARGET)"

.PHONY: verify-targets-iop
verify-targets-iop:
	$(TARGET_DOCKER) $(TARGET_TOOL) sound-all

# Opt-in PAL growth experiment. Never feed these links to the matching pipeline.
.PHONY: shift-pal shift-study shift-effects
shift-pal:
	$(MAKE) build TARGET=pal
	$(TARGET_DOCKER) ffx-decomp python3 -B -m tools.shift_pal
	python3 -B -m tools.shift_audit --resident-only

shift-study: shift-pal
	$(TARGET_DOCKER) ffx-decomp python3 -B -m tools.shift_audit

shift-effects: shift-pal
	$(TARGET_DOCKER) ffx-decomp python3 -B -m tools.relink_effects

.PHONY: extract-target-overlays verify-target-overlays verify-targets-overlays port-target-overlays
extract-target-overlays:
	@test -f "$(ISO)" || { echo 'Set ISO to an existing PS2 disc image'; exit 1; }
	python3 -B -m tools.overlay_targets extract "$(TARGET)" "$(ISO)"

verify-target-overlays:
	$(TARGET_DOCKER) ffx-decomp python3 -B -m tools.overlay_targets verify "$(TARGET)"

verify-targets-overlays:
	$(TARGET_DOCKER) ffx-decomp python3 -B -m tools.overlay_targets verify-all

port-target-overlays:
	$(TARGET_DOCKER) ffx-decomp python3 -B -m tools.overlay_targets port "$(TARGET)" $(if $(filter 1,$(APPLY)),--apply)

.PHONY: verify-target-hasm verify-targets-hasm port-target-hasm
verify-target-hasm:
	$(TARGET_DOCKER) ffx-decomp python3 -B -m tools.target_hasm verify "$(TARGET)"

verify-targets-hasm:
	$(TARGET_DOCKER) ffx-decomp python3 -B -m tools.target_hasm verify-all

port-target-hasm:
	$(TARGET_DOCKER) ffx-decomp python3 -B -m tools.target_hasm port "$(TARGET)" $(if $(filter 1,$(APPLY)),--apply)
