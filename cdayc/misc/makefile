
#  makefile for GNU GCC




# ------------------------------- defintions ---------------------------

INC = -I.  $(INC_DEF)
CFLAGS = -O3 -Wall $(INC)
LDFLAGS = -L. $(LIB_DEF)

LIBS = $(INC_LIB)
CLIBS = -L$(INC_LIB)

SRC = commafmt.c daynum.c  fnsplit.c jdn_l.c l2roman.c lls.c \
       ord_text.c scaldate.c w_wrap.c

OBJ = $(SRC:.c=.o)

# ------------------------------- make stuff ---------------------------

all : libmisc.a

.c.o :  %.c 
	$(CC) $(CFLAGS) -c $< -o $@

libmisc.a : $(OBJ)
#if exist libmisc.a del libmisc.a
	$(AR) rc libmisc.a $(OBJ) 
	ranlib libmisc.a

clean :
	$(RM) *.o
	$(RM) *.a

