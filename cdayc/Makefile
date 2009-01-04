
# ------------------------------- defintions ---------------------------

INC = -I. -I./misc -I./cal $(INC_DEF)
CFLAGS = $(INC) -Wall -O3
LDFLAGS = -L. $(LIB_DEF)

LIBS = $(INC_LIB)
CLIBS = -L$(INC_LIB)

SRC = library.c 

OBJ = $(SRC:.c=.o)

# ------------------------------- make stuff ---------------------------

all : cday 

data.o	: data.c data.h
	$(CC) $(CFLAGS) -c data.c

library.o : library.c library.h
	$(CC) $(CFLAGS) -c library.c

cal/libcal.a :
	cd cal; make; cd ..

misc/libmisc.a :
	cd misc; make; cd ..

libcday.a : $(OBJ)
	$(AR) rc libcday.a $(OBJ) 
	ranlib libcday.a

cdaywx	: wx/cdaywx cal/libcal.a misc/libmisc.a
	cd wx;make

cday : cday.c cday.h libcday.a cal/libcal.a misc/libmisc.a
	$(CC) $(INC) -o cday cday.c libcday.a cal/libcal.a misc/libmisc.a

text2xml : text2xml.c libcday.a cal/libcal.a
	$(CC) $(INC) -o text2xml text2xml.c libcday.a misc/libmisc.a cal/libcal.a

oldtest : testcal.c cal/libcal.a misc/libmisc.a
	$(CC) $(INC) -o testcal testcal.c cal/libcal.a misc/libmisc.a
	./testcal

test : unittest.cpp cal/libcal.a misc/libmisc.a
	cppunit-config --version || exit
	$(CC) $(CFLAGS) $(INC) -o unittest unittest.cpp cal/libcal.a misc/libmisc.a `cppunit-config --libs`
	./unittest

clean :
	rm -f *.o *.a cday unittest
	cd cal; make clean; cd ..
	cd misc; make clean; cd ..

