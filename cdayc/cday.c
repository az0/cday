/*
 *  CDAY Calendar-Almanac
 *  (c) 1997, 1998, 1999, 2003 by Andrew Ziem.  All rights reserved.
 *  http://cday.sourceforge.net
 *  http://cday.sourceforge.net
 *
 *     CDAY.C -- main source
 *
 */  
  
#define INC_DATABASE
#define INC_CALENDAR
  
#include "cday.h"
  
#include "lls.h"
#include "ctype.h"
#include "scaldate.h"
#include "datetime.h"
  
#include "data.h"
#if defined(INC_DATABASE)
#include "library.h"
#endif /*  */
#if defined(INC_CALENDAR)
#include "calendar.h"
#endif /*  */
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
      DATAENTRY dataentry;
      
      do
	
	{
	  LLSnodeDataTo (ListEvents, &dataentry);
	  FREE (dataentry.text);
	}
      while (LLSnodePtr2Next (ListEvents));
      events = 0;
    }
}				/* exitfunc() */


#endif /*  */
  void
show_banner (int force)
{
  static int banner_sent;

  if (!banner_sent)
    {
      printf (PROG_NAME " version " PROG_VER " -- " PROG_DATE "\n");
      printf ("Copyright (C) 2003 by Andrew Ziem.  All Rights Reserved.\n");
    }

}
void
show_usage (void) 
{
  show_banner (TRUE);

  printf ("\n");
  printf ("usage: cday [arguments]\n");
  printf ("\n");
  printf ("Arguments:\n");
  printf ("(+/-)c(x)       Add/remove calendar x\n");
  printf ("-fdd[mm[yyyy]]  Force date dd-mm-yyyy\n");
  printf ("-h              Print this usage information\n");
  printf ("-l(+/-)         Enable/disable library support\n");
  printf ("-lib=x          Scan library directory\n");
  printf ("-v              Print version information\n");
  printf ("\n");
  printf ("Who is Jesus Christ?\n");
  printf ("http://ChristianAnswers.Net/jesus/\n");
  printf ("\n");
  printf ("For further information, see the enclosed documentation.\n");
  exit (EXIT_SUCCESS);
}


void
show_version ()
{
  show_banner (TRUE);
  printf ("Portions public domain and copyright other authors.\n");	  

//                        printf("\nCompiled on " __DATE__ " at " __TIME__ " using " COMPILER_NAME " (runtime revision %X).\n", _emx_rev);
  //                          printf("\nCompiled on " __DATE__ " at " __TIME__ " using " COMPILER_NAME " (runtime version %X.%02X).\n", (_emx_rev >> 16) >> 8, (_emx_rev & 0xFFFF) & 0xFF);
  printf ("\nCompiled on " __DATE__ " at " __TIME__ " using " COMPILER_NAME
	  ".\n");

  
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
  printf ("http://cday.sourceforge.net\n");
  printf ("http://cday.sourceforge.net\n");
  printf ("\n");
  printf ("Who is Jesus Christ?\n");
  printf ("http://ChristianAnswers.Net/jesus/\n");
  printf ("\n");
  printf ("Portions public domain and copyright other authors.\n");
  printf ("For further information, see the enclosed documentation.\n");
  exit (EXIT_SUCCESS);
}
int 
main (int argc, char *argv[]) 
{
  time_t t;			/* long same as time_t */
  struct tm *my_tm;
  int i;

  mopts.debug = mopts.quiet = mopts.is_cgi = FALSE;
  mopts.display_mode = DISPLAY_TEXT;

  if (NULL != getenv ("GATEWAY_INTERFACE"))
    {
      if (NULL != strstr (getenv ("GATEWAY_INTERFACE"), "CGI"))
	{
	  mopts.is_cgi = TRUE;
	  mopts.display_mode = DISPLAY_HTML;
	}
    }

  if (mopts.is_cgi)
    {
#ifdef NKAJS
      printf ("HTTP/1.1 200 OK\r\n");
      printf ("Date: %s\n", asctime (localtime (&t)));
      printf ("Connection: close\r\n");	/* to do: check on this */
#endif
      printf ("Content-Type: text/html\n");	/* to do: check on charset */
      printf ("\n");
    }

  if (DISPLAY_HTML == mopts.display_mode)
    {
      printf ("<HTML>\n");
      printf ("<BODY>\n");
    }
  
#if defined(INC_DATABASE)
    /* initilize safeties */ 
    atexit (exitfunc);
  
    /* initilize linked list */ 
    LLSsystemInit (2);
  ListEvents = LLScreate (SIZEOF_DATAENTRY);
  if (ERR_MEMORY == ListEvents)
    criterr ("unable to initilize primary linked list (memory error)\n");
  
#endif /*  */
    /* set current time */
    tzset ();
  t = time (NULL);
  my_tm = localtime (&t);
  greg.year = my_tm->tm_year + 1900;	/* calendar year */
  greg.month = my_tm->tm_mon + 1;	/* month of year (1..12) */
  greg.mday = my_tm->tm_mday;	/* day of month (1..31) */
  
    /* initilize command line */ 
    for (i = 1; i < argc; i++)
    
    {
      char opt[100], ss[10];
      
	/* printf("debug: command line: %s\n",argv[i]); */ 
	strcpy (opt, argv[i]);
      if (opt[0] == '/' || opt[0] == '-' || opt[0] == '+')
	
	{
	  switch (toupper (opt[1]))
	    
	    {
	    case 'C':
	      
		/* calendars */ 
		switch (toupper (opt[2]))
		
		{
		case 'F':
		  opts.showfrench = (opt[0] == '+');
		  break;
		case 'G':
		  switch (toupper (opt[3]))
		    
		    {
		    case 'R':
		      opts.showgregorian = (opt[0] == '+');
		      break;
		    case 'U':
		      opts.showgue = (opt[0] == '+');
		      break;
		    default:
		      fprintf (stderr, "bad switch: %s\n", opt);
		      break;
		    }
		case 'J':
		  switch (toupper (opt[3]))
		    
		    {
		    case 'E':
		      opts.showjewish = (opt[0] == '+');
		      break;
		    case 'D':
		      opts.showjdn = (opt[0] == '+');
		      break;
		    case 'U':
		      opts.showjulian = (opt[0] == '+');
		      break;


		    default:
		      fprintf (stderr, "bad switch: %s\n", opt);
		      break;
		    }
		case 'M':
		  switch (toupper (opt[3]))
		    
		    {
		    case 'A':
		      opts.showmaya = (opt[0] == '+');
		      break;
		    case 'O':
		      opts.showmoon = (opt[0] == '+');
		      break;
		    default:
		      fprintf (stderr, "bad switch: %s\n", opt);
		    }
		case 'S':
		  opts.showshire = (opt[0] == '+');
		  break;
		default:
		  opts.showfrench = opts.showgregorian = opts.showmaya =
		    opts.showgue = opts.showjewish = opts.showjulian =
		    opts.showjdn = opts.showshire = opts.showmoon =
		    (opt[0] == '+');
		  break;
		}		/* 'C' (calendars */
	      break;
	    case 'D':
	      mopts.debug = (opt[0] == '+');
	      break;
	    case 'L':
	      
#if defined(INC_DATABASE)
		/* 0123456 */ 
		/* -lib=dirname */ 
		opt[4] = NUL;
	      if (0 == stricmp (&opt[1], "lib"))
		
		{
		add_library (&opt[5]);
		}
	      
	      else
		switch (toupper (opt[2]))
		  
		  {
		  case 'E':
		    opts.showevents = (opt[0] == '+');
		    break;
		  case 'B':
		    opts.showbirthdays = (opt[0] == '+');
		    break;
		  case 'R':
		    opts.showreminders = (opt[0] == '+');
		    break;
		  default:
		    opts.showevents = opts.showbirthdays =
		      opts.showreminders = (opt[0] == '+');
		  }
	      
#else /*  */
		printf ("Sorry, library functions not linked.\n");
	      
#endif /*  */
		break;
	    case 'F':
	      if (mopts.debug)
		
		{
		  printf ("debug: raw date (pre-modified): %i-%i-%i\n",
			   greg.year, greg.month, greg.mday);
		  printf ("debug: f.opt = `%s`\n", opt);
		}
	      strncpy (ss, opt + 2, 2);
	      ss[2] = NUL;
	      greg.mday = atoi (ss);
	      if (strlen (opt + 2) >= 4)
		
		{
		  strncpy (ss, opt + 4, 2);
		  ss[2] = NUL;
		  greg.month = atoi (strncpy (ss, opt + 4, 2));
		}
	      if (strlen (opt + 2) >= 7)
		
		{
		  strncpy (ss, opt + 6, 7);
		  ss[7] = NUL;
		  greg.year = atoi (ss);
		}
	      if (mopts.debug)
		
		{
		  printf ("debug: raw date (post-modified): %i-%i-%i\n",
			   greg.year, greg.month, greg.mday);
		}
	      break;
	    case 'V':
	      show_version ();
	      break;
	    case 'S':
	      opts.sort = (opt[0] == '+');
	      break;
	    default:
	      
//           printf("debug: argv[%i] = %s\n", i, argv[i]);
		show_usage ();
	    }			/* switch */
	}			/* if... */
      
      else
	
	{
	  if (file_exists (opt))
	    {
	      search_datafile (opt);
	    }
	  else
	    {
	      if (!resource_exists(opt))
	      {
	        show_usage ();
	}
	    }
	}
    }				/* for */
  if (!checkdate (greg.year, greg.month, greg.mday))
    criterr ("\ninvalid date:\n day=%d\n month=%d\n year=%d", greg.mday,
	      greg.month, greg.year);
  if (mopts.debug)
    
    {
      printf ("debug: raw date: %i-%i-%i\n", greg.year, greg.month,
	       greg.mday);
    }
  greg.yday = daynum (greg.year, greg.month, greg.mday);
  greg.wday = dow (greg.year, greg.month, greg.mday);
  greg.jdn = ymd_to_jdnl (greg.year, greg.month, greg.mday, 0);
  
#if defined(INC_CALENDAR)
    show_calendars ();
  
#endif /* show calendars */
    
#if defined(INC_DATABASE)
    if (opts.showevents || opts.showbirthdays)
    
    {
      if (0 == events)
	
	{
	  
	    /* if no libraries added, scan current working directory */
	    add_library ("./*");
	    add_library ("./lib/*");	    
	}
      
	/* show */ 
	if ((opts.showbirthdays || opts.showevents) && events == 0)
	{
	  if (DISPLAY_HTML == mopts.display_mode)
	    printf
	      ("<P>No birthdays or other events found for today.</P>\n");
	  else
	    printf ("\nNo birthdays or other events found for today.\n");
	}
      
      else if (opts.showbirthdays || opts.showevents)
	
	{
	  
	    /* sort */ 
	    sort_data ();
	  
	    /* show */ 
	    if (opts.showbirthdays)
	    
	    {
	      show_data (T_BIRTHDAY);
	    }
	  if (opts.showevents)
	    
	    {
	      show_data (T_EVENT);
	    }
	  if (mopts.debug)
	    
	    {
	      printf ("\ndebug: %i total events\n", events);
	    }
	}
    }
  
#endif	/* INC_DATABASE */
  if (DISPLAY_HTML==mopts.display_mode)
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


