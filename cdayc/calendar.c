/*
 *  CDAY Calendar-Almanac
 *  (c) 1997, 1998, 1999, 2003 by Andrew Ziem.  All rights reserved.
 *  http://cday.sourceforge.net
 *  http://cday.sourceforge.net
 *
 *     CALENDER.C -- calender code
 *
 *
 */  
  
#include "calendar.h"
  
/*
   ** Return: year's Golden Number (1-19).
   ** Warning: untested.
   **
 */ 
  
#define golden_number(year)      ((year % 19) + 1)
  
/*
   ** Return: year's Epact (1-30), Gregorian method
   ** Accepts: positive years
   ** Warning: untested
   **
   ** "In the Gregorian calendar, the Epact is the age of the moon at the
   ** start of the year."
   **
   ** Adapted to C from the Calendar FAQ.
   **
 */ 
int 
epact (YEAR year) 
{
  unsigned int epact = 0, century;
  century = (year / 100) + 1;
  epact = (11 * (golden_number (year) - 1)) % 30;
  epact = epact - (3 * century) / 4;
  epact = epact + (8 * century + 5) / 25;
  epact = epact + 8;
  
/* 5) Add or subtract 30 until the Epact lies between 1 and 30. */ 
    if (epact > 30)
    epact -= 30;
  return epact;
}				/* epact() */


/*
   ** Return: phase of the moon for a certian point in time (0-7, 0=new).
   **
   ** Stolen from Doorskel, where it was stolel from Lynn Nash, who hacked it
   ** from BSD Unix (I think).  Tweeked by myself.
   **
 */ 
unsigned int 
Moon_Phase (YEAR year, int diy) 
{
  int phase;			/* Moon phase                  */
  
    /* Calculate the phase, using the magic numbers defined above. Note that
     * (phase and 7) is equivalent to (phase mod 8) and is needed on two days
     * per year (when the algorithm yields 8). */ 
    phase = (((((diy + epact (year)) * 6) + 11) % 177) / 22) & 7;
  if (8 == phase)
    
    {
      printf ("debug: phase 8!!!\n");
      phase = (((((diy + epact (year)) * 6) + 11) % 177) / 22) % 8;
    }
  return phase;
}


/*
   ** Return: is date valid in the Gregorian calendar?  (0 = false, 1 = true)
   ** From: DAYNUM.C by Bob Stout.
   **
   ** Modified to not accept the year '0' and slightly optimized.
   **
 */ 
int 
checkdate (unsigned yr, unsigned mo, unsigned day) 
{
  unsigned int days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
  if ((1 > mo || 12 < mo) || 
	(1 > day || day > (days[mo - 1] + (2 == mo && isleap (yr)))) || 
	(0 == yr))
    return FALSE;
  
  else
    return TRUE;
}


/*
 ** Return: day of week in French Republican calendar (1..10)
 ** By: Andrew Ziem
 **
 */ 
  int
french_dow (int mday) 
{
  if (0 == mday % 10)
    return (int) (10);
  
  else
    return (int) (mday % 10);
}
void
show_days (void) 
{
  
    /* not quite right, but... */ 
    /*
       if (opts.showfrench || 
       opts.showgregorian || opts.showmaya ||
       opts.showjewish ||
       opts.showjulian || opts.showjdn || opts.showshire ||
       opts.showgue || opts.showmoon)
       printf("\n");
               */
    if (opts.showfrench)
    
    {
      int fyear, fmonth, fday;
      SdnToFrench (greg.jdn, &fyear, &fmonth, &fday);
      if (fyear != 0)
	
	{
	  printf (SHOWFMT, "French Rep.:");
	  printf ("%s, %s %i, %i\n", FrenchWeekDays[french_dow (fday)],
		   FrenchMonthName[fmonth], fday, fyear);
	}
      
	/*
	   1. Jour de la vertu (Virtue Day)
	   2. Jour du genie (Genius Day)
	   3. Jour du travail (Labour Day)
	   4. Jour de l'opinion (Reason Day)
	   5. Jour des recompenses (Rewards Day)
	   6. Jour de la revolution (Revolution Day)  (the leap day)
	 */ 
    }				/* French Republican */
  if (opts.showgue)
    
    {
      printf (SHOWFMT, "Great Empire:");
      printf ("%s, %s %i, %i\n", gue_days[greg.wday],
	       gue_months[greg.month - 1], greg.mday,
	       abs (greg.year - 1027));
    }				/* Great Underground Empire */
  if (opts.showgregorian)
    
    {
      printf (SHOWFMT, "Gregorian:");
      printf ("%s, %s %i, %s%i%s\n", gregorian_days[greg.wday],
	       gregorian_months[greg.month - 1], greg.mday,
	       greg.year > 0 ? "AD " : "", abs (greg.year),
	       greg.year < 0 ? " BC" : "");
    }				/* Gregorian */
  
#if !defined(__16__)
    if (opts.showjewish)
    
    {
      int jday, jmonth, jyear;
      printf (SHOWFMT, "Hebrew:");
      SdnToJewish (greg.jdn, &jyear, &jmonth, &jday);
      printf ("%s %i, AM %i\n", JewishMonthName[jmonth], jday, jyear);
    }
  
#endif /* not 16-bit */

    /* The Julian calendar is not related to JDNs. */
    if (opts.showjulian)
    
    {
      int jday, jmonth, jyear;
      printf (SHOWFMT, "Julian:");
      SdnToJulian (greg.jdn, &jyear, &jmonth, &jday);
      printf ("%s %i, %i\n", gregorian_months[jmonth - 1], jday,
	       jyear);
    }				/* Julian */
    
    /* JDNs are not related to the Julian calendar. */
    if (opts.showjdn)
    
    {
      char szJDN[10];
      printf (SHOWFMT, "JDN:");
      commafmt (szJDN, 10, greg.jdn);
      printf ("%s\n", szJDN);
    }				/* JDN */
    
    
    
  if (opts.showmaya)
    
    {
      char lc[30];
      int hm, hd;
      printf (SHOWFMT, "Mayan:");
      SdnToHaab (greg.jdn, &hm, &hd);
      SdnToMayaLongcountStr (greg.jdn, lc);
      printf ("%s, %i %s, %i %s\n", lc, SdnToTzolkin13 (greg.jdn),
	       MayaTzolkinDays[SdnToTzolkin20 (greg.jdn)], hd,
	       MayaHaabMonths[hm]);
    }
  if (opts.showmoon)
    
    {
      printf (SHOWFMT, "Moon Phase:");
      printf ("%s\n", MoonPhaseText[Moon_Phase (greg.year, greg.yday)]);
    }				/* lunar calendar */
  if (opts.showshire)
    
    {
      struct shire_tm *my_shire_tm;

      printf (SHOWFMT, "Shire:");
      my_shire_tm =
	shire_date (greg.year, greg.month, greg.mday, greg.yday - 1);

/*
	printf("debug: yday = %i\n", greg.yday);	
	printf("debug: sh_holiday = %i\n", my_shire_tm->sh_holiday);
	printf("debug: sh_holiday = %s\n",  shire_holidays[my_shire_tm->sh_holiday]);	
*/

      if (my_shire_tm->sh_holiday > 0)
	{
	  /* no months and days for holidays */
	  if (my_shire_tm->sh_wday)
	    {
	      printf ("%s ", shire_days_archaic[my_shire_tm->sh_wday]);
	    }
	  printf ("%s %i\n", shire_holidays[my_shire_tm->sh_holiday],
		  my_shire_tm->sh_year);
	}
      else
	{
	  printf ("%s %i %s %i\n", shire_days_archaic[my_shire_tm->sh_wday],
		  my_shire_tm->sh_mday, shire_months[my_shire_tm->sh_mon],
		  my_shire_tm->sh_year);
	}
    }
  				/* shire */
}				/* show_calendars() */


