#ifndef __JUSANO_H__
#define __JUSANO_H__


/* -- includes ------------------------------------------------------- */

#include "scaldate.h"
#include "cday.h"


/* -- definitions ---------------------------------------------------- */

#define BASE_LTOSTR 26
#define NUL '\0'


/* -- prototypes ----------------------------------------------------- */


void jusanotoron_date(YEAR gyear, unsigned int gyday, signed int *jyear, unsigned int *jyday);
char *lstr(long num, char *string, int max_chars);



#endif /* __JUSANO_H__ */
