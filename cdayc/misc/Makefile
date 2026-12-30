
# ------------------------------- defintions ---------------------------

INC = -I.  $(INC_DEF)
CFLAGS = -std=gnu99 -pedantic -W -Wall -O2 $(INC)
LDFLAGS = -L. $(LIB_DEF)

LIBS = $(INC_LIB)
CLIBS = -L$(INC_LIB)

SRC = commafmt.c daynum.c fnsplit.c jdn_l.c lls.c \
       ord_text.c scaldate.c w_wrap.c

OBJ = $(SRC:.c=.o)

# ------------------------------- make stuff ---------------------------

all : libmisc.a

fnsplit.o : fnsplit.h sniptype.h

.c.o :
	$(CC) $(CFLAGS) -c $< -o $@

libmisc.a : $(OBJ)
	$(AR) rc libmisc.a $(OBJ) 
	ranlib libmisc.a

clean :
	rm -f *.a 
	rm -f *.o

