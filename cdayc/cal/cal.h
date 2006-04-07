#ifndef __CAL_H_
#define __CAL_H_

#ifdef __cplusplus
extern "C" {
#endif

extern char *gregorian_days[7];
extern char *gregorian_months[];

extern char *gue_months[12];
extern char *gue_days[7];

extern char *FrenchMonthName[14];
extern char *FrenchWeekDays[];
extern char *MoonPhaseText[8];

unsigned int gregorian_epact (int year);

unsigned int gregorian_moon_phase (int year, int diy);

int gregorian_check_date (unsigned yr, unsigned mo, unsigned day);

int french_dow (int mday);

#ifdef __cplusplus
}
#endif

#endif /* __CAL_H_ */

