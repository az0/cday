/*
 *  CDAY Calendar-Almanac
 *  Copyright (c) 2003 by Andrew Ziem.  All rights reserved.
 *  http://cday.sourceforge.net
 *  http://cday.sourceforge.net 
 *
 *     LIBRARY.C -- library access routines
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
 *  Problems and Concerns:
 *    - handle leap day
 *    - Day of Week (DoW) mishandled
 *    - '!' mishandled (not handled)
 *    - convert character set or decode HTML entities
 *
 *
 */

#include <sys/stat.h>
#include <string.h>
#include <stdlib.h>
#include "scaldate.h"

int ListLibraries;
int libraries;
int ListEvents;
int events;
int CompareResult;

#define	is_digit(ch) (((ch)>=(unsigned)'0'&&(ch)<=(unsigned)'9')?1:0)	/* from Linux kernel headers */


#define _GNU_SOURCE
#include "library.h"
int
file_exists (char *fname)
{
#ifdef OLD_NOT_USED
  FILE *f;

  f = fopen (filename, "rb");

  if (!f)
    {

      return FALSE;
    }

  fclose (f);
  return TRUE;
#else
  struct stat stat_buf;
  int rc;

  rc = stat (fname, &stat_buf);

  /* return if file is not a standard file */

  return (S_ISREG (stat_buf.st_mode) || S_ISLNK (stat_buf.st_mode));

#endif
}


void
strip_crlf (char *line)
{
  /* remove trailing CR/LF */

  if (strchr (line, 0x0D))
    {
      char *pszline;
      pszline = strchr (line, 0x0D);
      pszline[0] = '\0';
    }

  if (strchr (line, 0x0A))
    {
      char *pszline;
      pszline = strchr (line, 0x0A);
      pszline[0] = '\0';
    }
}



int
resource_exists (char *rname)
{
  struct stat stat_buf;
  int rc;

  rc = stat (rname, &stat_buf);

  return (0 == rc);
}


/*
 * events_compare()
 * Compare two events for sorting.
 */
int
events_compare (const void *C1, const void *C2)
{
  int RetVal;
  RetVal = 0;

  /* events with years */
  if (0 == ((EVENT *) C1)->year && 0 != ((EVENT *) C2)->year)
    {
      RetVal = ((EVENT *) C2)->year;
    }
  else if (0 != ((EVENT *) C1)->year)
    {
      RetVal = ((EVENT *) C2)->year - ((EVENT *) C1)->year;
    }

  if (0 == RetVal)
    RetVal = strcasecmp (((EVENT *) C2)->text, ((EVENT *) C1)->text);
  CompareResult = RetVal;
  return RetVal >= 0 ? 0 : 1;
}				/* events_compare() */

int
library_sort (void)
{
  EVENT e;
  int ListSort;
  ListSort = LLScreate (sizeof (EVENT));
  if (ERR_MEMORY == ListSort)

    {
      fprintf (stderr, "\nerror: insufficient memory\n");
      fprintf (stderr,
	       "warning: unable to initilize linked list for sorting (memory error)\n");
      return FALSE;
    }
  if (!LLSnodePtr2First (ListEvents))

    {
      fprintf (stderr,
	       "warning: unable to initilize linked list for sorting\n");
      return FALSE;
    }

  do

    {
      LLSnodeDataTo (ListEvents, &e);
      LLSnodePtr2First (ListSort);
      LLSnodeFind (ListSort, events_compare, &e);
      if (0 <= CompareResult)
	LLSnodeInsertFrom (ListSort, &e);

      else
	LLSnodeAddFrom (ListSort, &e);

/*      LLSnodeDelete(ListEvents); */
    }
  while (LLSnodePtr2Next (ListEvents));
  LLSdelete (ListEvents);
  ListEvents = ListSort;
  return TRUE;
}				/* library_sort() */


#include <glob.h>
#include <fnmatch.h>
#ifdef FNM_CASEFOLD
#define GLOB_FLAG FNM_CASEFOLD	/* FNM_CASEFOLD = case insensitive match */
#else
#define GLOB_FLAG 0
#endif
int
filename_matches (char *fname, int force)
{
  char *library_extensions[] =
    { "*.own", "*.all", "*.jan", "*.feb", "*.mar", "*.apr", "*.may", "*.jun",
    "*.jul", "*.aug", "*.sep", "*.oct", "*.nov", "*.dec"
  };
  int i;

  for (i = 0; i <= 13; i++)
    {
      if (0 == fnmatch (library_extensions[i], fname, GLOB_FLAG))
	{
	  /* matches one extension */
	  if (force || i <= 1)
	    return TRUE;
	  /* month? */
	  if (2 <= i && (i - 1) == greg.month)
	    return TRUE;
	}
    }

  return FALSE;

}


/* queue file to scan later */
void
library_file_queue (char *fname)
{
  LIBRARY l;

  l.fname = malloc (strlen (fname) + 1);

  if (NULL == l.fname)
    {
      fprintf (stderr, "error: unable to allocate memory (%i bytes)\n",
	       (int) strlen (fname) + 1);
      return;
    }

  strcpy (l.fname, fname);

  LLSnodeAddFrom (ListLibraries, &l);

}				/* library_file_queue () */




/* read files previously queued */
void
library_file_read_queued (void)
{
  LIBRARY l;

  if (!LLSnodePtr2First (ListLibraries))
    return;

  do
    {
      LLSnodeDataTo (ListLibraries, &l);
      library_file_read (l.fname);
    }
  while (LLSnodePtr2Next (ListLibraries));




}				/* library_file_queue () */


/* search for library files to scan */
void
library_file_add (char *fname, int force)
{
  glob_t globbuf;
  int i;
  int rc;


#ifdef GLOB_TILDE
  rc = glob (fname, GLOB_TILDE, NULL, &globbuf);
#else
  rc = glob (fname, 0, NULL, &globbuf);
#endif

  if (0 == rc)
    {
      for (i = 0; i < globbuf.gl_pathc; i++)
	{
	  if (filename_matches (globbuf.gl_pathv[i], force))
	    {
	      library_file_queue (globbuf.gl_pathv[i]);
	    }
	}
    }
  globfree (&globbuf);


}				/* library_file_add() */


int
date_between (mon, day, b_mon, b_day, e_mon, e_day)
{
  int b, c, e;

  // use scalar value for current, beginning, and ending
  b = ymd_to_scalar (2000, b_mon, b_day);
  c = ymd_to_scalar (2000, mon, day);
  e = ymd_to_scalar (2000, e_mon, e_day);

  if (-1 == e_mon || -1 == e_day)
    {
      /* single day */
      return (b == c);
    }
  else
    {
      /* date range */
      if (e >= b)
	{
	  return (b <= c && c <= e);
	}
      else
	{
	  return (e <= c && c <= b);
	}
    }
}

/*
 *              y	wday	m1	d1	m2	d2
 *  BIRTHDAY    year	n/a	month	day	n/a	n/a
 *  EVENT	year	wday	month	day	n/a	n/a
 *  REMINDER	n/a	wday	b_month	b_day	e_month	e_day
 *
 */
int
library_entry_add (int e_type, int y, int wday, int m1, int d1, int m2,
		   int d2, char *pszMessage, char *pszLanguage,
		   char *pszCharset, char *pszCategory, int force)
{
  EVENT e;

  e.type = e.year = 0;
  e.m1 = e.d1 = e.d2 = e.m2 = e.wday = -1;
  e.text = NULL;

  if (!force)
    {
      /* If wday specifies a day of week, compare to current day of week. */
      if (T_BIRTHDAY != e_type && -1 != wday && wday != greg.wday)
	{
	  return FALSE;
	}

      /* Compare library month and day to current month/day */
      if ((T_EVENT == e_type || T_BIRTHDAY == e_type)
	  && (m1 != greg.month || d1 != greg.mday))
	{
	  return FALSE;
	}

      if (T_REMINDER == e_type
	  && !date_between (greg.month, greg.mday, m1, d1, m2, d2))
	{
	  return FALSE;
	}
    }

  /* fill out record */

  if (e_type == T_REMINDER)
    {
      printf ("debug: adding reminder %s\n", pszMessage);
      e.m2 = m2;
      e.d2 = d2;
    }
  e.type = e_type;
  e.year = y;
  e.m1 = m1;
  e.d1 = d1;
  e.text = malloc (strlen (pszMessage) + 1);
  if (NULL == e.text)

    {
      fprintf (stderr, "error: unable to allocate %i bytes memory\n",
	       (int) strlen (pszMessage) + 1);
      return FALSE;
    }
  strcpy (e.text, pszMessage);

  /* add record */
  LLSnodeAppendFrom (ListEvents, &e);
  events++;

  return TRUE;
}

void
library_file_read (char *fname)
{
  FILE *in;
  char line[MAX_FGETS_READ], szLanguage[30], szCharset[30], szCategory[30];
  int c;
  long fpos;


  /* default values */
  strcpy (szLanguage, "en_US");
  strcpy (szCharset, "ISO-8859-1");
  strcpy (szCategory, "general");

  if (mopts.debug)
    {
      printf ("debug: searching database `%s'...\n", fname);
      printf ("debug: raw-date(search) %i-%i-%i\n", greg.year, greg.month,
	      greg.mday);
    }

  if (!file_exists (fname))
    {
      return;
    }

  /* open file */

  in = fopen (fname, "rt");
  if (!in)

    {
      fprintf (stderr, "cday: unable to open %s for reading\n", fname);
      return;
    }

  /* read file */

  c = 0;

  while (NULL != fgets (line, MAX_FGETS_READ, in))
    {
      char *value;

      c++;

      strip_crlf (line);

      if ('X' == line[0] && strlen (line) > 5)
	{

	  if ((value = strchr (line, '=')) != NULL)
	    {
	      *value = '\0';
	      *value++ = 0;

	      /* configuration */

	      if (0 == strcmp (&line[1], "language"))
		{
		  strncpy (szLanguage, value, 29);
		  szLanguage[30] = '\0';
		}
	      else if (0 == strcmp (&line[1], "charset"))
		{
		  strncpy (szCharset, value, 29);
		  szCharset[30] = '\0';
		}
	      else if (0 == strcmp (&line[1], "category"))
		{
		  strncpy (szCategory, value, 29);
		  szCategory[30] = '\0';
		}
	      else
		{
		  fprintf (stderr, "cday: %s line %i: bad code %s for X\n",
			   fname, c, &line[1]);
		}
	    }
	}
      if (strlen (line) > 12
	  && ('B' == line[0] || 'S' == line[0] || 'R' == line[0]))
	{
	  /* birthdays, events */

	  int y, wday, m1, d1, m2, d2, e_type;
	  char *pszDate, *pszMessage;

	  y = 0;
	  wday = m1 = d1 = d2 = m2 = e_type = -1;

	  if (is_digit (line[9]))
	    wday = atoi (&line[9]);

	  pszMessage = malloc (strlen (&line[10]) + 1);

	  if (NULL == pszMessage)
	    {
	      fprintf (stderr, "cday: memory allocation error\n");
	      return;
	    }

	  strncpy (pszMessage, &line[10], strlen (&line[10]));

	  pszMessage[strlen (&line[10])] = '\0';

	  if ('B' == line[0])
	    {
	      e_type = T_BIRTHDAY;
	    }
	  else if ('S' == line[0])
	    {
	      e_type = T_EVENT;
	    }
	  else if ('R' == line[0])
	    {
	      e_type = T_REMINDER;
	    }

	  pszDate = &line[1];

	  if (T_EVENT == e_type || T_BIRTHDAY == e_type)
	    {
	      int rc;

	      /* date format: MMDD[YYYY] */
	      rc = sscanf (pszDate, "%02i%02i%04i", &m1, &d1, &y);

	    }
	  else if (T_REMINDER == e_type)
	    {
	      int rc;

	      /* date format: MMDD[MMDD] */
	      rc = sscanf (pszDate, "%02i%02i%02i%02i", &m1, &d1, &m2, &d2);
	      if (rc < 4)
		{
		  m2 = d2 = -1;
		}
	    }

	  /* check if contined */

	  fpos = ftell (in);

	  while (NULL != fgets (line, MAX_FGETS_READ, in))
	    {
	      char *pszMessage2;

	      if ('C' != line[9])
		break;

	      strip_crlf (line);

	      if (strlen (line) > 12)
		{
		  pszMessage2 =
		    malloc (strlen (pszMessage) + 1 + 1 + strlen (&line[10]));
		  sprintf (pszMessage2, "%s %s", pszMessage, &line[10]);
		  free (pszMessage);
		  pszMessage = pszMessage2;
		  pszMessage2 = NULL;
		  if (mopts.debug)
		    printf ("debug: Continued = %s\n", pszMessage);
		  fpos = ftell (in);
		}
	    }

	  if (0 != fseek (in, fpos, SEEK_SET))
	    {
	      perror ("seeking");
	    }

	  library_entry_add (e_type, y, wday, m1, d1, m2, d2,
			     pszMessage, szLanguage, szCharset,
			     szCategory, FALSE);

	  free (pszMessage);
	}
    }
  fclose (in);
}				/* library_file_read() */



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

	  library_event_show (e.text, e.year == 0 ? 2 : 8);
	  if (DISPLAY_HTML == mopts.display_mode)
	    printf ("<BR>\n");
	  printf ("\n");
	}
    }
  while (LLSnodePtr2Next (ListEvents));

}				/* library_show() */
