@echo off
call \mingw\m.bat
REM mingw32-make.exe CC="gcc" -f makefile.gcc | more
mingw32-make.exe CC="c++" -f makefile.gcc | more
SET Path=c:\windows\;c:\windows\command;c:\utils;c:\mingw\bin\
REM gcc.exe -I.\cal -I.\misc -c *.c
REM pause
REM gcc.exe -I.\cal -I.\misc cday.c *.o cal\*.o misc\*.o
REM gcc.exe -I./cal -I./misc cday.c libcday.a cal/libcal.a misc/libmisc.a