/* +++Date last modified: 05-Jul-1997 */

/*
**  Header for SNIPPETS date & time function, excluding scalar dates
*/

#ifndef DATETIME__H
#define DATETIME__H


#include "sniptype.h"

#ifdef __cplusplus
extern "C" {
#endif



/*
**  Julian day number functions from JDN_L.C
*/

long ymd_to_jdnl(int y, int m, int d, int julian);
void jdnl_to_ymd(long jdn, int *yy, int *mm, int *dd, int julian);

/*
**  Add times from ADDTIME.C
*/

int add_time(unsigned basehrs, unsigned basemins, unsigned basesecs,
             int spanhrs, int spanmins, int spansecs,
             unsigned *hrs, unsigned *mins, unsigned *secs, int *days);

/*
**  Determine the date of Easter for any given year
*/

void easter(int year, int *easter_month, int *easter_day);


/*
**  Moon phase from MOON_AGE.C
*/

int moon_age(int month, int day, int year);

#ifdef __cplusplus
}
#endif


#endif /* DATETIME__H */
