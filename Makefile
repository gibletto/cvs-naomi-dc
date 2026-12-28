# Capcom vs. SNK Pro (NAOMI GD-ROM): the game image, SNKGD_SL.BIN decrypted; make dc builds the
# Dreamcast's program, 1ST_READ.BIN, and make cvs1, cvs1test, cvs1dc, cvs1us and cvs1eu the original
# Capcom vs. SNK's (its cartridge's two and its three discs'). Set SHC to the bin folder of Hitachi SHC 5.1 Release 08,
# SHC_5_0R10 to SHC 5.0 Release 10's, for the discs SHC_5_0R28 to Release 28's, and SDK_LIBS to the SDK's
# library folders (README.md), and put your disc and its PIC in rom/ (or the folder ROM_DIR names).
ifndef SHC
$(error set SHC to the folder of SHC 5.1 Release 08)
endif
ifndef SDK_LIBS
$(error set SDK_LIBS to the SDK library folders, separated by ;)
endif
export SHC_LIB = $(SHC)
PYTHON ?= python
ROM_DIR ?= rom

# Capcom's compiler options
COPTS = -cpu=sh4 -endian=little -fpu=single -round=nearest -macsave=0 -pic=0 -optimize=1 -size \
	-string=const -extra=a=400 -define=_STRICT_UNION_,__DEV_TYPE_DC__
AFLAGS = -cpu=sh4 -endian=little

# the link order is cvs.sub's and cvstest.sub's
SRCS = $(wildcard src/*.c src/*.src)
LIBSRCS = $(wildcard src/lib/*/*.c)
LIBASMS = $(wildcard src/lib/*/*.src)
OBJS = $(patsubst src/%,build/obj/%.obj,$(basename $(SRCS))) \
	$(patsubst %,build/obj/%.obj,$(basename $(notdir $(LIBSRCS) $(LIBASMS))))
TESTSRCS = $(wildcard src/test/*.c src/test/*.src)
TESTOBJS = $(patsubst src/test/%,build/obj/test/%.obj,$(basename $(TESTSRCS)))
# the rest of the game's data, cut from your disc's image (tools/cvsrom.py)
DATA = build/link/data_2D0000.bin
# the tools take Windows paths (asmsh reads / as an option)
win = '$(subst /,\,$1)'

all: image

# each compile has its own folder for SHC's temporary files, so make -j works
build/obj/%.obj: src/%.c | build/obj
	@echo $<
	@mkdir -p build/tmp/$*; SHC_TMP='build\tmp\$*' "$(SHC)/shc.exe" $(call win,$<) $(COPTS) -include=include \
		-object=$(call win,$@) >$(@:.obj=.log) 2>&1; r=$$?; rm -rf build/tmp/$*; \
		grep ') : ' $(@:.obj=.log); rm -f $(@:.obj=.log); [ $$r = 0 ]

build/obj/%.obj: src/%.src | build/obj
	@echo $<
	@"$(SHC)/asmsh.exe" $(call win,$<) -object=$(call win,$@) $(AFLAGS) >$(@:.obj=.log); r=$$?; \
		grep '(E)\|(W)' $(@:.obj=.log); rm -f $(@:.obj=.log); [ $$r = 0 ]

# the compiler of a module of Sega's: SHC, unless its file NAME.shc or its folder's file shc names an
# older release that built it (5.0r10: the one in SHC_5_0R10)
upper = $(subst r,R,$(subst .,_,$1))
shcrel = $(firstword $(shell cat $(or $(wildcard $(basename $1).shc),$(wildcard $(dir $1)shc),/dev/null)))
shcof = $(if $(call shcrel,$1),$(or $(SHC_$(call upper,$(call shcrel,$1))),$(error set SHC_$(call upper,$(call shcrel,$1)) to the folder of SHC $(call shcrel,$1))),$(SHC))

# a module of Sega's libraries: its source, its folder for SHC's temporary files, whether it has
# inline assembler (then it is compiled to assembler source and assembled, as Sega's makefiles did)
define LIBRARY
build/obj/$(basename $(notdir $1)).obj: $1 $(or $(wildcard $(1:.c=.options)),$(dir $1)options) $(wildcard $(dir $1)*.h) | build/obj
	@echo $$<
	@mkdir -p build/tmp/$2; SHC_LIB='$(call shcof,$1)' SHC_TMP='build\tmp\$2' "$(call shcof,$1)/shc.exe" $$(call win,$$<) $$(shell cat $(or $(wildcard $(1:.c=.options)),$(dir $1)options)) \
		-include=$$(call win,$(dir $1)),include,'build\orig' $(if $3,-code=asmcode -object='build\tmp\$2\$2.src',-object=$$(call win,$$@)) \
		>$$(@:.obj=.log) 2>&1; r=$$$$?; \
		$(if $3,[ $$$$r = 0 ] && { "$$(SHC)/asmsh.exe" 'build\tmp\$2\$2.src' -object=$$(call win,$$@) $$(AFLAGS) >>$$(@:.obj=.log); r=$$$$?; };) \
		rm -rf build/tmp/$2; grep ') : \|(E)' $$(@:.obj=.log); rm -f $$(@:.obj=.log); [ $$$$r = 0 ]
endef
INLINEASM := $(if $(LIBSRCS),$(shell grep -l 'pragma inline_asm' $(LIBSRCS)))
$(foreach s,$(LIBSRCS),$(eval $(call LIBRARY,$s,$(basename $(notdir $s)),$(filter $s,$(INLINEASM)))))

# Sega's assembler modules
vpath %.src $(sort $(dir $(LIBASMS)))
build/obj/%.obj: %.src | build/obj
	@echo $<
	@"$(SHC)/asmsh.exe" $(call win,$<) -object=$(call win,$@) $(AFLAGS) >$(@:.obj=.log); r=$$?; \
		grep '(E)\|(W)' $(@:.obj=.log); rm -f $(@:.obj=.log); [ $$r = 0 ]

# the test program's own modules (src/test)
build/obj/test/%.obj: src/test/%.c | build/obj/test
	@echo $<
	@mkdir -p build/tmp/test_$*; SHC_TMP='build\tmp\test_$*' "$(SHC)/shc.exe" $(call win,$<) $(COPTS) \
		-include='src\test',include -object=$(call win,$@) >$(@:.obj=.log) 2>&1; r=$$?; rm -rf build/tmp/test_$*; \
		grep ') : ' $(@:.obj=.log); rm -f $(@:.obj=.log); [ $$r = 0 ]

build/obj/test/%.obj: src/test/%.src | build/obj/test
	@echo $<
	@"$(SHC)/asmsh.exe" $(call win,$<) -object=$(call win,$@) $(AFLAGS) >$(@:.obj=.log); r=$$?; \
		grep '(E)\|(W)' $(@:.obj=.log); rm -f $(@:.obj=.log); [ $$r = 0 ]

$(DATA):
	$(PYTHON) tools/cvsrom.py $(ROM_DIR) build
# the program Sega's library sends to the I/O controller is written with it
build/obj/nlam.obj: | $(if $(filter cvs1%,$(MAKECMDGOALS)),build/orig/nla6149.h,$(DATA))

# shc writes no dependency lists, so a header change rebuilds everything
$(OBJS) $(TESTOBJS): $(wildcard include/*.h)
$(TESTOBJS): $(wildcard src/test/*.h)

build/obj build/obj/test build/data:
	mkdir -p $@

# the fighters' data (data/*.c): each file is a part of a fighter's pack, linked alone at 0 (its
# tables hold offsets from its own start); tools/chrpack.py packs them as the image has them, at
# 0x240000. The files are many and small, so they are built side by side with or without make -j.
DATABINS = $(patsubst data/%.c,build/data/%.bin,$(wildcard data/*.c))
CHARDATA = build/chardata.bin

build/data/%.bin: data/%.c $(wildcard include/*.h) | build/data
	@echo $<
	@mkdir -p build/tmp/data_$*; SHC_TMP='build\tmp\data_$*' "$(SHC)/shc.exe" $(call win,$<) $(COPTS) -include=include \
		-object='build\data\$*.obj' >build/data/$*.log 2>&1; r=$$?; rm -rf build/tmp/data_$*; \
		grep ') : ' build/data/$*.log; [ $$r = 0 ]
	@cd build/data && printf 'input $*.obj\r\noutput $*.abs\r\nelf\r\nform a\r\nstart C(0)\r\nexit\r\n' >$*.sub && \
		{ "$(SHC)/lnk.exe" -subcommand=$*.sub >$*.log 2>&1 || { grep '^[*][*]' $*.log; exit 1; }; } && \
		$(ELF2BIN) $*.abs $*.bin >$*.log 2>&1 && rm -f $*.c $*.obj $*.abs $*.sub $*.log

databins: $(DATABINS)

$(CHARDATA): $(wildcard data/*.c include/*.h) tools/chrpack.py
	@$(MAKE) --no-print-directory $(if $(findstring j,$(MAKEFLAGS)),,-j$(or $(NUMBER_OF_PROCESSORS),4)) databins
	$(PYTHON) tools/chrpack.py build/data $@

# the libraries the links take modules from: build/sdk/N has those of the Nth folder of SDK_LIBS
build/sdk/libs: cvs.sub cvstest.sub
	@n=0; printf '%s\n' '$(SDK_LIBS)' | tr ';' '\n' | while read -r d; do n=$$((n + 1)); mkdir -p build/sdk/$$n; \
		for f in $$(grep -oh "sdk.$$n.[a-z0-9_]*[.][a-z]*" cvs.sub cvstest.sub | sort -u | sed 's/sdk.[0-9]*.//'); do \
			cp "$$d/$$f" build/sdk/$$n/ || exit 1; done; done
	@touch $@

build/cvs.abs: $(OBJS) build/sdk/libs cvs.sub
	"$(SHC)/lnk.exe" -subcommand=cvs.sub >build/lnk.log 2>&1; r=$$?; grep '^[*][*]' build/lnk.log; [ $$r = 0 ]

build/cvstest.abs: $(OBJS) $(TESTOBJS) build/sdk/libs cvstest.sub
	"$(SHC)/lnk.exe" -subcommand=cvstest.sub >build/lnktest.log 2>&1; r=$$?; grep '^[*][*]' build/lnktest.log; [ $$r = 0 ]

# the head and the main program from 0C020000 (image 0), and the test program from 0C020000
# (image 0x200000), to the end of their data: between sections the fill is elf2bin's 0xFF
ELF2BIN = "$(SHC)/elf2bin.exe"
build/cvs.bin: build/cvs.abs
	rm -f $@; cd build && $(ELF2BIN) -b ff -s 0C020000 cvs.abs cvs.bin >cvs.log 2>&1

build/cvstest.bin: build/cvstest.abs
	rm -f $@; cd build && $(ELF2BIN) -b ff -s 0C020000 cvstest.abs cvstest.bin >cvstest.log 2>&1

# 0xFF fill to length, cut from a link of nothing else
build/fill.abs: | build/obj
	printf "          .SECTION  FILL,DATA,ALIGN=4\r\n          .DATAB.B  H'80000,H'FF\r\n          .END\r\n" >build/fill.src
	printf 'input fill.obj\r\noutput fill.abs\r\nelf\r\nform a\r\nstart FILL(0)\r\nexit\r\n' >build/fill.sub
	cd build && "$(SHC)/asmsh.exe" fill.src -object=fill.obj $(AFLAGS) >fill.log && "$(SHC)/lnk.exe" -subcommand=fill.sub >>fill.log

# SNKGD_SL.BIN: the head and the main program, 0xFF up to 0x200000 (the main program's load is
# 0x200000 bytes from 0x1000, so its last 0x1000 are the test program's first), the test program
# and 0xFF to 0x240000, the fighters' data (0x90000 bytes), then the rest of the game's data to the
# image's end (cut from your image)
IMAGE = build/SNKGD_SL.BIN
IMAGE_SHA1 = 7462c2166d329c655b4b6ec312c069e886056349

$(IMAGE): build/cvs.bin build/cvstest.bin build/fill.abs $(CHARDATA) $(DATA)
	cd build && rm -f fill.bin tail.bin && \
		$(ELF2BIN) -s 0 -e $$(printf %X $$((0x200000 - $$(wc -c <cvs.bin)))) fill.abs fill.bin >>fill.log 2>&1 && \
		$(ELF2BIN) -s 0 -e $$(printf %X $$((0x40000 - $$(wc -c <cvstest.bin)))) fill.abs tail.bin >>fill.log 2>&1
	cat build/cvs.bin build/fill.bin build/cvstest.bin build/tail.bin $(CHARDATA) $(DATA) >$@

# $1 is $3 if its SHA-1 is $2
check = echo "$2 *$1" | sha1sum -c - >/dev/null 2>&1 && echo "$1 is $3: SHA-1 $2" || { echo "$1 is not $3"; exit 1; }
MAIN_SHA1 = c9cdd52cddb63613121fd2c55e1cf236c383f976
TEST_SHA1 = 07d363e1bf321a2c527fef4d926af13934103590

# the two programs and the image are checked, and the image is encrypted again with the PIC's key,
# which gives SNKGD_SL.BIN as the GD-ROM has it (tools/cvsrom.py checks it)
image: $(IMAGE)
	@$(call check,build/cvs.bin,$(MAIN_SHA1),the arcade's head and main program)
	@$(call check,build/cvstest.bin,$(TEST_SHA1),the arcade's test program)
	@$(call check,$(IMAGE),$(IMAGE_SHA1),the arcade's)
	@$(PYTHON) tools/cvsrom.py --encrypt $(ROM_DIR) $(IMAGE) build/gdrom/SNKGD_SL.BIN

# The programs that are linked by their own lists: the Dreamcast's of Japan's disc (make dc), and the original's: its
# cartridge's game and test programs (cvs1, cvs1test) and its Japanese, USA and European discs' (cvs1dc, cvs1us,
# cvs1eu). The discs' take three more folders in SDK_LIBS (README.md). Each object that the list takes from
# build/obj/PROGRAM is compiled from the first of the program's folders (DIRS) that has it, then of Sega's: Capcom's
# with the program's MACROS defined, Sega's (and the start-up's, which has its own options) with theirs.
PROGRAMS = dc cvs1 cvs1test cvs1dc cvs1us cvs1eu
DISCS = dc cvs1dc cvs1us cvs1eu
comma = ,
SUB_dc = cvsdc
MACROS_dc = TARGET_DC
DIRS_dc = src/dc src
SHA1_dc = d030cc0acfcba94bb29fa3948d31893b63b90283
BIN_dc = build/1ST_READ.BIN
IS_dc = the disc's
MACROS_cvs1 = CVS1,CVS1_AC
DIRS_cvs1 = src/cvs1 src
SHA1_cvs1 = 782845d8f74c91056aaa122e4e3de66f80580798
IS_cvs1 = the original's cartridge's head and main program
MACROS_cvs1test = CVS1,CVS1_AC
DIRS_cvs1test = src/test
SHA1_cvs1test = 96783926ac45809bbf4ccf76e1e881c6fd95cd92
IS_cvs1test = the original's cartridge's test program
MACROS_cvs1dc = TARGET_DC,CVS1,CVS1_DC
DIRS_cvs1dc = src/cvs1/dc src/dc src/cvs1 src
SHA1_cvs1dc = 9155ad6087f7148955d5a1dceb383c611c4b426d
IS_cvs1dc = the original's Japanese disc's
MACROS_cvs1us = TARGET_DC,CVS1,CVS1_DC,CVS1_WEST,CVS1_US
DIRS_cvs1us = $(DIRS_cvs1dc)
SHA1_cvs1us = 11d2d17efdb7a32c69fccbb283b8915510b1a293
IS_cvs1us = the original's USA disc's
MACROS_cvs1eu = TARGET_DC,CVS1,CVS1_DC,CVS1_WEST,CVS1_EU
DIRS_cvs1eu = $(DIRS_cvs1dc)
SHA1_cvs1eu = d960a9e5713ce1e05b7b24c51466d973582892cb
IS_cvs1eu = the original's European disc's
subof = $(or $(SUB_$1),$1)
disc = $(filter $1,$(DISCS))
binof = $(or $(BIN_$1),$(if $(call disc,$1),build/$1/1ST_READ.BIN,build/$1.bin))
# a disc's program runs from 8C010000 to the end of DSG, its gaps 0; the cartridge's, from 0C020000, have 0xFF there
fillof = $(if $(call disc,$1),-b 00 -s 8C010000,-b ff -s 0C020000)
# the names of the program's own objects, and of those it shares with Pro's arcade build
names = $(shell tr -d '\r' <$(call subof,$1).sub | sed -n 's/^input build.obj.$1.\(.*\)\.obj$$/\1/p')
shared = $(shell tr -d '\r' <$(call subof,$1).sub | sed -n 's/^input build.obj.\([A-Za-z0-9_]*\)\.obj$$/\1/p')
# $1: a module, $2: its program
libdirs = $(if $(call disc,$2),src/dc/lib/$1) src/lib/$1
srcof = $(firstword $(wildcard $(foreach d,$(DIRS_$2),$d/$1.c $d/$1.src) \
	$(foreach d,$(call libdirs,*,$2),$d/$1.c $d/$1.cpp $d/$1.src) $(call libsrc,$1,$2)))
# LIBRARY_NAME: a library's module with the name of one of Capcom's
libsrc = $(foreach l,$(firstword $(subst _, ,$1)),$(foreach d,$(call libdirs,$l,$2),$d/$(1:$l_%=%).c))
# a module's own options, its folder's, or else its library's in src/lib
optsof = $(or $(wildcard $(basename $1).options),$(wildcard $(dir $1)options),src/lib/$(notdir $(patsubst %/,%,$(dir $1)))/options)
sega = $(filter src/lib/% src/dc/lib/%,$1)$(wildcard $(basename $1).options)
# the folders of headers of a module of Capcom's: its own first, then include and the program's others
empty =
space = $(empty) $(empty)
own = $(patsubst %/,%,$(dir $1))
incs = $(subst $(space),$(comma),$(strip $(filter-out src,$(own)) include $(filter-out src $(own),$(DIRS_$2))))

# $1: a module, $2: its source, $3: its program
define MODULE
build/obj/$3/$1.obj: $2 $(if $(filter %.c %.cpp,$2),$(wildcard include/*.h $(DIRS_$3:%=%/*.h) $(dir $2)*.h)) | build/obj/$3
	@echo $2
ifneq ($(filter %.src,$2),)
	@"$$(SHC)/asmsh.exe" $$(call win,$2) -object='build\obj\$3\$1.obj' $$(AFLAGS) >build/obj/$3/$1.log; r=$$$$?; \
		grep '(E)\|(W)' build/obj/$3/$1.log; [ $$$$r = 0 ]
else ifneq ($(filter %.cpp,$2),)
	@# a C++ module (Sega's modem library), by the release's shcpp.exe: its command line is too short
	@# for the options, so they go in a subcommand file
	@mkdir -p build/tmp/$3_$1; printf '%s\n' '$$(shell cat $(call optsof,$2)) -include=$(subst /,\,$(dir $2)),include -object=build\obj\$3\$1.obj' \
		>build/tmp/$3_$1/options.sub; SHCPP_TMP='build\tmp\$3_$1' SHCPP_LIB='$$(call shcof,$2)' "$$(call shcof,$2)/shcpp.exe" \
		$$(call win,$2) -subcommand='build\tmp\$3_$1\options.sub' >build/obj/$3/$1.log 2>&1; r=$$$$?; \
		grep ') : \|(E)' build/obj/$3/$1.log; [ $$$$r = 0 ]
else ifneq ($(call sega,$2),)
	@mkdir -p build/tmp/$3_$1; SHC_TMP='build\tmp\$3_$1' SHC_LIB='$$(call shcof,$2)' "$$(call shcof,$2)/shc.exe" $$(call win,$2) $$(shell cat $(call optsof,$2)) \
		-include=$$(call win,$(dir $2)),include,'build\orig' \
		$(if $(shell grep -l 'pragma inline_asm' $2),-code=asmcode -object='build\tmp\$3_$1\$1.src',-object='build\obj\$3\$1.obj') \
		>build/obj/$3/$1.log 2>&1; r=$$$$?; \
		$(if $(shell grep -l 'pragma inline_asm' $2),[ $$$$r = 0 ] && { "$$(call shcof,$2)/asmsh.exe" 'build\tmp\$3_$1\$1.src' -object='build\obj\$3\$1.obj' $$(AFLAGS) >>build/obj/$3/$1.log; r=$$$$?; };) \
		grep ') : \|(E)' build/obj/$3/$1.log; [ $$$$r = 0 ]
else
	@mkdir -p build/tmp/$3_$1; SHC_TMP='build\tmp\$3_$1' "$$(SHC)/shc.exe" $$(call win,$2) $$(COPTS),$(MACROS_$3) \
		-include='$(subst /,\,$(call incs,$2,$3))' -object='build\obj\$3\$1.obj' >build/obj/$3/$1.log 2>&1; \
		r=$$$$?; grep ') : ' build/obj/$3/$1.log; [ $$$$r = 0 ]
endif
endef

# $1: a program
define PROGRAM
$(foreach n,$(call names,$1),$(eval $(call MODULE,$n,$(or $(call srcof,$n,$1),$(error no source for $n of $1)),$1)))

build/obj/$1:
	mkdir -p $$@

# the libraries its link takes, as build/sdk/libs has the arcade's
build/sdk/$1libs: $(call subof,$1).sub
	@n=0; printf '%s\n' '$$(SDK_LIBS)' | tr ';' '\n' | while read -r d; do n=$$$$((n + 1)); mkdir -p build/sdk/$$$$n; \
		for f in $$$$(grep -oh "sdk.$$$$n.[a-z0-9_]*[.][a-z]*" $$< | sort -u | sed 's/sdk.[0-9]*.//'); do \
			cp "$$$$d/$$$$f" build/sdk/$$$$n/ || exit 1; done; done
	@touch $$@

build/$(call subof,$1).abs: $(patsubst %,build/obj/$1/%.obj,$(call names,$1)) $(patsubst %,build/obj/%.obj,$(call shared,$1)) build/sdk/$1libs $(call subof,$1).sub
	"$$(SHC)/lnk.exe" -subcommand=$(call subof,$1).sub >build/lnk$1.log 2>&1; r=$$$$?; grep '^[*][*]' build/lnk$1.log; [ $$$$r = 0 ]

$(call binof,$1): build/$(call subof,$1).abs
	@mkdir -p $$(dir $$@)
	$$(ELF2BIN) $(call fillof,$1) $$(call win,$$<) $$(call win,$$@) >build/$(call subof,$1).log 2>&1

$1: $(call binof,$1)
	@$$(call check,$(call binof,$1),$(SHA1_$1),$(IS_$1))
endef
$(foreach p,$(filter $(PROGRAMS),$(MAKECMDGOALS)),$(eval $(call PROGRAM,$p)))

# the program Sega's library sends to the I/O controller, from the original's cartridge (or Pro's disc)
build/orig/nla6149.h:
	$(PYTHON) tools/cvsrom.py --io $(ROM_DIR) build
build/obj/cvs1/nlam.obj: | build/orig/nla6149.h

clean:
	rm -rf build/obj build/tmp build/data $(CHARDATA) build/sdk/libs $(PROGRAMS:%=build/sdk/%libs) build/cvs.* build/cvstest.* build/cvsdc.* \
		$(foreach p,$(filter cvs1%,$(PROGRAMS)),build/$p.* build/$p) \
		build/fill.* build/tail.bin build/lnk*.log $(IMAGE) build/gdrom build/1ST_READ.BIN

.PHONY: all image databins $(PROGRAMS) clean
