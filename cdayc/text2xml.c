/*
 *  CDAY Calendar-Almanac
 *  Copyright (c) 2003-2005 by Andrew Ziem.  All rights reserved.
 *  http://cday.sourceforge.net  
 *
 *     TEXT2XML.C -- converts old text data files into XML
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

#include <assert.h>
#include <errno.h>
#include <iconv.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

#include "library.h"
#include "sniptype.h"

#define T2X_ERR "text2xml: "

GREG greg;

OPTS opts;

MOPTS mopts;


void
show_usage ()
{
  printf
    ("text2xml Copyright (C) 2003 by Andrew Ziem.  All rights reserved.\n");
  printf ("Converts a simple event data file to XML.\n");
  printf ("\n");
  printf ("text2xml [in file] [out file]\n");
}				/* show_usage() */


int
library_write_xml (char *out_file)
{
  FILE *f_out;
  EVENT e;


  if (!LLSnodePtr2First (ListEvents))
    {
      fprintf (stderr, T2X_ERR "no events\n");
      return;
    }

  f_out = fopen (out_file, "w");

  if (!f_out)
    {
      perror ("convert() failed on fopen()");
      return 1;
    }

  fputs ("<?xml version=\"1.0\"?>\n", f_out);
  fputs (" <cdaylib>\n", f_out);

  do

    {
      char szEventType[20], szDateType[20], *pszMessage, *wrptr;
      iconv_t cd;
      size_t i, o;


      LLSnodeDataTo (ListEvents, &e);

      /* validate */

      assert (e.pszMessage != NULL);

      /* character set conversion */

      if (NULL == e.pszCharset)
	{
	  fprintf (stderr, "cday: assuming ISO-8859-1 charset\n");
	  cd = iconv_open ("UTF-8", "ISO-8859-1");
	}
      else
	{
	  cd = iconv_open ("UTF-8", e.pszCharset);
	}

      if ((iconv_t) (-1) == cd)
	{
	  if (errno = EINVAL)
	    {
	      fprintf (stderr,
		       "cday: conversion from %s to UTF-8 not available",
		       e.pszCharset);
	      continue;
	    }
	  else
	    {
	      perror ("iconv_open");
	      continue;
	    }
	}

      i = strlen (e.pszMessage);
      o = i * 2;

      pszMessage = malloc (o + 1);
      if (NULL == pszMessage)
	{
	  perror ("malloc");
	  return FALSE;
	}
      wrptr = (char *) pszMessage;

      if (-1 == iconv (cd, &e.pszMessage, &i, &wrptr, &o))
	{
	  fprintf (stderr, "cday: iconv() failed\n");
	  free (pszMessage);
	  continue;
	}
      *((wchar_t *) wrptr) = L'\0';

      iconv_close (cd);

      /* XML entities */


      /* write */

      switch (e.type)
	{
	case T_EVENT:
	  fprintf (f_out, "  <event type=\"general\">\n");
	  fprintf (f_out, "    <date type=\"single\"");
	  if (0 != e.year)
	    fprintf (f_out, " year=\"%i\"", e.year);
	  fprintf (f_out, " month=\"%i\" day=\"%i\"", e.m1, e.d1);
	  if (-1 != e.wday)
	    fprintf (f_out, " wday=\"%i\"", e.wday);
	  fprintf (f_out, "/>\n");

	  fprintf (f_out,
		   "   <message language=\"%s\">%s</message>\n",
		   e.pszLanguage, pszMessage);
	  break;

	case T_BIRTHDAY:
	  fprintf (f_out, "  <event type=\"birthday\">\n");
	  fprintf (f_out, "    <date type=\"single\"");
	  if (0 != e.year)
	    fprintf (f_out, " year=\"%i\"", e.year);
	  fprintf (f_out, " month=\"%i\" day=\"%i\" />\n", e.m1, e.d1);
	  fprintf (f_out,
		   "   <message language=\"%s\">%s</message>\n",
		   e.pszLanguage, pszMessage);
	  break;

	case T_REMINDER:
	  fprintf (f_out, "  <event type=\"reminder\">\n");
	  if (e.m2 > -1 && e.d2 > -1)
	    {
	      fprintf (f_out,
		       "    <date type=\"beginning\" month=\"%i\" day=\"%i\" />\n",
		       e.m1, e.d1);
	      fprintf (f_out,
		       "    <date type=\"end\" month=\"%i\" day=\"%i\" />\n",
		       e.m2, e.d2);
	    }
	  else
	    {
	      fprintf (f_out,
		       "    <date type=\"single\" month=\"%i\" day=\"%i\"",
		       e.m1, e.d1);
	      if (-1 != e.wday)
		fprintf (f_out, " wday=\"%i\"", e.wday);
	      fprintf (f_out, "/>\n");

	    }
	  fprintf (f_out,
		   "   <message language=\"%s\">%s</message>\n",
		   e.pszLanguage, pszMessage);

	  break;

	default:
	  fprintf (stderr, "cday: bad type %i\n", e.type);
	  break;
	}
      free (pszMessage);

      fprintf (f_out, "   </event>\n");

    }
  while (LLSnodePtr2Next (ListEvents));

  fputs (" </cdaylib>\n", f_out);

  fclose (f_out);


}				/* convert() */

int
main (int argc, char *argv[])
{
  mopts.debug = TRUE;

  LLSsystemInit (3);
  ListEvents = LLScreate (sizeof (EVENT));
  if (ERR_MEMORY == ListEvents)
    {
      fprintf (stderr, "error initilizing linked list (memory error)\n");
    }

  if (3 != argc)
    {
      show_usage ();
      exit (EXIT_FAILURE);
    }

  if (!file_exists (argv[1]))
    {
      fprintf (stderr, T2X_ERR "input file does not exist: %s", in_file);
      return 1;
    }

  library_file_read (argv[1], TRUE);

  library_write_xml (argv[2]);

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

  exit (EXIT_SUCCESS);

}				/* main() */
