#ifndef __DATA_H__
#define __DATA_H__

#include "cday.h"


extern GREG greg;
extern OPTS opts;
extern MOPTS mopts;

extern int ListEvents;
extern int events;
extern int CompareResult;

extern char *gregorian_days[7];
extern char *gregorian_months[];
//extern char *poee_seasons[];
//extern char *poee_days[];
//extern char *ill_seasons[];
//extern char *glc_months[26];
extern char *gue_months[12];
extern char *gue_days[7];
//extern char *moons[12];
extern char *FrenchMonthName[14];
extern char *FrenchWeekDays[];
extern char *MoonPhaseText[8];

/* declacred in JEWISH.C */
extern char *JewishMonthName[14];

#endif /* __DATA_H__ */
