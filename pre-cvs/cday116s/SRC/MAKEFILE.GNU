
#  makefile for GNU C compilers:
#     EMX 
#     RSXNT
#     DJGPP
#  for use with CDAY




# ------------------------------- defintions ---------------------------

INC = -I.  $(INC_DEF)
CFLAGS = $(INC)
LDFLAGS = -L. $(LIB_DEF)

LIBS = $(INC_LIB)
CLIBS = -L$(INC_LIB)

SRC = commafmt.c daynum.c dirport.c fnsplit.c jdn_l.c l2roman.c lls.c \
       ord_text.c scaldate.c w_wrap.c

OBJ = $(SRC:.c=.o)

# ------------------------------- make stuff ---------------------------

all : libmisc.a clean

.c.o :  
	$(CC) $(CFLAGS) -c $< -o $@

libmisc.a : $(OBJ)
	if exist libmisc.a del libmisc.a
	$(AR) rc libmisc.a $(OBJ) 

clean :
	del *.o
	

