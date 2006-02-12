VERSION := 0.5.2

DEBUG := NO

DEBUG_CXXFLAGS := -g -W -Wall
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
INSTALL_PROGRAM = $(INSTALL) -s
INSTALL_DATA = $(INSTALL) -m 644
INSTALL_DIR = $(INSTALL) -d -m 755

prefix ?= /usr/local
exec_prefix ?= $(prefix)
bindir ?= $(prefix)/bin
datarootdir ?= $(prefix)/share
datadir ?= $(datarootdir)
docrootdir ?= $(prefix)/share/doc

OBJECTS = ../misc/scaldate.o ../cal/french.o ../cal/cal.o ../misc/jdn_l.o ../cal/jewish.o ../cal/julian.o ../misc/commafmt.o ../cal/maya.o ../cal/shire.o ../cal/stardate.o ./calendar.o ./configuration.o ./library.o ./general.o ./cdaywx.o 

.SUFFIXES:	.o .cpp
.PHONY: install dist tarball rpm

all:    cdaywx
dist:	tarball

%.o	: %.cpp
	$(CXX) -c $(CXXFLAGS) $(INC) $< -o $@

cdaywx:	$(OBJECTS)
	$(CXX) -o cdaywx $(OBJECTS) `wx-config --libs` /usr/local/i386-mingw32/lib/libwxregex-2.6-i386-mingw32msvc.a

install:
	$(INSTALL_DIR) $(DESTDIR)$(bindir)
	$(INSTALL_DIR) $(DESTDIR)$(datadir)/applications
	$(INSTALL_DIR) $(DESTDIR)$(docrootdir)/cday
	
	$(INSTALL_PROGRAM) cdaywx $(DESTDIR)$(bindir)/
	$(INSTALL_DATA) cday.desktop $(DESTDIR)$(datadir)/applications/
#	$(INSTALL_DATA) ../COPYING $(DESTDIR)$(docrootdir)/cday/

tarball	:
	rm -rf ../_tmp_tar/cdaywx-$(VERSION)
	mkdir -p ../_tmp_tar/cdaywx-$(VERSION)/{cal,misc,wx}
	cd ..; cp -a *.h *.c Makefile COPYING _tmp_tar/cdaywx-$(VERSION)
	cd ..; cp -a cal/{*.c,*.h,Makefile} _tmp_tar/cdaywx-$(VERSION)/cal
	cd ..; cp -a misc/{*.c,*.h,Makefile} _tmp_tar/cdaywx-$(VERSION)/misc
	cd ..; cp -a wx/{*.cpp,*.h,Makefile,cday.desktop,cday.spec} _tmp_tar/cdaywx-$(VERSION)/wx
	cd ../_tmp_tar; tar cjf ../cdaywx-$(VERSION).tar.bz2 cdaywx-$(VERSION); cd ..
	rm -rf ../_tmp_tar

rpm	: cday.spec dist ../cdaywx-${VERSION}.tar.bz2
	rpmbuild -ba cday.spec


clean:
	rm -f *.o cdaywx *.d
