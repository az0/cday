/*
 *  CDAY Calendar-Almanac
 *  (c) 1997, 1998, 1999, 2003 by Andrew Ziem. All rights reserved.
 *  http://cday.sourceforge.net
 *  http://cday.sourceforge.net
 *
 *
 */  
  
#include "data.h"
  
/* --- variables ----------------------------------------------------- */ 
  OPTS opts = 
{
1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

MOPTS mopts = 
{
0, 0};

GREG greg;
int ListEvents;
int events;
int CompareResult;

/* --- string things ------------------------------------------------- */ 
char *gregorian_days[7] = 
  { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday",
"Saturday" 
};
char *gregorian_months[] = { "January", /* 1 */ 
    "February", /* 2 */ 
    "March", /* 3 */ 
    "April", /* 4 */ 
    "May", /* 5 */ 
    "June", /* 6 */ 
    "July", /* 7 */ 
    "August", /* 8 */ 
    "September",  /* 9 */
    "October", /* 10 */ 
    "November",  /* 11 */
    "December" /* 12 */
};
char *gue_months[12] = 
  { "Estuary", "Frobuary", "Arch", "Oracle", "Mage", "Jam", "Jelly",
"Augur", "Suspendur", "Ottobur", "Mumberbur", "Dismembur" 
};
char *gue_days[7] = 
  { "Sand Day", "Mud Day", "Grues Day", "Wands Day", "Birthday",
"Frob Day", "Star Day" 
};

/* (The second e in Vendemiaire and the e in Floreal carry an acute
   accent. The o's in Nivose, Pluviose, and Ventose carry a circumflex
   accent.) -- CALENDAR.FAQ */ 
  
/* from Scott Lee */ 
char *FrenchMonthName[14] = 
  { "", "Vendemiaire", "Brumaire", "Frimaire", "Nivose", "Pluviose",
"Ventose", "Germinal", "Floreal", "Prairial", "Messidor", "Thermidor", "Fructidor", "Extra" 
};
char *FrenchWeekDays[] = 
  { "", "Primidi", "Duodi", "Tridi", "Quartidi", "Quintidi", "Sextidi",
"Septidi", "Octidi", "Nonidi", "Decadi" 
};

/* from DAYNUM.C */ 
char *MoonPhaseText[8] = 
  { "new", "waxing crescent", "first quarter", "waxing gibbous", "full",
"waning gibbous", "third quarter", "waning crescent" 
};

#ifdef NOTUSED
char *moon_text[] = { "new", /* totally dark                         */ 
    "waxing crescent", /* increasing to full & quarter light   */ 
    "first quarter", /* increasing to full & half light      */ 
    "waxing gibbous", /* increasing to full & > than half     */ 
    "full", /* fully lighted                        */ 
    "waning gibbous", /* decreasing from full & > than half   */ 
    "last quarter", /* decreasing from full & half light    */ 
    "waning crescent" /* decreasing from full & quarter light */  
};
char *dias_espanoles[7] = 
  { "Domingo" 
"Lunes"  "Martes"  "Miercol‚s" /* accented 'e' #130 in DOS */  
    "Jueves"  "Viernes"  "S bado" /* accented 'a' #160 in DOS */  
};
char *meses_espanoles[12] = 
  { "Enero", "Febrero", "Marzo", "Abril", "Junio", "Julio", "Augusto",
"Septiembre", "Octubre", "Noviembre"  "Deciembre" 
};
char *german_days[7] = 
  { "Sonntag", "Muintag", "Tiustag", "Wotanstag", "Thunarrstag",
"Freyjastag", "Saturday" /* ? */  
};

#endif	/*  */
