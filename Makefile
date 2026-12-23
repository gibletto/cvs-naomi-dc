# Capcom vs. SNK Pro (NAOMI GD-ROM): the game image, SNKGD_SL.BIN decrypted; make dc builds the
# Dreamcast's program, 1ST_READ.BIN. Set SHC to the bin folder of Hitachi SHC 5.1 Release 08,
# SHC_5_0R10 to SHC 5.0 Release 10's, for dc SHC_5_0R28 to Release 28's, and SDK_LIBS to the SDK's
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
build/obj/nlam.obj: | $(DATA)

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

# The Dreamcast program, 1ST_READ.BIN of the Japanese disc (make dc). SDK_LIBS has three more folders
# (README.md). Each object that cvsdc.sub links is compiled from the first of src/dc, src, src/dc/lib and src/lib that has it:
# Capcom's with TARGET_DC defined, Sega's (and the start-up's, which has its own options) with theirs.
comma = ,
DCOPTS = $(COPTS),TARGET_DC
DC_SHA1 = d030cc0acfcba94bb29fa3948d31893b63b90283
DCNAMES = $(shell tr -d '\r' <cvsdc.sub | sed -n 's/^input build.obj.dc.\(.*\)\.obj$$/\1/p')
DCOBJS = $(patsubst %,build/obj/dc/%.obj,$(DCNAMES))
dcsrc = $(firstword $(wildcard src/dc/$1.c src/dc/$1.src src/$1.c src/$1.src src/dc/lib/*/$1.c \
	src/dc/lib/*/$1.cpp src/dc/lib/*/$1.src src/lib/*/$1.c src/lib/*/$1.src $(call libsrc,$1)))
# LIBRARY_NAME: a library's module with the name of one of Capcom's
libsrc = $(foreach l,$(firstword $(subst _, ,$1)),src/dc/lib/$l/$(1:$l_%=%).c src/lib/$l/$(1:$l_%=%).c)
# a module's own options, its folder's, or else its library's in src/lib
dcopts = $(or $(wildcard $(basename $1).options),$(wildcard $(dir $1)options),src/lib/$(notdir $(patsubst %/,%,$(dir $1)))/options)
sega = $(filter src/lib/% src/dc/lib/%,$1)$(wildcard $(basename $1).options)

define DCMODULE
build/obj/dc/$1.obj: $2 $(if $(filter %.c %.cpp,$2),$(wildcard include/*.h $(dir $2)*.h)) | build/obj/dc
	@echo $2
ifneq ($(filter %.src,$2),)
	@"$$(SHC)/asmsh.exe" $$(call win,$2) -object='build\obj\dc\$1.obj' $$(AFLAGS) >build/obj/dc/$1.log; r=$$$$?; \
		grep '(E)\|(W)' build/obj/dc/$1.log; rm -f build/obj/dc/$1.log; [ $$$$r = 0 ]
else ifneq ($(filter %.cpp,$2),)
	@# a C++ module (Sega's modem library), by the release's shcpp.exe: its command line is too short
	@# for the options, so they go in a subcommand file
	@mkdir -p build/tmp/dc_$1; printf '%s\n' '$$(shell cat $(call dcopts,$2)) -include=$(subst /,\,$(dir $2)),include -object=build\obj\dc\$1.obj' \
		>build/tmp/dc_$1/options.sub; SHCPP_TMP='build\tmp\dc_$1' SHCPP_LIB='$$(call shcof,$2)' "$$(call shcof,$2)/shcpp.exe" \
		$$(call win,$2) -subcommand='build\tmp\dc_$1\options.sub' >build/obj/dc/$1.log 2>&1; r=$$$$?; \
		rm -rf build/tmp/dc_$1; grep ') : \|(E)' build/obj/dc/$1.log; rm -f build/obj/dc/$1.log; [ $$$$r = 0 ]
else ifneq ($(call sega,$2),)
	@mkdir -p build/tmp/dc_$1; SHC_TMP='build\tmp\dc_$1' SHC_LIB='$$(call shcof,$2)' "$$(call shcof,$2)/shc.exe" $$(call win,$2) $$(shell cat $(call dcopts,$2)) \
		-include=$$(call win,$(dir $2)),include \
		$(if $(shell grep -l 'pragma inline_asm' $2),-code=asmcode -object='build\tmp\dc_$1\$1.src',-object='build\obj\dc\$1.obj') \
		>build/obj/dc/$1.log 2>&1; r=$$$$?; \
		$(if $(shell grep -l 'pragma inline_asm' $2),[ $$$$r = 0 ] && { "$$(call shcof,$2)/asmsh.exe" 'build\tmp\dc_$1\$1.src' -object='build\obj\dc\$1.obj' $$(AFLAGS) >>build/obj/dc/$1.log; r=$$$$?; };) \
		rm -rf build/tmp/dc_$1; grep ') : \|(E)' build/obj/dc/$1.log; rm -f build/obj/dc/$1.log; [ $$$$r = 0 ]
else
	@mkdir -p build/tmp/dc_$1; SHC_TMP='build\tmp\dc_$1' "$$(SHC)/shc.exe" $$(call win,$2) $$(DCOPTS) \
		-include=$(if $(filter src/dc/%,$2),'src\dc'$$(comma)include,include$$(comma)'src\dc') -object='build\obj\dc\$1.obj' >build/obj/dc/$1.log 2>&1; \
		r=$$$$?; rm -rf build/tmp/dc_$1; grep ') : ' build/obj/dc/$1.log; rm -f build/obj/dc/$1.log; [ $$$$r = 0 ]
endif
endef
ifneq ($(filter dc build/1ST_READ.BIN build/cvsdc.%,$(MAKECMDGOALS)),)
$(foreach n,$(DCNAMES),$(eval $(call DCMODULE,$n,$(call dcsrc,$n))))
endif

build/obj/dc:
	mkdir -p $@

# the libraries the Dreamcast link takes, as build/sdk/libs has the arcade's
build/sdk/dclibs: cvsdc.sub
	@n=0; printf '%s\n' '$(SDK_LIBS)' | tr ';' '\n' | while read -r d; do n=$$((n + 1)); mkdir -p build/sdk/$$n; \
		for f in $$(grep -oh "sdk.$$n.[a-z0-9_]*[.][a-z]*" cvsdc.sub | sort -u | sed 's/sdk.[0-9]*.//'); do \
			cp "$$d/$$f" build/sdk/$$n/ || exit 1; done; done
	@touch $@

build/cvsdc.abs: $(DCOBJS) build/sdk/dclibs cvsdc.sub
	"$(SHC)/lnk.exe" -subcommand=cvsdc.sub >build/lnkdc.log 2>&1; r=$$?; grep '^[*][*]' build/lnkdc.log; [ $$r = 0 ]

# from 8C010000 to the end of DSG; the Dreamcast's gaps are 0
build/1ST_READ.BIN: build/cvsdc.abs
	rm -f $@; cd build && $(ELF2BIN) -b 00 -s 8C010000 cvsdc.abs 1ST_READ.BIN >cvsdc.log 2>&1

dc: build/1ST_READ.BIN
	@echo "$(DC_SHA1) *build/1ST_READ.BIN" | sha1sum -c - >/dev/null 2>&1 \
		&& echo "build/1ST_READ.BIN is the disc's: SHA-1 $(DC_SHA1)" \
		|| { echo "build/1ST_READ.BIN is not the disc's"; exit 1; }

clean:
	rm -rf build/obj build/tmp build/data $(CHARDATA) build/sdk/libs build/sdk/dclibs build/cvs.* build/cvstest.* build/cvsdc.* \
		build/fill.* build/tail.bin build/lnk*.log $(IMAGE) build/gdrom build/1ST_READ.BIN

.PHONY: all image databins dc clean
