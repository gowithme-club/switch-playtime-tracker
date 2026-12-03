MODULE  := sysmodule
VERSION := $(strip $(shell cat VERSION))

# $(MODULE) is also a directory name, so without .PHONY make considers the
# target up to date and never descends into it.
.PHONY: all clean dist check-version $(MODULE) installer

all: dist

$(MODULE):
	@$(MAKE) --no-print-directory -C $(MODULE)

# The installer carries the module, so it is built second.
installer: $(MODULE)
	@$(MAKE) --no-print-directory -C installer

check-version:
	@grep -Eq '"version"[[:space:]]*:[[:space:]]*"$(VERSION)"' $(MODULE)/toolbox.json || \
		(echo "toolbox.json version does not match VERSION=$(VERSION)" >&2; exit 1)

# What a person copies to the SD card: one file, in the folder the homebrew
# menu reads, so `dist/` can still be dragged onto the card root as-is.
dist: check-version installer
	@rm -rf dist
	@mkdir -p dist/switch
	@cp installer/gowithme.club.nro dist/switch/gowithme.club.nro
	@echo "Built dist/switch/gowithme.club.nro (version $(VERSION))"

clean:
	@$(MAKE) --no-print-directory -C $(MODULE) clean
	@$(MAKE) --no-print-directory -C installer clean
	@rm -rf dist
