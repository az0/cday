@echo off
call \mingw\m.bat
mingw32-make.exe CC="gcc" RM="del" -f makefile.gcc
