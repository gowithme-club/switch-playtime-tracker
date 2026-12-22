MODULE  := sysmodule
VERSION := $(strip $(shell cat VERSION))

# $(MODULE) is also a directory name, so without .PHONY make considers the
# target up to date and never descends into it.
.PHONY: all clean dist check-version test $(MODULE) installer

all: dist

$(MODULE):
	@$(MAKE) --no-print-directory -C $(MODULE)

# The installer carries the module, so it is built second.
installer: $(MODULE)
	@$(MAKE) --no-print-directory -C installer

check-version:
	@grep -Eq '"version"[[:space:]]*:[[:space:]]*"$(VERSION)"' $(MODULE)/toolbox.json || \
		(echo "toolbox.json version does not match VERSION=$(VERSION)" >&2; exit 1)

# What a person copies to the SD card: one file, named with its version, in
# the folder the homebrew menu reads, so `dist/` can still be dragged onto the
# card root as-is.
NRO := gowithme.club_v$(VERSION).nro

dist: check-version installer
	@rm -rf dist
	@mkdir -p dist/switch
	@cp installer/gowithme.club.nro dist/switch/$(NRO)
	@echo "Built dist/switch/$(NRO)"

# Checked on this machine, with no devkitPro and no console: what a player
# reads, in every language; the installer's cleanup of its other copies; the
# CHANGELOG as installed copies read it; the profile a launch goes to when
# the journal names none; where a journal entry is placed in time; how the
# history goes to a server that fails or refuses some of it; and the module's
# reading of an HTTP answer and of the play-sessions answer a row at a time.
test:
	@mkdir -p build/test
	@c++ -std=c++17 -Wall -Wextra -Werror -Wformat=2 -Wno-format-nonliteral -Icommon -Isysmodule/source \
		-Iinstaller/source tests/strings_test.cpp sysmodule/source/toasts.cpp -o build/test/strings_test
	@build/test/strings_test
	@c++ -std=c++17 -Wall -Wextra -Werror -Iinstaller/source tests/old_copies_test.cpp installer/source/old_copies.cpp \
		-o build/test/old_copies_test
	@build/test/old_copies_test
	@c++ -std=c++17 -Wall -Wextra -Werror -Iinstaller/source tests/release_notes_test.cpp \
		installer/source/release_notes.cpp -o build/test/release_notes_test
	@build/test/release_notes_test
	@c++ -std=c++17 -Wall -Wextra -Werror -Isysmodule/source tests/launch_owner_test.cpp \
		sysmodule/source/launch_owner.cpp sysmodule/source/card_lines.cpp -o build/test/launch_owner_test
	@build/test/launch_owner_test
	@c++ -std=c++17 -Wall -Wextra -Werror -Isysmodule/source tests/http_answer_test.cpp \
		sysmodule/source/http_answer.cpp -o build/test/http_answer_test
	@build/test/http_answer_test
	@c++ -std=c++17 -Wall -Wextra -Werror -Isysmodule/source tests/json_rows_test.cpp \
		sysmodule/source/json_rows.cpp -o build/test/json_rows_test
	@build/test/json_rows_test
	@c++ -std=c++17 -Wall -Wextra -Werror -Isysmodule/source tests/journal_clock_test.cpp -o build/test/journal_clock_test
	@build/test/journal_clock_test
	@c++ -std=c++17 -Wall -Wextra -Werror -Isysmodule/source tests/backfill_test.cpp -o build/test/backfill_test
	@build/test/backfill_test

clean:
	@$(MAKE) --no-print-directory -C $(MODULE) clean
	@$(MAKE) --no-print-directory -C installer clean
	@rm -rf dist build
