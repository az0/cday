/*
 * Copyright (C) 2003 by Andrew Ziem.  All rights reserved.
 * http://cday.sourceforge.net
 * 
 */


#ifndef __SHIRE_H__
#define __SHIRE_H__
 
/* -- includes ------------------------------------------------------- */ 
  
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
  
/* -- structures ----------------------------------------------------- */ 
  struct shire_tm
{
  int sh_mon;			/* 1 to 12 */
  int sh_year;			/* usually about 5000 something */
  int sh_mday;
  int sh_wday;			/* 1 - 7 */
  int sh_yday;			/* 1 - 366 */
  int sh_holiday;

};


/* -- definitions ---------------------------------------------------- */ 
#define SHIRE_YEAR  7364
  
/* -- prototypes ----------------------------------------------------- */ 
extern struct shire_tm *shire_date (int greg_year, int greg_month,
				    int greg_day, int greg_daynum);
extern char *shire_days_archaic[];
extern char *shire_days_modern[];
extern char *shire_months[];
extern char *shire_holidays[];

#endif	/* __SHIRE_H__ */
