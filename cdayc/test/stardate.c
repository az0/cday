/*
 *
 * Copyright (C) 2003 by Andrew Ziem.  All rights reserved.
 *
 *
 * CREDITS
 * David Trimboli's sdcode (Pascal), 1995.
 */

#define SD_DAYS_IN_YEAR 365.25
#define SD_DAYS_IN_CENTURY 36525


#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int sd_last_leap_year(int year)
{
    while (0 != (year % 4))
    {
	year--;;
    }
    
    return (year % 100);
}


#define days_up_to_leap_year (a) (a * SD_DAYS_IN_YEAR)


/* Returns the number of days between the first of the last leap year and
 * the first of the current year */
int sd_days_since_leap_year(int current_year, int leap_year)
{
    int i;
    int days;
    
    i = leap_year;
    days = 0;    
    
    while (i != (current_year % 100))
    {
	days += 365;
	
	if (i == leap_year)
	    days++;
	i++;
	
    }
    return days;
    
}


/* Returns number of days beteween first of this year and first of month */
int sd_previous_months(int year, int month)
{
    int month_index;
    int days;

    month_index = 1;
    days = 0;
    
    while (month_index < month)
    {
	switch (month_index){
	
	    case  1:
	    case  3:
	    case  5:
	    case  7:
	    case  8:
	    case 10:
	       days += 31;
	       break;
	       
	    case 4:
	    case 6:
	    case 9:
	    case 11:
		days += 30;
		break;
	    case 2:
		if (0 == (year % 4)) /* leap */
		    days += 29;
		else
		    days += 28;
		break;
	    default:
		fprintf(stderr, "stardate: sanity error: invalid month!\n");
		break;
	
	}
	month_index++;
    }
    return days;
}


int sd_dst(int month, int day, int day_of_week)
{

}

/* fix me: should this adjust for time zones, DST, and non-24 days (DST)? */
float sd_fraction_of_day(int month, int day, int day_of_week)
{




}

    frac = 0.0;

    if (1 == my_tm->tm_isdst)
    {
	hour--
         Frac := 0.0;
         GetTime (Hour, Min, Sec, Sec100);
	 if DST_Detected (Month, Day, DayOfWeek) then
	    Hour := Hour - 1;
		{ The previous line subtracts one hour from the current time
			if the computer's clock is currently reading Daylight
			Saving Time. (U.S. definition: begins the first
			Sunday in April and ends the last Sunday in October)}
	 Hour := Hour + Time_Zone;
		{ Adds the time zone correction to resemble the time theoretically set for
		  Greenwich.  Time_Zone is a constant defined at the
                  beginning of the program and must be changed manually to
                  alter the setting. }

         Frac := Hour / 24;
         Frac := Frac + (Min/60)/24;
         Frac := Frac + (Sec/3600)/24;
         Fraction_Of_Day := Frac
      end;

   function SD (Days: real): real;

      begin
         SD := (Days / Days_In_Century) * 100000
      end;

   procedure Display_SD (StDt: real);

      begin
         StDt := (Trunc (StDt * 10) /10);
         writeln ('Stardate: ', StDt:10:1)
      end;

   begin {main}
      GetDate (Year, Month, Day, DayOfWeek);
      L_LY := Last_LY (Year);
      Days := Days_UpTo_LY (L_LY) + Days_Since_LY (Year, L_LY)
              + Prev_Months (Year, Month) + Num_Days_In_Month (Day)
              + Fraction_Of_Day (Month, Day, DayOfWeek);
      StDt := SD (Days);
      Display_SD (StDt)
   end.
</PRE>
</BODY>
</HTML>