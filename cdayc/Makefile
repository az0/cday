
# ------------------------------- defintions ---------------------------

INC = -I. -I./misc -I./cal $(INC_DEF)
CFLAGS = $(INC) -Wall -O3
LDFLAGS = -L. $(LIB_DEF)

LIBS = $(INC_LIB)
CLIBS = -L$(INC_LIB)

SRC = library.c 

OBJ = $(SRC:.c=.o)

# ------------------------------- make stuff ---------------------------

.PHONY: all clean cdaywx test test-wx FORCE
all : cday

data.o	: data.c data.h
	$(CC) $(CFLAGS) -c data.c

library.o : library.c library.h event_date.h cday.h cal/cal.h
	$(CC) $(CFLAGS) -c library.c

cal/libcal.a : FORCE
	$(MAKE) -C cal

misc/libmisc.a : FORCE
	$(MAKE) -C misc

libcday.a : $(OBJ)
	$(AR) rc libcday.a $(OBJ) 
	ranlib libcday.a

cdaywx : cal/libcal.a misc/libmisc.a
	$(MAKE) -C wx

cday : cday.c cday.h library.h libcday.a cal/libcal.a misc/libmisc.a
	$(CC) $(CFLAGS) -o cday cday.c libcday.a cal/libcal.a misc/libmisc.a

text2xml : text2xml.c library.h cday.h libcday.a cal/libcal.a misc/libmisc.a
	$(CC) $(CFLAGS) -o text2xml text2xml.c libcday.a misc/libmisc.a cal/libcal.a

oldtest : testcal.c cal/libcal.a misc/libmisc.a
	$(CC) $(CFLAGS) -o testcal testcal.c cal/libcal.a misc/libmisc.a
	./testcal

test-wx : cdaywx
	$(MAKE) -C wx test

test : unittest cday text2xml
	./unittest
	python3 test_cli.py

unittest : unittest.cpp unittest.h cal/libcal.a misc/libmisc.a
	pkg-config --exists cppunit
	$(CXX) $(CXXFLAGS) $(INC) -o $@ unittest.cpp cal/libcal.a misc/libmisc.a $(shell pkg-config --cflags --libs cppunit)

clean :
	rm -f *.o *.a cday text2xml unittest
	$(MAKE) -C cal clean
	$(MAKE) -C misc clean
	$(MAKE) -C wx clean
