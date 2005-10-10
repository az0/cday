CXX = $(shell wx-config --cxx)

OBJECTS = ../misc/scaldate.o ../cal/french.o ../cal/cal.o ../misc/jdn_l.o ../cal/jewish.o ../cal/julian.o ../misc/commafmt.o ../cal/maya.o ../cal/shire.o ../cal/stardate.o ./calendar.o ./configuration.o ./library.o ./cdaywx.o 

.SUFFIXES:	.o .cpp

all:    cdaywx

library.o : library.cpp library.h
	$(CXX) -c -I ../cal -I ../misc `wx-config --cxxflags` -o $@ $<

configuration.o : configuration.cpp configuration.h
	$(CXX) -c -I ../cal -I ../misc `wx-config --cxxflags` -o $@ $<

calendar.o : calendar.cpp calendar.h
	$(CXX) -c -I ../cal -I ../misc `wx-config --cxxflags` -o $@ $<

cdaywx.o : cdaywx.cpp
	$(CXX) -c -I ../cal -I ../misc `wx-config --cxxflags` -o $@ $<

cdaywx:	$(OBJECTS)
	$(CXX) -o cdaywx $(OBJECTS) `wx-config --libs`

clean:
	rm -f *.o cdaywx *.d
