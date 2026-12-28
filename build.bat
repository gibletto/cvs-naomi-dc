@echo off
setlocal
pushd "%~dp0"
rem Capcom vs. SNK Pro (NAOMI GD-ROM) - the game image, SNKGD_SL.BIN decrypted (same steps as the
rem Makefile). Set SHC to the bin folder of Hitachi SHC 5.1 Release 08, SHC_5_0R10 to SHC 5.0 Release
rem 10's (and for the discs SHC_5_0R28 to Release 28's) and SDK_LIBS to the SDK's library folders
rem (README.md), and put your disc and its PIC in rom\ (or the folder ROM_DIR names).
rem build.bat dc builds the Dreamcast program, build\1ST_READ.BIN. The original Capcom vs. SNK's: build.bat cvs1
rem (its cartridge's game program), cvs1test (its test program), cvs1dc, cvs1us and cvs1eu (its Japanese, USA and
rem European discs').
if "%SHC%"=="" echo set SHC to the folder of SHC 5.1 Release 08& goto fail
if "%SDK_LIBS%"=="" echo set SDK_LIBS to the SDK library folders, separated by ;& goto fail
if "%PYTHON%"=="" set PYTHON=python
if "%ROM_DIR%"=="" set ROM_DIR=rom
if not "%~1"=="" goto program
set DATA=build\link\data_2D0000.bin
rem what the source does not have, taken from your disc (tools\cvsrom.py): the rest of the game's
rem data (the pictures, the sound and the stages, image 0x2D0000 to its end), and the program Sega's
rem library sends to the I/O controller
set FROMDISC=
if not exist %DATA% set FROMDISC=1
if not exist build\orig\nla6149.h set FROMDISC=1
if defined FROMDISC %PYTHON% tools\cvsrom.py %ROM_DIR% build || goto fail
set SHC_LIB=%SHC%
set SHC_TMP=build\tmp
rem Capcom's compiler options
set COPTS=-cpu=sh4 -endian=little -fpu=single -round=nearest -macsave=0 -pic=0 -optimize=1 -size -string=const -extra=a=400 -define=_STRICT_UNION_,__DEV_TYPE_DC__
set AOPTS=-cpu=sh4 -endian=little
set OBJ=build\obj
set TOBJ=build\obj\test
set SHA1=7462c2166d329c655b4b6ec312c069e886056349
set MAIN_SHA1=c9cdd52cddb63613121fd2c55e1cf236c383f976
set TEST_SHA1=07d363e1bf321a2c527fef4d926af13934103590
set SUBS=cvs.sub cvstest.sub
for %%d in (%OBJ% %TOBJ% build\tmp) do if not exist %%d mkdir %%d

echo compiling
for %%f in (src\*.c) do (
	"%SHC%\shc.exe" %%f %COPTS% -include=include -object=%OBJ%\%%~nf.obj >%OBJ%\shc.log 2>&1 || (type %OBJ%\shc.log & goto fail)
	findstr /c:") : " %OBJ%\shc.log
)
for %%f in (src\*.src) do (
	"%SHC%\asmsh.exe" %%f -object=%OBJ%\%%~nf.obj %AOPTS% >%OBJ%\asm.log || (type %OBJ%\asm.log & goto fail)
)
rem Sega's modules: each library's options are in src\lib\LIBRARY\options (a module's own in
rem MODULE.options)
for /d %%d in (src\lib\*) do (
	for %%f in (%%d\*.c) do call :libc %%d %%f || goto fail
	for %%f in (%%d\*.src) do (
		"%SHC%\asmsh.exe" %%f -object=%OBJ%\%%~nf.obj %AOPTS% >%OBJ%\asm.log || (type %OBJ%\asm.log & goto fail)
	)
)
rem the test program's own modules; the rest of it is main's start-up and Sega's
for %%f in (src\test\*.c) do (
	"%SHC%\shc.exe" %%f %COPTS% -include=src\test,include -object=%TOBJ%\%%~nf.obj >%OBJ%\shc.log 2>&1 || (type %OBJ%\shc.log & goto fail)
	findstr /c:") : " %OBJ%\shc.log
)
for %%f in (src\test\*.src) do (
	"%SHC%\asmsh.exe" %%f -object=%TOBJ%\%%~nf.obj %AOPTS% >%OBJ%\asm.log || (type %OBJ%\asm.log & goto fail)
)
if exist %OBJ%\shc.log del %OBJ%\shc.log
if exist %OBJ%\asm.log del %OBJ%\asm.log

echo the fighters' data
rem data\*.c: each file is a part of a fighter's pack, linked alone at 0 (its tables hold offsets
rem from its own start); tools\chrpack.py packs them as the image has them, at 0x240000.
rem A file is built again only when it differs from the copy kept of the one built last, or a header does
if not exist build\data mkdir build\data
copy /b include\*.h build\data\headers.new >nul
fc /b build\data\headers.new build\data\headers.old >nul 2>&1 || del build\data\*.c 2>nul
move /y build\data\headers.new build\data\headers.old >nul
for %%f in (data\*.c) do call :data %%~nf || goto fail
%PYTHON% tools\chrpack.py build\data build\chardata.bin || goto fail

echo copying the libraries
rem build\sdk\N has those the links take from the Nth folder of SDK_LIBS
set N=0
for %%d in ("%SDK_LIBS:;=" "%") do call :sdk "%%~d" || goto fail

echo linking
"%SHC%\lnk.exe" -subcommand=cvs.sub >build\lnk.log || (findstr /b /c:"**" build\lnk.log & goto fail)
"%SHC%\lnk.exe" -subcommand=cvstest.sub >build\lnktest.log || (findstr /b /c:"**" build\lnktest.log & goto fail)
for %%f in (cvs cvstest fill tail) do if exist build\%%f.bin del build\%%f.bin
rem the head and the main program from 0C020000 (image 0), and the test program from 0C020000
rem (image 0x200000), to the end of their data: between sections the fill is elf2bin's 0xFF
pushd build
"%SHC%\elf2bin.exe" -b ff -s 0C020000 cvs.abs cvs.bin >cvs.log 2>&1
"%SHC%\elf2bin.exe" -b ff -s 0C020000 cvstest.abs cvstest.bin >cvstest.log 2>&1
popd

rem the 0xFF after the main program (up to 0x200000) and after the test program (to 0x240000) is cut
rem to length from a link of nothing else
>build\fill.src echo           .SECTION  FILL,DATA,ALIGN=4
echo           .DATAB.B  H'80000,H'FF>>build\fill.src
echo           .END>>build\fill.src
echo input build\fill.obj>build\fill.sub
echo output build\fill.abs>>build\fill.sub
echo elf>>build\fill.sub
echo form a>>build\fill.sub
echo start FILL(0)>>build\fill.sub
echo exit>>build\fill.sub
"%SHC%\asmsh.exe" build\fill.src -object=build\fill.obj %AOPTS% >build\fill.log || goto fail
"%SHC%\lnk.exe" -subcommand=build\fill.sub >>build\fill.log || goto fail
for %%f in (build\cvs.bin) do set /a PAD=0x200000-%%~zf
rem the length in hexadecimal
%ComSpec% /c exit %PAD%
"%SHC%\elf2bin.exe" -s 0 -e %=ExitCode% build\fill.abs build\fill.bin >>build\fill.log 2>&1
for %%f in (build\cvstest.bin) do set /a PAD=0x40000-%%~zf
%ComSpec% /c exit %PAD%
"%SHC%\elf2bin.exe" -s 0 -e %=ExitCode% build\fill.abs build\tail.bin >>build\fill.log 2>&1

rem SNKGD_SL.BIN: the head and the main program, 0xFF up to 0x200000 (the main program's load is
rem 0x200000 bytes from 0x1000, so its last 0x1000 are the test program's first), the test program
rem and 0xFF to 0x240000, the fighters' data (0x90000 bytes), then the rest of the game's data to the
rem image's end (cut from your image)
copy /b build\cvs.bin+build\fill.bin+build\cvstest.bin+build\tail.bin+build\chardata.bin+%DATA% build\SNKGD_SL.BIN >nul
rem the two programs and the image are checked, and the image is encrypted again with the PIC's
rem key, which gives SNKGD_SL.BIN as the GD-ROM has it (tools\cvsrom.py checks it)
call :check build\cvs.bin %MAIN_SHA1% "the arcade's head and main program" || goto fail
call :check build\cvstest.bin %TEST_SHA1% "the arcade's test program" || goto fail
call :check build\SNKGD_SL.BIN %SHA1% "the arcade's" || goto fail
%PYTHON% tools\cvsrom.py --encrypt %ROM_DIR% build\SNKGD_SL.BIN build\gdrom\SNKGD_SL.BIN || goto fail
popd
exit /b 0

:program
rem One program, linked by its own list: the Dreamcast's of Japan's disc (dc), or one of the original's. Each object
rem the list takes from build\obj\PROGRAM is compiled from the first of the program's folders (DIRS) that has it,
rem then of Sega's (LIBS): Capcom's with the program's macros defined, Sega's (and the start-up's, which has its own
rem options) with theirs. The discs' programs need three more folders in SDK_LIBS (README.md).
set PROG=
if /i "%~1"=="dc" (
	set PROG=dc
	set MACROS=TARGET_DC
	set DIRS=src\dc src
	set SHA1=d030cc0acfcba94bb29fa3948d31893b63b90283
	set IS=the disc's
)
if /i "%~1"=="cvs1" (
	set PROG=cvs1
	set MACROS=CVS1,CVS1_AC
	set DIRS=src\cvs1 src
	set SHA1=782845d8f74c91056aaa122e4e3de66f80580798
	set IS=the original's cartridge's head and main program
)
if /i "%~1"=="cvs1test" (
	set PROG=cvs1test
	set MACROS=CVS1,CVS1_AC
	set DIRS=src\test
	set SHA1=96783926ac45809bbf4ccf76e1e881c6fd95cd92
	set IS=the original's cartridge's test program
)
if /i "%~1"=="cvs1dc" (
	set PROG=cvs1dc
	set MACROS=TARGET_DC,CVS1,CVS1_DC
	set DIRS=src\cvs1\dc src\dc src\cvs1 src
	set SHA1=9155ad6087f7148955d5a1dceb383c611c4b426d
	set IS=the original's Japanese disc's
)
if /i "%~1"=="cvs1us" (
	set PROG=cvs1us
	set MACROS=TARGET_DC,CVS1,CVS1_DC,CVS1_WEST,CVS1_US
	set DIRS=src\cvs1\dc src\dc src\cvs1 src
	set SHA1=11d2d17efdb7a32c69fccbb283b8915510b1a293
	set IS=the original's USA disc's
)
if /i "%~1"=="cvs1eu" (
	set PROG=cvs1eu
	set MACROS=TARGET_DC,CVS1,CVS1_DC,CVS1_WEST,CVS1_EU
	set DIRS=src\cvs1\dc src\dc src\cvs1 src
	set SHA1=d960a9e5713ce1e05b7b24c51466d973582892cb
	set IS=the original's European disc's
)
if not defined PROG echo no program %1: dc, cvs1, cvs1test, cvs1dc, cvs1us or cvs1eu& goto fail
set SUBS=%PROG%.sub
if "%PROG%"=="dc" set SUBS=cvsdc.sub
for %%f in (%SUBS%) do set LINK=%%~nf
rem a disc's program: from 8C010000 to the end of DSG, its gaps 0. The cartridge's, from 0C020000, have 0xFF there
set LIBS=src\dc\lib src\lib
set BIN=build\%PROG%\1ST_READ.BIN
if "%PROG%"=="dc" set BIN=build\1ST_READ.BIN
set FILL=-b 00 -s 8C010000
if "%MACROS:TARGET_DC=%"=="%MACROS%" (
	set LIBS=src\lib
	set BIN=build\%PROG%.bin
	set FILL=-b ff -s 0C020000
)
rem the program Sega's library sends to the I/O controller, from your cartridge or disc (tools\cvsrom.py)
if "%LIBS%"=="src\lib" if not exist build\orig\nla6149.h %PYTHON% tools\cvsrom.py --io %ROM_DIR% build || goto fail
set SHC_LIB=%SHC%
set SHC_TMP=build\tmp
set COPTS=-cpu=sh4 -endian=little -fpu=single -round=nearest -macsave=0 -pic=0 -optimize=1 -size -string=const -extra=a=400 -define=_STRICT_UNION_,__DEV_TYPE_DC__,%MACROS%
set AOPTS=-cpu=sh4 -endian=little
rem the folders of headers after include: the program's, but src
set INCS=include
for %%d in (%DIRS%) do if not "%%d"=="src" call set INCS=%%INCS%%,%%d
for %%d in (build\obj\%PROG% build\tmp) do if not exist %%d mkdir %%d
for %%d in (%BIN%) do if not exist "%%~dpd" mkdir "%%~dpd"
echo compiling
for /f "tokens=2" %%i in ('findstr /b /c:"input build\obj" %SUBS%') do call :object %%i || goto fail
del build\obj\%PROG%\shc.log build\obj\%PROG%\asm.log 2>nul
echo copying the libraries
set N=0
for %%d in ("%SDK_LIBS:;=" "%") do call :sdk "%%~d" || goto fail
echo linking
"%SHC%\lnk.exe" -subcommand=%SUBS% >build\lnk%PROG%.log || (findstr /b /c:"**" build\lnk%PROG%.log & goto fail)
if exist %BIN% del %BIN%
"%SHC%\elf2bin.exe" %FILL% build\%LINK%.abs %BIN% >build\%LINK%.log 2>&1
call :check %BIN% %SHA1% "%IS%" || goto fail
popd
exit /b 0

:check
rem %1 is %3 if its SHA-1 is %2
certutil -hashfile %1 SHA1 | findstr /i /c:"%2" >nul || (echo %1 is not %~3& exit /b 1)
echo %1 is %~3: SHA-1 %2
exit /b 0

:object
rem compile the object %1 from the first source that has it; LIBRARY_NAME is a library's module with the name of
rem one of Capcom's. An object not in the program's own folder is one of Pro's build, made the same way
set OBJ=%1
for %%d in (%DIRS%) do for %%f in (%%d\%~n1.c %%d\%~n1.src) do if exist %%f (call :one %%f %%d & exit /b)
for %%l in (%LIBS%) do for /d %%d in (%%l\*) do for %%f in (%%d\%~n1.c %%d\%~n1.cpp %%d\%~n1.src) do if exist %%f (call :one %%f %%d & exit /b)
for /f "tokens=1* delims=_" %%a in ("%~n1") do for %%l in (%LIBS%) do if exist %%l\%%a\%%b.c (call :one %%l\%%a\%%b.c %%l\%%a & exit /b)
rem the test program shares the main one's start-up
if exist src\%~n1.src (call :one src\%~n1.src src & exit /b)
if exist src\%~n1.c (call :one src\%~n1.c src & exit /b)
echo no source for %1
exit /b 1
:one
if /i "%~x1"==".src" (
	"%SHC%\asmsh.exe" %1 -object=%OBJ% %AOPTS% >build\obj\%PROG%\asm.log || (type build\obj\%PROG%\asm.log & exit /b 1)
	exit /b 0
)
set LIB=%2
for %%l in ("%LIB%") do set LIBNAME=%%~nxl
for %%l in ("%LIB%\..") do set LIBDIR=%%~nxl
if exist %~dpn1.options goto sega
if /i "%LIBDIR%"=="lib" goto sega
set INC=%INCS%
if not "%LIB%"=="src" set INC=%LIB%,%INCS%
"%SHC%\shc.exe" %1 %COPTS% -include=%INC% -object=%OBJ% >build\obj\%PROG%\shc.log 2>&1 || (type build\obj\%PROG%\shc.log & exit /b 1)
findstr /c:") : " build\obj\%PROG%\shc.log
exit /b 0
:sega
rem Sega's (and the start-up's): the module's options, its folder's, or else its library's in src\lib;
rem one with inline assembler is compiled to assembler source and assembled
set OPTS=src\lib\%LIBNAME%\options
if exist %LIB%\options set OPTS=%LIB%\options
if exist %~dpn1.options set OPTS=%~dpn1.options
set /p OPTS=<%OPTS%
call :release %LIB% %~dpn1 || exit /b 1
findstr /c:"#pragma inline_asm" %1 >nul && goto segasm
if /i "%~x1"==".cpp" goto segacpp
"%CC%\shc.exe" %1 %OPTS% -include=%LIB%,include,build\orig -object=%OBJ% >build\obj\%PROG%\shc.log 2>&1 || (type build\obj\%PROG%\shc.log & exit /b 1)
findstr /c:") : " build\obj\%PROG%\shc.log
set SHC_LIB=%SHC%
exit /b 0
:segacpp
rem a C++ module (Sega's modem library), by the release's shcpp.exe: its command line is too short
rem for the options, so they go in a subcommand file
>build\tmp\%~n1.sub echo %OPTS% -include=%LIB%,include,build\orig -object=%OBJ%
set SHCPP_LIB=%CC%
set SHCPP_TMP=%SHC_TMP%
"%CC%\shcpp.exe" %1 -subcommand=build\tmp\%~n1.sub >build\obj\%PROG%\shc.log 2>&1 || (type build\obj\%PROG%\shc.log & exit /b 1)
findstr /c:") : " build\obj\%PROG%\shc.log
del build\tmp\%~n1.sub
set SHC_LIB=%SHC%
exit /b 0
:segasm
"%CC%\shc.exe" %1 %OPTS% -code=asmcode -include=%LIB%,include,build\orig -object=build\tmp\%~n1.src >build\obj\%PROG%\shc.log 2>&1 || (type build\obj\%PROG%\shc.log & exit /b 1)
"%CC%\asmsh.exe" build\tmp\%~n1.src -object=%OBJ% %AOPTS% >build\obj\%PROG%\asm.log || (type build\obj\%PROG%\asm.log & exit /b 1)
set SHC_LIB=%SHC%
exit /b 0

:data
rem compile data\%1.c, link it at 0 and convert it to build\data\%1.bin
if exist build\data\%1.bin fc /b data\%1.c build\data\%1.c >nul 2>&1 && exit /b 0
if exist build\data\%1.c del build\data\%1.c
"%SHC%\shc.exe" data\%1.c %COPTS% -include=include -object=build\data\%1.obj >build\data\shc.log 2>&1 || (type build\data\shc.log & exit /b 1)
findstr /c:") : " build\data\shc.log
>build\data\link.sub echo input build\data\%1.obj
echo output build\data\%1.abs>>build\data\link.sub
echo elf>>build\data\link.sub
echo form a>>build\data\link.sub
echo start C(0)>>build\data\link.sub
echo exit>>build\data\link.sub
"%SHC%\lnk.exe" -subcommand=build\data\link.sub >build\data\lnk.log || (findstr /b /c:"**" build\data\lnk.log & exit /b 1)
if exist build\data\%1.bin del build\data\%1.bin
"%SHC%\elf2bin.exe" build\data\%1.abs build\data\%1.bin >build\data\lnk.log 2>&1 || exit /b 1
del build\data\%1.obj build\data\%1.abs
copy /y data\%1.c build\data\%1.c >nul
exit /b 0

:sdk
rem copy the libraries that the links take from %1, the next folder of SDK_LIBS
set /a N+=1
if not exist build\sdk\%N% mkdir build\sdk\%N%
for /f "tokens=4,5 delims=\( " %%a in ('findstr /c:"input build\sdk" %SUBS%') do (
	if "%%a"=="%N%" if not exist build\sdk\%N%\%%b copy /y "%~1\%%b" build\sdk\%N% >nul || exit /b 1
)
exit /b 0

:libc
rem compile %2, a module of the library in %1; one with inline assembler is compiled to assembler
rem source and assembled, as Sega's makefiles did
set OPTS=%1\options
if exist %~dpn2.options set OPTS=%~dpn2.options
set /p OPTS=<%OPTS%
call :release %1 %~dpn2 || exit /b 1
findstr /c:"#pragma inline_asm" %2 >nul && goto libasm
"%CC%\shc.exe" %2 %OPTS% -include=%1,include,build\orig -object=%OBJ%\%~n2.obj >%OBJ%\shc.log 2>&1 || (type %OBJ%\shc.log & exit /b 1)
findstr /c:") : " %OBJ%\shc.log
set SHC_LIB=%SHC%
exit /b 0
:libasm
"%CC%\shc.exe" %2 %OPTS% -code=asmcode -include=%1,include,build\orig -object=build\tmp\%~n2.src >%OBJ%\shc.log 2>&1 || (type %OBJ%\shc.log & exit /b 1)
"%CC%\asmsh.exe" build\tmp\%~n2.src -object=%OBJ%\%~n2.obj %AOPTS% >%OBJ%\asm.log || (type %OBJ%\asm.log & exit /b 1)
set SHC_LIB=%SHC%
exit /b 0

:release
rem the compiler for a module of the library in folder %1: SHC unless the module's file %2.shc, or the
rem folder's file shc, names an older release that built it (5.0r10: the one in SHC_5_0R10)
set CC=%SHC%
set REL=
if exist %1\shc set /p REL=<%1\shc
if exist %2.shc set /p REL=<%2.shc
if not defined REL exit /b 0
if not defined SHC_%REL:.=_% echo set SHC_%REL:.=_% to the folder of SHC %REL%& exit /b 1
call set CC=%%SHC_%REL:.=_%%%
set SHC_LIB=%CC%
exit /b 0

:fail
popd
exit /b 1
