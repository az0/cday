#!/bin/bash

MINGW_PREFIX=i386-mingw32

export CC=$MINGW_PREFIX-gcc
export CXX=$MINGW_PREFIX-c++
export LD=$MINGW_PREFIX-ld
export AR=$MINGW_PREFIX-ar
export AS=$MINGW_PREFIX-as
export NM=$MINGW_PREFIX-nm
export STRIP=$MINGW_PREFIX-strip
export RANLIB=$MINGW_PREFIX-ranlib
export DLLTOOL=$MINGW_PREFIX-dlltool
export OBJDUMP=$MINGW_PREFIX-objdump
export RESCOMP=$MINGW_PREFIX-windres
export CFLAGS=-I/usr/local/i386-mingw32/include/
export CXXFLAGS=-I/usr/local/i386-mingw32/include/
export PATH=/usr/local/i386-mingw32/bin/:$PATH


make -f Makefile.win
