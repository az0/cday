@echo off
call \mingw\m.bat
mingw32-make.exe CC="c++" -f makefile.gcc | more
REM SET Path=c:\windows\;c:\windows\command;c:\utils;c:\mingw\bin\
