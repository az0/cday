#ifndef __POEE_H__
#define __POEE_H__


/* -- includes ------------------------------------------------------- */

#include <string.h>
#include "scaldate.h"
#include "cday.h"


/* -- prototypes ----------------------------------------------------- */

extern unsigned int poee_dayyear(unsigned int iday);
extern unsigned int poee_dayweek(unsigned int daynumber);
extern unsigned int poee_dayseason(unsigned int daynumber, YEAR year);
extern unsigned int poee_season(unsigned int daynumber, YEAR year);


#endif /* __POEE_H__ */
