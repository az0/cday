
# ------------------------------- definitions --------------------------

RM = rm -f

SRC = cal.c french.c gregor.c jewish.c julian.c maya.c shire.c stardate.c sd_trimboli.c

O=.o

OBJ = $(SRC:.c=$O)

CFLAGS = -I. -I.. -I../misc/ -std=gnu99 -pedantic -W -Wall -O3 $(INC_CFLAGS)

# ------------------------------- make stuff ---------------------------

all : libcal.a 

french$(O) : french.c
	$(CC) $(CFLAGS) -c french.c

gregor$(O) : gregor.c
	$(CC) $(CFLAGS) -c gregor.c

julian$(O) : julian.c
	$(CC) $(CFLAGS) -c julian.c

jewish$(O) : jewish.c
	$(CC) $(CFLAGS) -c jewish.c

maya$(O) : maya.c maya.h
	$(CC) $(CFLAGS) -c maya.c

sd_trimboli$(O) : sd_trimboli.c stardate.h

stardate$(O) : stardate.c stardate.h
	$(CC) $(CFLAGS) -c stardate.c

libcal.a : $(OBJ) 
	$(AR) rc libcal.a $(OBJ) 
	ranlib libcal.a

clean :
	$(RM) -f *.a
	$(RM) -f *.o
	$(RM) -f *~	

