DEBUG := NO

DEBUG_CXXFLAGS := -g -Wall
RELEASE_CXXFLAGS := -Wall -O3

ifeq (YES, $(DEBUG))
	CXXFLAGS := $(DEBUG_CXXFLAGS) -DDEBUG
else
	CXXFLAGS := $(RELEASE_CXXFLAGS)
endif

CXXFLAGS := $(CXXFLAGS) `wx-config --cxxflags`
INC = -I../misc -I../cal
CXX ?= $(shell wx-config --cxx)

INSTALL = install
INSTALL_PROGRAM = $(INSTALL)
INSTALL_DATA = $(INSTALL) -m 644
INSTALL_DIR = $(INSTALL) -d -m 755

prefix ?= /usr/local
exec_prefix ?= $(prefix)
bindir ?= $(prefix)/bin
datarootdir ?= $(prefix)/share
datadir ?= $(datarootdir)

OBJECTS = ../misc/scaldate.o ../cal/french.o ../cal/cal.o ../misc/jdn_l.o ../cal/jewish.o ../cal/julian.o ../misc/commafmt.o ../cal/maya.o ../cal/shire.o ../cal/stardate.o ./calendar.o ./configuration.o ./library.o ./general.o ./cdaywx.o 

.SUFFIXES:	.o .cpp

all:    cdaywx

%.o	: %.cpp
	$(CXX) -c $(CXXFLAGS) $(INC) $< -o $@

cdaywx:	$(OBJECTS)
	$(CXX) -o cdaywx $(OBJECTS) `wx-config --libs`  /usr/local/lib/libwx*

clean:
	rm -f *.o cdaywx *.d
