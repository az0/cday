/*
 *  CDAY Calendar-Almanac
 *  (c) 1997, 1998, 1999, 2003 by Andrew Ziem.  All rights reserved.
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
show_calendar (char *pszLongLabel, char *pszShortLabel, char *pszDescription)
{

  if (NULL == pszShortLabel)
  {
    pszShortLabel = pszLongLabel;
  }
  if (DISPLAY_HTML == mopts.display_mode)
    {
      printf ("<TR>\n<TD>%s</TD>\n", pszLongLabel);
      printf ("<TD>%s</TD>\n</TR>", pszDescription);
    }
  else
    {
      printf (SHOWFMT, pszShortLabel);
      printf ("%s\n", pszDescription);
    }
}


/* show_calendars()
 * Displays each calendar that is enabled.
 */
void
show_calendars (void)
{
  if ((opts.showfrench || opts.showgregorian || opts.showmaya
       || opts.showjewish || opts.showjulian || opts.showjdn
       || opts.showshire || opts.showgue || opts.showmoon)
      && DISPLAY_HTML == mopts.display_mode)

    {
      printf ("<TABLE>\n");
    }



  if (opts.showfrench)

    {
      int fyear, fmonth, fday;

      char szDescription[30];
      
            SdnToFrench (greg.jdn, &fyear, &fmonth, &fday);

    if (fyear != 0)
	
	{
	  sprintf (szDescription, "%s, %s %i, %i",
		   FrenchWeekDays[french_dow (fday)],
		   FrenchMonthName[fmonth], fday, fyear);
	  show_calendar ("French Republican", "French Rep.", szDescription);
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

      char szDescription[30];

      sprintf (szDescription, "%s, %s %i, %i", gue_days[greg.wday],
	       gue_months[greg.month - 1], greg.mday, abs (greg.year - 1027));
      show_calendar ("Great Undergrond Empire", "Great Under.", szDescription);

    }				/* Great Underground Empire */
  if (opts.showgregorian)

    {
      char szDescription[30];

      sprintf (szDescription, "%s, %s %i, %s%i%s",
	       gregorian_days[greg.wday], gregorian_months[greg.month - 1],
	       greg.mday, greg.year > 0 ? "AD " : "", abs (greg.year),
	       greg.year < 0 ? " BC" : "");
      show_calendar ("Gregorian", NULL, szDescription);
    }				/* Gregorian */
  if (opts.showjewish)

    {
      int jday, jmonth, jyear;
      char szDescription[30];
      SdnToJewish (greg.jdn, &jyear, &jmonth, &jday);

      sprintf (szDescription, "%s %i, AM %i", JewishMonthName[jmonth],
	       jday, jyear);
      show_calendar ("Hebrew", NULL, szDescription);
    }

  /* The Julian calendar is not related to JDNs. */
  if (opts.showjulian)
    {
      int jday, jmonth, jyear;
      char szDescription[30];

      SdnToJulian (greg.jdn, &jyear, &jmonth, &jday);
      sprintf (szDescription, "%s %i, %i",
	       gregorian_months[jmonth - 1], jday, jyear);

      show_calendar ("Julian", NULL, szDescription);

    }				/* Julian */

  /* JDNs are not related to the Julian calendar. */
  if (opts.showjdn)

    {
      char szJDN[10];

      commafmt (szJDN, 10, greg.jdn);
      show_calendar ("JDN", NULL, szJDN);

    }				/* JDN */



  if (opts.showmaya)
   
    {
      char lc[30];
      int hm, hd;
      char szDescription[30];

      SdnToHaab (greg.jdn, &hm, &hd);
      SdnToMayaLongcountStr (greg.jdn, lc);

      sprintf (szDescription, "%s, %i %s, %i %s", lc,
	       SdnToTzolkin13 (greg.jdn),
	       MayaTzolkinDays[SdnToTzolkin20 (greg.jdn)], hd,
	       MayaHaabMonths[hm]);
	show_calendar("Mayan", NULL, szDescription);
    }
  if (opts.showmoon)

    {

      show_calendar ("Moon",NULL,
		     MoonPhaseText[Moon_Phase (greg.year, greg.yday)]);
    }				/* lunar calendar */
  if (opts.showshire)
    
    {
      struct shire_tm *my_shire_tm;
      char szDescription[30];


      my_shire_tm =
	shire_date (greg.year, greg.month, greg.mday, greg.yday - 1);

      szDescription[0] = '\0';
      
      if (my_shire_tm->sh_holiday > 0)
	{
	  /* no months and days for holidays */
	  if (my_shire_tm->sh_wday)
	    {
	      sprintf (szDescription, "%s ",
		       shire_days_archaic[my_shire_tm->sh_wday]);
	    }
	  sprintf (szDescription, "%s%s %i",
		   szDescription, shire_holidays[my_shire_tm->sh_holiday],
		   my_shire_tm->sh_year);
	}
      else
	{
	  sprintf (szDescription, "%s %i %s %i",
		   shire_days_archaic[my_shire_tm->sh_wday],
		   my_shire_tm->sh_mday, shire_months[my_shire_tm->sh_mon],
		   my_shire_tm->sh_year);
	}

      show_calendar ("Shire", NULL, szDescription);
    }
  /* shire */

  if (DISPLAY_HTML == mopts.display_mode)
    
    {
      printf ("</TABLE>\n");
    }
}				/* show_calendars() */


