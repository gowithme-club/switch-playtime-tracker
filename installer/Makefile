#---------------------------------------------------------------------------------
.SUFFIXES:
#---------------------------------------------------------------------------------

ifeq ($(strip $(DEVKITPRO)),)
$(error "Please set DEVKITPRO in your environment. export DEVKITPRO=<path to>/devkitpro")
endif

TOPDIR ?= $(CURDIR)
include $(DEVKITPRO)/libnx/switch_rules

#---------------------------------------------------------------------------------
# TARGET is the name of the output
# BUILD is the directory where object files & intermediate files will be placed
# SOURCES is a list of directories containing source code
# DATA is a list of directories containing data files
# INCLUDES is a list of directories containing header files
# ROMFS is the directory containing data to be added to RomFS, relative to the Makefile (Optional)
#
# NO_ICON: if set to anything, do not use icon.
# NO_NACP: if set to anything, no .nacp file is generated.
# APP_TITLE is the name of the app stored in the .nacp file (Optional)
# APP_AUTHOR is the author of the app stored in the .nacp file (Optional)
# APP_VERSION is the version of the app stored in the .nacp file (Optional)
# APP_TITLEID is the titleID of the app stored in the .nacp file (Optional)
# ICON is the filename of the icon (.jpg), relative to the project folder.
#   If not set, it attempts to use one of the following (in this order):
#     - <Project name>.jpg
#     - icon.jpg
#     - <libnx folder>/default_icon.jpg
#
# CONFIG_JSON is the filename of the NPDM config file (.json), relative to the project folder.
#   If not set, it attempts to use one of the following (in this order):
#     - <Project name>.json
#     - config.json
#   If a JSON file is provided or autodetected, an ExeFS PFS0 (.nsp) is built instead
#   of a homebrew executable (.nro). This is intended to be used for sysmodules.
#   NACP building is skipped as well.
#---------------------------------------------------------------------------------
TARGET		:=	gowithme.club
BUILD		:=	build
SOURCES		:=	source ../common third_party
DATA		:=	data
# The journal and its upload, as the module does them: the same slices, so a
# history begun by one is carried on by the other.
MODULE_SOURCES	:=	card_lines.cpp config.cpp http.cpp http_answer.cpp ingest.cpp json_rows.cpp launch_owner.cpp \
			play_journal.cpp recent_sessions.cpp takeover.cpp title_names.cpp utilities.cpp
INCLUDES	:=	source ../common third_party ../sysmodule/source
# A batch here is many times the module's: the server is given longer.
DEFINES		:=	-DREQUEST_TIMEOUT_MS=60000
ROMFS		:=	romfs
VERSION_FILE	:=	$(TOPDIR)/../VERSION
VERSION		:=	$(strip $(shell cat $(VERSION_FILE)))
APP_TITLE	:=	gowithme.club
APP_AUTHOR	:=	gowithme.club
APP_VERSION	:=	$(VERSION)
ICON		:=	icon.jpg
# The module this installer carries, built by ../sysmodule.
MODULE_DIR	:=	$(TOPDIR)/../sysmodule

#---------------------------------------------------------------------------------
# options for code generation
#---------------------------------------------------------------------------------
ARCH	:=	-march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -fPIE

CFLAGS	:=	-g -Wall -O2 -ffunction-sections \
			$(ARCH) $(DEFINES) `curl-config --cflags`

CFLAGS	+=	$(INCLUDE) -D__SWITCH__

CXXFLAGS	:= $(CFLAGS) -fno-rtti -fno-exceptions

ASFLAGS	:=	-g $(ARCH)
LDFLAGS	=	-specs=$(DEVKITPRO)/libnx/switch.specs -g $(ARCH) -Wl,-Map,$(notdir $*.map)

LIBS	:= `curl-config --libs` -ljson-c -lnx

#---------------------------------------------------------------------------------
# list of directories containing libraries, this must be the top level containing
# include and lib
#---------------------------------------------------------------------------------
LIBDIRS	:= $(PORTLIBS) $(LIBNX)


#---------------------------------------------------------------------------------
# no real need to edit anything past this point unless you need to add additional
# rules for different file extensions
#---------------------------------------------------------------------------------
ifneq ($(BUILD),$(notdir $(CURDIR)))
#---------------------------------------------------------------------------------

export OUTPUT	:=	$(CURDIR)/$(TARGET)
export TOPDIR	:=	$(CURDIR)

export VPATH	:=	$(foreach dir,$(SOURCES),$(CURDIR)/$(dir)) \
			$(foreach dir,$(DATA),$(CURDIR)/$(dir)) $(MODULE_DIR)/source

export DEPSDIR	:=	$(CURDIR)/$(BUILD)

CFILES		:=	$(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
CPPFILES	:=	$(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.cpp))) $(MODULE_SOURCES)
SFILES		:=	$(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.s)))
BINFILES	:=	$(foreach dir,$(DATA),$(notdir $(wildcard $(dir)/*.*)))

#---------------------------------------------------------------------------------
# use CXX for linking C++ projects, CC for standard C
#---------------------------------------------------------------------------------
ifeq ($(strip $(CPPFILES)),)
#---------------------------------------------------------------------------------
	export LD	:=	$(CC)
#---------------------------------------------------------------------------------
else
#---------------------------------------------------------------------------------
	export LD	:=	$(CXX)
#---------------------------------------------------------------------------------
endif
#---------------------------------------------------------------------------------

export OFILES_BIN	:=	$(addsuffix .o,$(BINFILES))
export OFILES_SRC	:=	$(CPPFILES:.cpp=.o) $(CFILES:.c=.o) $(SFILES:.s=.o)
export OFILES 	:=	$(OFILES_BIN) $(OFILES_SRC)
export HFILES_BIN	:=	$(addsuffix .h,$(subst .,_,$(BINFILES)))

export INCLUDE	:=	$(foreach dir,$(INCLUDES),-I$(CURDIR)/$(dir)) \
			$(foreach dir,$(LIBDIRS),-I$(dir)/include) \
			-I$(CURDIR)/$(BUILD)

export LIBPATHS	:=	$(foreach dir,$(LIBDIRS),-L$(dir)/lib)

ifeq ($(strip $(CONFIG_JSON)),)
	jsons := $(wildcard *.json)
	ifneq (,$(findstring $(TARGET).json,$(jsons)))
		export APP_JSON := $(TOPDIR)/$(TARGET).json
	else
		ifneq (,$(findstring config.json,$(jsons)))
			export APP_JSON := $(TOPDIR)/config.json
		endif
	endif
else
	export APP_JSON := $(TOPDIR)/$(CONFIG_JSON)
endif

ifeq ($(strip $(ICON)),)
	icons := $(wildcard *.jpg)
	ifneq (,$(findstring $(TARGET).jpg,$(icons)))
		export APP_ICON := $(TOPDIR)/$(TARGET).jpg
	else
		ifneq (,$(findstring icon.jpg,$(icons)))
			export APP_ICON := $(TOPDIR)/icon.jpg
		endif
	endif
else
	export APP_ICON := $(TOPDIR)/$(ICON)
endif

ifeq ($(strip $(NO_ICON)),)
	export NROFLAGS += --icon=$(APP_ICON)
endif

ifeq ($(strip $(NO_NACP)),)
	export NROFLAGS += --nacp=$(CURDIR)/$(TARGET).nacp
endif

ifneq ($(APP_TITLEID),)
	export NACPFLAGS += --titleid=$(APP_TITLEID)
endif

ifneq ($(ROMFS),)
	export NROFLAGS += --romfsdir=$(CURDIR)/$(ROMFS)
endif

.PHONY: $(BUILD) clean all

#---------------------------------------------------------------------------------
all: $(BUILD)

$(BUILD):
	@[ -d $@ ] || mkdir -p $@
	@$(MAKE) --no-print-directory -C $(BUILD) -f $(CURDIR)/Makefile

# romfs/ is assembled here, not kept in git: the module comes from its own
# build, and the .nro is packed again every time so it always carries the
# module that is on disk now.
$(BUILD): romfs
.PHONY: romfs
romfs:
	@test -f $(MODULE_DIR)/sysmodule.nsp || (echo "Build ../sysmodule first" >&2; exit 1)
	@mkdir -p romfs/module
	@cp $(MODULE_DIR)/sysmodule.nsp romfs/module/exefs.nsp
	@cp $(MODULE_DIR)/toolbox.json romfs/module/toolbox.json
	@cp assets/*.rgba romfs/
	@rm -f $(TARGET).nro

# The marks the screens draw, rasterised from the SVGs beside them (the site's
# own marks) at the size the screens draw them: the services on the help
# screen, the wordmark in the header, and the gamepad beside a module that is
# not running, in the theme's `raised`. Needs ImageMagick; the .rgba files are
# committed, so a build does not. The format: width and height as 32-bit
# little-endian words, then straight RGBA.
ICONS := telegram discord github
ICON_SIZE := 24
WORDMARK_HEIGHT := 30
EMBLEM_WIDTH := 300
EMBLEM_COLOR := rgb(43,46,49)
RASTER := magick -background none -density 600
.PHONY: icons
icons:
	@for name in $(ICONS); do \
		perl -e 'print pack("VV", @ARGV)' $(ICON_SIZE) $(ICON_SIZE) > assets/$$name.rgba; \
		$(RASTER) assets/$$name.svg -resize $(ICON_SIZE)x$(ICON_SIZE) -depth 8 RGBA:- >> assets/$$name.rgba; \
	done
	@$(RASTER) assets/wordmark.svg -resize x$(WORDMARK_HEIGHT) -format '%w %h' info: \
		| xargs perl -e 'print pack("VV", @ARGV)' > assets/wordmark.rgba
	@$(RASTER) assets/wordmark.svg -resize x$(WORDMARK_HEIGHT) -depth 8 RGBA:- >> assets/wordmark.rgba
	@$(RASTER) assets/emblem.svg -resize $(EMBLEM_WIDTH)x -format '%w %h' info: \
		| xargs perl -e 'print pack("VV", @ARGV)' > assets/emblem.rgba
	@$(RASTER) assets/emblem.svg -resize $(EMBLEM_WIDTH)x -fill '$(EMBLEM_COLOR)' -colorize 100 -depth 8 RGBA:- \
		>> assets/emblem.rgba

# The screens rendered on this machine, in every language, as PPM files:
#   make preview FONT=<standard.ttf> SYMBOLS=<extension.ttf> OUT=<dir> \
#       EXTRA="ko=<korean.ttf> zh-Hans=<chinese.ttf> zh-Hant=<chinese.ttf>"
# The console's fonts are Nintendo's; dump them with plGetSharedFontByType.
# EXTRA puts a font of a language's own first, as the console does for
# Chinese and Korean.
.PHONY: preview
preview:
	@mkdir -p $(OUT) build/preview
	@cc -c -O1 third_party/qrcodegen.c -o build/preview/qrcodegen.o
	@c++ -std=c++17 -O1 -Isource -I../common -Ithird_party tools/preview.cpp source/canvas.cpp source/screens.cpp \
		source/release_notes.cpp build/preview/qrcodegen.o -o build/preview/preview
	@build/preview/preview $(FONT) $(SYMBOLS) assets $(OUT) $(EXTRA)

#---------------------------------------------------------------------------------
clean:
	@echo clean ...
ifeq ($(strip $(APP_JSON)),)
	@rm -fr $(BUILD) romfs $(TARGET).nro $(TARGET).nacp $(TARGET).elf
else
	@rm -fr $(BUILD) $(TARGET).nsp $(TARGET).nso $(TARGET).npdm $(TARGET).elf
endif


#---------------------------------------------------------------------------------
else
.PHONY:	all

DEPENDS	:=	$(OFILES:.o=.d)

#---------------------------------------------------------------------------------
# main targets
#---------------------------------------------------------------------------------
ifeq ($(strip $(APP_JSON)),)

all	:	$(OUTPUT).nro

ifeq ($(strip $(NO_NACP)),)
$(OUTPUT).nro	:	$(OUTPUT).elf $(OUTPUT).nacp
# The menu shows the version from the .nacp, which make otherwise keeps from
# the first build in this folder.
$(OUTPUT).nacp	:	$(VERSION_FILE)
else
$(OUTPUT).nro	:	$(OUTPUT).elf
endif

else

all	:	$(OUTPUT).nsp

$(OUTPUT).nsp	:	$(OUTPUT).nso $(OUTPUT).npdm

$(OUTPUT).nso	:	$(OUTPUT).elf

endif

$(OUTPUT).elf	:	$(OFILES)

$(OFILES_SRC)	: $(HFILES_BIN) $(DEPSDIR)/version.hpp

$(DEPSDIR)/version.hpp: $(VERSION_FILE)
	@printf '#pragma once\n#define INSTALLER_VERSION "%s"\n#define MODULE_VERSION "%s"\n#define MODULE_CLIENT "switch-installer/%s"\n' "$(VERSION)" "$(VERSION)" "$(VERSION)" > $@.tmp
	@cmp -s $@.tmp $@ 2>/dev/null || cp $@.tmp $@
	@rm -f $@.tmp

#---------------------------------------------------------------------------------
# you need a rule like this for each extension you use as binary data
#---------------------------------------------------------------------------------
%.bin.o	%_bin.h :	%.bin
#---------------------------------------------------------------------------------
	@echo $(notdir $<)
	@$(bin2o)

-include $(DEPENDS)

#---------------------------------------------------------------------------------------
endif
#---------------------------------------------------------------------------------------
