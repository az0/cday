
#  makefile for GNU GCC
#    DOS: DJGPP
#    Linux: GCC


# ------------------------------- defintions ---------------------------

CC = gcc

INC = -I.  $(INC_DEF)
CFLAGS = -ansi -pedantic -W -Wall -O2 $(INC)
LDFLAGS = -L. $(LIB_DEF)

LIBS = $(INC_LIB)
CLIBS = -L$(INC_LIB)

SRC = commafmt.c daynum.c jdn_l.c lls.c \
       ord_text.c scaldate.c w_wrap.c

OBJ = $(SRC:.c=.o)

# ------------------------------- make stuff ---------------------------

all : libmisc.a

.c.o :  $(SRC) 
	$(CC) $(CFLAGS) -c $< -o $@

libmisc.a : $(OBJ)
#if exist libmisc.a del libmisc.a
	$(AR) rc libmisc.a $(OBJ) 
	ranlib libmisc.a

clean :
	rm -f *.a 
	rm -f *.o

