/*
 *  CDAY Calendar-Almanac
 *  Copyright (c) 2003 by Andrew Ziem.  All rights reserved.
 *  http://cday.sourceforge.net
 *  http://cday.sourceforge.net  
 *
 *     CDAY.C -- command-line code, configures and displays
 *
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 *
 */


/*
 * TO DO
 *  - use snprintf instead of sprintf
 *
 */


#include <fcntl.h>
#include <sys/ioctl.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <sys/stat.h>
#include <getopt.h>
#include <wordexp.h>

#define INC_DATABASE
#define INC_CALENDAR

#if defined(INC_DATABASE)
#include "library.h"
#endif /* INC_CALENDAR */

#if defined(INC_CALENDAR)
#include "cal.h"
#include "shire.h"
#include "sdncal.h"
#include "maya.h"
#endif /* INC_CALENDAR  */


OPTS opts;

MOPTS mopts;

GREG greg;


void
library_event_show (char *string, int indent)
{
  char *line, *end_line;
  int last = 0, first = 0;
  size_t len;
  word_wrap (string, get_terminal_width () - indent);
  line = string;
  while (!last)

    {
      end_line = strchr (line, '\n');
      if (NULL == end_line)

	{
	  last = 1;
	  end_line = strchr (line, '\0');
	}
      len = end_line - line;
      if (0 != first)

	{
	  printf ("\n");
	  if (indent)
	    printf ("%*c", indent, ' ');
	}

      else
	first++;
      printf ("%*.*s", (int) len, (int) len, line);
      line = end_line + 1;
    }
}				/* library_show_event() */

void
library_show (TYPE showtype)
{
  int first = 0;
  EVENT e;


  if (!LLSnodePtr2First (ListEvents))
    return;

  do

    {
      LLSnodeDataTo (ListEvents, &e);
      if (e.type == showtype)

	{
	  if (0 == first)

	    {
	      switch (showtype)
		{
		case T_EVENT:

		  if (DISPLAY_HTML == mopts.display_mode)
		    printf ("<H3>On this day...</H3>\n");
		  else
		    printf ("\nOn this day...\n");
		  break;

		case T_BIRTHDAY:

		  if (DISPLAY_HTML == mopts.display_mode)
		    printf ("<H3>Happy Birthday to...</H3>\n");

		  else

		    printf ("\nHappy Birthday to...\n");
		  break;

		case T_REMINDER:

		  if (DISPLAY_HTML == mopts.display_mode)
		    {
		      printf ("<H3>Don't forget...</H3>\n");
		    }
		  else
		    {
		      printf ("\nDon't forget...\n");
		    }
		  break;

		}

	      ++first;

	    }

	  if (0 != e.year)
	    printf ("In %4i ", e.year);

	  library_event_show (e.pszMessage, e.year == 0 ? 2 : 8);
	  if (DISPLAY_HTML == mopts.display_mode)
	    printf ("<BR>\n");
	  printf ("\n");
	}
    }
  while (LLSnodePtr2Next (ListEvents));

}				/* library_show() */


int
get_terminal_width (void)
{
  int ttyfd;
#ifdef TIOCGWINSZ
  struct winsize ws;
#endif


  /* to do: implement command line override (for pipe to file) */

  if (!isatty (0))
    {
      /* no tty */
      return 80;
    }

#ifdef TIOCGWINSZ
  /* if stdout tty, use TIOCGWINSZ ioctl */

  ttyfd = open ((char *) ttyname (0), O_RDWR);

  if (-1 != ttyfd)
    {
      ioctl (ttyfd, TIOCGWINSZ, &ws);
      close (ttyfd);
      return (ws.ws_col);
    }
#endif

  /* check COLUMNS env var */

  if (NULL != getenv ("COLUMNS"))
    {
      return (atoi (getenv ("COLUMNS")));
    }


  /* if TERM set, retrive info from termcap or terminfo */

  /* to do: implement termcap / terminfo */

  /* assume 80 */

  return 80;
}


/* Did the program run today?  For --once-daily */
int
get_ran_today ()
{
  struct stat statbuf;
  struct tm *ptm;
  time_t t_midnight;
  time_t t_now;
  int rc;
  wordexp_t we;


  /* find time for last run */

  /* open configuration file in home directory */

  rc = wordexp ("~/.cday", &we, 0);

  if (!(rc == 0 && we.we_wordc == 1 && we.we_offs == 0))
    {
      fprintf (stderr, "cday: error using wordexp()\n");
      wordfree (&we);
      exit (EXIT_FAILURE);
    }

  rc = stat (we.we_wordv[0], &statbuf);

  wordfree (&we);

  if (-1 == rc)
    {
      // cannot stat (e.g., not found)
      return FALSE;
    }


  /* find time for midnight */

  t_now = time (&t_now);

  ptm = localtime (&t_now);

  ptm->tm_hour = ptm->tm_min = ptm->tm_sec = 0;

  t_midnight = mktime (ptm);

  /* which is greater? */

  return (statbuf.st_mtime > t_midnight);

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
      printf ("%-15s", pszShortLabel);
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
      show_calendar ("Great Undergrond Empire", "Great Under.",
		     szDescription);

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
      show_calendar ("Mayan", NULL, szDescription);
    }
  if (opts.showmoon)

    {

      show_calendar ("Moon", NULL,
		     MoonPhaseText[gregorian_moon_phase
				   (greg.year, greg.yday)]);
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


void
criterr (char const *errmsg, ...)
{
  va_list args;
  va_start (args, errmsg);
  fprintf (stderr, "cday: ");
  vfprintf (stderr, errmsg, args);
  fputc ('\n', stderr);
  va_end (args);
  exit (EXIT_FAILURE);
}				/* criterr() */


#if defined(INC_DATABASE)
void
exitfunc (void)
{
  if (events && LLSnodePtr2First (ListEvents))

    {
      EVENT event;

      do

	{
	  LLSnodeDataTo (ListEvents, &event);
	  FREE (event.pszCategory);
	  FREE (event.pszCharset);
	  FREE (event.pszLanguage);
	  FREE (event.pszMessage);
	}
      while (LLSnodePtr2Next (ListEvents));
      events = 0;
    }

  if (libraries && LLSnodePtr2First (ListLibraries))

    {
      LIBRARY library;

      do

	{
	  LLSnodeDataTo (ListLibraries, &library);
	  FREE (library.fname);
	}
      while (LLSnodePtr2Next (ListLibraries));
      libraries = 0;
    }
}				/* exitfunc() */
#endif /* INC_DATABASE */


void
show_banner (int force)
{
  static int banner_sent;

  if (!banner_sent || force)
    {
      printf (PROG_NAME " version " PROG_VER " -- " PROG_DATE "\n");
      printf ("Copyright (C) 2003 by Andrew Ziem.  All Rights Reserved.\n");
      printf
	("This program comes with NO WARRANTY.  Redistribute freely under GPL.\n");
      printf ("\n");
    }

}
void
show_usage (int err)
{
  show_banner (TRUE);

  printf ("Usage: cday [OPTION]... [FILE...]\n");
  printf ("Display dates in several calendars and list historical events.\n");
  printf ("\n");
  printf ("FILE is a library of events.  See documentation for format.\n");
  printf ("\n");
  printf (" -d, --date=DATE     use DATE instead of today\n");
  printf (" -s, --show=X        show calendar or type of event X\n");
  printf (" --html              print HTML codes\n");
  printf (" -h, --hide=X        hide calendar or type of event X\n");
  printf (" -o, --once_daily    run once daily\n");
  printf (" -v, --version       display version information\n");
  printf ("\n");
  printf ("DATE format is DD[-MM[-YYYY].\n");
  printf ("\n");
  printf
    ("X specifies a comma-separated list of calendars or types of events:\n");
  printf (" calendars all calendars\n");
  printf (" french    French Revolutionary calendar\n");
  printf (" gregorian Gregorian calendar\n");
  printf (" gue       Great Underground Empire (Zork) calendar\n");
  printf (" hebrew    Hebrew calendar\n");
  printf (" julian    Julian calendar\n");
  printf (" jdn       Julian day numbers\n");
  printf (" mayan     Mayan calendar\n");
  printf (" moon      moon phase\n");
  printf (" shire     Shire (LOTR) calendar\n");
  printf (" events    all events\n");
  printf (" reminder  reminder events\n");
  printf (" birthday  birthday events\n");
  printf (" general   general events\n");
  printf ("\n");
  printf ("Who is Jesus Christ?\n");
  printf ("   http://ChristianAnswers.Net/jesus/\n");
  printf ("\n");
  printf ("For further information, see the enclosed documentation or:\n");
  printf ("   http://cday.sourceforge.net\n");
  if (err)
    exit (EXIT_FAILURE);
  exit (EXIT_SUCCESS);
}


void
show_version ()
{
  show_banner (TRUE);

/*                        printf("\nCompiled on " __DATE__ " at " __TIME__ " using " COMPILER_NAME " (runtime revision %X).\n", _emx_rev); 
                          printf("\nCompiled on " __DATE__ " at " __TIME__ " using " COMPILER_NAME " (runtime version %X.%02X).\n", (_emx_rev >> 16) >> 8, (_emx_rev & 0xFFFF) & 0xFF); 
/*  printf ("\nCompiled on " __DATE__ " at " __TIME__ " using " COMPILER_NAME
	  ".\n");*/

  if (NULL == getenv ("TZ"))
    {
#if (defined __USE_SVID) || defined (__USE_XOPEN)
      if (0 == timezone)
	{
	  printf ("Timezone set to 0:00.\n");
	}
      else
	{
	  printf ("Timezone set to %02i:%02i.\n", timezone / (60 * 60),
		  timezone / (60 * 60 * 60));
	}
#else
      printf ("Unknown timezone.\n");
#endif
    }
  else
    {
      printf ("Environment variable 'TZ' set to '%s'.\n", getenv ("TZ"));
    }

  printf ("\n");
  printf ("CDAY\n");
  printf ("   http://cday.sourceforge.net\n");
  printf ("   http://cday.sourceforge.net\n");
  printf ("\n");
  printf ("Who is Jesus Christ?\n");
  printf ("   http://ChristianAnswers.Net/jesus/\n");
  printf ("\n");
  printf ("Portions public domain and copyright other authors.\n");
  printf ("For further information, see the enclosed documentation.\n");
  exit (EXIT_SUCCESS);
}


enum
{
  DEBUG_OPTION = CHAR_MAX + 1,
  HTML_OPTION,
  HELP_OPTION
};


int
main (int argc, char *argv[])
{
  time_t t;
  struct tm *my_tm;
  int c;


  /* Give variables default values. */
  opts.showfrench = opts.showgregorian = opts.showmaya =
    opts.showgue = opts.showjewish = opts.showjulian =
    opts.showjdn = opts.showshire = opts.showmoon = TRUE;

  opts.showevents = opts.showbirthdays = opts.showreminders = TRUE;

  mopts.debug = mopts.quiet = mopts.is_cgi = FALSE;
  mopts.display_mode = DISPLAY_TEXT;

  /* Is CGI detected? */

  if (NULL != getenv ("GATEWAY_INTERFACE"))
    {
      if (NULL != strstr (getenv ("GATEWAY_INTERFACE"), "CGI"))
	{
	  mopts.is_cgi = TRUE;
	  mopts.display_mode = DISPLAY_HTML;
	}
    }

#if defined(INC_DATABASE)
  /* Initilize clean-up to be executed at program close. */
  atexit (exitfunc);

  /* Initilize linked list to hold data. */
  LLSsystemInit (3);
  ListEvents = LLScreate (sizeof (EVENT));
  ListLibraries = LLScreate (sizeof (LIBRARY));
  if (ERR_MEMORY == ListEvents || ERR_MEMORY == ListLibraries)
    {
      criterr ("error initilizing linked list (memory error)\n");
    }
#endif /* INC_DATABASE */

  /* If CGI enviroment, print headers. */
  if (mopts.is_cgi)
    {
#ifdef THIS_NOT_TRUE
      printf ("HTTP/1.1 200 OK\r\n");
      printf ("Date: %s\n", asctime (localtime (&t)));
      printf ("Connection: close\r\n");	/* to do: check on this */
#endif
      printf ("Content-Type: text/html\n");	/* to do: check on charset */
      printf ("\n");
    }

  /* Set current time. */
  tzset ();
  t = time (NULL);
  my_tm = localtime (&t);
  greg.year = my_tm->tm_year + 1900;	/* calendar year */
  greg.month = my_tm->tm_mon + 1;	/* month of year (1..12) */
  greg.mday = my_tm->tm_mday;	/* day of month (1..31) */

  while (1)
    {

      static struct option long_options[] = {
	{"debug", no_argument, NULL, DEBUG_OPTION},
	{"html", no_argument, NULL, HTML_OPTION},
	{"help", no_argument, NULL, '?'},
	{"once-daily", no_argument, NULL, 'o'},
	{"show", required_argument, NULL, 's'},
	{"hide", required_argument, NULL, 'h'},
	{"date", required_argument, NULL, 'd'},
	{0, 0, 0, 0}
      };

      int option_index = 0;

      c = getopt_long (argc, argv, "s:h:d:o?", long_options, &option_index);

      if (-1 == c)
	/* No more options */
	break;

      switch (c)
	{
	case 'd':
	  {
	    int y, m, d;
	    int rc;

	    rc = sscanf (optarg, "%02i-%02i-%04i", &d, &m, &y);
	    if (mopts.debug)
	      printf ("debug: date rc = %i\n", rc);
	    switch (rc)
	      {
	      case 3:
		greg.year = y;
	      case 2:
		if (1 <= m && m <= 12)
		  {
		    greg.month = m;
		  }
		else
		  {
		    fprintf (stderr, "cday: invalid month %i\n", m);
		    exit (EXIT_FAILURE);
		  }
	      case 1:
		if (1 <= d && d <= 31)
		  {
		    greg.mday = d;
		  }
		else
		  {
		    fprintf (stderr, "cday: invalid day %i\n", d);
		    exit (EXIT_FAILURE);
		  }
		break;
	      case 0:
		fprintf (stderr, "cday: bad argument for DATE %s\n", optarg);
		exit (EXIT_FAILURE);
		break;
	      }
	  }
	  break;

	case 'o':
	  mopts.once_daily = TRUE;
	  break;

	case 's':

	case 'h':
	  {
	    bit b;
	    char *s;

	    b = ('s' == c);

	    for (s = strtok (optarg, ","); s; s = strtok (NULL, ","))
	      {

		if (0 == strcmp (s, "calendars"))
		  {
		    opts.showfrench = opts.showgregorian = opts.showmaya =
		      opts.showgue = opts.showjewish = opts.showjulian =
		      opts.showjdn = opts.showshire = opts.showmoon = b;
		  }
		else if (0 == strcmp (s, "french"))
		  {
		    opts.showfrench = b;
		  }
		else if (0 == strcmp (s, "gregorian"))
		  {
		    opts.showgregorian = b;
		  }
		else if (0 == strcmp (s, "gue"))
		  {
		    opts.showgue = b;
		  }
		else if (0 == strcmp (s, "julian"))
		  {
		    opts.showjulian = b;
		  }
		else if (0 == strcmp (s, "hebrew"))
		  {
		    opts.showjewish = b;
		  }
		else if (0 == strcmp (s, "jdn"))
		  {
		    opts.showjdn = b;
		  }
		else if (0 == strcmp (s, "mayan"))
		  {
		    opts.showmaya = b;
		  }
		else if (0 == strcmp (s, "moon"))
		  {
		    opts.showmoon = b;
		  }
		else if (0 == strcmp (s, "shire"))
		  {
		    opts.showshire = b;
		  }
		else if (0 == strcmp (s, "events"))
		  {
		    opts.showevents = opts.showbirthdays =
		      opts.showreminders = b;
		  }
		else if (0 == strcmp (s, "birthday"))
		  {
		    opts.showbirthdays = b;
		  }
		else if (0 == strcmp (s, "general"))
		  {
		    opts.showevents = b;
		  }
		else
		  {
		    fprintf (stderr, "cday: unknown calendar or event: %s\n",
			     s);
		    exit (EXIT_FAILURE);
		  }
	      }

	  }
	  break;

	case DEBUG_OPTION:
	  mopts.debug = TRUE;
	  break;

	case HTML_OPTION:
	  mopts.display_mode = DISPLAY_HTML;
	  break;

	case '?':
	  show_usage (FALSE);
	  break;

	default:
	  fprintf (stderr, "unknown command line parameter %c %s\n", optopt,
		   optarg);
	  exit (EXIT_FAILURE);
	}			/* switch */

    }				/* while */

  if (optind < argc)
    {
      /* non-option argv-elements */
      while (optind < argc)
	{
	  library_file_add (argv[optind], FALSE);
	  optind++;
	}
    }

  if (!gregorian_check_date (greg.year, greg.month, greg.mday))
    {
      criterr ("\ninvalid date:\n day=%d\n month=%d\n year=%d", greg.mday,
	       greg.month, greg.year);
    }

  if (mopts.once_daily)
    {
      FILE *f_last;
      wordexp_t we;
      int rc;

      /* Program run earlier today? */
      if (get_ran_today ())
	{
	  exit (EXIT_SUCCESS);
	}

      /* Touch configuration file */

      rc = wordexp ("~/.cday", &we, 0);

      if (1 != we.we_wordc || 0 != we.we_offs)
	{
	  fprintf (stderr,
		   "cday: error expanding shell argument with wordexp()\n");
	  exit (EXIT_FAILURE);
	}

      f_last = fopen (we.we_wordv[0], "a");

      if (NULL == f_last)
	{
	  perror (": error touching");
	  //fprintf(stderr, "cday: unable to touch %s", we.we_wordv[0]);
	  wordfree (&we);
	  exit (EXIT_FAILURE);
	}

      wordfree (&we);

      fwrite ("", 0, 0, f_last);

      fclose (f_last);
    }


  if (mopts.debug)

    {
      printf ("debug: raw date: %i-%i-%i\n", greg.year, greg.month,
	      greg.mday);
    }

  greg.yday = daynum (greg.year, greg.month, greg.mday);
  greg.wday = dow (greg.year, greg.month, greg.mday);
  greg.jdn = ymd_to_jdnl (greg.year, greg.month, greg.mday, 0);

  if (DISPLAY_HTML == mopts.display_mode)
    {
      printf ("<HTML>\n");
      printf ("<BODY>\n");
    }

#if defined(INC_CALENDAR)
  show_calendars ();
#endif /* show calendars */

#if defined(INC_DATABASE)
  if (opts.showevents || opts.showbirthdays || opts.showreminders)
    {
      library_file_read_queued ();

      if (mopts.debug)
	printf ("debug: %i events now\n", events);

      if (0 == events)
	{
	  if (mopts.debug)
	    printf ("debug: searching for more events\n");

	  /* if no libraries added, scan current working directory */
	  library_file_add ("./*", FALSE);
	  library_file_add ("./lib/*", FALSE);

	  library_file_read_queued ();

	  if (0 == events)
	    {
	      /* try universal directories */
#if defined(__DOS__) || defined(__WIN32__)
	      library_file_add ("c:\\program files\\cday\\lib\\*", FALSE);
#else
	      library_file_add ("~/cday/lib/*", FALSE);
	      library_file_add ("/var/lib/cday/*", FALSE);
#endif
	      library_file_read_queued ();
	    }
	}
      /* show */

      if ((opts.showbirthdays || opts.showevents || opts.showreminders)
	  && events == 0)
	{
	  if (DISPLAY_HTML == mopts.display_mode)
	    printf ("<P>No birthdays or other events found for today.</P>\n");
	  else
	    printf ("\nNo birthdays or other events found for today.\n");
	}

      else if (opts.showbirthdays || opts.showevents || opts.showreminders)

	{

	  /* sort */
	  library_sort ();

	  /* show */
	  if (opts.showbirthdays)

	    {
	      library_show (T_BIRTHDAY);
	    }
	  if (opts.showevents)

	    {
	      library_show (T_EVENT);
	    }
	  if (opts.showreminders)

	    {
	      library_show (T_REMINDER);
	    }


	  if (mopts.debug)

	    {
	      printf ("\ndebug: %i total events\n", events);
	    }
	}
    }
#else
  if (mopts.debug)
    {
      printf ("debug: not displaying database because not linked\n");
    }

#endif /* INC_DATABASE */
  if (DISPLAY_HTML == mopts.display_mode)
    printf ("<P>That's all for today.</P>\n");
  else

    printf ("\nThat's all for today.\n");

  if (DISPLAY_HTML == mopts.display_mode)
    {
      printf ("</BODY>\n");
      printf ("</HTML>\n");
    }

  return 0;
}				/* main() */
