#ifndef __CAL_H_
#define __CAL_H_

#include "cday.h"
#include "scaldate.h" /* isleap() */

extern char *gregorian_days[7];
extern char *gregorian_months[];

extern char *gue_months[12];
extern char *gue_days[7];

extern char *FrenchMonthName[14];
extern char *FrenchWeekDays[];
extern char *MoonPhaseText[8];

int gregorian_epact (YEAR year);

unsigned int 
gregorian_moon_phase (YEAR year, int diy);

int
gregorian_check_date (unsigned yr, unsigned mo, unsigned day);


#endif /* __CAL_H_ */

