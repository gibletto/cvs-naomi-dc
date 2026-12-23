@echo off
setlocal
pushd "%~dp0"
rem Capcom vs. SNK Pro (NAOMI GD-ROM) - the game image, SNKGD_SL.BIN decrypted (same steps as the
rem Makefile). Set SHC to the bin folder of Hitachi SHC 5.1 Release 08, SHC_5_0R10 to SHC 5.0 Release
rem 10's (and for dc SHC_5_0R28 to Release 28's) and SDK_LIBS to the SDK's library folders
rem (README.md), and put your disc and its PIC in rom\ (or the folder ROM_DIR names).
rem build.bat dc builds the Dreamcast program, build\1ST_READ.BIN.
if "%SHC%"=="" echo set SHC to the folder of SHC 5.1 Release 08& goto fail
if "%SDK_LIBS%"=="" echo set SDK_LIBS to the SDK library folders, separated by ;& goto fail
if "%PYTHON%"=="" set PYTHON=python
if "%ROM_DIR%"=="" set ROM_DIR=rom
if /i "%~1"=="dc" goto dc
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

:dc
rem The Dreamcast program, 1ST_READ.BIN of the Japanese disc (build.bat dc). SDK_LIBS has three more
rem folders (README.md). Each object that cvsdc.sub links is compiled from the first of src\dc,
rem src, src\dc\lib and src\lib that has it: Capcom's with TARGET_DC defined, Sega's (and the
rem start-up's, which has its own options) with theirs.
set SHC_LIB=%SHC%
set SHC_TMP=build\tmp
set COPTS=-cpu=sh4 -endian=little -fpu=single -round=nearest -macsave=0 -pic=0 -optimize=1 -size -string=const -extra=a=400 -define=_STRICT_UNION_,__DEV_TYPE_DC__,TARGET_DC
set AOPTS=-cpu=sh4 -endian=little
set SUBS=cvsdc.sub
set SHA1=d030cc0acfcba94bb29fa3948d31893b63b90283
for %%d in (build\obj\dc build\tmp) do if not exist %%d mkdir %%d
echo compiling
for /f "tokens=2" %%i in ('findstr /b /c:"input build\obj\dc" %SUBS%') do call :dcobj %%~ni || goto fail
del build\obj\dc\shc.log build\obj\dc\asm.log 2>nul
echo copying the libraries
set N=0
for %%d in ("%SDK_LIBS:;=" "%") do call :sdk "%%~d" || goto fail
echo linking
"%SHC%\lnk.exe" -subcommand=%SUBS% >build\lnkdc.log || (findstr /b /c:"**" build\lnkdc.log & goto fail)
if exist build\1ST_READ.BIN del build\1ST_READ.BIN
rem from 8C010000 to the end of DSG; the Dreamcast's gaps are 0
pushd build
"%SHC%\elf2bin.exe" -b 00 -s 8C010000 cvsdc.abs 1ST_READ.BIN >cvsdc.log 2>&1
popd
call :check build\1ST_READ.BIN %SHA1% "the disc's" || goto fail
popd
exit /b 0

:check
rem %1 is %3 if its SHA-1 is %2
certutil -hashfile %1 SHA1 | findstr /i /c:"%2" >nul || (echo %1 is not %~3& exit /b 1)
echo %1 is %~3: SHA-1 %2
exit /b 0

:dcobj
rem compile build\obj\dc\%1.obj from the first source that has it; LIBRARY_NAME is a library's
rem module with the name of one of Capcom's
set DCOBJ=%1
for %%d in (src\dc src) do for %%f in (%%d\%1.c %%d\%1.src) do if exist %%f (call :dcone %%f %%d & exit /b)
for %%l in (src\dc\lib src\lib) do for /d %%d in (%%l\*) do for %%f in (%%d\%1.c %%d\%1.cpp %%d\%1.src) do if exist %%f (call :dcone %%f %%d & exit /b)
for /f "tokens=1* delims=_" %%a in ("%1") do for %%l in (src\dc\lib src\lib) do if exist %%l\%%a\%%b.c (call :dcone %%l\%%a\%%b.c %%l\%%a & exit /b)
echo no source for build\obj\dc\%1.obj
exit /b 1
:dcone
if /i "%~x1"==".src" (
	"%SHC%\asmsh.exe" %1 -object=build\obj\dc\%DCOBJ%.obj %AOPTS% >build\obj\dc\asm.log || (type build\obj\dc\asm.log & exit /b 1)
	exit /b 0
)
set LIB=%2
for %%l in ("%LIB%") do set LIBNAME=%%~nxl
for %%l in ("%LIB%\..") do set LIBDIR=%%~nxl
if exist %~dpn1.options goto dclib
if /i "%LIBDIR%"=="lib" goto dclib
set INC=include,src\dc
if /i "%LIBNAME%"=="dc" set INC=src\dc,include
"%SHC%\shc.exe" %1 %COPTS% -include=%INC% -object=build\obj\dc\%DCOBJ%.obj >build\obj\dc\shc.log 2>&1 || (type build\obj\dc\shc.log & exit /b 1)
findstr /c:") : " build\obj\dc\shc.log
exit /b 0
:dclib
rem Sega's (and the start-up's): the module's options, its folder's, or else its library's in src\lib;
rem one with inline assembler is compiled to assembler source and assembled
set OPTS=src\lib\%LIBNAME%\options
if exist %LIB%\options set OPTS=%LIB%\options
if exist %~dpn1.options set OPTS=%~dpn1.options
set /p OPTS=<%OPTS%
call :release %LIB% %~dpn1 || exit /b 1
findstr /c:"#pragma inline_asm" %1 >nul && goto dclibasm
if /i "%~x1"==".cpp" goto dccpp
"%CC%\shc.exe" %1 %OPTS% -include=%LIB%,include -object=build\obj\dc\%DCOBJ%.obj >build\obj\dc\shc.log 2>&1 || (type build\obj\dc\shc.log & exit /b 1)
findstr /c:") : " build\obj\dc\shc.log
set SHC_LIB=%SHC%
exit /b 0
:dccpp
rem a C++ module (Sega's modem library), by the release's shcpp.exe: its command line is too short
rem for the options, so they go in a subcommand file
>build\tmp\%DCOBJ%.sub echo %OPTS% -include=%LIB%,include -object=build\obj\dc\%DCOBJ%.obj
set SHCPP_LIB=%CC%
set SHCPP_TMP=%SHC_TMP%
"%CC%\shcpp.exe" %1 -subcommand=build\tmp\%DCOBJ%.sub >build\obj\dc\shc.log 2>&1 || (type build\obj\dc\shc.log & exit /b 1)
findstr /c:") : " build\obj\dc\shc.log
del build\tmp\%DCOBJ%.sub
set SHC_LIB=%SHC%
exit /b 0
:dclibasm
"%CC%\shc.exe" %1 %OPTS% -code=asmcode -include=%LIB%,include -object=build\tmp\%DCOBJ%.src >build\obj\dc\shc.log 2>&1 || (type build\obj\dc\shc.log & exit /b 1)
"%CC%\asmsh.exe" build\tmp\%DCOBJ%.src -object=build\obj\dc\%DCOBJ%.obj %AOPTS% >build\obj\dc\asm.log || (type build\obj\dc\asm.log & exit /b 1)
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
